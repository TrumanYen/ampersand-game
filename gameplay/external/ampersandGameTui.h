#pragma once

#include <memory>
#include <ncurses.h>

class NcursesStyleManager;
class WindowTui;

namespace gameplay {
enum class ThrusterState;

class ViewModel;
class KeypressHandler;

class AmpersandGameTui {
public:
  AmpersandGameTui(ViewModel &viewModel, NcursesStyleManager &styles,
                   KeypressHandler &keypressHandler);
  ~AmpersandGameTui();

  void run();

private:
  ViewModel &viewModel_;
  NcursesStyleManager &styles_;
  KeypressHandler &keypressHandler_;

  std::unique_ptr<WindowTui> mainWindow_;
  std::unique_ptr<WindowTui> healthBar_;
  std::unique_ptr<WindowTui> timerTui_;
};
} // namespace gameplay
