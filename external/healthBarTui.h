#pragma once

#include "external/ncursesStyleManager.h"
#include "toolkit/vector2d.h"
#include <ncurses.h>
#include <toolkit/vector2d_fwd.h>

class TuiWindowState;
class NcursesStyleManager;

// TODO: rename to something more generic.. There's no health bar concepts in
// here
class HealthBarTui {
public:
  HealthBarTui(const TuiWindowState &windowState, NcursesStyleManager &styles);
  ~HealthBarTui();

  void refresh();
  void stop();

private:
  const TuiWindowState &windowState_;
  NcursesStyleManager &styles_;
  const Vector2D<int> &healthBarDimensions_;
  const Vector2D<int> &healthBarStartLocation_;
  WINDOW *healthBarWindow_;
};
