#pragma once

#include <chrono>
#include <optional>
#include <vector>

namespace settings {
class Settings;
}

namespace main_menu {
class KeypressCalibrator {
public:
  KeypressCalibrator(settings::Settings &settings);
  ~KeypressCalibrator();

  void registerKeypress(
      const std::chrono::time_point<std::chrono::system_clock> &timePoint);
  double progressAsFraction() const;
  bool isComplete() const;

private:
  void clearUntilLastKeypressIfCooldownElapsed();

private:
  settings::Settings &settings_;
  std::vector<std::chrono::system_clock::time_point> keypressTimestamps_;
  bool isComplete_;
  std::optional<std::chrono::system_clock::time_point> cooldownPeriodEnd_;
};
} // namespace main_menu
