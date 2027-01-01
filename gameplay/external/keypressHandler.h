#pragma once

#include <chrono>

namespace settings {
class Settings;
}

namespace gameplay {

class ViewModel;
enum class ThrusterState;

class KeypressHandler {
public:
  KeypressHandler(ViewModel &viewModel, const settings::Settings &settings);
  ~KeypressHandler();

  void readKeypresses();

private:
  ViewModel &viewModel_;
  const settings::Settings &settings_;
  std::chrono::system_clock::time_point timeLastThrusterStateUpdated_;
  ThrusterState inferredThrusterState_;
  bool inGracePeriod_; // there is a longer delay between the first and second
                       // keypress when held.  We should account for this with a
                       // grace period.
};
} // namespace gameplay
