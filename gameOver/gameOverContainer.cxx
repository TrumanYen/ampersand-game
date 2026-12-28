#include <gameOver/adapter/gameOverViewModel.h>
#include <gameOver/external/gameOverTui.h>
#include <gameOver/gameOverContainer.h>
#include <gameOver/useCase/useCase.h>
#include <memory>

namespace game_over {
GameOverContainer::GameOverContainer(NcursesStyleManager &styles,
                                     const gameplay::UseCase &gameplayUseCase)
    : useCase_(std::make_unique<UseCase>(gameplayUseCase)),
      viewModel_(std::make_unique<GameOverViewModel>(*useCase_)),
      tui_(std::make_unique<GameOverTui>(styles, *viewModel_)) {}

GameOverContainer::~GameOverContainer() = default;

GameOverTui &GameOverContainer::presenter() { return *tui_; }
} // namespace game_over
