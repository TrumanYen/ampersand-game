#pragma once

namespace main_menu {

enum class MenuState {
  Running,
  ReadyToStartGame,
  Quit,
};

class UseCase {
public:
  UseCase();
  ~UseCase();

  MenuState menuState() const;

  void quit();
  void startGame();

private:
  MenuState state_;
};
} // namespace main_menu
