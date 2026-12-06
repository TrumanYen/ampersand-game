#include <adapter/tuiWindow.h>

#include <adapter/tuiCell.h>

namespace {
const TuiColor DEFAULT_TITLE_COLOR = TuiColor::White;
}

TuiWindow::TuiWindow(const std::string &title,
                     const Vector2D<int> &topLeftCorner,
                     const Vector2D<int> &dimensions)
    : topLeftCorner_(topLeftCorner), dimensions_(dimensions),
      title_(title, DEFAULT_TITLE_COLOR, centeredTitlePosition(title)) {}

TuiWindow::~TuiWindow() = default;

const std::vector<TuiCell> &TuiWindow::cells() const { return cells_; }

const std::vector<TuiString> &TuiWindow::textContent() const {
  return textContent_;
}

const TuiString &TuiWindow::title() const { return title_; }

const Vector2D<int> &TuiWindow::topLeftCorner() const { return topLeftCorner_; }

const Vector2D<int> &TuiWindow::dimensions() const { return dimensions_; }

void TuiWindow::setCells(const std::vector<TuiCell> &cells) { cells_ = cells; }

void TuiWindow::setTextContent(const std::vector<TuiString> &text) {
  textContent_ = text;
}

void TuiWindow::setTopLeftCorner(const Vector2D<int> &topLeft) {
  topLeftCorner_ = topLeft;
}

void TuiWindow::setDimensions(const Vector2D<int> &dimensions) {
  dimensions_ = dimensions;
  title_ = title_.withLocation(centeredTitlePosition(title_.stringView()));
}

Vector2D<int> TuiWindow::centeredTitlePosition(std::string_view title) {
  return Vector2D<int>(static_cast<int>(dimensions_.x - title.length()) / 2, 0);
}
