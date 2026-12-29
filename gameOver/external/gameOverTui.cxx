#include <gameOver/external/gameOverTui.h>

#include <gameOver/adapter/gameOverViewModel.h>
#include <ncurses.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/external/windowTui.h>

namespace game_over {
GameOverTui::GameOverTui(NcursesStyleManager &styles,
                         GameOverViewModel &viewModel)
    : styles_(styles), viewModel_(viewModel),
      windowTui_(
          std::make_unique<WindowTui>(viewModel_.windowState(), styles_)) {}

GameOverTui::~GameOverTui() = default;

void GameOverTui::run() {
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

void GameOverTui::waitForAndHandleKeyPress() {
  int keypress = getch();

  switch (keypress) {
  case 'q':
    viewModel_.quit();
    break;
  case KEY_RESIZE:
    viewModel_.updateTerminalDimensions(Vector2D<int>(COLS, LINES));
    break;
  default:
    break;
  }
}
} // namespace game_over
