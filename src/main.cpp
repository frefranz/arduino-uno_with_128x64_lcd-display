#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <avr/pgmspace.h>

constexpr uint8_t TFT_CS = 10;
constexpr uint8_t TFT_DC = 9;
constexpr uint8_t TFT_RST = 8;

// Scene layout and colors, in landscape screen coordinates.
constexpr int16_t SCREEN_WIDTH = 160;
constexpr int16_t SCREEN_HEIGHT = 128;
constexpr uint16_t BACKGROUND_COLOR = ST77XX_BLACK;
constexpr uint16_t TEXT_COLOR = ST77XX_YELLOW;
constexpr uint16_t TREE_COLOR = ST77XX_GREEN;
constexpr uint16_t WOOD_COLOR = 0x8200;
constexpr uint16_t CANDLE_COLOR = ST77XX_RED;
constexpr uint16_t FLAME_COLOR = ST77XX_YELLOW;
constexpr uint16_t SNOW_COLOR = ST77XX_WHITE;

constexpr int16_t TEXT_X = 4;
constexpr int16_t TEXT_Y = 32;
constexpr uint8_t TEXT_LINE_SPACING = 9;
constexpr uint8_t TEXT_SCALE = 1;
const char FIRST_LINE[] = "MERRY CHRISTMAS &";
const char SECOND_LINE[] = "A HAPPY NEW YEAR";

constexpr int16_t TREE_X = 109;
constexpr int16_t TREE_TOP = 22;
constexpr uint8_t TREE_TIERS = 5;
constexpr uint8_t TIER_SPACING = 15;
constexpr uint8_t TIER_HEIGHT = 25;
constexpr uint8_t FIRST_TIER_HALF_WIDTH = 5;
constexpr uint8_t TIER_WIDTH_STEP = 4;
constexpr uint8_t TREE_WIDTH_PERCENT = 175;
constexpr uint8_t TRUNK_HALF_WIDTH = 4;
constexpr int16_t GROUND_Y = 117;
constexpr uint8_t GROUND_WAVE_WIDTH = 20;
constexpr uint8_t CANDLE_WIDTH = 3;
constexpr uint8_t CANDLE_HEIGHT = 6;
constexpr uint8_t FLAME_HEIGHT = 2;

constexpr uint8_t MIN_SNOWFLAKES_PER_START = 1;
constexpr uint8_t MAX_SNOWFLAKES_PER_START = 4;
constexpr uint32_t SNOW_START_INTERVAL_MS = 1000;
constexpr uint32_t FALL_DURATION_MS = 15000;
constexpr uint32_t SNOW_STEP_MS = FALL_DURATION_MS / GROUND_Y;
constexpr uint8_t SNOWFLAKE_SIZE = 3;
constexpr uint8_t SNOW_GROUP_COUNT =
    ((GROUND_Y + 1) * SNOW_STEP_MS + SNOW_START_INTERVAL_MS - 1) / SNOW_START_INTERVAL_MS;
static_assert(MIN_SNOWFLAKES_PER_START > 0 &&
                  MIN_SNOWFLAKES_PER_START <= MAX_SNOWFLAKES_PER_START &&
                  MAX_SNOWFLAKES_PER_START <= SCREEN_WIDTH / SNOWFLAKE_SIZE,
              "Invalid snowflake count");

// Each row of the 4x7 font is stored in its low four bits, for A-Z and &.
const uint8_t FONT[][7] PROGMEM = {
  {6, 9, 9, 15, 9, 9, 9},    // A
  {14, 9, 9, 14, 9, 9, 14},  // B
  {7, 8, 8, 8, 8, 8, 7},     // C
  {14, 9, 9, 9, 9, 9, 14},   // D
  {15, 8, 8, 14, 8, 8, 15},  // E
  {15, 8, 8, 14, 8, 8, 8},   // F
  {7, 8, 8, 11, 9, 9, 7},    // G
  {9, 9, 9, 15, 9, 9, 9},    // H
  {15, 6, 6, 6, 6, 6, 15},   // I
  {3, 1, 1, 1, 9, 9, 6},     // J
  {9, 10, 12, 8, 12, 10, 9}, // K
  {8, 8, 8, 8, 8, 8, 15},    // L
  {9, 15, 15, 9, 9, 9, 9},   // M
  {9, 13, 13, 15, 11, 11, 9}, // N
  {6, 9, 9, 9, 9, 9, 6},     // O
  {14, 9, 9, 14, 8, 8, 8},   // P
  {6, 9, 9, 9, 11, 10, 5},   // Q
  {14, 9, 9, 14, 12, 10, 9}, // R
  {7, 8, 8, 6, 1, 1, 14},    // S
  {15, 6, 6, 6, 6, 6, 6},    // T
  {9, 9, 9, 9, 9, 9, 6},     // U
  {9, 9, 9, 9, 9, 6, 6},     // V
  {9, 9, 9, 9, 15, 15, 9},   // W
  {9, 9, 6, 6, 6, 9, 9},     // X
  {9, 9, 9, 6, 6, 6, 6},     // Y
  {15, 1, 2, 6, 4, 8, 15},   // Z
  {6, 9, 10, 4, 11, 9, 7}    // &
};

