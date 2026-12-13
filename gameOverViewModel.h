#pragma once

#include <memory>

class TuiWindowState;

class GameOverViewModel {
public:
  GameOverViewModel();
  ~GameOverViewModel();

  const TuiWindowState &windowState();
  // TODO: add update window dimensions function and center the window

private:
  std::unique_ptr<TuiWindowState> windowState_;
};
