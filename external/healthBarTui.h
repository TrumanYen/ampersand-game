#pragma once

#include "external/ncursesStyleManager.h"
#include "toolkit/vector2d.h"
#include <ncurses.h>
#include <toolkit/vector2d_fwd.h>

class TuiWindow;
class NcursesStyleManager;

class HealthBarTui {
public:
  HealthBarTui(const TuiWindow &windowState, NcursesStyleManager &styles);
  ~HealthBarTui();

  void refresh();
  void stop();

private:
  const TuiWindow &windowState_;
  NcursesStyleManager &styles_;
  const Vector2D<int> &healthBarDimensions_;
  const Vector2D<int> &healthBarStartLocation_;
  WINDOW *healthBarWindow_;
};
