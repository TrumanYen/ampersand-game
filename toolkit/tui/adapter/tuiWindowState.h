#pragma once

#include <string>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/i_tuiWindow.h>
#include <toolkit/tui/adapter/tuiString.h>
#include <vector>

struct TuiCell;

class TuiWindowState : public I_TuiWindow {
public:
  TuiWindowState(const std::string &title, const Vector2D<int> &topLeftCorner,
                 const Vector2D<int> &dimensions, bool drawBorders = true);

  ~TuiWindowState();

  const std::vector<TuiCell> &cells() const override;
  const std::vector<TuiString> &textContent() const override;
  const Vector2D<int> &topLeftCorner() const override;
  const Vector2D<int> &dimensions() const override;
  const TuiString &title() const override;
  bool drawBorders() const override;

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
  bool drawBorders_;
};
