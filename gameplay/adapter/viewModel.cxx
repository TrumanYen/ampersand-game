#include <gameplay/adapter/viewModel.h>

#include <algorithm>
#include <gameplay/adapter/statusBarViewModel.h>
#include <gameplay/useCase/ampersand.h>
#include <gameplay/useCase/gameState.h>
#include <gameplay/useCase/thrusterState.h>
#include <gameplay/useCase/useCase.h>
#include <toolkit/core/domain/vector2d.h>
#include <toolkit/tui/adapter/tuiCell.h>
#include <toolkit/tui/adapter/tuiWindowState.h>

namespace {
const int STATUS_BAR_HEIGHT = 3;
const Vector2D<int> DEFAULT_MAIN_WINDOW_DIMENSIONS(1, 1);
} // namespace

namespace gameplay {
ViewModel::ViewModel(UseCase &useCase)
    : maxXChars_(0), maxYChars_(0), simToTerminalScaleX_(0.0),
      simToTerminalScaleY_(0.0), useCase_(useCase),
      statusBarViewModel_(
          std::make_unique<StatusBarViewModel>(useCase, STATUS_BAR_HEIGHT)),
      mainWindow_(std::make_unique<TuiWindowState>(
          "", Vector2D<int>(0, STATUS_BAR_HEIGHT),
          DEFAULT_MAIN_WINDOW_DIMENSIONS, false)) {}

ViewModel::~ViewModel() = default;

const I_TuiWindow &ViewModel::mainWindow() const { return *mainWindow_; }

const StatusBarViewModel &ViewModel::statusBarViewModel() const {
  return *statusBarViewModel_;
}

bool ViewModel::shouldContinueRunning() const {
  return useCase_.gameStatus() == GameStatus::Alive;
}

void ViewModel::updateTerminalDimensions(int numCharsX, int numCharsY) {
  int numAvailableCharsY = numCharsY - STATUS_BAR_HEIGHT;
  mainWindow_->setDimensions(Vector2D<int>(numCharsX, numAvailableCharsY));

  maxXChars_ = numCharsX - 1;
  maxYChars_ = numAvailableCharsY - 1;

  double heightToWidthAspectRatio = 2.0 *
                                    static_cast<double>(numAvailableCharsY) /
                                    static_cast<double>(numCharsX);
  useCase_.setNewAspectRatio(heightToWidthAspectRatio);
  simToTerminalScaleX_ =
      static_cast<double>(numCharsX) / useCase_.mapWidthMeters();
  simToTerminalScaleY_ = 0.5 * simToTerminalScaleX_;
  statusBarViewModel_->dimensionsChanged(
      Vector2D<int>(numCharsX, numAvailableCharsY));
}

void ViewModel::incrementTimeMs(int milliseconds) {
  double timeDeltaSeconds = 1e-3 * static_cast<double>(milliseconds);
  useCase_.incrementTime(timeDeltaSeconds);
  statusBarViewModel_->refreshHealthLevel();
  statusBarViewModel_->refreshTimer();
  mainWindow_->setCells(cellsToRender());
}

void ViewModel::setThrusterState(ThrusterState state) {
  useCase_.commandFriendlyThrusterState(state);
}

void ViewModel::quit() { useCase_.quit(); }

std::vector<TuiCell> ViewModel::cellsToRender() const {
  std::vector<TuiCell> cells;
  addRenderableCellsForShrapnel(cells);
  addRenderableCellsForAmpersand(useCase_.friendlyAmpersand(), TuiColor::Green,
                                 cells);
  addRenderableCellsForAmpersand(useCase_.enemyAmpersand(), TuiColor::Red,
                                 cells);
  return cells;
}

Vector2D<int> ViewModel::scaleFromMapSpaceToTerminalCoords(
    const Vector2D<double> &locMapSpace) const {
  int posXUnbounded = locMapSpace.x * simToTerminalScaleX_;
  int posYUnbounded = locMapSpace.y * simToTerminalScaleY_;
  int posXBounded = std::clamp(posXUnbounded, 0, maxXChars_);
  int posYBounded = std::clamp(posYUnbounded, 0, maxYChars_);

  return Vector2D<int>(posXBounded, posYBounded);
}

void ViewModel::addRenderableCellsForAmpersand(
    const Ampersand &ampersand, TuiColor color,
    std::vector<TuiCell> &cellsOut) const {
  Vector2D<int> loc =
      scaleFromMapSpaceToTerminalCoords(ampersand.currentPosition());
  cellsOut.emplace_back('&', color, loc);
  ThrusterState thrusterState = ampersand.currentThrusterState();
  TuiColor blue = TuiColor::Blue;
  switch (thrusterState) {
  case ThrusterState::Left:
    cellsOut.emplace_back('<', blue, loc + Vector2D<int>(1, 0));
    cellsOut.emplace_back('<', blue, loc + Vector2D<int>(2, 0));
    break;
  case ThrusterState::Right:
    cellsOut.emplace_back('>', blue, loc + Vector2D<int>(-1, 0));
    cellsOut.emplace_back('>', blue, loc + Vector2D<int>(-2, 0));
    break;
  case ThrusterState::Down:
    cellsOut.emplace_back('v', blue, loc + Vector2D<int>(0, -1));
    cellsOut.emplace_back('v', blue, loc + Vector2D<int>(0, -2));
    break;
  case ThrusterState::Up:
    cellsOut.emplace_back('^', blue, loc + Vector2D<int>(0, 1));
    cellsOut.emplace_back('^', blue, loc + Vector2D<int>(0, 2));
    if (loc.y + 2 > maxYChars_) {
      cellsOut.emplace_back('>', blue, Vector2D<int>(loc.x - 1, maxYChars_));
      cellsOut.emplace_back('<', blue, Vector2D<int>(loc.x + 1, maxYChars_));
    }
    if (loc.y + 1 > maxYChars_) {
      cellsOut.emplace_back('>', blue, Vector2D<int>(loc.x - 2, maxYChars_));
      cellsOut.emplace_back('<', blue, Vector2D<int>(loc.x + 2, maxYChars_));
    }
    break;
  case ThrusterState::Off:
  default:
    break;
  }
}

void ViewModel::addRenderableCellsForShrapnel(
    std::vector<TuiCell> &cellsOut) const {
  std::vector<Vector2D<double>> shrapnelLocations;
  useCase_.putTheShrapnelInTheBag(shrapnelLocations);
  TuiColor white = TuiColor::White;
  for (const Vector2D<double> &shrapnelLoc : shrapnelLocations) {
    cellsOut.emplace_back('.', white,
                          scaleFromMapSpaceToTerminalCoords(shrapnelLoc));
  }
}
} // namespace gameplay
