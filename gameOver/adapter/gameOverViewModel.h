#pragma once

#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>

class ResizingTuiWindow;
class I_TuiWindow;

namespace game_over {
class UseCase;

class GameOverViewModel {
public:
  GameOverViewModel(UseCase &useCase);
  ~GameOverViewModel();

  const I_TuiWindow &windowState() const;
  bool shouldContinue() const;

  void quit();
  void updateTerminalDimensions(const Vector2D<int> &dimensions);

private:
  UseCase &useCase_;
  std::unique_ptr<ResizingTuiWindow> windowState_;
};
} // namespace game_over
