#include <gameOver/adapter/gameOverViewModel.h>
#include <gameOver/external/gameOverTui.h>
#include <gameOver/gameOverContainer.h>

GameOverContainer::GameOverContainer(NcursesStyleManager &styles)
    : viewModel_(std::make_unique<GameOverViewModel>()),
      tui_(std::make_unique<GameOverTui>(styles, *viewModel_)) {}

GameOverContainer::~GameOverContainer() = default;

GameOverTui &GameOverContainer::presenter() { return *tui_; }
