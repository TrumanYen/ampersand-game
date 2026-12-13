#pragma once

#include <memory>

class NcursesStyleManager;
class GameOverViewModel;
class GameOverTui;

class GameOverContainer {
public:
  GameOverContainer(NcursesStyleManager &styles);
  ~GameOverContainer();

  GameOverTui &presenter();

private:
  std::unique_ptr<GameOverViewModel> viewModel_;
  std::unique_ptr<GameOverTui> tui_;
};
