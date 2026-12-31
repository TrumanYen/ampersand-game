#include <memory>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/resizingTuiWindow.h>
#include <toolkit/tui/adapter/tuiCell.h>
#include <toolkit/tui/adapter/tuiWindowState.h>

namespace {
const Vector2D<int> DEFAULT_INITIAL_DIMENSIONS(1, 1);
const int PADDING = 2; // one cell on each side for borders
} // namespace

ResizingTuiWindow::ResizingTuiWindow(const std::string &title,
                                     const Vector2D<int> &topLeftCorner,
                                     bool drawBorders)
    : underlyingWindowState_(std::make_unique<TuiWindowState>(
          title, topLeftCorner, DEFAULT_INITIAL_DIMENSIONS, drawBorders)) {}

ResizingTuiWindow::~ResizingTuiWindow() = default;

const std::vector<TuiCell> &ResizingTuiWindow::cells() const {
  return underlyingWindowState_->cells();
}

const std::vector<TuiString> &ResizingTuiWindow::textContent() const {
  return underlyingWindowState_->textContent();
}

const Vector2D<int> &ResizingTuiWindow::topLeftCorner() const {
  return underlyingWindowState_->topLeftCorner();
}

const Vector2D<int> &ResizingTuiWindow::dimensions() const {
  return underlyingWindowState_->dimensions();
}

const TuiString &ResizingTuiWindow::title() const {
  return underlyingWindowState_->title();
}

bool ResizingTuiWindow::drawBorders() const {
  return underlyingWindowState_->drawBorders();
}

void ResizingTuiWindow::setCells(const std::vector<TuiCell> &cells) {
  Vector2D<int> updatedDimensions = underlyingWindowState_->dimensions();
  for (const TuiCell &cell : cells) {
    if (cell.location.x > underlyingWindowState_->dimensions().x) {
      updatedDimensions.x = cell.location.x + PADDING;
    }
    if (cell.location.y > underlyingWindowState_->dimensions().y) {
      updatedDimensions.y = cell.location.y + PADDING;
    }
  }
  underlyingWindowState_->setDimensions(updatedDimensions);
  underlyingWindowState_->setCells(cells);
}

void ResizingTuiWindow::setTextContent(const std::vector<TuiString> &text) {
  Vector2D<int> updatedDimensions = underlyingWindowState_->dimensions();
  for (const TuiString &string : text) {
    Vector2D<int> stringEndLocation = string.location();
    stringEndLocation.x += (static_cast<int>(string.stringView().length()) - 1);

    if (stringEndLocation.x > underlyingWindowState_->dimensions().x) {
      updatedDimensions.x = stringEndLocation.x + PADDING;
    }
    if (stringEndLocation.y > underlyingWindowState_->dimensions().y) {
      updatedDimensions.y = stringEndLocation.y + PADDING;
    }
  }
  underlyingWindowState_->setDimensions(updatedDimensions);
  underlyingWindowState_->setTextContent(text);
}

void ResizingTuiWindow::setTopLeftCorner(const Vector2D<int> &topLeft) {
  underlyingWindowState_->setTopLeftCorner(topLeft);
}
