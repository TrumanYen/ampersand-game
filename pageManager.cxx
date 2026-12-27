#include <pageManager.h>

#include <gameplay/ampersandGameContainer.h>
#include <gameplay/external/ampersandGameTui.h>
#include <toolkit/tui/external/ncursesStyleManager.h>
#include <gameOver/external/gameOverTui.h>
#include <gameOver/gameOverContainer.h>
#include <ncurses.h>

PageManager::PageManager() {
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  styles_ = std::make_unique<NcursesStyleManager>();
}

PageManager::~PageManager() { endwin(); }

void PageManager::run() {
  AmpersandGameContainer gameContainer(*styles_);
  gameContainer.presenter().run();
  GameOverContainer gameOverContainer(*styles_);
  gameOverContainer.presenter().run();
}
