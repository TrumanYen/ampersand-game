#pragma once

#include <toolkit/tui/adapter/tuiString.h>
#include <string>
#include <toolkit/core/domain/vector2d.h>
#include <vector>

struct TuiCell;

class TuiWindowState {
public:
  TuiWindowState(const std::string &title, const Vector2D<int> &topLeftCorner,
                 const Vector2D<int> &dimensions);

  ~TuiWindowState();

  const std::vector<TuiCell> &cells() const;
  const std::vector<TuiString> &textContent() const;
  const Vector2D<int> &topLeftCorner() const;
  const Vector2D<int> &dimensions() const;
  const TuiString &title() const;

  void setCells(const std::vector<TuiCell> &cells);
  void setTextContent(const std::vector<TuiString> &text);
  void setTopLeftCorner(const Vector2D<int> &topLeft);
  void setDimensions(const Vector2D<int> &dimensions);

private:
  Vector2D<int> centeredTitlePosition(std::string_view title);

private:
  std::vector<TuiCell> cells_;
  std::vector<TuiString> textContent_;
  Vector2D<int> topLeftCorner_;
  Vector2D<int> dimensions_;
  TuiString title_;
};
