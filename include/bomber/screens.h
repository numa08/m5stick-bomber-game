#pragma once
#include <M5GFX.h>
#include <math.h>

#include "bomber/game.h"

// 縦向き 135x240 の画面を前提にした描画
namespace screens {

constexpr int CX = 67;
constexpr int BOMB_Y = 148;
constexpr int BOMB_R = 54;

// 導火線と火花。remain は残りの長さ (0.0〜1.0)
inline void drawFuse(M5Canvas& c, float remain, uint32_t now) {
  float x = CX, y = BOMB_Y - BOMB_R - 12;
  const float x0 = x, y0 = y;
  constexpr int STEPS = 40;
  for (int i = 0; i <= STEPS * remain; ++i) {
    const float t = (float)i / STEPS, u = 1 - t;
    x = u * u * x0 + 2 * u * t * CX + t * t * 112;
    y = u * u * y0 + 2 * u * t * 36 + t * t * 46;
    c.fillCircle(x, y, 2, c.color565(200, 160, 100));
  }
  const int phase = now / 80;
  for (int i = 0; i < 8; ++i) {
    const float a = i * M_PI / 4 + phase * 0.4f;
    const int len = (i + phase) % 2 ? 14 : 9;
    c.drawLine(x, y, x + cosf(a) * len, y + sinf(a) * len, TFT_ORANGE);
  }
  c.fillCircle(x, y, 5, TFT_ORANGE);
  c.fillCircle(x, y, 3, TFT_YELLOW);
}

inline void drawBomb(M5Canvas& c, float remain, uint32_t now) {
  drawFuse(c, remain, now);
  const auto body = c.color565(35, 35, 45);
  c.fillRoundRect(CX - 14, BOMB_Y - BOMB_R - 11, 28, 18, 3, c.color565(80, 80, 95));
  c.fillCircle(CX, BOMB_Y, BOMB_R, body);
  c.fillEllipse(CX - 28, BOMB_Y - 32, 9, 5, c.color565(190, 190, 210));
}

inline void drawCaption(M5Canvas& c, const char* text, uint16_t color) {
  c.setFont(&fonts::efontJA_16);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.setTextColor(color);
  c.drawString(text, CX, 224);
}

inline void drawTitle(M5Canvas& c, uint32_t now) {
  c.fillScreen(c.color565(70, 130, 200));
  drawBomb(c, 1.0f, now);
  if (now / 600 % 2 == 0) drawCaption(c, "ボタンでスタート", TFT_WHITE);
}

inline void drawCounting(M5Canvas& c, const Game& g, uint32_t now) {
  const uint32_t elapsed = now - g.since;
  const float remain = elapsed < COUNT_MS ? 1.0f - (float)elapsed / COUNT_MS : 0.0f;
  // 残り2秒からは背景を点滅させて焦らせる
  const bool alert = g.shown <= 2 && now / 125 % 2 == 0;
  c.fillScreen(alert ? c.color565(200, 30, 30) : c.color565(230, 140, 40));
  drawBomb(c, remain, now);
  c.setFont(&fonts::Font7);
  c.setTextSize(1.3f);
  c.setTextDatum(middle_center);
  c.setTextColor(g.shown <= 2 ? TFT_RED : TFT_WHITE);
  c.drawNumber(g.shown, CX, BOMB_Y + 8);
  drawCaption(c, "ボタンでリセット", TFT_WHITE);
}

inline void fillBurst(M5Canvas& c, int cy, float r, float turn, uint16_t color) {
  constexpr int SPIKES = 12;
  for (int i = 0; i < SPIKES; ++i) {
    const float a = turn + i * 2 * M_PI / SPIKES;
    const float half = M_PI / SPIKES;
    const float tip = i % 2 ? r : r * 0.8f, base = r * 0.6f;
    c.fillTriangle(CX + cosf(a) * tip, cy + sinf(a) * tip,
                   CX + cosf(a - half) * base, cy + sinf(a - half) * base,
                   CX + cosf(a + half) * base, cy + sinf(a + half) * base, color);
  }
  c.fillCircle(CX, cy, r * 0.6f, color);
}

inline void drawExploded(M5Canvas& c, const Game& g, uint32_t now) {
  const uint32_t elapsed = now - g.since;
  if (elapsed < 80) {
    c.fillScreen(TFT_WHITE);
    return;
  }
  constexpr int CY = 112;
  const float grow = elapsed < 400 ? elapsed / 400.0f : 1.0f;
  const float r = 125 * grow + 4 * sinf(now / 60.0f);
  c.fillScreen(c.color565(60, 10, 10));
  fillBurst(c, CY, r, 0.0f, TFT_RED);
  fillBurst(c, CY, r * 0.8f, 0.2f, TFT_ORANGE);
  fillBurst(c, CY, r * 0.58f, 0.1f, TFT_YELLOW);
  if (elapsed < 400) return;
  c.setFont(&fonts::lgfxJapanGothicP_32);
  c.setTextSize(1);
  c.setTextDatum(middle_center);
  c.setTextColor(TFT_RED);
  c.drawString("ドカン!", CX, CY);
  if (elapsed >= EXPLOSION_LOCK_MS) drawCaption(c, "ボタンでもどる", TFT_WHITE);
}

inline void draw(M5Canvas& c, const Game& g, uint32_t now) {
  switch (g.state) {
    case State::Title: drawTitle(c, now); break;
    case State::Counting: drawCounting(c, g, now); break;
    case State::Exploded: drawExploded(c, g, now); break;
  }
}

}  // namespace screens
