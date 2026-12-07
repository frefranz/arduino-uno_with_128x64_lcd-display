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
constexpr uint8_t TEXT_LINE_SPACING = 13;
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
constexpr uint32_t SNOW_START_INTERVAL_MS = 2000;
constexpr uint32_t FALL_DURATION_MS = 14000;
constexpr uint32_t SNOW_STEP_MS = FALL_DURATION_MS / GROUND_Y;
constexpr uint8_t SNOWFLAKE_SIZE = 3;
constexpr uint8_t SNOW_COLUMN_COUNT = SCREEN_WIDTH / SNOWFLAKE_SIZE;
constexpr uint8_t SNOW_SLIDE_MIN_DIFFERENCE = 2;
constexpr uint8_t GAME_OVER_HEIGHT = SCREEN_HEIGHT / 3;
constexpr uint32_t GAME_OVER_DURATION_MS = 8000;
constexpr uint8_t SNOW_GROUP_COUNT =
    ((GROUND_Y + 1 + SNOWFLAKE_SIZE) * SNOW_STEP_MS + SNOW_START_INTERVAL_MS - 1) /
    SNOW_START_INTERVAL_MS;
static_assert(SNOW_SLIDE_MIN_DIFFERENCE > 0, "Snow can only slide to a lower pile");
static_assert(MIN_SNOWFLAKES_PER_START > 0 &&
                  MIN_SNOWFLAKES_PER_START <= MAX_SNOWFLAKES_PER_START &&
                  MAX_SNOWFLAKES_PER_START <= 16 &&
                  MAX_SNOWFLAKES_PER_START <= SCREEN_WIDTH / SNOWFLAKE_SIZE,
              "Invalid snowflake count");

// Each row of the 4x7 font is stored in its low four bits.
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
  {6, 9, 10, 4, 11, 9, 7},   // &
  {0, 0, 6, 1, 7, 9, 7},     // a
  {8, 8, 14, 9, 9, 9, 14},   // b
  {0, 0, 7, 8, 8, 8, 7},     // c
  {1, 1, 7, 9, 9, 9, 7},     // d
  {0, 0, 6, 9, 15, 8, 7},    // e
  {3, 4, 4, 14, 4, 4, 4},    // f
  {0, 7, 9, 9, 7, 1, 6},     // g
  {8, 8, 14, 9, 9, 9, 9},    // h
  {2, 0, 6, 2, 2, 2, 7},     // i
  {1, 0, 3, 1, 1, 9, 6},     // j
  {8, 8, 9, 10, 12, 10, 9},  // k
  {6, 2, 2, 2, 2, 2, 7},     // l
  {0, 0, 14, 15, 15, 9, 9},  // m
  {0, 0, 14, 9, 9, 9, 9},    // n
  {0, 0, 6, 9, 9, 9, 6},     // o
  {0, 14, 9, 9, 14, 8, 8},   // p
  {0, 7, 9, 9, 7, 1, 1},     // q
  {0, 0, 11, 12, 8, 8, 8},   // r
  {0, 0, 7, 8, 6, 1, 14},    // s
  {4, 4, 14, 4, 4, 4, 3},    // t
  {0, 0, 9, 9, 9, 9, 7},     // u
  {0, 0, 9, 9, 9, 6, 6},     // v
  {0, 0, 9, 9, 15, 15, 9},   // w
  {0, 0, 9, 6, 6, 6, 9},     // x
  {0, 9, 9, 9, 7, 1, 6},     // y
  {0, 0, 15, 2, 4, 8, 15}    // z
};

struct Snowflake {
  uint8_t x;
};

struct SnowGroup {
  Snowflake flakes[MAX_SNOWFLAKES_PER_START];
  uint32_t startedAt;
  int16_t y;
  uint8_t count;
};

Adafruit_ST7735 display(TFT_CS, TFT_DC, TFT_RST);
SnowGroup snowGroups[SNOW_GROUP_COUNT];
uint8_t snowPiles[SNOW_COLUMN_COUNT];
uint32_t lastSnowStep;
uint32_t lastSnowStart;
uint32_t gameOverAt;
uint8_t nextSnowGroup;
bool gameOver;

int16_t groundAt(int16_t x) {
  return GROUND_Y + ((x / GROUND_WAVE_WIDTH) % 2);
}

