#include <chrono>
#include <settings/domain/settings.h>

namespace {
const settings::KeyboardCalibration DEFAULT_KEYBOARD_CALIBRATION{
    std::chrono::milliseconds(500), std::chrono::milliseconds(40)};
}

namespace settings {
Settings::Settings() {}

Settings::~Settings() = default;

void Settings::setKeyboardCalibration(
    const KeyboardCalibration &keyboardCalibration) {
  keyboardCalibration_ = keyboardCalibration;
}

const KeyboardCalibration &Settings::keyboardCalibration() const {
  if (keyboardCalibration_.has_value()) {
    return *keyboardCalibration_;
  }
  return DEFAULT_KEYBOARD_CALIBRATION;
}
} // namespace settings
