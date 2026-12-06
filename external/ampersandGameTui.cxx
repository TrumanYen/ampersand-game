#include <external/ampersandGameTui.h>

#include <adapter/healthBarViewModel.h>
#include <adapter/tuiWindow.h>
#include <adapter/viewModel.h>
#include <chrono>
#include <external/ncursesStyleManager.h>
#include <thread>
#include <useCase/thrusterState.h>

namespace {
const int TARGET_FPS = 60;
const int FRAME_PERIOD_MS = 1000 / TARGET_FPS;
const int TARGET_KEYPRESS_CAPTURE_FREQ = 10;
const int FRAMES_PER_KEYPRESS_READ = TARGET_FPS / TARGET_KEYPRESS_CAPTURE_FREQ;
} // namespace

AmpersandGameTui::AmpersandGameTui(ViewModel &viewModel)
    : viewModel_(viewModel),
      healthBarWindowState_(
          viewModel.healthBarViewModel().currentHealthBarWindow()),
      healthBarWindow_(nullptr) {
  initscr();
  nodelay(stdscr, TRUE);
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  styles_ = std::make_unique<NcursesStyleManager>();
  running_ = false;
}

AmpersandGameTui::~AmpersandGameTui() {
  if (healthBarWindow_ != nullptr) {
    delwin(healthBarWindow_);
  }
  endwin();
}

void AmpersandGameTui::run() {
  viewModel_.updateTerminalDimensions(COLS, LINES);
  running_ = true;
  int framesSinceLastProcessedKeypresses = 0;

  healthBarWindow_ = newwin(0, 0, 0, 0);
  const Vector2D<int> &healthBarDimensions = healthBarWindowState_.dimensions();
  const Vector2D<int> &healthBarStartLocation =
      healthBarWindowState_.topLeftCorner();
  while (running_) {
    // Should switch over to actually measuring key pressed and release events,
    // because this logic relies on the OS's key repeat rate being faster than
    // the FPS. This is why we're only processing keypresses every 6 frames
    if (framesSinceLastProcessedKeypresses >= FRAMES_PER_KEYPRESS_READ) {
      handleKeyPresses();
      framesSinceLastProcessedKeypresses = 0;
    } else {
      framesSinceLastProcessedKeypresses++;
    }
    viewModel_.incrementTimeMs(FRAME_PERIOD_MS);
    werase(healthBarWindow_);
    erase();

    mvwin(healthBarWindow_, healthBarStartLocation.y, healthBarStartLocation.x);
    wresize(healthBarWindow_, healthBarDimensions.y, healthBarDimensions.x);
    box(healthBarWindow_, 0, 0);
    mvwprintw(healthBarWindow_, healthBarWindowState_.title().location().y,
              healthBarWindowState_.title().location().x,
              healthBarWindowState_.title().string());
    for (const TuiCell &cell : healthBarWindowState_.cells()) {
      mvwaddch(healthBarWindow_, cell.location.y, cell.location.x,
               cell.character | styles_->styleWithColor(cell.color));
    }
    for (const TuiCell &cell : viewModel_.cellsToRender()) {
      mvaddch(cell.location.y, cell.location.x,
              cell.character | styles_->styleWithColor(cell.color));
    }

    wnoutrefresh(stdscr);
    wnoutrefresh(healthBarWindow_);
    doupdate();
    // Quick and dirty timing loop.  Should thread properly later
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_PERIOD_MS));
  }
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
