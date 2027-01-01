#pragma once

#include <memory>

class NcursesStyleManager;
class WindowTui;

namespace main_menu {

class ViewModel;

class Tui {
public:
  Tui(NcursesStyleManager &styles, ViewModel &viewModel);
  ~Tui();

  void run();

private:
  void waitForAndHandleKeyPress();

private:
  ViewModel &viewModel_;
  std::unique_ptr<WindowTui> windowTui_;
};
} // namespace main_menu