bool textPixel(const char *text, int16_t x, int16_t y, int16_t left, int16_t top) {
  if (x < left || y < top || y >= top + 7 * TEXT_SCALE) {
    return false;
  }
  const int16_t character = (x - left) / (5 * TEXT_SCALE);
  for (int16_t i = 0; i < character; ++i) {
    if (text[i] == '\0') return false;
  }
  const char letter = text[character];
  const uint8_t column = ((x - left) / TEXT_SCALE) % 5;
  if ((letter < 'A' || letter > 'Z') &&
      (letter < 'a' || letter > 'z') && letter != '&') return false;
  if (column >= 4) return false;
  const uint8_t row = (y - top) / TEXT_SCALE;
  const uint8_t glyph = letter == '&' ? 26 : letter >= 'a' ? 27 + letter - 'a' : letter - 'A';
  return pgm_read_byte(&FONT[glyph][row]) & (8 >> column);
}

uint16_t scenePixel(int16_t x, int16_t y) {
  if (y == groundAt(x)) return WOOD_COLOR;
  if (textPixel(FIRST_LINE, x, y, TEXT_X, TEXT_Y) ||
      textPixel(SECOND_LINE, x, y, TEXT_X, TEXT_Y + TEXT_LINE_SPACING)) {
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

void markSnowRows(uint8_t *rows, int16_t top) {
  for (uint8_t dy = 0; dy < SNOWFLAKE_SIZE; ++dy) {
    const int16_t y = top + dy;
    if (y >= 0 && y < SCREEN_HEIGHT) rows[y / 8] |= 1U << (y % 8);
  }
}

void addSnowRowPixels(uint8_t *pixels, const SnowGroup &group, int16_t top, uint8_t y,
                      uint16_t excluded) {
  if (y < top || y - top >= SNOWFLAKE_SIZE) return;
  const uint8_t dy = y - top;
  for (uint8_t i = 0; i < group.count; ++i) {
    if (excluded & (1U << i)) continue;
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

void addPileRowPixels(uint8_t *pixels, const uint8_t *piles, uint8_t y) {
  for (uint8_t column = 0; column < SNOW_COLUMN_COUNT; ++column) {
    const uint8_t x = column * SNOWFLAKE_SIZE;
    const int16_t depth = groundAt(x) - 1 - y;
    if (depth < 0 || depth >= piles[column] * SNOWFLAKE_SIZE) continue;
    const uint8_t dy = SNOWFLAKE_SIZE - 1 - depth % SNOWFLAKE_SIZE;
    for (uint8_t dx = 0; dx < SNOWFLAKE_SIZE; ++dx) {
      if (snowPixel(dx, dy)) pixels[(x + dx) / 8] |= 1U << ((x + dx) % 8);
    }
  }
}

uint8_t landingColumn(uint8_t column) {
  const bool left = column > 0 &&
      snowPiles[column] >= snowPiles[column - 1] + SNOW_SLIDE_MIN_DIFFERENCE;
  const bool right = column + 1 < SNOW_COLUMN_COUNT &&
      snowPiles[column] >= snowPiles[column + 1] + SNOW_SLIDE_MIN_DIFFERENCE;
  if (left && right) {
    if (snowPiles[column - 1] == snowPiles[column + 1]) {
      return random(2) == 0 ? column - 1 : column + 1;
    }
    return snowPiles[column - 1] < snowPiles[column + 1] ? column - 1 : column + 1;
  }
  if (left) return column - 1;
  if (right) return column + 1;
  return column;
}

bool updateSnow(uint32_t now) {
  int16_t nextY[SNOW_GROUP_COUNT];
  uint16_t landed[SNOW_GROUP_COUNT] = {};
  uint8_t oldPiles[SNOW_COLUMN_COUNT];
  uint8_t dirtyRows[(SCREEN_HEIGHT + 7) / 8] = {};
  memcpy(oldPiles, snowPiles, sizeof(snowPiles));
  for (uint8_t i = 0; i < SNOW_GROUP_COUNT; ++i) {
    const SnowGroup &group = snowGroups[i];
    nextY[i] = SCREEN_HEIGHT;
    if (group.count == 0) continue;
    const uint32_t steps = (now - group.startedAt) / SNOW_STEP_MS;
    if (steps < GROUND_Y + 1 + SNOWFLAKE_SIZE) {
      nextY[i] = static_cast<int16_t>(steps) - SNOWFLAKE_SIZE;
    }
    if (group.y != nextY[i]) {
      markSnowRows(dirtyRows, group.y);
      markSnowRows(dirtyRows, nextY[i]);
    }
  }

  // Process older groups first, so simultaneous landings stack from bottom to top.
  for (uint8_t n = 0; n < SNOW_GROUP_COUNT; ++n) {
    const uint8_t i = (nextSnowGroup + n) % SNOW_GROUP_COUNT;
    const SnowGroup &group = snowGroups[i];
    for (uint8_t j = 0; j < group.count; ++j) {
      uint8_t column = group.flakes[j].x / SNOWFLAKE_SIZE;
      const int16_t surface = groundAt(group.flakes[j].x) -
                              snowPiles[column] * SNOWFLAKE_SIZE;
      const uint32_t steps = (now - group.startedAt) / SNOW_STEP_MS;
      if (steps >= static_cast<uint32_t>(surface)) {
        landed[i] |= 1U << j;
        markSnowRows(dirtyRows, group.y);
        column = landingColumn(column);
        const uint8_t top = groundAt(column * SNOWFLAKE_SIZE) -
                            (snowPiles[column] + 1) * SNOWFLAKE_SIZE;
        ++snowPiles[column];
        if (snowPiles[column] * SNOWFLAKE_SIZE >= GAME_OVER_HEIGHT) return true;
        markSnowRows(dirtyRows, top);
      }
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
      addSnowRowPixels(oldPixels, group, group.y, y, 0);
      addSnowRowPixels(newPixels, group, nextY[i], y, landed[i]);
    }
    addPileRowPixels(oldPixels, oldPiles, y);
    addPileRowPixels(newPixels, snowPiles, y);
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
      SnowGroup &group = snowGroups[i];
      uint8_t remaining = 0;
      for (uint8_t j = 0; j < group.count; ++j) {
        if (!(landed[i] & (1U << j))) group.flakes[remaining++] = group.flakes[j];
      }
      group.count = remaining;
      group.y = nextY[i];
    }
  }
  return false;
}

void startSnowGroup(uint32_t now) {
  SnowGroup &group = snowGroups[nextSnowGroup];
  nextSnowGroup = (nextSnowGroup + 1) % SNOW_GROUP_COUNT;
  group.startedAt = now;
  group.y = -SNOWFLAKE_SIZE;
  group.count = random(MIN_SNOWFLAKES_PER_START, MAX_SNOWFLAKES_PER_START + 1);
  for (uint8_t i = 0; i < group.count; ++i) {
    const int16_t left = static_cast<int32_t>(i) * SNOW_COLUMN_COUNT / group.count;
    const int16_t right = static_cast<int32_t>(i + 1) * SNOW_COLUMN_COUNT / group.count;
    group.flakes[i].x = random(left, right) * SNOWFLAKE_SIZE;
  }
}

void restartScene() {
  memset(snowPiles, 0, sizeof(snowPiles));
  memset(snowGroups, 0, sizeof(snowGroups));
  nextSnowGroup = 0;
  gameOver = false;
  display.fillScreen(BACKGROUND_COLOR);
  drawScene();
  lastSnowStep = lastSnowStart = millis();
  startSnowGroup(lastSnowStart);
  drawSnowGroup(snowGroups[0], true);
}

void showGameOver() {
  const char first[] = "Too much Snow";
  const char second[] = "Restarting";
  constexpr uint8_t padding = 10;
  const int16_t width = ((sizeof(first) - 1) * 5 - 1) * TEXT_SCALE + 2 * (padding + 1);
  const int16_t height = TEXT_LINE_SPACING + 7 * TEXT_SCALE + 2 * (padding + 1);
  const int16_t left = (SCREEN_WIDTH - width) / 2;
  const int16_t top = (SCREEN_HEIGHT - height) / 2;
  const int16_t textLeft = left + padding + 1;
  const int16_t textTop = top + padding + 1;

  display.fillRect(left, top, width, height, BACKGROUND_COLOR);
  display.drawRect(left, top, width, height, ST77XX_RED);
  for (int16_t y = textTop; y < textTop + TEXT_LINE_SPACING + 7 * TEXT_SCALE; ++y) {
    for (int16_t x = textLeft; x < left + width - padding - 1; ++x) {
      if (textPixel(first, x, y, textLeft, textTop) ||
          textPixel(second, x, y, textLeft, textTop + TEXT_LINE_SPACING)) {
        display.drawPixel(x, y, TEXT_COLOR);
      }
    }
  }
  gameOver = true;
  gameOverAt = millis();
}

void setup() {
  display.initR(INITR_BLACKTAB);
  display.setRotation(1);
  randomSeed(analogRead(A0));
  restartScene();
}

void loop() {
  const uint32_t now = millis();
  if (gameOver) {
    if (now - gameOverAt >= GAME_OVER_DURATION_MS) restartScene();
    return;
  }
  if (now - lastSnowStep < SNOW_STEP_MS) return;
  lastSnowStep = now;

  if (updateSnow(now)) {
    showGameOver();
    return;
  }
  if (now - lastSnowStart >= SNOW_START_INTERVAL_MS) {
    startSnowGroup(now);
    lastSnowStart = now;
    const uint8_t index = (nextSnowGroup + SNOW_GROUP_COUNT - 1) % SNOW_GROUP_COUNT;
    drawSnowGroup(snowGroups[index], true);
  }
}
