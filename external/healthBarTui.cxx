#include <adapter/tuiCell.h>
#include <adapter/tuiWindow.h>
#include <external/healthBarTui.h>
#include <external/ncursesStyleManager.h>

HealthBarTui::HealthBarTui(const TuiWindow &windowState,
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
  mvwprintw(healthBarWindow_, windowState_.title().location().y,
            windowState_.title().location().x, windowState_.title().string());
  for (const TuiCell &cell : windowState_.cells()) {
    mvwaddch(healthBarWindow_, cell.location.y, cell.location.x,
             cell.character | styles_.styleWithColor(cell.color));
  }
  wnoutrefresh(healthBarWindow_);
}

void HealthBarTui::stop() { delwin(healthBarWindow_); }
