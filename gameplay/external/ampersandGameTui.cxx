#include <gameplay/external/ampersandGameTui.h>

#include <chrono>
#include <gameplay/adapter/statusBarViewModel.h>
#include <gameplay/adapter/viewModel.h>
#include <gameplay/useCase/thrusterState.h>
#include <thread>
#include <toolkit/tui/external/ncursesStyleManager.h>
#include <toolkit/tui/external/windowTui.h>

namespace {
const int TARGET_FPS = 60;
const int FRAME_PERIOD_MS = 1000 / TARGET_FPS;
const int TARGET_KEYPRESS_CAPTURE_FREQ = 10;
const int FRAMES_PER_KEYPRESS_READ = TARGET_FPS / TARGET_KEYPRESS_CAPTURE_FREQ;
} // namespace

AmpersandGameTui::AmpersandGameTui(ViewModel &viewModel,
                                   NcursesStyleManager &styles)
    : viewModel_(viewModel), styles_(styles) {
  nodelay(stdscr, TRUE);
  healthBar_ = std::make_unique<WindowTui>(
      viewModel_.statusBarViewModel().currentHealthBarWindow(), styles_);
  timerTui_ = std::make_unique<WindowTui>(
      viewModel_.statusBarViewModel().timerWindow(), styles_);

  running_ = false;
}

AmpersandGameTui::~AmpersandGameTui() = default;

void AmpersandGameTui::run() {
  viewModel_.updateTerminalDimensions(COLS, LINES);
  running_ = true;
  int framesSinceLastProcessedKeypresses = 0;

  while (running_ && viewModel_.shouldContinueRunning()) {
    // Should switch over to actually measuring key pressed and release events,
    // because this logic relies on the OS's key repeat rate being faster than
    // the FPS. This is why we're only processing keypresses every 6 frames
    if (framesSinceLastProcessedKeypresses >= FRAMES_PER_KEYPRESS_READ) {
      handleKeyPresses();
      framesSinceLastProcessedKeypresses = 0;
    } else {
    }
    framesSinceLastProcessedKeypresses++;
    viewModel_.incrementTimeMs(FRAME_PERIOD_MS);
    erase();

    for (const TuiCell &cell : viewModel_.cellsToRender()) {
      mvaddch(cell.location.y, cell.location.x,
              cell.character | styles_.styleWithColor(cell.color));
    }

    wnoutrefresh(stdscr);
    healthBar_->refresh();
    timerTui_->refresh();
    doupdate();
    // Quick and dirty timing loop.  Should thread properly later
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_PERIOD_MS));
  }

  healthBar_->stop();
  timerTui_->stop();
  erase();
  refresh();
}
void AmpersandGameTui::handleKeyPresses() {
  // There may be many read from the buffer.  We should process all of them.
  ThrusterState commandedThrusterState = ThrusterState::Off;
  do {
    lastCharReadFromBuffer_ = getch();
    switch (lastCharReadFromBuffer_) {
    case 'h':
      commandedThrusterState = ThrusterState::Left;
      break;
    case 'l':
      commandedThrusterState = ThrusterState::Right;
      break;
    case 'j':
      commandedThrusterState = ThrusterState::Down;
      break;
    case 'k':
      commandedThrusterState = ThrusterState::Up;
      break;
    case 'q':
      running_ = false;
      break;
    case KEY_RESIZE:
      viewModel_.updateTerminalDimensions(COLS, LINES);
    default:
      break;
    }
  } while (lastCharReadFromBuffer_ != ERR);
  viewModel_.setThrusterState(commandedThrusterState);
}
