#pragma once

#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>

class I_TuiWindow;
class ResizingTuiWindow;

namespace main_menu {

class UseCase;

class ViewModel {
public:
  ViewModel(UseCase &useCase);
  ~ViewModel();

  const I_TuiWindow &window() const;
  const bool shouldContinue() const;

  void updateTerminalDimensions(const Vector2D<int> &dimensions);
  void quit();
  void startGame();

private:
  UseCase &useCase_;
  std::unique_ptr<ResizingTuiWindow> window_;
};
} // namespace main_menu
