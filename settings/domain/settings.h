#pragma once

#include <optional>
#include <settings/domain/keyboardCalibration.h>

namespace settings {
class Settings {
public:
  Settings();
  ~Settings();

  void setKeyboardCalibration(const KeyboardCalibration &keyboardCalibration);
  const KeyboardCalibration &keyboardCalibration() const;

private:
  std::optional<KeyboardCalibration> keyboardCalibration_;
};
} // namespace settings
