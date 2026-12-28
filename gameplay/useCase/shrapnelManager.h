#pragma once

#include <cstdint>
#include <deque>
#include <random>
#include <vector>

#include <toolkit/core/domain/vector2d_fwd.h>

namespace gameplay {
class ElasticBodyRegistry;

class ShrapnelManager {
public:
  ShrapnelManager(ElasticBodyRegistry &elasticBodyRegistry);

  ~ShrapnelManager();

  void incrementTime(double deltaTimeSeconds);
  void putTheShrapnelInTheBag(std::vector<Vector2D<double>> &theBag) const;
  void createShrapnelPieces(const Vector2D<double> &blastLocation,
                            double collisionVelocity,
                            const Vector2D<double> &averageShrapnelVelocity);

private:
  double randomDouble(double min, double max);
  double generateShrapnelVelFromCollisionVel(double collisionVelocity);

private:
  ElasticBodyRegistry &elasticBodyRegistry_;
  double currentTimeSeconds_;
  std::deque<std::pair<uint64_t, double>> idToExpiryTimeQueue_;
  std::minstd_rand rng_;
};
} // namespace gameplay
