#include <chrono>
#include <gameplay/external/keypressHandler.h>

#include <gameplay/adapter/viewModel.h>
#include <gameplay/useCase/thrusterState.h>
#include <ncurses.h>
#include <optional>
#include <settings/domain/settings.h>

namespace gameplay {
KeypressHandler::KeypressHandler(ViewModel &viewModel,
                                 const settings::Settings &settings)
    : viewModel_(viewModel), settings_(settings),
      timeLastThrusterStateUpdated_(
          std::chrono::system_clock::duration::zero()),
      inferredThrusterState_(ThrusterState::Off), inGracePeriod_(true) {}

KeypressHandler::~KeypressHandler() = default;

void KeypressHandler::readKeypresses() {
  std::chrono::system_clock::duration keyRepeatTimeout =
      inGracePeriod_ ? settings_.keyboardCalibration().repeatDelay
                     : settings_.keyboardCalibration().repeatPeriod;
  std::chrono::system_clock::duration timeSinceLastThrusterStateKey =
      std::chrono::system_clock::now() - timeLastThrusterStateUpdated_;
  if (timeSinceLastThrusterStateKey > keyRepeatTimeout) {
    inferredThrusterState_ = ThrusterState::Off;
  }

  std::optional<ThrusterState> updatedThrusterState;
  int lastCharReadFromBuffer;
  do {
    lastCharReadFromBuffer = getch();
    switch (lastCharReadFromBuffer) {
    case 'h':
      updatedThrusterState = ThrusterState::Left;
      break;
    case 'l':
      updatedThrusterState = ThrusterState::Right;
      break;
    case 'j':
      updatedThrusterState = ThrusterState::Down;
      break;
    case 'k':
      updatedThrusterState = ThrusterState::Up;
      break;
    case 'q':
      viewModel_.quit();
      break;
    case KEY_RESIZE:
      viewModel_.updateTerminalDimensions(COLS, LINES);
    default:
      break;
    }
  } while (lastCharReadFromBuffer != ERR);
  if (updatedThrusterState.has_value()) {
    // enter grace period upon initial change of thruster state.  Exit grace
    // period once that same state has been read more than once.
    inGracePeriod_ = (*updatedThrusterState != inferredThrusterState_);
    inferredThrusterState_ = *updatedThrusterState;
    timeLastThrusterStateUpdated_ = std::chrono::system_clock::now();
  }
  viewModel_.setThrusterState(inferredThrusterState_);
}
} // namespace gameplay
