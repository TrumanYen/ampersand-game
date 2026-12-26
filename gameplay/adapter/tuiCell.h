#pragma once

#include <gameplay/adapter/tuiColor.h>
#include <toolkit/vector2d.h>

struct TuiCell {
  char character;
  TuiColor color;
  Vector2D<int> location;
};
