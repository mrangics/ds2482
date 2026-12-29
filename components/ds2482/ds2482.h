#pragma once

#include "esphome/core/component.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/components/sensor/sensor.h"
#include <array>
#include <vector>

#ifdef USE_BUTTON
#include "esphome/components/button/button.h"
#endif

namespace esphome {
namespace ds2482 {

class DS2482Component;

struct OneWireSensor {
  sensor::Sensor *sensor_obj;
  uint64_t address;
};

class DS2482Sensor : public sensor::Sensor {};

#ifdef USE_BUTTON
class DS2482ScanButton : public button::Button {
 public:
  void set_parent(DS2482Component *parent) { parent_ = parent; }

 protected:
  void press_action() override;
  DS2482Component *parent_{nullptr};
};
#endif

class DS2482Component : public i2c::I2CDevice, public PollingComponent {
 public:
  void setup() override;
  void update() override;
  void dump_config() override;

  void register_sensor(sensor::Sensor *obj, uint64_t address) {
    this->sensors_.push_back({obj, address});
  }

  void manual_scan();
  bool set_strong_pullup(bool enable);

 protected:
  // Low level I2C helpers
  bool ds2482WriteCmd(uint8_t cmd);
  bool ds2482WriteCmdParam(uint8_t cmd, uint8_t param);
  bool ds2482SetReadPtr(uint8_t ptr);
  bool readStatus(uint8_t &status);
  bool readData(uint8_t &data);
  bool waitIdle(uint8_t &status);

  // 1-Wire primitives
  bool owReset();
  bool owWriteByte(uint8_t b);
  bool owReadBytes(uint8_t *buf, size_t len);
  bool oneWireTriplet(uint8_t dirBit, uint8_t &status);
  bool owSearch(bool first, std::array<uint8_t, 8> &romOut);

  void read_sensors_();

  void search_bus();
  void log_yaml_suggestion(uint64_t address);

  bool lastDeviceFlag_{false};
  uint8_t lastDiscrepancy_{0};
  std::array<uint8_t, 8> rom_{};
  bool init_success_{false};
  bool conversion_pending_{false};

  std::vector<OneWireSensor> sensors_;
  std::vector<uint64_t> found_devices_;
};

#ifdef USE_BUTTON
inline void DS2482ScanButton::press_action() {
  if (this->parent_ != nullptr)
    this->parent_->manual_scan();
}
#endif

}  // namespace ds2482
}  // namespace esphome
