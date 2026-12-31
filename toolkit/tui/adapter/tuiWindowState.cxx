#include <toolkit/tui/adapter/tuiWindowState.h>

#include <toolkit/tui/adapter/tuiCell.h>

namespace {
const TuiColor DEFAULT_TITLE_COLOR = TuiColor::White;
}

TuiWindowState::TuiWindowState(const std::string &title,
                               const Vector2D<int> &topLeftCorner,
                               const Vector2D<int> &dimensions,
                               bool drawBorders)
    : topLeftCorner_(topLeftCorner), dimensions_(dimensions),
      title_(title, DEFAULT_TITLE_COLOR, centeredTitlePosition(title)),
      drawBorders_(drawBorders) {}

TuiWindowState::~TuiWindowState() = default;

const std::vector<TuiCell> &TuiWindowState::cells() const { return cells_; }

const std::vector<TuiString> &TuiWindowState::textContent() const {
  return textContent_;
}

const TuiString &TuiWindowState::title() const { return title_; }

bool TuiWindowState::drawBorders() const { return drawBorders_; }

const Vector2D<int> &TuiWindowState::topLeftCorner() const {
  return topLeftCorner_;
}

const Vector2D<int> &TuiWindowState::dimensions() const { return dimensions_; }

void TuiWindowState::setCells(const std::vector<TuiCell> &cells) {
  cells_ = cells;
}

void TuiWindowState::setTextContent(const std::vector<TuiString> &text) {
  textContent_ = text;
}

void TuiWindowState::setTopLeftCorner(const Vector2D<int> &topLeft) {
  topLeftCorner_ = topLeft;
}

void TuiWindowState::setDimensions(const Vector2D<int> &dimensions) {
  dimensions_ = dimensions;
  title_ = title_.withLocation(centeredTitlePosition(title_.stringView()));
}

Vector2D<int> TuiWindowState::centeredTitlePosition(std::string_view title) {
  if (title.length() >= dimensions_.x) {
    return Vector2D<int>(0, 0);
  }

  return Vector2D<int>(static_cast<int>(dimensions_.x - title.length()) / 2, 0);
}
