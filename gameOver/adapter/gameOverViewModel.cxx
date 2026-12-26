#include <gameOver/adapter/gameOverViewModel.h>

#include <gameplay/adapter/tuiString.h>
#include <gameplay/adapter/tuiWindowState.h>

namespace {
std::string GAME_OVER_TITLE = "GAME OVER";
std::string TEXT_CONTENTS = "Press 'q' to exit";
int WIDTH = std::max(GAME_OVER_TITLE.length(), TEXT_CONTENTS.length()) + 2;
int HEIGHT = 3;
} // namespace

GameOverViewModel::GameOverViewModel()
    : windowState_(std::make_unique<TuiWindowState>(
          GAME_OVER_TITLE, Vector2D<int>(0, 0), Vector2D<int>(WIDTH, HEIGHT))) {
  windowState_->setTextContent(
      {TuiString(TEXT_CONTENTS, TuiColor::Red, Vector2D<int>(1, 1))});
}

GameOverViewModel::~GameOverViewModel() = default;

const TuiWindowState &GameOverViewModel::windowState() { return *windowState_; }
