#include <cstdio>
#include "monitor.h"
int main() {
  const unsigned samples[] = {614,614,614,614,614,0,614,614,614,614,614,
    348,348,348,348,348,430,430,430,430,430,532,532,532,532,532};
  voltwatch::Monitor monitor;
  puts("time_ms,adc,raw_mv,mean_mv,alarm");
  unsigned i = 0;
  for (const auto adc : samples) {
    const auto mv = voltwatch::adcToMv(adc);
    const auto r = monitor.push(mv);
    std::printf("%u,%u,%u,%u,%u\n", i++ * 100U, adc,
                unsigned(mv), unsigned(r.meanMv), unsigned(r.alarm));
  }
}
