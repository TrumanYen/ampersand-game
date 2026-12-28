#include <gameOver/useCase/useCase.h>

#include <gameplay/useCase/gameState.h>
#include <gameplay/useCase/useCase.h>

namespace game_over {
UseCase::UseCase(const gameplay::UseCase &gameplayUseCase)
    : gameplayUseCase_(gameplayUseCase),
      shouldContinue_(gameplayUseCase_.gameStatus() ==
                      gameplay::GameStatus::Ded) {}

UseCase::~UseCase() = default;

bool UseCase::shouldContinue() const { return shouldContinue_; }

std::chrono::system_clock::duration UseCase::timeSurvived() const {
  return gameplayUseCase_.timeSinceGameStart();
}

void UseCase::quit() { shouldContinue_ = false; }
} // namespace game_over
