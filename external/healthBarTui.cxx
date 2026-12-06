#include <adapter/tuiCell.h>
#include <adapter/tuiWindowState.h>
#include <external/healthBarTui.h>
#include <external/ncursesStyleManager.h>

HealthBarTui::HealthBarTui(const TuiWindowState &windowState,
                           NcursesStyleManager &styles)
    : windowState_(windowState), styles_(styles),
      healthBarDimensions_(windowState.dimensions()),
      healthBarStartLocation_(windowState.topLeftCorner()) {
  healthBarWindow_ = newwin(0, 0, 0, 0);
}

HealthBarTui::~HealthBarTui() = default;

void HealthBarTui::refresh() {
  werase(healthBarWindow_);
  mvwin(healthBarWindow_, healthBarStartLocation_.y, healthBarStartLocation_.x);
  wresize(healthBarWindow_, healthBarDimensions_.y, healthBarDimensions_.x);
  box(healthBarWindow_, 0, 0);
  // TODO: make title just one of the tui strings so we don't have to repeat
  // this
  mvwprintw(healthBarWindow_, windowState_.title().location().y,
            windowState_.title().location().x, windowState_.title().string());
  for (const TuiCell &cell : windowState_.cells()) {
    mvwaddch(healthBarWindow_, cell.location.y, cell.location.x,
             cell.character | styles_.styleWithColor(cell.color));
  }
  for (const TuiString &str : windowState_.textContent()) {
    chtype color = styles_.styleWithColor(str.color());

    wattron(healthBarWindow_, color);
    mvwprintw(healthBarWindow_, str.location().y, str.location().x,
              str.string());
    wattroff(healthBarWindow_, color);
  }
  wnoutrefresh(healthBarWindow_);
}

void HealthBarTui::stop() { delwin(healthBarWindow_); }
