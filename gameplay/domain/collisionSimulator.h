#pragma once

#include <toolkit/core/domain/vector2d.h>

namespace gameplay {
class ElasticBody;

class CollisionSimulator {
public:
  CollisionSimulator(ElasticBody &bodyA, ElasticBody &bodyB);
  ~CollisionSimulator();

  void detectAndSimulateCollision();
  const Vector2D<double> &avgVelBeforeCollision() const;
  bool collisionOccured() const;
  double approachVelocity() const;

private:
  ElasticBody &bodyA_;
  ElasticBody &bodyB_;
  Vector2D<double> avgVelBeforeCollision_;
  bool collisionDetected_;
  double separationVelocity_;
};
} // namespace gameplay
