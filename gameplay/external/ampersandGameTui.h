#pragma once

#include <memory>
#include <ncurses.h>

class NcursesStyleManager;
class WindowTui;

namespace gameplay {
enum class ThrusterState;
class ViewModel;

class AmpersandGameTui {
public:
  AmpersandGameTui(ViewModel &viewModel, NcursesStyleManager &styles);
  ~AmpersandGameTui();

  void run();

private:
  void handleKeyPresses();

private:
  ViewModel &viewModel_;
  int lastCharReadFromBuffer_;

  std::unique_ptr<WindowTui> mainWindow_;
  std::unique_ptr<WindowTui> healthBar_;
  std::unique_ptr<WindowTui> timerTui_;
  NcursesStyleManager &styles_;
};
} // namespace gameplay
