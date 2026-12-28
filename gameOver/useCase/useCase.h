#pragma once

#include <chrono>

namespace gameplay {
class UseCase;
}

namespace game_over {
class UseCase {
public:
  UseCase(const gameplay::UseCase &gameplayUseCase);
  ~UseCase();

  bool shouldContinue() const;
  std::chrono::system_clock::duration timeSurvived() const;

  void quit();

private:
  const gameplay::UseCase &gameplayUseCase_;
  bool shouldContinue_;
};
} // namespace game_over
