#pragma once

#include <chrono>
#include <memory>
#include <toolkit/core/domain/vector2d_fwd.h>
#include <vector>

class Ampersand;
class EnemyPilot;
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
  bool isAlive() const;
  std::chrono::system_clock::duration timeSinceGameStart() const;

  void commandFriendlyThrusterState(ThrusterState state);
  void setNewAspectRatio(double heightToWidthRatio);
  void incrementTime(double timeSeconds);

private:
  SimulationDomain &domain_;
  std::unique_ptr<Ampersand> friendlyAmpersand_;
  std::unique_ptr<Ampersand> enemyAmpersand_;
  std::unique_ptr<EnemyPilot> enemyPilot_;
  std::unique_ptr<ShrapnelManager> shrapnelManager_;
  double remainingHealthPercent_;
  std::chrono::time_point<std::chrono::system_clock> gameStartTime_;
};
