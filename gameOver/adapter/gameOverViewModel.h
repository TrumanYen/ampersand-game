#pragma once

#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>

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
  void updateTerminalDimensions(const Vector2D<int> &dimensions);

private:
  UseCase &useCase_;
  std::unique_ptr<TuiWindowState> windowState_;
};
} // namespace game_over
