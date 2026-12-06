#pragma once

#include <memory>
#include <toolkit/vector2d_fwd.h>

class TuiWindow;
class UseCase;

// TODO: rename to status bar view model
class HealthBarViewModel {
public:
  HealthBarViewModel(const UseCase &useCase);
  ~HealthBarViewModel();

  const TuiWindow &currentHealthBarWindow() const;
  const TuiWindow &timerWindow() const;

  void dimensionsChanged(const Vector2D<int> &newDimensions);
  void refreshHealthLevel();
  void refreshTimer();

private:
  const UseCase &useCase_;
  std::unique_ptr<TuiWindow> healthBarWindow_;
  std::unique_ptr<TuiWindow> timerWindow_;
  double percentHealthLastChecked_;
};
