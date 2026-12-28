#pragma once

#include <memory>
#include <ncurses.h>
#include <toolkit/core/domain/vector2d_fwd.h>
#include <vector>

struct TuiCell;
enum class TuiColor;

namespace gameplay {
class Ampersand;
class UseCase;
enum class ThrusterState;
class StatusBarViewModel;

class ViewModel {
public:
  ViewModel(UseCase &useCase);

  ~ViewModel();

  std::vector<TuiCell> cellsToRender() const;
  const StatusBarViewModel &statusBarViewModel() const;
  bool shouldContinueRunning() const;

  void updateTerminalDimensions(int numCharsX, int numCharsY);
  void incrementTimeMs(int milliseconds);
  void setThrusterState(ThrusterState state);
  void quit();

private:
  Vector2D<int>
  scaleFromMapSpaceToTerminalCoords(const Vector2D<double> &locMapSpace) const;
  void addRenderableCellsForAmpersand(const Ampersand &ampersand,
                                      TuiColor color,
                                      std::vector<TuiCell> &cellsOut) const;

  void addRenderableCellsForShrapnel(std::vector<TuiCell> &cellsOut) const;

private:
  int maxXChars_;
  int maxYChars_;
  double simToTerminalScaleX_;
  double simToTerminalScaleY_;

  UseCase &useCase_;
  std::unique_ptr<StatusBarViewModel> statusBarViewModel_;
};
} // namespace gameplay
