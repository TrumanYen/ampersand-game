#include <mainMenu/adapter/viewModel.h>

#include <array>
#include <mainMenu/useCase/useCase.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/resizingTuiWindow.h>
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
const std::string START_INSTRUCTIONS = "Press Space To Start Game";
const Vector2D<int> DEFAULT_TOP_LEFT_POSITION(0, 0);
} // namespace

namespace main_menu {
ViewModel::ViewModel(UseCase &useCase)
    : useCase_(useCase), window_(std::make_unique<ResizingTuiWindow>(
                             "Ampersand Game", DEFAULT_TOP_LEFT_POSITION)) {
  std::vector<TuiString> textContents;
  int row = 1;
  textContents.push_back(
      TuiString(DESCRIPTION, TuiColor::White, Vector2D<int>(1, row++)));
  row++;
  textContents.push_back(
      TuiString("Keymaps:", TuiColor::White, Vector2D<int>(1, row++)));
  row++;
  for (const std::string &keymapString : KEYMAP_STRINGS) {
    textContents.push_back(
        TuiString(keymapString, TuiColor::Blue, Vector2D<int>(1, row++)));
  }
  row++;
  textContents.push_back(
      TuiString(START_INSTRUCTIONS, TuiColor::Green, Vector2D<int>(1, row++)));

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

void ViewModel::startGame() { useCase_.startGame(); }
} // namespace main_menu
