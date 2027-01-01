#include <chrono>
#include <gameplay/useCase/gameState.h>

namespace gameplay {
GameState::GameState(double initialHealthPercent)
    : remainingHealthPercent_(initialHealthPercent), timeSinceGameStart_(0),
      status_(GameStatus::Alive) {}

GameState::~GameState() = default;

double GameState::remainingHealthPercent() const {
  return remainingHealthPercent_;
}

std::chrono::system_clock::duration GameState::timeSinceGameStart() const {
  return timeSinceGameStart_;
}

GameStatus GameState::status() const { return status_; }

void GameState::inflictDamage(double percentHealthDamage) {
  if (status_ == GameStatus::Alive) {
    remainingHealthPercent_ -= percentHealthDamage;
    status_ =
        remainingHealthPercent_ > 0.0 ? GameStatus::Alive : GameStatus::Ded;
  }
}

void GameState::incrementTime(int timeMs) {
  if (status_ == GameStatus::Alive) {
    timeSinceGameStart_ += std::chrono::milliseconds(timeMs);
  }
}

void GameState::quit() { status_ = GameStatus::Quit; }
} // namespace gameplay
