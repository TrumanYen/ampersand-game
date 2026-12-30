#include <gameOver/adapter/gameOverViewModel.h>

#include <format>
#include <gameOver/useCase/useCase.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/resizingTuiWindow.h>
#include <toolkit/tui/adapter/tuiString.h>
#include <vector>

namespace {
std::string GAME_OVER_TITLE = "GAME OVER";
std::string EXIT_INSTRUCTIONS = "Press 'q' to exit";
} // namespace

namespace game_over {
GameOverViewModel::GameOverViewModel(UseCase &useCase)
    : useCase_(useCase), windowState_(std::make_unique<ResizingTuiWindow>(
                             GAME_OVER_TITLE, Vector2D<int>(0, 0))) {
  std::string timeSurvivedString = std::format(
      "Score: {:%Mm:%Ss}", std::chrono::duration_cast<std::chrono::seconds>(
                               useCase_.timeSurvived()));

  std::vector<TuiString> text;
  text.push_back(
      TuiString(timeSurvivedString, TuiColor::Green, Vector2D<int>(1, 1)));
  text.push_back(
      TuiString(EXIT_INSTRUCTIONS, TuiColor::Red, Vector2D<int>(1, 3)));

  windowState_->setTextContent(text);
}

GameOverViewModel::~GameOverViewModel() = default;

const I_TuiWindow &GameOverViewModel::windowState() const {
  return *windowState_;
}

bool GameOverViewModel::shouldContinue() const {
  return useCase_.shouldContinue();
}
void GameOverViewModel::quit() { useCase_.quit(); }

void GameOverViewModel::updateTerminalDimensions(
    const Vector2D<int> &dimensions) {
  Vector2D<int> topLeftCorner = (dimensions - windowState_->dimensions()) / 2;
  windowState_->setTopLeftCorner(topLeftCorner);
}
} // namespace game_over
