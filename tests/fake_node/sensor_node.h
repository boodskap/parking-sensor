// Stands in for the shared sensor_node.h: settings, a battery, one saved file, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

extern uint16_t fakeBatteryMv;
extern int32_t fakeSensitivity;  // -1: as in config.h
extern int32_t fakeZeroAgain;
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
inline int32_t setting(uint8_t code) {
  if (code == sensorlink::kSensitivity && fakeSensitivity >= 0) return fakeSensitivity;
  if (code == sensorlink::kZeroAgain) return fakeZeroAgain;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
// One small file is enough here
extern uint8_t fakeFile[64];
extern size_t fakeFileSize;
extern int fakeWrites;
inline bool writeFile(const char*, const void* data, size_t size) {
  memcpy(fakeFile, data, size);
  fakeFileSize = size;
  fakeWrites++;
  return true;
}
inline bool readFile(const char*, void* data, size_t size) {
  if (fakeFileSize != size) return false;
  memcpy(data, fakeFile, size);
  return true;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
