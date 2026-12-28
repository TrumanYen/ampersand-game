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
  void refreshTimeSinceStart();
  void quit();

private:
  double remainingHealthPercent_;
  std::chrono::system_clock::duration timeSinceGameStart_;
  GameStatus status_;
  std::chrono::time_point<std::chrono::system_clock> gameStartTime_;
};
} // namespace gameplay
