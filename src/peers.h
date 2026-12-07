#pragma once
// What the radar screen shows. Filled by a data source (simulated for now).
#include <stdint.h>

constexpr int kMaxPeers = 4;

struct Peer {
  float distanceM;    // meters from the wearer
  float bearingDeg;   // 0 = north, 90 = east, clockwise
  uint16_t color;     // RGB565
};

struct WatchState {
  float headingDeg;   // where the wearer is facing, 0 = north, clockwise
  uint8_t peerCount;
  Peer peers[kMaxPeers];
};
