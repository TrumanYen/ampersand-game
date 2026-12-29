#pragma once
#include <memory>

class NcursesStyleManager;
class WindowTui;

namespace game_over {
class GameOverViewModel;

class GameOverTui {
public:
  GameOverTui(NcursesStyleManager &styles, GameOverViewModel &viewModel);
  ~GameOverTui();

  void run();

private:
  void waitForAndHandleKeyPress();

private:
  NcursesStyleManager &styles_;
  GameOverViewModel &viewModel_;
  std::unique_ptr<WindowTui> windowTui_;
};
} // namespace game_over
