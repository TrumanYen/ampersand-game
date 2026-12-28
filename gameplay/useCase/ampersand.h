#pragma once

#include <toolkit/core/domain/vector2d.h>

namespace gameplay {
class ElasticBody;
enum class ThrusterState;

class Ampersand {
public:
  // ideally should take in a interface of the underlying sim but we don't have
  // that yet
  Ampersand(ElasticBody &elasticBody);
  ~Ampersand();

  ThrusterState currentThrusterState() const;
  const Vector2D<double> &currentPosition() const;

  void setThrusterState(ThrusterState thrusterState);
  void fireThruster();

private:
  ElasticBody &elasticBody_;
  ThrusterState thrusterState_;
};
} // namespace gameplay
