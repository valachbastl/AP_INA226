#pragma once

#include "driver/i2c_master.h"

// INA226 register addresses
#define INA226_REG_CONFIG        0x00
#define INA226_REG_SHUNT_V       0x01
#define INA226_REG_BUS_V         0x02
#define INA226_REG_POWER         0x03
#define INA226_REG_CURRENT       0x04
#define INA226_REG_CALIBRATION   0x05
#define INA226_REG_MASK_ENABLE   0x06
#define INA226_REG_ALERT_LIMIT   0x07
#define INA226_REG_MANUFACTURER  0xFE
#define INA226_REG_DIE_ID        0xFF

class AP_INA226
{
public:
    /**
     * @brief Konstruktor
     * @param bus I2C master bus handle (z i2c_new_master_bus)
     * @param address I2C adresa (0x40 vychozi)
     */
    AP_INA226(i2c_master_bus_handle_t bus, uint8_t address);

    /**
     * @brief Konfigurace mereni
     * @param shuntOhm Hodnota shunt rezistoru [Ohm]
     * @param currentLsbMa Rozliseni proudu [mA] (LSB)
     * @param zeroOffsetMa Offset nuloveho proudu [mA]
     * @param busVScaling Scaling napeti (10000 = 1:1, 10900 = korekce +9%)
     * @return ESP_OK pri uspechu
     */
    esp_err_t configure(float shuntOhm, float currentLsbMa, float zeroOffsetMa = 0.0f, uint16_t busVScaling = 10000);

    /**
     * @brief Precte napeti na sbernici [V]
     * @param voltage Vystupni napeti
     * @return ESP_OK pri uspechu
     */
    esp_err_t getBusVoltage(float &voltage);

    /**
     * @brief Precte proud [mA]
     * @param current Vystupni proud
     * @return ESP_OK pri uspechu
     */
    esp_err_t getCurrent(float &current);

    /**
     * @brief Precte vykon [W]
     * @param power Vystupni vykon
     * @return ESP_OK pri uspechu
     */
    esp_err_t getPower(float &power);

    /**
     * @brief Precte napeti na shuntu [mV]
     * @param voltage Vystupni napeti
     * @return ESP_OK pri uspechu
     */
    esp_err_t getShuntVoltage(float &voltage);

    /**
     * @brief Precte vsechny hodnoty najednou (voltage, current, power)
     * @param voltage Vystupni napeti [V]
     * @param current Vystupni proud [mA]
     * @param power Vystupni vykon [W]
     * @return ESP_OK pri uspechu
     */
    esp_err_t readAll(float &voltage, float &current, float &power);

    /**
     * @brief Provede reset zarizeni
     * @return ESP_OK pri uspechu
     */
    esp_err_t reset();

    /**
     * @brief Overi identitu zarizeni (manufacturer ID + die ID)
     * @return ESP_OK pokud je zarizeni INA226
     */
    esp_err_t verify();

private:
    i2c_master_dev_handle_t _dev;
    float _currentLsb;
    float _zeroOffset;
    float _busVScale;

    esp_err_t _readReg(uint8_t reg, uint16_t &value);
    esp_err_t _writeReg(uint8_t reg, uint16_t value);
};
