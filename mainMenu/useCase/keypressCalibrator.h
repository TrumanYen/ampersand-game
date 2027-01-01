#pragma once

#include <chrono>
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
  settings::Settings &settings_;
  std::vector<std::chrono::time_point<std::chrono::system_clock>>
      keypressTimestamps_;
  bool isComplete_;
};
} // namespace main_menu
