#pragma once
// Radar look and geometry for the 240x240 round display.
// Display pins and driver settings are in platformio.ini (build_flags).
#include <stdint.h>

constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

namespace cfg {

constexpr int kScreen = 240;
constexpr int kCx = 120;
constexpr int kCy = 120;

// Range rings: radius in pixels and the distance each one stands for.
constexpr int kRingCount = 4;
constexpr int kRingR[kRingCount] = {42, 67, 92, 119};
constexpr int kRingMeters[kRingCount] = {50, 100, 150, 200};
constexpr float kMaxMeters = 200.0f;  // farther peers are drawn on the outer ring

// Distance label: pixels below the top of its ring (to the label's center).
constexpr int kLabelDy[kRingCount] = {14, 20, 20, 22};

// Compass letters, distance from the screen edge to the letter's center.
constexpr int kCardinalInset = 9;

// Heading beam
constexpr float kBeamHalfAngleDeg = 10.0f;  // total wedge is 2x this
constexpr int kBeamLength = 80;             // pixels, fades to black at the end
constexpr float kBeamPeak = 235.0f;         // brightest gray level (0-255)

// Dots
constexpr int kCenterDotR = 3;
constexpr int kPeerOutlineR = 4;  // white outline
constexpr int kPeerFillR = 3;

// Palette
constexpr uint16_t kBlack = rgb565(0, 0, 0);
constexpr uint16_t kWhite = rgb565(255, 255, 255);
constexpr uint16_t kRing = rgb565(150, 150, 150);
constexpr uint16_t kLabel = rgb565(150, 150, 150);
constexpr uint16_t kGreen = rgb565(0, 200, 80);
constexpr uint16_t kBlue = rgb565(30, 90, 255);
constexpr uint16_t kYellow = rgb565(245, 205, 20);
constexpr uint16_t kRed = rgb565(235, 55, 50);

// Simulated data: true animates, false freezes the layout of the reference image.
constexpr bool kAnimate = true;

}  // namespace cfg
