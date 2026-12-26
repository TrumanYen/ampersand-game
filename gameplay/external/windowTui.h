#pragma once

#include "gameplay/external/ncursesStyleManager.h"
#include "toolkit/vector2d.h"
#include <ncurses.h>
#include <toolkit/vector2d_fwd.h>

// TODO: split this and the ncurses style manager out into a tuitoolkit folder
class TuiWindowState;
class NcursesStyleManager;

class WindowTui {
public:
  WindowTui(const TuiWindowState &windowState, NcursesStyleManager &styles);
  ~WindowTui();

  void refresh();
  void stop();

private:
  const TuiWindowState &windowState_;
  NcursesStyleManager &styles_;
  const Vector2D<int> &dimensions_;
  const Vector2D<int> &startLocation_;
  WINDOW *window_;
};
