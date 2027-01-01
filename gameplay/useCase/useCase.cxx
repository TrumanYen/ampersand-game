#include <gameplay/useCase/useCase.h>

#include <gameplay/domain/mapState.h>
#include <gameplay/domain/simulationDomain.h>
#include <gameplay/useCase/ampersand.h>
#include <gameplay/useCase/enemyPilot.h>
#include <gameplay/useCase/gameState.h>
#include <gameplay/useCase/shrapnelManager.h>
#include <memory>

namespace {
const double INITIAL_HEALTH_PERCENT = 100.0;
const double COLLISION_VEL_TO_DAMAGE_PERCENT_SCALE = 1.0;

} // namespace

namespace gameplay {
UseCase::UseCase(SimulationDomain &domain)
    : domain_(domain),
      friendlyAmpersand_(std::make_unique<Ampersand>(domain.collidableBodyA())),
      enemyAmpersand_(std::make_unique<Ampersand>(domain.collidableBodyB())),
      enemyPilot_(std::make_unique<EnemyPilot>(
          *friendlyAmpersand_, *enemyAmpersand_, domain_.mapState())),
      shrapnelManager_(
          std::make_unique<ShrapnelManager>(domain.elasticBodyRegistry())),
      gameState_(std::make_unique<GameState>(INITIAL_HEALTH_PERCENT)) {}

UseCase::~UseCase() = default;

const Ampersand &UseCase::friendlyAmpersand() const {
  return *friendlyAmpersand_;
}

const Ampersand &UseCase::enemyAmpersand() const { return *enemyAmpersand_; }

double UseCase::mapWidthMeters() const {
  return domain_.mapState().mapWidthMeters();
}

void UseCase::putTheShrapnelInTheBag(
    std::vector<Vector2D<double>> &theBag) const {
  shrapnelManager_->putTheShrapnelInTheBag(theBag);
}

double UseCase::remainingHealthPercent() const {
  return gameState_->remainingHealthPercent();
}

std::chrono::system_clock::duration UseCase::timeSinceGameStart() const {
  return gameState_->timeSinceGameStart();
}

GameStatus UseCase::gameStatus() const { return gameState_->status(); }

void UseCase::commandFriendlyThrusterState(ThrusterState state) {
  friendlyAmpersand_->setThrusterState(state);
}

void UseCase::setNewAspectRatio(double heightToWidthRatio) {
  domain_.mapState().setNewAspectRatio(heightToWidthRatio);
}

void UseCase::quit() { gameState_->quit(); }

void UseCase::incrementTime(double timeSeconds) {
  enemyPilot_->update(timeSeconds);
  friendlyAmpersand_->fireThruster();
  enemyAmpersand_->fireThruster();
  domain_.incrementTime(timeSeconds);
  shrapnelManager_->incrementTime(timeSeconds);
  if (domain_.bodiesHaveCollided()) {
    shrapnelManager_->createShrapnelPieces(
        friendlyAmpersand_->currentPosition(),
        domain_.approachVelocityOfBodies(),
        domain_.avgVelocityBeforeCollision());
    gameState_->inflictDamage(COLLISION_VEL_TO_DAMAGE_PERCENT_SCALE *
                              domain_.approachVelocityOfBodies());
  }
  gameState_->incrementTime(static_cast<int>(1000.0 * timeSeconds));
}
} // namespace gameplay
