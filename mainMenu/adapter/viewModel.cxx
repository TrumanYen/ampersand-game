#include <mainMenu/adapter/viewModel.h>

#include <array>
#include <mainMenu/useCase/useCase.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/resizingTuiWindow.h>
#include <toolkit/tui/adapter/tuiCell.h>
#include <toolkit/tui/adapter/tuiColor.h>
#include <toolkit/tui/adapter/tuiString.h>
#include <vector>

namespace {
const std::string DESCRIPTION =
    "You are the green ampersand.  Evade the red ampersand!";
const std::array<std::string, 5> KEYMAP_STRINGS = {
    "q - Quit Game", "h - Fire Right Thruster (Accelerate Left)",
    "j - Fire Top Thruster (Accelerate Down)",
    "k - Fire Bottom Thruster (Accelerate Up)",
    "l - Fire Left Thruster (Accelerate Right)"};
const std::string START_INSTRUCTIONS = "Press and hold space to start game...";
const Vector2D<int> DEFAULT_TOP_LEFT_POSITION(0, 0);
} // namespace

namespace main_menu {
ViewModel::ViewModel(UseCase &useCase)
    : useCase_(useCase), window_(std::make_unique<ResizingTuiWindow>(
                             "Ampersand Game", DEFAULT_TOP_LEFT_POSITION)),
      nextAvailableRow_(1) {
  std::vector<TuiString> textContents;
  textContents.push_back(TuiString(DESCRIPTION, TuiColor::White,
                                   Vector2D<int>(1, nextAvailableRow_++)));
  nextAvailableRow_++;
  textContents.push_back(TuiString("Keymaps:", TuiColor::White,
                                   Vector2D<int>(1, nextAvailableRow_++)));
  nextAvailableRow_++;
  for (const std::string &keymapString : KEYMAP_STRINGS) {
    textContents.push_back(TuiString(keymapString, TuiColor::Blue,
                                     Vector2D<int>(1, nextAvailableRow_++)));
  }
  nextAvailableRow_++;
  textContents.push_back(TuiString(START_INSTRUCTIONS, TuiColor::Green,
                                   Vector2D<int>(1, nextAvailableRow_++)));

  window_->setTextContent(textContents);
}

ViewModel::~ViewModel() = default;

const I_TuiWindow &ViewModel::window() const { return *window_; }

const bool ViewModel::shouldContinue() const {
  return useCase_.menuState() == MenuState::Running;
}

void ViewModel::updateTerminalDimensions(const Vector2D<int> &dimensions) {
  Vector2D<int> topLeftCorner = (dimensions - window_->dimensions()) / 2;
  window_->setTopLeftCorner(topLeftCorner);
}

void ViewModel::quit() { useCase_.quit(); }

void ViewModel::registerKeypress(
    const std::chrono::system_clock::time_point &timePoint) {
  useCase_.registerKeypress(timePoint);
  refreshCalibrationProgressBar();
}

void ViewModel::refreshCalibrationProgressBar() {
  double maximumCells = window_->dimensions().x - 2.0; // account for padding
  int cellsToFill =
      static_cast<int>(useCase_.calibrationProgressAsFraction() * maximumCells);
  std::vector<TuiCell> progressBarCells;
  // x=0 is the border of the window
  for (int x = 1; x <= cellsToFill; x++) {
    progressBarCells.push_back(TuiCell{' ', TuiColor::BlackOnYellow,
                                       Vector2D<int>(x, nextAvailableRow_)});
  }
  window_->setCells(progressBarCells);
}
} // namespace main_menu
