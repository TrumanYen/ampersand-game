#pragma once

#include <memory>
#include <ncurses.h>

class NcursesStyleManager;
enum class ThrusterState;
class ViewModel;
class TuiWindow;
class HealthBarTui;

class AmpersandGameTui {
public:
  AmpersandGameTui(ViewModel &viewModel);
  ~AmpersandGameTui();

  void run();

private:
  void handleKeyPresses();

private:
  ViewModel &viewModel_;
  bool running_;
  int lastCharReadFromBuffer_;

  std::unique_ptr<NcursesStyleManager> styles_;
  std::unique_ptr<HealthBarTui> healthBar_;
  std::unique_ptr<HealthBarTui> timerTui_;
};
