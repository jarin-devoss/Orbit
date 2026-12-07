#pragma once
// Canvas for radar_scene.h on the real display (TFT_eSPI).
// Drawing goes to a sprite that holds a horizontal band of the screen; main.cpp draws the
// scene once per band and pushes each band, so a full 16-bit frame is never held in RAM.
#include <TFT_eSPI.h>
#include "radar_scene.h"

class TftCanvas {
 public:
  explicit TftCanvas(TFT_eSprite& band) : spr_(band) {}

  // Select which rows of the screen the sprite currently stands for.
  void setBand(int y0, int height) {
    y0_ = y0;
    h_ = height;
  }

  int top() const { return y0_; }
  int bottom() const { return y0_ + h_; }

  void fill(uint16_t color) { spr_.fillSprite(color); }
  void drawPixel(int x, int y, uint16_t color) { spr_.drawPixel(x, y - y0_, color); }
  void drawCircle(int x, int y, int r, uint16_t color) { spr_.drawCircle(x, y - y0_, r, color); }
  void fillCircle(int x, int y, int r, uint16_t color) { spr_.fillCircle(x, y - y0_, r, color); }

  void text(int cx, int cy, const char* s, uint16_t color, TextSize size) {
    spr_.setFreeFont(size == TextSize::Cardinal ? &FreeSansBold9pt7b : &FreeSans9pt7b);
    spr_.setTextDatum(MC_DATUM);
    spr_.setTextColor(color);  // no background color: text is transparent
    spr_.drawString(s, cx, cy - y0_);
  }

 private:
  TFT_eSprite& spr_;
  int y0_ = 0;
  int h_ = 0;
};
