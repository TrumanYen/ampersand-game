#pragma once

#include <memory>

class NcursesStyleManager;

namespace gameplay {
class UseCase;
}

namespace game_over {
class UseCase;
class GameOverViewModel;
class GameOverTui;

class GameOverContainer {
public:
  GameOverContainer(NcursesStyleManager &styles,
                    const gameplay::UseCase &gameplayUseCase);
  ~GameOverContainer();

  GameOverTui &presenter();

private:
  std::unique_ptr<UseCase> useCase_;
  std::unique_ptr<GameOverViewModel> viewModel_;
  std::unique_ptr<GameOverTui> tui_;
};
} // namespace game_over