struct Snowflake {
  uint8_t x;
};

struct SnowGroup {
  Snowflake flakes[MAX_SNOWFLAKES_PER_START];
  uint32_t startedAt;
  uint8_t y;
  uint8_t count;
};

Adafruit_ST7735 display(TFT_CS, TFT_DC, TFT_RST);
SnowGroup snowGroups[SNOW_GROUP_COUNT];
uint32_t lastSnowStep;
uint32_t lastSnowStart;
uint8_t nextSnowGroup;

int16_t groundAt(int16_t x) {
  return GROUND_Y + ((x / GROUND_WAVE_WIDTH) % 2);
}

bool textPixel(const char *text, int16_t x, int16_t y, int16_t top) {
  if (x < TEXT_X || y < top || y >= top + 7 * TEXT_SCALE) {
    return false;
  }
  const int16_t character = (x - TEXT_X) / (5 * TEXT_SCALE);
  for (int16_t i = 0; i < character; ++i) {
    if (text[i] == '\0') return false;
  }
  const char letter = text[character];
  const uint8_t column = ((x - TEXT_X) / TEXT_SCALE) % 5;
  if ((letter < 'A' || letter > 'Z') && letter != '&') return false;
  if (column >= 4) return false;
  const uint8_t row = (y - top) / TEXT_SCALE;
  const uint8_t glyph = letter == '&' ? 26 : letter - 'A';
  return pgm_read_byte(&FONT[glyph][row]) & (8 >> column);
}

uint16_t scenePixel(int16_t x, int16_t y) {
  if (y == groundAt(x)) return WOOD_COLOR;
  if (textPixel(FIRST_LINE, x, y, TEXT_Y) ||
      textPixel(SECOND_LINE, x, y, TEXT_Y + TEXT_LINE_SPACING)) {
    return TEXT_COLOR;
  }

  const int16_t distance = abs(x - TREE_X);
  for (uint8_t tier = 0; tier < TREE_TIERS; ++tier) {
    const int16_t top = TREE_TOP + tier * TIER_SPACING;
    const int16_t bottom = top + TIER_HEIGHT - 1;
    const int16_t halfWidth =
        ((FIRST_TIER_HALF_WIDTH + tier * TIER_WIDTH_STEP) * TREE_WIDTH_PERCENT + 50) / 100;
    if (distance >= halfWidth && distance < halfWidth + CANDLE_WIDTH) {
      if (distance == halfWidth + CANDLE_WIDTH / 2 &&
          y <= bottom - CANDLE_HEIGHT &&
          y > bottom - CANDLE_HEIGHT - FLAME_HEIGHT) return FLAME_COLOR;
      if (y > bottom - CANDLE_HEIGHT && y <= bottom) return CANDLE_COLOR;
    }
    if (y >= top && y <= bottom &&
        distance <= (y - top) * halfWidth / (TIER_HEIGHT - 1)) {
      return TREE_COLOR;
    }
  }
  const int16_t trunkTop = TREE_TOP + (TREE_TIERS - 1) * TIER_SPACING + TIER_HEIGHT;
  if (distance <= TRUNK_HALF_WIDTH && y >= trunkTop && y < groundAt(x)) {
    return WOOD_COLOR;
  }
  return BACKGROUND_COLOR;
}

void drawScene() {
  for (int16_t y = 0; y < SCREEN_HEIGHT; ++y) {
    int16_t start = 0;
    uint16_t color = scenePixel(0, y);
    for (int16_t x = 1; x <= SCREEN_WIDTH; ++x) {
      const uint16_t next = x < SCREEN_WIDTH ? scenePixel(x, y) : BACKGROUND_COLOR;
      if (x == SCREEN_WIDTH || next != color) {
        if (color != BACKGROUND_COLOR) {
          display.drawFastHLine(start, y, x - start, color);
        }
        start = x;
        color = next;
      }
    }
  }
}

bool snowPixel(uint8_t dx, uint8_t dy) {
  return dx == dy || dx + dy == SNOWFLAKE_SIZE - 1;
}

void drawSnowflake(const Snowflake &flake, int16_t top, bool visible) {
  if (top + SNOWFLAKE_SIZE - 1 >= groundAt(flake.x)) return;
  for (uint8_t dy = 0; dy < SNOWFLAKE_SIZE; ++dy) {
    for (uint8_t dx = 0; dx < SNOWFLAKE_SIZE; ++dx) {
      const int16_t x = flake.x + dx;
      const int16_t y = top + dy;
      if (snowPixel(dx, dy) && x >= 0 && x < SCREEN_WIDTH &&
          y >= 0 && y < SCREEN_HEIGHT && scenePixel(x, y) == BACKGROUND_COLOR) {
        display.drawPixel(x, y, visible ? SNOW_COLOR : BACKGROUND_COLOR);
      }
    }
  }
}

