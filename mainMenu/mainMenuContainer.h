#pragma once

#include <memory>

class NcursesStyleManager;

namespace gameplay {
class UseCase;
}

namespace main_menu {
class UseCase;
class ViewModel;
class Tui;

class MainMenuContainer {
public:
  MainMenuContainer(NcursesStyleManager &styles);
  ~MainMenuContainer();

  Tui &presenter();
  UseCase &useCase();

private:
  std::unique_ptr<UseCase> useCase_;
  std::unique_ptr<ViewModel> viewModel_;
  std::unique_ptr<Tui> tui_;
};
} // namespace main_menu
