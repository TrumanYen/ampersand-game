#include <adapter/healthBarViewModel.h>

#include <adapter/tuiCell.h>
#include <adapter/tuiWindow.h>
#include <useCase/useCase.h>

namespace {
const std::string HEALTH_BAR_TITLE = "HEALTH";
const double H_PADDING_AS_FRACTION_OF_SCREEN = 0.1;
const int V_PADDING_CELLS = 1;
const int HEALTH_BAR_HEIGHT = 3;
const double HEALTH_BAR_WIDTH_AS_FRACTION_OF_SCREEN =
    1.0 - (2.0 * H_PADDING_AS_FRACTION_OF_SCREEN);
const TuiColor HEALTH_COLOR = TuiColor::BlackOnYellow;
} // namespace

HealthBarViewModel::HealthBarViewModel(const UseCase &useCase)
    : useCase_(useCase),
      window_(std::make_unique<TuiWindow>(HEALTH_BAR_TITLE, Vector2D<int>(0, 0),
                                          Vector2D<int>(0, 0))),
      percentHealthLastChecked_(-1.0) {}

HealthBarViewModel::~HealthBarViewModel() = default;

const TuiWindow &HealthBarViewModel::currentHealthBarWindow() const {
  return *window_;
}

void HealthBarViewModel::dimensionsChanged(const Vector2D<int> &newDimensions) {
  window_->setTopLeftCorner(Vector2D<int>(
      static_cast<int>(H_PADDING_AS_FRACTION_OF_SCREEN * newDimensions.x),
      V_PADDING_CELLS));
  int healthBarWidth = static_cast<double>(newDimensions.x) *
                       HEALTH_BAR_WIDTH_AS_FRACTION_OF_SCREEN;
  window_->setDimensions(Vector2D<int>(healthBarWidth, HEALTH_BAR_HEIGHT));
  refreshHealthLevel();
}

void HealthBarViewModel::refreshHealthLevel() {
  int maxHealthNumCells = window_->dimensions().x - 2;
  double updatedPercentageHealth = useCase_.remainingHealthPercent();
  if (updatedPercentageHealth != percentHealthLastChecked_) {
    percentHealthLastChecked_ = updatedPercentageHealth;

    int numCellsToFill =
        useCase_.remainingHealthPercent() * 0.01 * maxHealthNumCells;
    std::vector<TuiCell> cells;
    for (int i = 1; i <= numCellsToFill; i++) {
      cells.emplace_back(' ', HEALTH_COLOR, Vector2D<int>(i, 1));
    }
    window_->setCells(cells);
  }
}
