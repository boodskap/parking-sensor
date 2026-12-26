// Runs the sketch itself against a pretend chip and pretend cars. Runs on a computer: tests/run.sh
#include <cstdio>

#include "fake_chip.h"
#include "parking_sensor.ino"

uint32_t fakeMs = 0;
double fakeSeconds = 0;
uint8_t fakeOut[16], fakeMode[16];
uint16_t fakeBatteryMv = 4000;
int32_t fakeSensitivity = -1, fakeZeroAgain = 0;
uint8_t fakeFile[64];
size_t fakeFileSize = 0;
int fakeWrites = 0;
FakeChip chip;
void fakePin(uint8_t pin, bool pulledLow) { if (pin == D6 || pin == D7) chip.wire(pin == D6, pulledLow); }
bool fakeLevel(uint8_t pin) { return chip.level(pin == D6); }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static uint32_t roundAt = 0;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
  roundAt = millis();
}
// Sleeps as sensor_node.h does, and sends an early report no sooner than 5 s after the last.
static void sleepS(double seconds) {
  const double end = fakeSeconds + seconds;
  while (fakeSeconds < end) {
    if (reportNow() && millis() - roundAt >= 5000) {
      early++;
      round();
    }
    CHECK(fakeMode[D6] != OUTPUT && fakeMode[D7] != OUTPUT);  // both wires let go, or they drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static bool says(int vehicle, int count, int fault) {
  return last.values.get(sensorlink::kVehicle, -1) == vehicle && last.values.get(sensorlink::kCount, -1) == count &&
         last.values.get(sensorlink::kSensorFault, -1) == fault;
}

// The field of the empty bay, and cars as magnets. A whole car is about 200 A m2 (J. H. Marshall's
// measurements of 1978). Close by it is not one magnet, so here it is three: the engine and front
// axle, the middle, and the rear axle, 0.45 m above the sensor. 1e-7 T = 1 mG.
static float eX = 380, eY = 40, eZ = 120;
static void empty() { chip.x = eX, chip.y = eY, chip.z = eZ; }
static void magnetAt(float x, float y, float z, float mx, float my, float mz) {
  const float r = sqrtf(x * x + y * y + z * z), r3 = r * r * r, dot = (x * mx + y * my + z * mz) / (r * r);
  chip.x += (3 * x * dot - mx) / r3;
  chip.y += (3 * y * dot - my) / r3;
  chip.z += (3 * z * dot - mz) / r3;
}
// ahead: from the sensor to the front axle, along the bay. side: from the sensor to the car's middle.
static void addCar(float ahead, float side, float share = 1, float turn = 1) {
  magnetAt(ahead, side, 0.45f, 60 * share, 25 * turn * share, -65 * share);
  magnetAt(ahead + 1.3f, side, 0.55f, 25 * share, 10 * turn * share, -20 * share);
  magnetAt(ahead + 2.6f, side, 0.45f, 35 * share, 15 * turn * share, -35 * share);
}
static float change() { return apart({chip.x, chip.y, chip.z}, {eX, eY, eZ}); }

int main() {
  // Not fitted yet: it says no word about the bay, and reports every 5 minutes so that zero_again arrives soon
  empty();
  setup();
  round();
  CHECK(says(-1, 0, 0));
  sleepS(3600);
  std::printf("before it is fitted: %d reports in the first hour\n", early);
  CHECK(early >= 11 && early <= 13 && says(-1, 0, 0) && fakeWrites == 0);

  // Zero is asked for while somebody still tightens the last screw with a steel spanner
  early = 0;
  fakeZeroAgain = 1;
  for (int i = 0; i < 60; i++) {
    chip.y = eY + (i % 3) * 25;
    sleepS(2);
  }
  empty();
  CHECK(!bay.known());
  sleepS(80);
  CHECK(bay.known() && says(0, 0, 0) && fakeWrites == 1 && zeroNumber == 1);
  sleepS(24 * 3600);
  CHECK(early == 1 && fakeWrites == 1);  // the same number again does nothing

  // The whole reading: with the chip's own error and 50 Hz taken away
  Field f;
  CHECK(magnet.read(f) && apart(f, {eX, eY, eZ}) < 3);

  // How strong is each case? Printed for the README.
  struct { const char* what; float ahead; } places[] = {{"right over the front axle", 0}, {"at a wheel stop, 0.35 m before it", 0.35f},
                                                       {"car stops 0.5 m short", 0.85f}, {"car stops 1 m short", 1.35f},
                                                       {"backed in: over the rear axle", -2.6f}, {"backed in, at a wheel stop", -2.95f}};
  for (const auto& p : places) { empty(); addCar(p.ahead, 0); std::printf("own car, %-36s %5.0f mG\n", p.what, change()); }
  empty(); addCar(0.35f, 2.5f); std::printf("one car in the next bay, 2.5 m                %5.0f mG\n", change());
  empty(); addCar(0.35f, 2.5f); addCar(0.35f, -2.5f, 1, -1); std::printf("cars in both next bays, 2.5 m                 %5.0f mG\n", change());
  empty(); addCar(0.35f, 2.2f); addCar(0.35f, -2.2f, 1, -1); std::printf("cars in both next bays, 2.2 m                 %5.0f mG\n", change());
  empty();

  // A car comes and parks, stays two weeks while the days warm and cool the chip, and leaves
  early = 0;
  addCar(0, 0.2f);
  sleepS(30);
  CHECK(early == 1 && says(1, 1, 0));
  for (int day = 0; day < 14; day++) {
    chip.x += 12; sleepS(12 * 3600);
    chip.x -= 12; sleepS(12 * 3600);
  }
  CHECK(early == 1 && says(1, 1, 0));
  empty();
  sleepS(30);
  CHECK(early == 2 && says(0, 1, 0));

  // One that only drives over is not parked
  addCar(0, 0); sleepS(7); empty(); sleepS(60);
  CHECK(early == 2 && bay.count() == 1);

  // Cars in both next bays, for a day and night: not ours. Then ours comes too, and goes
  addCar(-0.3f, 2.5f); addCar(-0.3f, -2.5f, 1, -1);
  sleepS(24 * 3600);
  CHECK(!bay.isThere() && bay.count() == 1);
  addCar(0, 0);
  sleepS(30);
  CHECK(says(1, 2, 0));
  empty(); addCar(-0.3f, 2.5f); addCar(-0.3f, -2.5f, 1, -1);
  sleepS(30);
  CHECK(says(0, 2, 0));
  empty();
  sleepS(30);
  CHECK(!bay.isThere() && bay.count() == 2);
  sleepS(12 * 3600);

  // A car that creeps in very slowly must not be followed until it seems to be the empty bay
  for (int i = 0; i < 24 * 60; i++) {
    empty();
    addCar(3.0f - 3.0f * i / (24 * 60), 0);
    sleepS(60);
  }
  CHECK(bay.isThere());
  empty();
  sleepS(60);
  CHECK(!bay.isThere());

  // The day warms the chip up by 12 mG and cools it again: nobody parks. At every sensitivity
  for (int s = 1; s <= 10; s++) {
    fakeSensitivity = s;
    const uint32_t before = bay.count();
    for (int i = 0; i < 720; i++) { chip.x = eX + 12 * sinf(2 * M_PI * i / 720); sleepS(120); }
    CHECK(bay.count() == before);
  }
  fakeSensitivity = -1;

  // The battery is changed with a car there: the program starts again and still knows the empty bay
  addCar(0, 0);
  bay = BayWatch();
  zeroNumber = 0;
  loadZero();
  sleepS(30);
  CHECK(bay.known() && bay.isThere() && bay.count() == 1);
  // The case is screwed down again, turned by half a degree
  empty(); chip.x += 1; chip.y += 4;
  sleepS(60);
  CHECK(!bay.isThere());
  // A damaged file is not believed
  fakeFile[5] ^= 1;
  bay = BayWatch();
  zeroNumber = 0;
  loadZero();
  CHECK(!bay.known());
  empty();
  sleepS(120);
  CHECK(bay.known() && zeroNumber == 1);  // zero_again still asks for number 1, so it learns afresh

  // A steel post is put up next to it. That looks like a car, until zero is set again
  eX += 90;
  empty();
  sleepS(60);
  CHECK(says(1, 1, 0));
  fakeZeroAgain = 7;
  sleepS(90);
  CHECK(says(0, 1, 0) && zeroNumber == 7);
  addCar(0, 0);
  sleepS(30);
  CHECK(says(1, 2, 0));
  empty();
  sleepS(30);

  // Back to "not fitted", as after the command "defaults"
  fakeZeroAgain = 0;
  sleepS(30);
  CHECK(says(-1, 2, 0));
  fakeZeroAgain = 8;
  sleepS(90);
  CHECK(says(0, 2, 0));

  // One bad measurement is not a car
  uint32_t before = bay.count();
  for (int i = 0; i < 600; i++) { chip.spike = 300; sleepS(11); }
  CHECK(bay.count() == before);
  // Nor is a power cable that is switched on
  chip.mains = 100;
  sleepS(3 * 3600);
  CHECK(bay.count() == before && !bay.isThere());
  chip.mains = 0;

  // The receiver was off while a car came and went: the count tells it afterwards
  receiverThere = false;
  addCar(0, 0); sleepS(600); empty(); sleepS(60);
  receiverThere = true;
  sleepS(600);
  CHECK(says(0, before + 1, 0));

  // A wire comes off, and on again. The car that was there is told again
  sleepS(3600);
  addCar(0, 0);
  sleepS(30);
  early = 0;
  chip.there = false;
  sleepS(60);
  CHECK(early == 1 && says(-1, before + 2, 1));
  chip.there = true;
  sleepS(70);
  CHECK(early == 2 && says(1, before + 2, 0));
  empty();
  sleepS(30);

  // A chip that answers but feels nothing, and a magnet on the case
  chip.dead = true;
  sleepS(20 * 60);
  CHECK(says(-1, last.values.get(sensorlink::kCount, -1), 1));
  chip.dead = false;
  sleepS(20 * 60);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 0);
  chip.z = 7900;
  sleepS(40 * 60);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 1);
  empty();
  sleepS(20 * 60);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 0 && !bay.isThere());

  // An empty battery sends nothing and leaves the chip alone
  fakeBatteryMv = 3200;
  sleepS(601);
  early = 0;
  const int measured = chip.measurements;
  addCar(0, 0);
  sleepS(1200);
  CHECK(early == 0 && chip.measurements == measured);
  empty();
  fakeBatteryMv = 4000;
  sleepS(1200);

  // A bay as busy as a drive-through: twelve reports, then one every five minutes, and the count has all
  sleepS(3600);
  before = bay.count();
  early = 0;
  for (int i = 0; i < 240; i++) { addCar(0, 0); sleepS(60); empty(); sleepS(60); }
  std::printf("%lu cars in 8 hours: %d early reports\n", static_cast<unsigned long>(bay.count() - before), early);
  CHECK(bay.count() - before == 240 && early <= 12 + 8 * 12 + 2);
  sleepS(11 * 60);
  CHECK(says(0, before + 240, 0));

  std::printf(failures ? "%d checks failed\n" : "All parking sensor checks passed\n", failures);
  return failures != 0;
}
