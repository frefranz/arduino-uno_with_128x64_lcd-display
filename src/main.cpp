#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

constexpr uint8_t TFT_CS = 10;
constexpr uint8_t TFT_DC = 9;
constexpr uint8_t TFT_RST = 8;

Adafruit_ST7735 display(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  display.initR(INITR_BLACKTAB);
  display.setRotation(1);             // Landscape mode
  display.fillScreen(ST77XX_BLACK);
  display.setTextColor(ST77XX_GREEN);
  display.setTextSize(2);

  display.setCursor(10, 56);          // text placed roughly in the middle of the display 
  display.print("Hello World!");
}

void loop() {}