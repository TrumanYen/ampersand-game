#include <mainMenu/mainMenuContainer.h>

#include <mainMenu/adapter/viewModel.h>
#include <mainMenu/external/tui.h>
#include <mainMenu/useCase/useCase.h>

namespace main_menu {
MainMenuContainer::MainMenuContainer(NcursesStyleManager &styles,
                                     settings::Settings &settings)
    : useCase_(std::make_unique<UseCase>(settings)),
      viewModel_(std::make_unique<ViewModel>(*useCase_)),
      tui_(std::make_unique<Tui>(styles, *viewModel_)) {}

MainMenuContainer::~MainMenuContainer() = default;

Tui &MainMenuContainer::presenter() { return *tui_; }

UseCase &MainMenuContainer::useCase() { return *useCase_; }
} // namespace main_menu
