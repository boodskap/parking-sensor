// Parking sensor: Seeed XIAO nRF52840 + Wio-SX1262 + an MMC5983MA magnetic sensor board, in a flat
// case at the head of a parking bay. It tells the home receiver or a LoRaWAN gateway when the bay is
// taken or free. Deciding that is in bay_watch.h, and reading the magnetic sensor in mmc5983.h.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
// It is a notice, not a safety device: never let it move a gate, a barrier or a bollard.
#include "sensor_node.h"

#include "bay_watch.h"
#include "mmc5983.h"
#include "report_pace.h"

Mmc5983 magnet(D6, D7);  // SCL, SDA
BayWatch bay;
ReportPace pace;

constexpr uint32_t CHECK_EVERY_MS = 600000;  // the chip and the battery, every ten minutes
constexpr uint32_t RETRY_EVERY_MS = 60000;   // the same after a fault
constexpr uint32_t UNFITTED_REPORT_MS = 300000;  // until zero has been set, so that the setting arrives soon
constexpr int BAD_LOOKS = 10;    // failed looks in a row until the sensor counts as broken
constexpr int BAD_CHECKS = 3;    // the same for the check
constexpr float LEAST_FIELD = 50, MOST_FIELD = 7000;  // milligauss: the Earth's field is always there

struct State {
  bool known, there, fault;
  uint32_t count;
  bool operator==(const State& o) const { return known == o.known && there == o.there && fault == o.fault && count == o.count; }
};
State told = {false, false, false, 0}, onItsWay = told;
bool everTold = false, askedEarly = false;
int badLooks = BAD_LOOKS, badChecks = 0;  // broken until it has worked once
bool started = false, batteryEmpty = false;
uint32_t lookedAt = 0, checkedAt = 0, reportedAt = 0;

// The empty bay, kept in flash, because a restart or a change of battery must not learn a parked car
struct SavedZero {
  int32_t number;  // the value of zero_again that it was made for. 0: none yet
  Field empty;
  uint32_t check;
};
constexpr const char* ZERO_FILE = "/zero";
int32_t zeroNumber = 0;      // that of the zero in use
int32_t zeroingNumber = 0;   // that of the zero being made

uint32_t checkOf(const SavedZero& z) {
  const uint8_t key[16] = {};  // only finds damage, so it needs no secret
  uint8_t bytes[sizeof(z.number) + sizeof(z.empty)];
  memcpy(bytes, &z.number, sizeof(z.number));
  memcpy(bytes + sizeof(z.number), &z.empty, sizeof(z.empty));
  return static_cast<uint32_t>(sensorlink::siphash24(key, bytes, sizeof(bytes)));
}
void loadZero() {
  SavedZero saved;
  if (!readFile(ZERO_FILE, &saved, sizeof(saved)) || saved.check != checkOf(saved) || saved.number == 0) return;
  zeroNumber = saved.number;
  bay.useZero(saved.empty);
}
void saveZero() {
  SavedZero saved = {zeroNumber, bay.zeroField(), 0};
  saved.check = checkOf(saved);
  writeFile(ZERO_FILE, &saved, sizeof(saved));
}

// Does what zero_again asks for, once for each new number.
void obeyZeroAgain() {
  const int32_t wanted = setting(sensorlink::kZeroAgain);
  if (wanted == (bay.zeroing() ? zeroingNumber : zeroNumber)) return;
  zeroingNumber = wanted;
  if (wanted != 0) return bay.zero();
  zeroNumber = 0;  // back to a sensor that is not fitted yet
  bay.forget();
}

bool broken() { return badLooks >= BAD_LOOKS || badChecks >= BAD_CHECKS; }
State state() { return {bay.known(), bay.isThere(), broken(), bay.count()}; }

// Now and then: is there charge left, and is the magnetic sensor well?
void check() {
  checkedAt = millis();
  batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
  if (batteryEmpty) return;
  // After a fault it starts the chip afresh, in case only a wire was loose.
  started = started && !broken() ? magnet.centre() : magnet.begin();
  Field field;
  // No field at all means a dead chip, and a huge one a magnet that sticks to the case.
  const bool good = started && magnet.read(field) && strength(field) >= LEAST_FIELD && strength(field) <= MOST_FIELD;
  badChecks = good ? 0 : badChecks < BAD_CHECKS ? badChecks + 1 : BAD_CHECKS;
}

void look() {
  static bool first = true;
  if (first) loadZero();
  const bool unwell = badLooks > 0 || badChecks > 0;
  if (first || millis() - checkedAt >= (unwell ? RETRY_EVERY_MS : CHECK_EVERY_MS)) check();
  const uint32_t now = millis();
  uint32_t step = first ? 0 : now - lookedAt;
  if (step > RETRY_EVERY_MS) step = RETRY_EVERY_MS;
  first = false;
  lookedAt = now;
  if (batteryEmpty) return;
  Field field;
  if (!started || !magnet.read(field)) {
    if (badLooks < BAD_LOOKS) badLooks++;
    return;
  }
  badLooks = 0;
  if (broken()) return;
  obeyZeroAgain();
  if (!bay.look(field, BayWatch::limitFor(setting(sensorlink::kSensitivity)), step)) return;
  zeroNumber = zeroingNumber;
  saveZero();
}

void prepareSensor() {}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  const bool fitted = bay.known() || bay.zeroing();
  const bool news = !everTold || !(state() == told);
  askedEarly = !batteryEmpty && (news || (!fitted && millis() - reportedAt >= UNFITTED_REPORT_MS)) && pace.ready();
  return askedEarly;
}

void measure(sensorlink::Report& report, float) {
  look();
  onItsWay = state();
  if (onItsWay.known && !onItsWay.fault) report.values.add(sensorlink::kVehicle, onItsWay.there);
  report.values.add(sensorlink::kCount, onItsWay.count);
  report.values.add(sensorlink::kSensorFault, onItsWay.fault);
}

void reported(bool delivered) {
  reportedAt = millis();
  if (!delivered) return;  // sensor_node.h itself tries less and less often
  told = onItsWay;
  everTold = true;
  if (askedEarly) pace.used();
}

void setup() { beginNode(); }
void loop() { runNode(); }
