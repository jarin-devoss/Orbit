#pragma once
// All radar drawing. No hardware or Arduino code here, so it can run on a PC too.
//
// Canvas is any type with:
//   int  top() const / bottom() const     visible rows [top, bottom) in screen coordinates
//   void fill(uint16_t color)
//   void drawPixel(int x, int y, uint16_t color)
//   void drawCircle(int x, int y, int r, uint16_t color)
//   void fillCircle(int x, int y, int r, uint16_t color)
//   void text(int cx, int cy, const char* s, uint16_t color, TextSize size)   // centered
// All coordinates are full-screen (0..239); the canvas clips to its visible rows.
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include "config.h"
#include "peers.h"

enum class TextSize : uint8_t { Label, Cardinal };

namespace radar {

constexpr float kDegToRad = 0.017453292519943295f;

inline int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Soft wedge in the heading direction: bright at the wearer, fading with distance and
// toward the sides. Computed per pixel, so it needs no trigonometry inside the loop.
template <class Canvas>
void drawBeam(Canvas& c, float headingDeg) {
  const float hx = sinf(headingDeg * kDegToRad);
  const float hy = -cosf(headingDeg * kDegToRad);  // screen y grows downward
  const float tanHalf = tanf(cfg::kBeamHalfAngleDeg * kDegToRad);
  const float len = (float)cfg::kBeamLength;

  const int y0 = clampi(cfg::kCy - cfg::kBeamLength, c.top(), c.bottom() - 1);
  const int y1 = clampi(cfg::kCy + cfg::kBeamLength, c.top(), c.bottom() - 1);
  const int x0 = clampi(cfg::kCx - cfg::kBeamLength, 0, cfg::kScreen - 1);
  const int x1 = clampi(cfg::kCx + cfg::kBeamLength, 0, cfg::kScreen - 1);

  for (int y = y0; y <= y1; y++) {
    const float dy = (float)(y - cfg::kCy);
    for (int x = x0; x <= x1; x++) {
      const float dx = (float)(x - cfg::kCx);
      const float along = dx * hx + dy * hy;
      if (along < 1.0f || along > len) continue;
      const float half = along * tanHalf;
      const float side = fabsf(dx * hy - dy * hx);
      if (side > half) continue;
      const float fadeAlong = 1.0f - along / len;
      const float fadeSide = 1.0f - side / half;
      const float k = fadeAlong * fadeSide;
      const uint8_t g = (uint8_t)(cfg::kBeamPeak * k);
      if (g) c.drawPixel(x, y, rgb565(g, g, g));
    }
  }
}

template <class Canvas>
void drawRings(Canvas& c) {
  for (int i = 0; i < cfg::kRingCount; i++) {
    c.drawCircle(cfg::kCx, cfg::kCy, cfg::kRingR[i], cfg::kRing);
  }
}

template <class Canvas>
void drawLabels(Canvas& c) {
  char buf[8];
  for (int i = 0; i < cfg::kRingCount; i++) {
    snprintf(buf, sizeof buf, "%dm", cfg::kRingMeters[i]);
    const int y = cfg::kCy - cfg::kRingR[i] + cfg::kLabelDy[i];
    c.text(cfg::kCx, y, buf, cfg::kLabel, TextSize::Label);
  }
}

template <class Canvas>
void drawCardinals(Canvas& c) {
  const int lo = cfg::kCardinalInset;
  const int hi = cfg::kScreen - 1 - cfg::kCardinalInset;
  c.text(cfg::kCx, lo, "N", cfg::kWhite, TextSize::Cardinal);
  c.text(cfg::kCx, hi, "S", cfg::kWhite, TextSize::Cardinal);
  c.text(lo + 1, cfg::kCy, "W", cfg::kWhite, TextSize::Cardinal);
  c.text(hi - 1, cfg::kCy, "E", cfg::kWhite, TextSize::Cardinal);
}

template <class Canvas>
void drawPeers(Canvas& c, const WatchState& s) {
  for (int i = 0; i < s.peerCount; i++) {
    const Peer& p = s.peers[i];
    float d = p.distanceM < 0 ? 0 : p.distanceM;
    if (d > cfg::kMaxMeters) d = cfg::kMaxMeters;  // clamp to the outer ring
    const float r = d / cfg::kMaxMeters * (float)cfg::kRingR[cfg::kRingCount - 1];
    const float b = p.bearingDeg * kDegToRad;
    const int x = cfg::kCx + (int)lroundf(r * sinf(b));
    const int y = cfg::kCy - (int)lroundf(r * cosf(b));  // north is up
    c.fillCircle(x, y, cfg::kPeerOutlineR, cfg::kWhite);
    c.fillCircle(x, y, cfg::kPeerFillR, p.color);
  }
}

}  // namespace radar

// Draws one full frame (or the visible rows of it) onto the canvas.
template <class Canvas>
void drawRadar(Canvas& c, const WatchState& s) {
  c.fill(cfg::kBlack);
  radar::drawBeam(c, s.headingDeg);
  radar::drawRings(c);
  radar::drawLabels(c);
  radar::drawCardinals(c);
  radar::drawPeers(c, s);
  c.fillCircle(cfg::kCx, cfg::kCy, cfg::kCenterDotR, cfg::kWhite);
}
