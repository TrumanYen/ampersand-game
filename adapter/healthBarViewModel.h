#pragma once

#include <memory>
#include <toolkit/vector2d_fwd.h>

class TuiWindow;
class UseCase;

class HealthBarViewModel {
public:
  HealthBarViewModel(const UseCase &useCase);
  ~HealthBarViewModel();

  const TuiWindow &currentHealthBarWindow() const;

  void dimensionsChanged(const Vector2D<int> &newDimensions);
  void refreshHealthLevel();

private:
  const UseCase &useCase_;
  std::unique_ptr<TuiWindow> window_;
  double percentHealthLastChecked_;
};
