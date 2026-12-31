#pragma once

#include <toolkit/core/domain/vector2d_fwd.h>
#include <vector>

class TuiCell;
class TuiString;

class I_TuiWindow {
public:
  virtual ~I_TuiWindow() = default;

  virtual const std::vector<TuiCell> &cells() const = 0;
  virtual const std::vector<TuiString> &textContent() const = 0;
  virtual const Vector2D<int> &topLeftCorner() const = 0;
  virtual const Vector2D<int> &dimensions() const = 0;
  virtual const TuiString &title() const = 0;
  virtual bool drawBorders() const = 0;
};
