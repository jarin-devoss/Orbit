#include <Arduino.h>
#include <TFT_eSPI.h>

#include "config.h"
#include "peers.h"
#include "radar_scene.h"
#include "sim_source.h"
#include "tft_canvas.h"

TFT_eSPI tft;
TFT_eSprite band(&tft);
TftCanvas canvas(band);
SimSource source;
WatchState state;

int bandHeight = 0;

// Colors and wiring check: red, green, blue, then text.
static void selfTest() {
  const uint16_t colors[] = {TFT_RED, TFT_GREEN, TFT_BLUE};
  for (uint16_t c : colors) {
    tft.fillScreen(c);
    delay(350);
  }
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(3);
  tft.drawString("ORBIT", cfg::kCx, cfg::kCy, 1);
  delay(700);
}

// Largest band that fits in memory (a full 240x240 frame at 16 bits is 115 KB).
static bool createBand() {
  const int heights[] = {120, 60, 40, 30};  // all divide 240
  band.setColorDepth(16);
  for (int h : heights) {
    if (band.createSprite(cfg::kScreen, h)) {
      bandHeight = h;
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(100);

  tft.init();
  tft.setRotation(0);
  selfTest();

  if (!createBand()) {
    Serial.println("Not enough memory for a draw buffer");
    while (true) delay(1000);
  }
  Serial.printf("Free heap: %u bytes, band height: %d rows\n", ESP.getFreeHeap(), bandHeight);
}

void loop() {
  static uint32_t lastReport = 0;
  static uint32_t frames = 0;

  source.update(millis(), state);

  for (int y0 = 0; y0 < cfg::kScreen; y0 += bandHeight) {
    canvas.setBand(y0, bandHeight);
    drawRadar(canvas, state);
    band.pushSprite(0, y0);
  }

  frames++;
  const uint32_t now = millis();
  if (now - lastReport >= 2000) {
    Serial.printf("%.1f fps, free heap %u\n", frames * 1000.0f / (now - lastReport), ESP.getFreeHeap());
    frames = 0;
    lastReport = now;
  }
}
