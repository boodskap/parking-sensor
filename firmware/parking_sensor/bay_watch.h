// Decides from the magnetic field whether a vehicle stands in the bay. A car is a lot of steel, which
// bends the Earth's field around it. So the watch knows the field of the empty bay, and looks how far
// the field is from that. It knows nothing about the radio or about saving.
#pragma once
#include <stdint.h>

#include "mmc5983.h"

class BayWatch {
 public:
  // How long the field must stay still until it is taken for that of the empty bay
  static constexpr uint32_t kZeroMs = 60000;
  static constexpr float kStill = 10;  // milligauss: more than this is somebody at work, or a car
  // So many looks in a row must agree before the bay changes. At one look in 2 s that is 10 s, so
  // a car that only drives over or turns here does not count.
  static constexpr int kSureLooks = 5;
  // The empty field is followed over the day, because the chip and the Earth's field drift with the
  // sun. Slowly, and never further from the zero that a person set than 40 % of the limit: a parked
  // car can't become "empty", and the bay is always found empty again (less than 60 %) when it leaves.
  static constexpr float kFollowMs = 2 * 3600000.0f;
  static constexpr float kMostDrift = 0.4f;

  // The change in milligauss that counts as a vehicle, for a sensitivity of 1 to 10. Cars in the
  // next bays make some too, so this is far above the chip's own noise of about 1.
  static float limitFor(int32_t sensitivity) {
    static const float limits[10] = {200, 160, 125, 100, 80, 65, 50, 40, 30, 22};
    return limits[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
  }

  // Learns the empty bay now. Until that is done nothing is known.
  void zero() {
    zeroing_ = true;
    known_ = there_ = false;
    agree_ = 0;
    stillMs_ = 0;
    samples_ = 0;
  }
  // The empty bay from before a restart
  void useZero(const Field& empty) {
    zeroing_ = false;
    known_ = true;
    zero_ = empty_ = empty;
  }
  void forget() { zeroing_ = known_ = there_ = false; }

  // Takes in one look at the field. stepMs: the time since the look before. True: a new zero has
  // just been found, which is worth saving.
  bool look(const Field& now, float limit, uint32_t stepMs) {
    if (zeroing_) return learn(now, stepMs);
    if (!known_) return false;
    const float away = apart(now, empty_);
    // Coming needs the whole limit, and going less than 60 % of it, so that it doesn't flicker.
    const bool other = there_ ? away < limit * 0.6f : away >= limit;
    agree_ = other ? agree_ + 1 : 0;
    if (agree_ >= kSureLooks) {
      agree_ = 0;
      there_ = !there_;
      if (there_) count_++;
    } else if (!there_ && !other) {
      follow(now, stepMs, limit * kMostDrift);
    }
    return false;
  }

  bool known() const { return known_; }  // false until the empty bay is known
  bool zeroing() const { return zeroing_; }
  bool isThere() const { return there_; }
  uint32_t count() const { return count_; }  // arrivals since power-up
  const Field& zeroField() const { return zero_; }

 private:
  bool learn(const Field& now, uint32_t stepMs) {
    if (samples_ > 0 && apart(now, zero_) >= kStill) samples_ = 0, stillMs_ = 0;
    // The mean of all looks since it became still
    samples_++;
    if (samples_ == 1) {
      zero_ = now;
    } else {
      zero_.x += (now.x - zero_.x) / samples_;
      zero_.y += (now.y - zero_.y) / samples_;
      zero_.z += (now.z - zero_.z) / samples_;
      stillMs_ += stepMs;
    }
    if (stillMs_ < kZeroMs) return false;
    useZero(zero_);
    return true;
  }

  void follow(const Field& now, uint32_t stepMs, float most) {
    const float share = stepMs / kFollowMs;
    const Field next = {empty_.x + (now.x - empty_.x) * share, empty_.y + (now.y - empty_.y) * share,
                        empty_.z + (now.z - empty_.z) * share};
    if (apart(next, zero_) < most) empty_ = next;
  }

  bool known_ = false, there_ = false, zeroing_ = false;
  int agree_ = 0;  // looks in a row that say the bay has changed
  int samples_ = 0;
  uint32_t count_ = 0, stillMs_ = 0;
  Field zero_ = {0, 0, 0}, empty_ = {0, 0, 0};
};
