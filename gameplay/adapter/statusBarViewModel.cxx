#include <gameplay/adapter/statusBarViewModel.h>

#include <gameplay/useCase/useCase.h>
#include <toolkit/tui/adapter/tuiCell.h>
#include <toolkit/tui/adapter/tuiWindowState.h>

namespace {
const int HORIZONTAL_GAP = 1;
const int V_PADDING_CELLS = 0;
const int H_PADDING_CELLS = 0;
const int STATUS_BAR_HEIGHT = 3;

const std::string HEALTH_BAR_TITLE = "HEALTH";
const TuiColor HEALTH_COLOR = TuiColor::BlackOnYellow;

const std::string TIMER_TITLE = "TIME";
const int TIMER_WINDOW_WIDTH = 7;
} // namespace

namespace gameplay {
StatusBarViewModel::StatusBarViewModel(const UseCase &useCase)
    : useCase_(useCase), healthBarWindow_(std::make_unique<TuiWindowState>(
                             HEALTH_BAR_TITLE, Vector2D<int>(0, 0),
                             Vector2D<int>(0, STATUS_BAR_HEIGHT))),
      timerWindow_(std::make_unique<TuiWindowState>(
          TIMER_TITLE, Vector2D<int>(0, 0),
          Vector2D<int>(TIMER_WINDOW_WIDTH, STATUS_BAR_HEIGHT))),
      percentHealthLastChecked_(-1.0) {}

StatusBarViewModel::~StatusBarViewModel() = default;

const TuiWindowState &StatusBarViewModel::currentHealthBarWindow() const {
  return *healthBarWindow_;
}

const TuiWindowState &StatusBarViewModel::timerWindow() const {
  return *timerWindow_;
}

void StatusBarViewModel::dimensionsChanged(const Vector2D<int> &newDimensions) {
  healthBarWindow_->setTopLeftCorner(
      Vector2D<int>(H_PADDING_CELLS, V_PADDING_CELLS));
  int healthBarWidth = newDimensions.x - (H_PADDING_CELLS + TIMER_WINDOW_WIDTH +
                                          HORIZONTAL_GAP + H_PADDING_CELLS);
  healthBarWindow_->setDimensions(
      Vector2D<int>(healthBarWidth, STATUS_BAR_HEIGHT));
  refreshHealthLevel();

  timerWindow_->setTopLeftCorner(Vector2D<int>(
      H_PADDING_CELLS + healthBarWidth + HORIZONTAL_GAP, V_PADDING_CELLS));
}

void StatusBarViewModel::refreshHealthLevel() {
  int maxHealthNumCells = healthBarWindow_->dimensions().x - 2;
  double updatedPercentageHealth = useCase_.remainingHealthPercent();
  if (updatedPercentageHealth != percentHealthLastChecked_) {
    percentHealthLastChecked_ = updatedPercentageHealth;

    int numCellsToFill =
        useCase_.remainingHealthPercent() * 0.01 * maxHealthNumCells;
    std::vector<TuiCell> cells;
    for (int i = 1; i <= numCellsToFill; i++) {
      cells.emplace_back(' ', HEALTH_COLOR, Vector2D<int>(i, 1));
    }
    healthBarWindow_->setCells(cells);
  }
}
void StatusBarViewModel::refreshTimer() {
  std::string formattedTime =
      std::format("{:%M:%S}", std::chrono::duration_cast<std::chrono::seconds>(
                                  useCase_.timeSinceGameStart()));
  TuiString tuiString(formattedTime, TuiColor::Green, Vector2D<int>(1, 1));

  timerWindow_->setTextContent({tuiString});
}
} // namespace gameplay
