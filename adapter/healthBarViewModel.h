#pragma once

#include <memory>
#include <toolkit/vector2d_fwd.h>

class TuiWindowState;
class UseCase;

// TODO: rename to status bar view model
class HealthBarViewModel {
public:
  HealthBarViewModel(const UseCase &useCase);
  ~HealthBarViewModel();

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
