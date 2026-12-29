#ifndef VOLTWATCH_MONITOR_H
#define VOLTWATCH_MONITOR_H

#include <stdint.h>

namespace voltwatch {
constexpr uint8_t WINDOW = 5;
constexpr uint16_t LOW_MV = 2000;
constexpr uint16_t CLEAR_MV = 2200;

// Nominal 5 V reference; display estimate, not a calibrated measurement.
inline uint16_t adcToMv(uint16_t adc) {
  if (adc > 1023) adc = 1023;
  return static_cast<uint16_t>((uint32_t(adc) * 5000 + 511) / 1023);
}

struct Reading {
  uint16_t meanMv;
  bool alarm;
};

class Monitor {
 public:
  Reading push(uint16_t mv) {
    if (mv > 5000) mv = 5000;
    sum_ -= ring_[pos_];
    ring_[pos_] = mv;
    sum_ += mv;
    pos_ = (pos_ + 1) % WINDOW;
    if (count_ < WINDOW) ++count_;
    const uint16_t mean = (sum_ + count_ / 2) / count_;
    if (mean <= LOW_MV) alarm_ = true;
    else if (mean >= CLEAR_MV) alarm_ = false;
    return {mean, alarm_};
  }
 private:
  uint16_t ring_[WINDOW] = {};
  uint16_t sum_ = 0;  // 5 x 5000 fits in 16 bits.
  uint8_t pos_ = 0;
  uint8_t count_ = 0;
  bool alarm_ = false;
};
}
#endif
