#include <gameplay/domain/simulationDomain.h>

#include <gameplay/domain/collisionSimulator.h>
#include <gameplay/domain/elasticBody.h>
#include <gameplay/domain/elasticBodyRegistry.h>
#include <gameplay/domain/mapState.h>
#include <memory>

namespace {
const double AMPERSAND_ELASTICITY = 0.9;
}

namespace gameplay {
SimulationDomain::SimulationDomain()
    : mapState_(std::make_unique<MapState>()),
      elasticBodyRegistry_(std::make_unique<ElasticBodyRegistry>(*mapState_)),
      collidableBodyA_(std::make_unique<ElasticBody>(
          *mapState_, AMPERSAND_ELASTICITY, mapState_->topLeft(),
          Vector2D<double>(0.0, 0.0))),
      collidableBodyB_(std::make_unique<ElasticBody>(
          *mapState_, AMPERSAND_ELASTICITY, mapState_->topRight(),
          Vector2D<double>(0.0, 0.0))),
      collisionSim_(std::make_unique<CollisionSimulator>(*collidableBodyA_,
                                                         *collidableBodyB_)) {}

SimulationDomain::~SimulationDomain() {}

bool SimulationDomain::bodiesHaveCollided() const {
  return collisionSim_->collisionOccured();
}

const Vector2D<double> &SimulationDomain::avgVelocityBeforeCollision() const {
  return collisionSim_->avgVelBeforeCollision();
}

double SimulationDomain::approachVelocityOfBodies() const {
  return collisionSim_->approachVelocity();
}

void SimulationDomain::incrementTime(double timeDeltaSeconds) {
  mapState_->incrementTime(timeDeltaSeconds);
  elasticBodyRegistry_->incrementTimeForAllBodies(timeDeltaSeconds);
  collidableBodyA_->incrementTime(timeDeltaSeconds);
  collidableBodyB_->incrementTime(timeDeltaSeconds);
  collisionSim_->detectAndSimulateCollision();
}

MapState &SimulationDomain::mapState() { return *mapState_; }

ElasticBodyRegistry &SimulationDomain::elasticBodyRegistry() {
  return *elasticBodyRegistry_;
}

ElasticBody &SimulationDomain::collidableBodyA() { return *collidableBodyA_; }

ElasticBody &SimulationDomain::collidableBodyB() { return *collidableBodyB_; }
} // namespace gameplay
