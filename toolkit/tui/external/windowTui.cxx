#include <toolkit/tui/adapter/i_tuiWindow.h>
#include <toolkit/tui/adapter/tuiCell.h>
#include <toolkit/tui/adapter/tuiString.h>
#include <toolkit/tui/external/ncursesStyleManager.h>
#include <toolkit/tui/external/windowTui.h>

WindowTui::WindowTui(const I_TuiWindow &windowState,
                     NcursesStyleManager &styles)
    : windowState_(windowState), styles_(styles),
      dimensions_(windowState.dimensions()),
      startLocation_(windowState.topLeftCorner()) {
  window_ =
      newwin(dimensions_.y, dimensions_.x, startLocation_.y, startLocation_.x);
}

WindowTui::~WindowTui() = default;

void WindowTui::refresh() {
  werase(window_);
  // Note: very important to resize before moving, because on the first refresh,
  // the window is fullscreen.  Moving it anywhere but 0,0 causes it to fail, as
  // it would go out of bounds.
  wresize(window_, dimensions_.y, dimensions_.x);
  mvwin(window_, startLocation_.y, startLocation_.x);
  if (windowState_.drawBorders()) {
    box(window_, 0, 0);
  }
  mvwprintw(window_, windowState_.title().location().y,
            windowState_.title().location().x, "%s",
            windowState_.title().string());

  for (const TuiCell &cell : windowState_.cells()) {
    mvwaddch(window_, cell.location.y, cell.location.x,
             cell.character | styles_.styleWithColor(cell.color));
  }
  for (const TuiString &str : windowState_.textContent()) {
    chtype color = styles_.styleWithColor(str.color());

    wattron(window_, color);
    mvwprintw(window_, str.location().y, str.location().x, "%s", str.string());
    wattroff(window_, color);
  }
  wnoutrefresh(window_);
}

void WindowTui::stop() { delwin(window_); }
