#pragma once

#include <chrono>

namespace settings {
struct KeyboardCalibration {
  std::chrono::milliseconds repeatDelay;
  std::chrono::milliseconds repeatPeriod;
};
} // namespace settings
