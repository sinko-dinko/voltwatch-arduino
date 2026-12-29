#include <Arduino.h>
#include "monitor.h"

constexpr uint32_t SAMPLE_MS = 100;
uint32_t lastSample = 0;
voltwatch::Monitor monitor;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("time_ms,adc,raw_mv,mean_mv,alarm"));
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  const uint16_t adc = analogRead(A0);
  const uint16_t mv = voltwatch::adcToMv(adc);
  const voltwatch::Reading reading = monitor.push(mv);
  digitalWrite(LED_BUILTIN, reading.alarm ? HIGH : LOW);

  Serial.print(now);
  Serial.print(',');
  Serial.print(adc);
  Serial.print(',');
  Serial.print(mv);
  Serial.print(',');
  Serial.print(reading.meanMv);
  Serial.print(',');
  Serial.println(reading.alarm ? 1 : 0);
}
