#include <gameOver/external/gameOverTui.h>

#include <toolkit/tui/external/windowTui.h>
#include <gameOver/adapter/gameOverViewModel.h>
#include <ncurses.h>

GameOverTui::GameOverTui(NcursesStyleManager &styles,
                         GameOverViewModel &viewModel)
    : styles_(styles), viewModel_(viewModel),
      windowTui_(
          std::make_unique<WindowTui>(viewModel_.windowState(), styles_)) {}

GameOverTui::~GameOverTui() = default;

void GameOverTui::run() {
  nodelay(stdscr, FALSE);
  bool running = true;
  while (running) {
    windowTui_->refresh();
    doupdate();
    char keypress = getch();
    if (keypress == 'q') {
      running = false;
    }
  }
  windowTui_->stop();
}
