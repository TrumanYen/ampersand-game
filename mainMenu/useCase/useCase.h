#pragma once

#include <chrono>
#include <memory>

namespace settings {
class Settings;
}

namespace main_menu {

class KeypressCalibrator;

enum class MenuState {
  Running,
  ReadyToStartGame,
  Quit,
};

class UseCase {
public:
  UseCase(settings::Settings &settings);
  ~UseCase();

  MenuState menuState() const;
  double calibrationProgressAsFraction() const;

  void quit();
  void registerKeypress(const std::chrono::system_clock::time_point &timePoint);

private:
  std::unique_ptr<KeypressCalibrator> keypressCalibrator_;
  MenuState state_;
};
} // namespace main_menu
