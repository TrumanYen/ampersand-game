#include <pageManager.h>

#include <gameOver/external/gameOverTui.h>
#include <gameOver/gameOverContainer.h>
#include <gameplay/ampersandGameContainer.h>
#include <gameplay/external/ampersandGameTui.h>
#include <gameplay/useCase/gameState.h>
#include <gameplay/useCase/useCase.h>
#include <ncurses.h>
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
  gameplay::AmpersandGameContainer gameContainer(*styles_);
  gameContainer.presenter().run();
  const gameplay::UseCase &useCase = gameContainer.useCase();
  if (useCase.gameStatus() == gameplay::GameStatus::Ded) {
    game_over::GameOverContainer gameOverContainer(*styles_);
    gameOverContainer.presenter().run();
  }
}
