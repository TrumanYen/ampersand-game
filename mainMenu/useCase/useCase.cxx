#include <mainMenu/useCase/useCase.h>

#include <mainMenu/useCase/keypressCalibrator.h>

namespace main_menu {
UseCase::UseCase(settings::Settings &settings)
    : keypressCalibrator_(std::make_unique<KeypressCalibrator>(settings)),
      state_(MenuState::Running) {}

UseCase::~UseCase() = default;

MenuState UseCase::menuState() const { return state_; }

double UseCase::calibrationProgressAsFraction() const {
  return keypressCalibrator_->progressAsFraction();
}

void UseCase::quit() { state_ = MenuState::Quit; }

void UseCase::registerKeypress(
    const std::chrono::system_clock::time_point &timePoint) {
  keypressCalibrator_->registerKeypress(timePoint);
  if (keypressCalibrator_->isComplete()) {
    state_ = MenuState::ReadyToStartGame;
  }
}
} // namespace main_menu
