#include <adapter/tuiCell.h>
#include <adapter/tuiWindowState.h>
#include <external/ncursesStyleManager.h>
#include <external/windowTui.h>

WindowTui::WindowTui(const TuiWindowState &windowState,
                     NcursesStyleManager &styles)
    : windowState_(windowState), styles_(styles),
      dimensions_(windowState.dimensions()),
      startLocation_(windowState.topLeftCorner()) {
  window_ = newwin(0, 0, 0, 0);
}

WindowTui::~WindowTui() = default;

void WindowTui::refresh() {
  werase(window_);
  mvwin(window_, startLocation_.y, startLocation_.x);
  wresize(window_, dimensions_.y, dimensions_.x);
  box(window_, 0, 0);
  // TODO: make title just one of the tui strings so we don't have to repeat
  // this
  mvwprintw(window_, windowState_.title().location().y,
            windowState_.title().location().x, windowState_.title().string());
  for (const TuiCell &cell : windowState_.cells()) {
    mvwaddch(window_, cell.location.y, cell.location.x,
             cell.character | styles_.styleWithColor(cell.color));
  }
  for (const TuiString &str : windowState_.textContent()) {
    chtype color = styles_.styleWithColor(str.color());

    wattron(window_, color);
    mvwprintw(window_, str.location().y, str.location().x, str.string());
    wattroff(window_, color);
  }
  wnoutrefresh(window_);
}

void WindowTui::stop() { delwin(window_); }
