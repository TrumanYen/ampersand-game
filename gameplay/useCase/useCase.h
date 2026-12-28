#pragma once

#include <chrono>
#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>
#include <vector>

namespace gameplay {
class Ampersand;
class EnemyPilot;
class GameState;
enum class GameStatus;
class ShrapnelManager;
class SimulationDomain;
enum class ThrusterState;

class UseCase {
public:
  UseCase(SimulationDomain &domain);
  ~UseCase();

  const Ampersand &friendlyAmpersand() const;
  const Ampersand &enemyAmpersand() const;
  double mapWidthMeters() const;
  void putTheShrapnelInTheBag(std::vector<Vector2D<double>> &theBag) const;
  double remainingHealthPercent() const;
  std::chrono::system_clock::duration timeSinceGameStart() const;
  GameStatus gameStatus() const;

  void commandFriendlyThrusterState(ThrusterState state);
  void setNewAspectRatio(double heightToWidthRatio);
  void quit();
  void incrementTime(double timeSeconds);

private:
  SimulationDomain &domain_;
  std::unique_ptr<Ampersand> friendlyAmpersand_;
  std::unique_ptr<Ampersand> enemyAmpersand_;
  std::unique_ptr<EnemyPilot> enemyPilot_;
  std::unique_ptr<ShrapnelManager> shrapnelManager_;
  std::unique_ptr<GameState> gameState_;
};
} // namespace gameplay
