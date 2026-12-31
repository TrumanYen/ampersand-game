#pragma once

#include <memory>
#include <toolkit/tui/adapter/i_tuiWindow.h>

class TuiWindowState;

// Decorator on top of TuiWindowState that automatically resizes based on
// contents of window
class ResizingTuiWindow : public I_TuiWindow {
public:
  ResizingTuiWindow(const std::string &title,
                    const Vector2D<int> &topLeftCorner,
                    bool drawBorders = true);

  ~ResizingTuiWindow();

  const std::vector<TuiCell> &cells() const override;
  const std::vector<TuiString> &textContent() const override;
  const Vector2D<int> &topLeftCorner() const override;
  const Vector2D<int> &dimensions() const override;
  const TuiString &title() const override;
  bool drawBorders() const override;

  void setCells(const std::vector<TuiCell> &cells);
  void setTextContent(const std::vector<TuiString> &text);
  void setTopLeftCorner(const Vector2D<int> &topLeft);

private:
  std::unique_ptr<TuiWindowState> underlyingWindowState_;
};
