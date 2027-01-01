#include <gameplay/external/ampersandGameTui.h>

#include <chrono>
#include <gameplay/adapter/statusBarViewModel.h>
#include <gameplay/adapter/viewModel.h>
#include <gameplay/external/keypressHandler.h>
#include <gameplay/useCase/thrusterState.h>
#include <thread>
#include <toolkit/tui/external/ncursesStyleManager.h>
#include <toolkit/tui/external/windowTui.h>

namespace {
const int TARGET_FPS = 60;
const int FRAME_PERIOD_MS = 1000 / TARGET_FPS;
} // namespace

namespace gameplay {
AmpersandGameTui::AmpersandGameTui(ViewModel &viewModel,
                                   NcursesStyleManager &styles,
                                   KeypressHandler &keypressHandler)
    : viewModel_(viewModel), styles_(styles),
      keypressHandler_(keypressHandler) {
  nodelay(stdscr, TRUE);
  mainWindow_ = std::make_unique<WindowTui>(viewModel_.mainWindow(), styles_);
  healthBar_ = std::make_unique<WindowTui>(
      viewModel_.statusBarViewModel().currentHealthBarWindow(), styles_);
  timerTui_ = std::make_unique<WindowTui>(
      viewModel_.statusBarViewModel().timerWindow(), styles_);
}

AmpersandGameTui::~AmpersandGameTui() = default;

void AmpersandGameTui::run() {
  viewModel_.updateTerminalDimensions(COLS, LINES);

  while (viewModel_.shouldContinueRunning()) {
    keypressHandler_.readKeypresses();
    viewModel_.incrementTimeMs(FRAME_PERIOD_MS);
    erase();
    wnoutrefresh(stdscr);
    mainWindow_->refresh();
    healthBar_->refresh();
    timerTui_->refresh();
    doupdate();
    // Quick and dirty timing loop.  Should thread properly later
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_PERIOD_MS));
  }

  mainWindow_->stop();
  healthBar_->stop();
  timerTui_->stop();
  erase();
  refresh();
}
} // namespace gameplay
