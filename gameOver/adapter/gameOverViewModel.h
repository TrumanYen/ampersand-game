#pragma once

#include <memory>

class TuiWindowState;

namespace game_over {
class UseCase;

class GameOverViewModel {
public:
  GameOverViewModel(UseCase &useCase);
  ~GameOverViewModel();

  const TuiWindowState &windowState() const;
  // TODO: add update window dimensions function and center the window
  bool shouldContinue() const;

  void quit();

private:
  UseCase &useCase_;
  std::unique_ptr<TuiWindowState> windowState_;
};
} // namespace game_over
