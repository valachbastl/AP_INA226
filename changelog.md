# Changelog

## [1.0.0] - 2026-02-16

### Added
- Konfigurace s uzivatelskym shuntem, current LSB, zero offsetem a bus voltage scalingem `configure()`
- Cteni napeti `getBusVoltage()`, proudu `getCurrent()`, vykonu `getPower()`, shunt napeti `getShuntVoltage()`
- Hromadne cteni `readAll(voltage, current, power)`
- Reset zarizeni `reset()`
- Overeni identity `verify()` (manufacturer ID + die ID)
