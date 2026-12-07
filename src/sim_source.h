#pragma once
// Simulated data so the screen can be built before GNSS, compass and radio exist.
// Real hardware replaces this with a source that fills WatchState the same way.
#include <math.h>
#include "config.h"
#include "peers.h"

class SimSource {
 public:
  // At t = 0 the layout matches the reference image.
  void update(uint32_t ms, WatchState& s) const {
    const uint16_t kColors[kMaxPeers] = {cfg::kGreen, cfg::kBlue, cfg::kYellow, cfg::kRed};
    const float kRefBearing[kMaxPeers] = {318.0f, 69.0f, 233.0f, 141.0f};
    const float kRefDistance[kMaxPeers] = {138.0f, 125.0f, 88.0f, 141.0f};
    const float t = cfg::kAnimate ? ms / 1000.0f : 0.0f;

    s.headingDeg = wrap360(39.0f + 15.0f * t);
    s.peerCount = kMaxPeers;
    for (int i = 0; i < kMaxPeers; i++) {
      const float dir = (i % 2) ? -1.0f : 1.0f;
      s.peers[i].color = kColors[i];
      s.peers[i].bearingDeg = wrap360(kRefBearing[i] + dir * 4.0f * t);
      s.peers[i].distanceM = kRefDistance[i] + 15.0f * sinf(0.4f * t + 1.7f * i);
    }
  }

 private:
  static float wrap360(float d) {
    d = fmodf(d, 360.0f);
    return d < 0 ? d + 360.0f : d;
  }

};
