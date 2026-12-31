#pragma once

#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>

class TuiWindowState;
class I_TuiWindow;

namespace gameplay {
class UseCase;

class StatusBarViewModel {
public:
  StatusBarViewModel(const UseCase &useCase, int height);
  ~StatusBarViewModel();

  const I_TuiWindow &currentHealthBarWindow() const;
  const I_TuiWindow &timerWindow() const;

  void dimensionsChanged(const Vector2D<int> &newDimensions);
  void refreshHealthLevel();
  void refreshTimer();

private:
  const UseCase &useCase_;
  const int height_;
  std::unique_ptr<TuiWindowState> healthBarWindow_;
  std::unique_ptr<TuiWindowState> timerWindow_;
  double percentHealthLastChecked_;
};
} // namespace gameplay
