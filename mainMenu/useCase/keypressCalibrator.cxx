#include <chrono>
#include <mainMenu/useCase/keypressCalibrator.h>

#include <settings/domain/settings.h>

namespace {
const size_t NUM_REQUIRED_KEYPRESSES = 5;
const float REPEAT_PERIOD_LENIENCY_MULTIPLIER = 1.2;
} // namespace

namespace main_menu {
KeypressCalibrator::KeypressCalibrator(settings::Settings &settings)
    : settings_(settings), keypressTimestamps_(), isComplete_(false) {}

KeypressCalibrator::~KeypressCalibrator() = default;

void KeypressCalibrator::registerKeypress(
    const std::chrono::time_point<std::chrono::system_clock> &timePoint) {
  keypressTimestamps_.push_back(timePoint);
  if (keypressTimestamps_.size() >= NUM_REQUIRED_KEYPRESSES) {
    std::chrono::system_clock::duration repeatDelay =
        keypressTimestamps_[1] - keypressTimestamps_[0];
    std::chrono::system_clock::duration averageRepeatPeriod =
        (keypressTimestamps_[keypressTimestamps_.size() - 1] -
         keypressTimestamps_[1]) /
        (keypressTimestamps_.size() - 2);
    settings::KeyboardCalibration results = {
        std::chrono::duration_cast<std::chrono::milliseconds>(repeatDelay),
        std::chrono::duration_cast<std::chrono::milliseconds>(
            averageRepeatPeriod * REPEAT_PERIOD_LENIENCY_MULTIPLIER)};
    settings_.setKeyboardCalibration(results);
    isComplete_ = true;
  }
}

double KeypressCalibrator::progressAsFraction() const {
  return static_cast<double>(keypressTimestamps_.size()) /
         static_cast<double>(NUM_REQUIRED_KEYPRESSES);
}

bool KeypressCalibrator::isComplete() const { return isComplete_; }
} // namespace main_menu
