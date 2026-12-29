#include <cassert>
#include <cstdio>
#include "monitor.h"

using voltwatch::Monitor;
int main() {
  assert(voltwatch::adcToMv(0) == 0);
  assert(voltwatch::adcToMv(1023) == 5000);
  assert(voltwatch::adcToMv(512) == 2502);
  assert(voltwatch::adcToMv(1024) == 5000);
  Monitor initial;
  assert(initial.push(3000).meanMv == 3000);
  Monitor threshold;
  assert(threshold.push(2000).alarm);
  for (int i = 0; i < 10; ++i) assert(threshold.push(2100).alarm);
  for (int i = 0; i < 4; ++i) assert(threshold.push(2200).alarm);
  assert(!threshold.push(2200).alarm);
  Monitor noise;
  for (int i = 0; i < 5; ++i) assert(!noise.push(3000).alarm);
  assert(noise.push(0).meanMv == 2400);
  Monitor step;
  for (int i = 0; i < 5; ++i) assert(!step.push(3000).alarm);
  for (int i = 0; i < 3; ++i) assert(!step.push(1700).alarm);
  assert(step.push(1700).alarm);
  assert(step.push(1700).meanMv == 1700);
  assert(step.push(2100).alarm);
  for (int i = 0; i < 2; ++i) assert(step.push(2600).alarm);
  assert(!step.push(2600).alarm);
  puts("PASS: ADC conversion, startup, 2.00/2.20 V hysteresis, noise and step response.");
}
