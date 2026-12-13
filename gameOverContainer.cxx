#include <gameOverContainer.h>
#include <gameOverTui.h>
#include <gameOverViewModel.h>

GameOverContainer::GameOverContainer(NcursesStyleManager &styles)
    : viewModel_(std::make_unique<GameOverViewModel>()),
      tui_(std::make_unique<GameOverTui>(styles, *viewModel_)) {}

GameOverContainer::~GameOverContainer() = default;

GameOverTui &GameOverContainer::presenter() { return *tui_; }
