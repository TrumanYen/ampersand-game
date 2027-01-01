#pragma once

#include <chrono>

namespace gameplay {
enum class GameStatus {
  Alive,
  Ded,
  Quit,
};

class GameState {
public:
  GameState(double initialHealthPercent);
  ~GameState();

  double remainingHealthPercent() const;
  std::chrono::system_clock::duration timeSinceGameStart() const;
  GameStatus status() const;

  void inflictDamage(double percentHealthDamage);
  void incrementTime(int timeMs);
  void quit();

private:
  double remainingHealthPercent_;
  std::chrono::system_clock::duration timeSinceGameStart_;
  GameStatus status_;
};
} // namespace gameplay
