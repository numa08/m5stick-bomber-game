#include <M5Unified.h>

#include "bomber/explosion_sound.h"
#include "bomber/game.h"
#include "bomber/screens.h"

constexpr uint8_t VOLUME = 200;  // 0〜255
constexpr int SOUND_CH = 0;

static M5Canvas canvas(&M5.Display);
static Game game;
static int16_t explosion[EXPLOSION_SAMPLES];

static void playSound(Event e) {
  switch (e) {
    case Event::Tick:
      // 0に近づくほど高い音にする
      M5.Speaker.tone(880 + (COUNT_SECONDS - game.shown) * 220, 100, SOUND_CH, true);
      break;
    case Event::Explode:
      M5.Speaker.playRaw(explosion, EXPLOSION_SAMPLES, EXPLOSION_RATE, false, 1, SOUND_CH, true);
      break;
    case Event::BackToTitle:
      M5.Speaker.stop(SOUND_CH);
      break;
    case Event::None:
      break;
  }
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Speaker.setVolume(VOLUME);
  M5.Display.setRotation(0);
  canvas.setColorDepth(16);
  if (!canvas.createSprite(M5.Display.width(), M5.Display.height())) {
    M5.Display.println("canvas alloc failed");
    while (true) delay(1000);
  }
  makeExplosion(explosion);
}

void loop() {
  M5.update();
  const uint32_t now = millis();
  playSound(game.update(now, M5.BtnA.wasPressed()));
  screens::draw(canvas, game, now);
  canvas.pushSprite(0, 0);
  delay(5);
}
