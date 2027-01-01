#include <mainMenu/useCase/useCase.h>

namespace main_menu {
UseCase::UseCase() : state_(MenuState::Running) {}

UseCase::~UseCase() = default;

MenuState UseCase::menuState() const { return state_; }

void UseCase::quit() { state_ = MenuState::Quit; }

void UseCase::startGame() { state_ = MenuState::ReadyToStartGame; }
} // namespace main_menu
