#pragma once
#include <memory>

class NcursesStyleManager;
class GameOverViewModel;
class WindowTui;

class GameOverTui {
public:
  GameOverTui(NcursesStyleManager &styles, GameOverViewModel &viewModel);
  ~GameOverTui();

  void run();

private:
  NcursesStyleManager &styles_;
  GameOverViewModel &viewModel_;
  std::unique_ptr<WindowTui> windowTui_;
};
