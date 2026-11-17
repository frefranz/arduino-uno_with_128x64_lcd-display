#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

constexpr uint8_t TFT_CS = 10;
constexpr uint8_t TFT_DC = 9;
constexpr uint8_t TFT_RST = 8;
constexpr uint8_t TEXT_SIZE = 2;
constexpr uint8_t LINE_HEIGHT = 12 * TEXT_SIZE;

Adafruit_ST7735 display(TFT_CS, TFT_DC, TFT_RST);

uint32_t uptimeSeconds = 0;
uint32_t lastTick = 0;

void printCentered(const char *text, int16_t top) {
  int16_t x1, y1;
  uint16_t width, height;
  display.setTextSize(TEXT_SIZE);
  display.getTextBounds(text, 0, 0, &x1, &y1, &width, &height);
  if (width > static_cast<uint16_t>(display.width())) {
    display.setTextSize(1);
    display.getTextBounds(text, 0, 0, &x1, &y1, &width, &height);
  }
  display.setCursor((display.width() - width) / 2 - x1,
                    top + (LINE_HEIGHT - height) / 2 - y1);
  display.print(text);
}

void drawUptime() {
  char text[19];
  snprintf(text, sizeof(text), "Uptime %lus", static_cast<unsigned long>(uptimeSeconds));
  const int16_t top = (display.height() - 2 * LINE_HEIGHT) / 2 + LINE_HEIGHT;
  display.fillRect(0, top, display.width(), LINE_HEIGHT, ST77XX_BLACK);
  printCentered(text, top);
}

void setup() {
  display.initR(INITR_BLACKTAB);
  display.setRotation(1);  // Landscape
  display.fillScreen(ST77XX_BLACK);
  display.setTextColor(ST77XX_GREEN);

  printCentered("Hello World!", (display.height() - 2 * LINE_HEIGHT) / 2);
  drawUptime();
  lastTick = millis();
}

void loop() {
  const uint32_t elapsed = millis() - lastTick;
  if (elapsed >= 1000) {
    const uint32_t seconds = elapsed / 1000;
    uptimeSeconds += seconds;
    lastTick += seconds * 1000;
    drawUptime();
  }
}