#pragma once

#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>

class TuiWindowState;

namespace gameplay {
class UseCase;

class StatusBarViewModel {
public:
  StatusBarViewModel(const UseCase &useCase);
  ~StatusBarViewModel();

  const TuiWindowState &currentHealthBarWindow() const;
  const TuiWindowState &timerWindow() const;

  void dimensionsChanged(const Vector2D<int> &newDimensions);
  void refreshHealthLevel();
  void refreshTimer();

private:
  const UseCase &useCase_;
  std::unique_ptr<TuiWindowState> healthBarWindow_;
  std::unique_ptr<TuiWindowState> timerWindow_;
  double percentHealthLastChecked_;
};
} // namespace gameplay
