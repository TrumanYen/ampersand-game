#pragma once

#include <toolkit/tui/adapter/tuiColor.h>
#include <toolkit/core/domain/vector2d.h>

struct TuiCell {
  char character;
  TuiColor color;
  Vector2D<int> location;
};
