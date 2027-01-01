#include <pageManager.h>

#include <gameOver/external/gameOverTui.h>
#include <gameOver/gameOverContainer.h>
#include <gameplay/ampersandGameContainer.h>
#include <gameplay/external/ampersandGameTui.h>
#include <gameplay/useCase/gameState.h>
#include <gameplay/useCase/useCase.h>
#include <mainMenu/external/tui.h>
#include <mainMenu/mainMenuContainer.h>
#include <mainMenu/useCase/useCase.h>
#include <ncurses.h>
#include <settings/domain/settings.h>
#include <toolkit/tui/external/ncursesStyleManager.h>

PageManager::PageManager() {
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  styles_ = std::make_unique<NcursesStyleManager>();
}

PageManager::~PageManager() { endwin(); }

void PageManager::run() {
  settings::Settings settings;
  main_menu::MainMenuContainer mainMenuContainer(*styles_, settings);

  mainMenuContainer.presenter().run();
  if (mainMenuContainer.useCase().menuState() == main_menu::MenuState::Quit) {
    return;
  }
  gameplay::AmpersandGameContainer gameContainer(*styles_, settings);
  gameContainer.presenter().run();
  game_over::GameOverContainer gameOverContainer(*styles_,
                                                 gameContainer.useCase());
  gameOverContainer.presenter().run();
}
