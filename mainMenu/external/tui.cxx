#include <chrono>
#include <mainMenu/external/tui.h>

#include <mainMenu/adapter/viewModel.h>
#include <toolkit/tui/external/windowTui.h>

namespace main_menu {
Tui::Tui(NcursesStyleManager &styles, ViewModel &viewModel)
    : viewModel_(viewModel),
      windowTui_(std::make_unique<WindowTui>(viewModel_.window(), styles)) {}

Tui::~Tui() = default;

void Tui::run() {
  nodelay(stdscr, FALSE);
  viewModel_.updateTerminalDimensions(Vector2D<int>(COLS, LINES));
  while (viewModel_.shouldContinue()) {
    // Clear stdscr:
    erase();
    refresh();
    // Draw window:
    windowTui_->refresh();
    doupdate();

    waitForAndHandleKeyPress();
  }
  windowTui_->stop();
}

void Tui::waitForAndHandleKeyPress() {
  int keypress = getch();

  switch (keypress) {
  case 'q':
    viewModel_.quit();
    break;
  case ' ':
    viewModel_.registerKeypress(std::chrono::system_clock::now());
  case KEY_RESIZE:
    viewModel_.updateTerminalDimensions(Vector2D<int>(COLS, LINES));
    break;
  default:
    break;
  }
}
} // namespace main_menu
