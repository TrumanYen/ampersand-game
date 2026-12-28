#pragma once

#include <memory>

class TuiWindowState;

namespace game_over {
class GameOverViewModel {
public:
  GameOverViewModel();
  ~GameOverViewModel();

  const TuiWindowState &windowState();
  // TODO: add update window dimensions function and center the window

private:
  std::unique_ptr<TuiWindowState> windowState_;
};
} // namespace game_over
