#pragma once

#include <ncurses.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/core/domain/vector2d_fwd.h>
#include <toolkit/tui/external/ncursesStyleManager.h>

class I_TuiWindow;
class NcursesStyleManager;

class WindowTui {
public:
  WindowTui(const I_TuiWindow &windowState, NcursesStyleManager &styles);
  ~WindowTui();

  void refresh();
  void stop();

private:
  const I_TuiWindow &windowState_;
  NcursesStyleManager &styles_;
  const Vector2D<int> &dimensions_;
  const Vector2D<int> &startLocation_;
  WINDOW *window_;
};
