#include <mainMenu/useCase/keypressCalibrator.h>

#include <chrono>
#include <optional>
#include <settings/domain/settings.h>

namespace {
const size_t NUM_REQUIRED_KEYPRESSES = 5;
const float REPEAT_PERIOD_LENIENCY_MULTIPLIER = 1.2;

// This cooldown period is used to delineate distinct attempts at calibration.
// (When the cooldown period elapses, subsequent keypresses are considered part
// of a new calibration attempt).  When a calibration fails, the user must wait
// for the duration of the cooldown period before reattempting.
const std::chrono::system_clock::duration
    COOLDOWN_PERIOD(std::chrono::milliseconds(750));
const int MAX_ALLOWED_REPEAT_PERIOD_VARIANCE_MS_SQUARED = 2;
} // namespace

namespace main_menu {
KeypressCalibrator::KeypressCalibrator(settings::Settings &settings)
    : settings_(settings), keypressTimestamps_(), isComplete_(false) {}

KeypressCalibrator::~KeypressCalibrator() = default;

void KeypressCalibrator::registerKeypress(
    const std::chrono::time_point<std::chrono::system_clock> &timePoint) {
  if (cooldownPeriodEnd_.has_value()) {
    if (std::chrono::system_clock::now() < *cooldownPeriodEnd_) {
      cooldownPeriodEnd_ = std::chrono::system_clock::now() + COOLDOWN_PERIOD;
      return;
    } else {
      cooldownPeriodEnd_ = std::nullopt;
    }
  }
  keypressTimestamps_.push_back(timePoint);
  clearUntilLastKeypressIfCooldownElapsed();
  if (keypressTimestamps_.size() >= NUM_REQUIRED_KEYPRESSES) {
    std::chrono::system_clock::duration repeatDelay =
        keypressTimestamps_[1] - keypressTimestamps_[0];
    std::chrono::system_clock::duration averageRepeatPeriod =
        (keypressTimestamps_[keypressTimestamps_.size() - 1] -
         keypressTimestamps_[1]) /
        (keypressTimestamps_.size() - 2);
    int sumOfSquaresMsSquared = 0;
    for (int i = 2; i < keypressTimestamps_.size(); i++) {
      std::chrono::system_clock::duration timeBetweenPresses =
          keypressTimestamps_[i] - keypressTimestamps_[i - 1];
      int deviationMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                            timeBetweenPresses - averageRepeatPeriod)
                            .count();
      sumOfSquaresMsSquared += (deviationMs * deviationMs);
    }
    int varianceMsSquared =
        sumOfSquaresMsSquared / (keypressTimestamps_.size() - 2);
    if (varianceMsSquared >= MAX_ALLOWED_REPEAT_PERIOD_VARIANCE_MS_SQUARED) {
      keypressTimestamps_.clear();
      cooldownPeriodEnd_ = std::chrono::system_clock::now() + COOLDOWN_PERIOD;
    } else {
      settings::KeyboardCalibration results = {
          std::chrono::duration_cast<std::chrono::milliseconds>(repeatDelay),
          std::chrono::duration_cast<std::chrono::milliseconds>(
              averageRepeatPeriod * REPEAT_PERIOD_LENIENCY_MULTIPLIER)};
      settings_.setKeyboardCalibration(results);
      isComplete_ = true;
    }
  }
}

double KeypressCalibrator::progressAsFraction() const {
  return static_cast<double>(keypressTimestamps_.size()) /
         static_cast<double>(NUM_REQUIRED_KEYPRESSES);
}

bool KeypressCalibrator::isComplete() const { return isComplete_; }

void KeypressCalibrator::clearUntilLastKeypressIfCooldownElapsed() {
  if (keypressTimestamps_.size() < 2) {
    return;
  }
  std::chrono::system_clock::duration timeBetweenLastTwoKeypresses =
      keypressTimestamps_[keypressTimestamps_.size() - 1] -
      keypressTimestamps_[keypressTimestamps_.size() - 2];
  if (timeBetweenLastTwoKeypresses > COOLDOWN_PERIOD) {
    keypressTimestamps_.erase(keypressTimestamps_.begin(),
                              keypressTimestamps_.end() - 1);
  }
}
} // namespace main_menu
