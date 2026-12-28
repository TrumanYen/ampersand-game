#include <gameOver/adapter/gameOverViewModel.h>

#include <toolkit/tui/adapter/tuiString.h>
#include <toolkit/tui/adapter/tuiWindowState.h>

namespace {
std::string GAME_OVER_TITLE = "GAME OVER";
std::string TEXT_CONTENTS = "Press 'q' to exit";
int WIDTH = std::max(GAME_OVER_TITLE.length(), TEXT_CONTENTS.length()) + 2;
int HEIGHT = 3;
} // namespace

namespace game_over {
GameOverViewModel::GameOverViewModel()
    : windowState_(std::make_unique<TuiWindowState>(
          GAME_OVER_TITLE, Vector2D<int>(0, 0), Vector2D<int>(WIDTH, HEIGHT))) {
  windowState_->setTextContent(
      {TuiString(TEXT_CONTENTS, TuiColor::Red, Vector2D<int>(1, 1))});
}

GameOverViewModel::~GameOverViewModel() = default;

const TuiWindowState &GameOverViewModel::windowState() { return *windowState_; }
} // namespace game_over
