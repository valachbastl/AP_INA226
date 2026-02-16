#include "AP_INA226.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <cmath>

AP_INA226::AP_INA226(i2c_master_bus_handle_t bus, uint8_t address)
    : _currentLsb(0), _zeroOffset(0), _busVScale(1.0f)
{
    i2c_device_config_t dev_cfg = {};
    dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dev_cfg.device_address = address;
    dev_cfg.scl_speed_hz = 100000;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &_dev));
}

esp_err_t AP_INA226::configure(float shuntOhm, float currentLsbMa, float zeroOffsetMa, uint16_t busVScaling)
{
    _currentLsb = currentLsbMa / 1000.0f;  // mA -> A
    _zeroOffset = zeroOffsetMa / 1000.0f;   // mA -> A
    _busVScale = (float)busVScaling / 10000.0f;

    // Calibration register = 0.00512 / (current_LSB * R_shunt)
    uint16_t calib = (uint16_t)roundf(0.00512f / (_currentLsb * shuntOhm));

    return _writeReg(INA226_REG_CALIBRATION, calib);
}

esp_err_t AP_INA226::getBusVoltage(float &voltage)
{
    uint16_t raw;
    esp_err_t ret = _readReg(INA226_REG_BUS_V, raw);
    if (ret != ESP_OK) return ret;

    // LSB = 1.25 mV, se scalingem
    voltage = (float)raw * 1.25e-3f * _busVScale;
    return ESP_OK;
}

esp_err_t AP_INA226::getCurrent(float &current)
{
    uint16_t raw;
    esp_err_t ret = _readReg(INA226_REG_CURRENT, raw);
    if (ret != ESP_OK) return ret;

    // Signed value, vysledek v mA
    int16_t signed_raw = (int16_t)raw;
    current = ((float)signed_raw * _currentLsb - _zeroOffset) * 1000.0f;
    return ESP_OK;
}

esp_err_t AP_INA226::getPower(float &power)
{
    uint16_t raw;
    esp_err_t ret = _readReg(INA226_REG_POWER, raw);
    if (ret != ESP_OK) return ret;

    // Power LSB = 25 * current_LSB
    power = (float)raw * _currentLsb * 25.0f;
    return ESP_OK;
}

esp_err_t AP_INA226::getShuntVoltage(float &voltage)
{
    uint16_t raw;
    esp_err_t ret = _readReg(INA226_REG_SHUNT_V, raw);
    if (ret != ESP_OK) return ret;

    // Signed, LSB = 2.5 uV -> mV
    int16_t signed_raw = (int16_t)raw;
    voltage = (float)signed_raw * 2.5e-3f;
    return ESP_OK;
}

esp_err_t AP_INA226::readAll(float &voltage, float &current, float &power)
{
    esp_err_t ret = getBusVoltage(voltage);
    if (ret != ESP_OK) return ret;

    ret = getCurrent(current);
    if (ret != ESP_OK) return ret;

    return getPower(power);
}

esp_err_t AP_INA226::reset()
{
    // Bit 15 = reset
    return _writeReg(INA226_REG_CONFIG, 0x8000);
}

esp_err_t AP_INA226::verify()
{
    uint16_t mfr, die;
    esp_err_t ret = _readReg(INA226_REG_MANUFACTURER, mfr);
    if (ret != ESP_OK) return ret;

    ret = _readReg(INA226_REG_DIE_ID, die);
    if (ret != ESP_OK) return ret;

    // Manufacturer ID = 0x5449 ("TI"), Die ID = 0x2260
    if (mfr != 0x5449 || die != 0x2260) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    return ESP_OK;
}

esp_err_t AP_INA226::_readReg(uint8_t reg, uint16_t &value)
{
    uint8_t data[2];
    esp_err_t ret = i2c_master_transmit_receive(_dev, &reg, 1, data, 2, 100);
    if (ret != ESP_OK) return ret;

    // Big-endian -> uint16
    value = ((uint16_t)data[0] << 8) | data[1];
    return ESP_OK;
}

esp_err_t AP_INA226::_writeReg(uint8_t reg, uint16_t value)
{
    uint8_t data[3];
    data[0] = reg;
    data[1] = (value >> 8) & 0xFF;  // MSB
    data[2] = value & 0xFF;         // LSB

    return i2c_master_transmit(_dev, data, 3, 100);
}
