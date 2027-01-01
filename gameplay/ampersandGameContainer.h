#pragma once

#include <memory>

class NcursesStyleManager;

namespace settings {
class Settings;
}

namespace gameplay {
class SimulationDomain;
class AmpersandGameTui;
class KeypressHandler;
class UseCase;
class ViewModel;
class UseCase;

class AmpersandGameContainer {
public:
  AmpersandGameContainer(NcursesStyleManager &styles,
                         const settings::Settings &settings);
  ~AmpersandGameContainer();

  AmpersandGameTui &presenter();
  const UseCase &useCase() const;

private:
  std::unique_ptr<SimulationDomain> simulationDomain_;
  std::unique_ptr<UseCase> useCase_;
  std::unique_ptr<ViewModel> viewModel_;
  std::unique_ptr<KeypressHandler> keypressHandler_;
  std::unique_ptr<AmpersandGameTui> presenter_;
};
} // namespace gameplay
