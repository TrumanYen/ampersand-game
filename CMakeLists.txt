cmake_minimum_required(VERSION 3.28.3)

project(AmpersandGame)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)

set(ExeName "ampersand_game")
add_executable(${ExeName})

set_target_properties(${ExeName} PROPERTIES 
  CXX_STANDARD 20
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)
target_sources(${ExeName} PRIVATE

  main.cxx
  gameplay/ampersandGameContainer.cxx
  pageManager.cxx
  gameOver/gameOverContainer.cxx
  gameOver/external/gameOverTui.cxx
  gameOver/adapter/gameOverViewModel.cxx
  gameOver/useCase/useCase.cxx
  gameplay/external/ampersandGameTui.cxx
  gameplay/external/keypressHandler.cxx
  gameplay/adapter/statusBarViewModel.cxx
  gameplay/adapter/viewModel.cxx
  gameplay/useCase/useCase.cxx
  gameplay/useCase/ampersand.cxx
  gameplay/useCase/enemyPilot.cxx
  gameplay/useCase/shrapnelManager.cxx
  gameplay/useCase/gameState.cxx
  gameplay/domain/mapState.cxx
  gameplay/domain/simulationDomain.cxx
  gameplay/domain/elasticBody.cxx
  gameplay/domain/elasticBodyRegistry.cxx
  gameplay/domain/collisionSimulator.cxx
  mainMenu/adapter/viewModel.cxx
  mainMenu/useCase/useCase.cxx
  mainMenu/useCase/keypressCalibrator.cxx
  mainMenu/external/tui.cxx
  mainMenu/mainMenuContainer.cxx
  settings/domain/settings.cxx
  toolkit/core/external/logger.cxx
  toolkit/tui/adapter/resizingTuiWindow.cxx
  toolkit/tui/adapter/tuiWindowState.cxx
  toolkit/tui/adapter/tuiString.cxx
  toolkit/tui/external/windowTui.cxx
  toolkit/tui/external/ncursesStyleManager.cxx
)

target_include_directories(${ExeName} PRIVATE 
  ${CURSES_INCLUDE_DIRS}
  ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(${ExeName} PRIVATE ${CURSES_LIBRARIES})