void drawSnowGroup(const SnowGroup &group, bool visible) {
  for (uint8_t i = 0; i < group.count; ++i) {
    drawSnowflake(group.flakes[i], group.y, visible);
  }
}

void markSnowRows(uint8_t *rows, uint8_t top) {
  for (uint8_t dy = 0; dy < SNOWFLAKE_SIZE && top + dy < SCREEN_HEIGHT; ++dy) {
    const uint8_t y = top + dy;
    rows[y / 8] |= 1U << (y % 8);
  }
}

void addSnowRowPixels(uint8_t *pixels, const SnowGroup &group, uint8_t top, uint8_t y) {
  if (y < top || y - top >= SNOWFLAKE_SIZE) return;
  const uint8_t dy = y - top;
  for (uint8_t i = 0; i < group.count; ++i) {
    const Snowflake &flake = group.flakes[i];
    if (top + SNOWFLAKE_SIZE - 1 >= groundAt(flake.x)) continue;
    for (uint8_t dx = 0; dx < SNOWFLAKE_SIZE; ++dx) {
      if (snowPixel(dx, dy)) {
        const uint8_t x = flake.x + dx;
        pixels[x / 8] |= 1U << (x % 8);
      }
    }
  }
}

void updateSnow(uint32_t now) {
  uint8_t nextY[SNOW_GROUP_COUNT];
  uint8_t dirtyRows[(SCREEN_HEIGHT + 7) / 8] = {};
  for (uint8_t i = 0; i < SNOW_GROUP_COUNT; ++i) {
    const SnowGroup &group = snowGroups[i];
    nextY[i] = SCREEN_HEIGHT;
    if (group.count == 0) continue;
    const uint32_t y = (now - group.startedAt) / SNOW_STEP_MS;
    if (y < GROUND_Y + 1) nextY[i] = y;
    if (group.y != nextY[i]) {
      markSnowRows(dirtyRows, group.y);
      markSnowRows(dirtyRows, nextY[i]);
    }
  }

  // Compose one scanline at a time; the Uno cannot hold a full-screen buffer.
  for (uint8_t y = 0; y < SCREEN_HEIGHT; ++y) {
    if (!(dirtyRows[y / 8] & (1U << (y % 8)))) continue;
    uint8_t oldPixels[(SCREEN_WIDTH + 7) / 8] = {};
    uint8_t newPixels[(SCREEN_WIDTH + 7) / 8] = {};
    for (uint8_t i = 0; i < SNOW_GROUP_COUNT; ++i) {
      const SnowGroup &group = snowGroups[i];
      if (group.count == 0) continue;
      addSnowRowPixels(oldPixels, group, group.y, y);
      addSnowRowPixels(newPixels, group, nextY[i], y);
    }
    for (int16_t x = 0; x < SCREEN_WIDTH; ++x) {
      const uint8_t bit = 1U << (x % 8);
      if (((oldPixels[x / 8] ^ newPixels[x / 8]) & bit) &&
          scenePixel(x, y) == BACKGROUND_COLOR) {
        display.drawPixel(x, y, (newPixels[x / 8] & bit) ? SNOW_COLOR : BACKGROUND_COLOR);
      }
    }
  }

  for (uint8_t i = 0; i < SNOW_GROUP_COUNT; ++i) {
    if (nextY[i] == SCREEN_HEIGHT) {
      snowGroups[i].count = 0;
    } else {
      snowGroups[i].y = nextY[i];
    }
  }
}

void startSnowGroup(uint32_t now) {
  SnowGroup &group = snowGroups[nextSnowGroup];
  nextSnowGroup = (nextSnowGroup + 1) % SNOW_GROUP_COUNT;
  group.startedAt = now;
  group.y = 0;
  group.count = random(MIN_SNOWFLAKES_PER_START, MAX_SNOWFLAKES_PER_START + 1);
  for (uint8_t i = 0; i < group.count; ++i) {
    const int16_t left = static_cast<int32_t>(i) * SCREEN_WIDTH / group.count;
    const int16_t right = static_cast<int32_t>(i + 1) * SCREEN_WIDTH / group.count;
    group.flakes[i].x = random(left, right - SNOWFLAKE_SIZE + 1);
  }
}

void setup() {
  display.initR(INITR_BLACKTAB);
  display.setRotation(1);
  display.fillScreen(BACKGROUND_COLOR);
  drawScene();

  randomSeed(analogRead(A0));
  lastSnowStep = lastSnowStart = millis();
  startSnowGroup(lastSnowStart);
  drawSnowGroup(snowGroups[0], true);
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSnowStep < SNOW_STEP_MS) return;
  lastSnowStep = now;

  updateSnow(now);
  if (now - lastSnowStart >= SNOW_START_INTERVAL_MS) {
    startSnowGroup(now);
    lastSnowStart = now;
    const uint8_t index = (nextSnowGroup + SNOW_GROUP_COUNT - 1) % SNOW_GROUP_COUNT;
    drawSnowGroup(snowGroups[index], true);
  }
}
