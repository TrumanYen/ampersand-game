#include <gameplay/ampersandGameContainer.h>

#include <gameplay/adapter/viewModel.h>
#include <gameplay/domain/simulationDomain.h>
#include <gameplay/external/ampersandGameTui.h>
#include <gameplay/external/keypressHandler.h>
#include <gameplay/useCase/useCase.h>

namespace gameplay {
AmpersandGameContainer::AmpersandGameContainer(
    NcursesStyleManager &styles, const settings::Settings &settings)
    : simulationDomain_(std::make_unique<SimulationDomain>()),
      useCase_(std::make_unique<UseCase>(*simulationDomain_)),
      viewModel_(std::make_unique<ViewModel>(*useCase_)),
      keypressHandler_(
          std::make_unique<KeypressHandler>(*viewModel_, settings)),
      presenter_(std::make_unique<AmpersandGameTui>(*viewModel_, styles,
                                                    *keypressHandler_)) {}

AmpersandGameContainer::~AmpersandGameContainer() = default;

AmpersandGameTui &AmpersandGameContainer::presenter() { return *presenter_; }

const UseCase &AmpersandGameContainer::useCase() const { return *useCase_; }
} // namespace gameplay
