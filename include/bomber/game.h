#pragma once
#include <stdint.h>

// ゲームの進行。画面と音には触らず、起きたことを Event で返す。
constexpr uint32_t COUNT_SECONDS = 5;
constexpr uint32_t COUNT_MS = COUNT_SECONDS * 1000;
// 爆発直後の連打で、爆発画面が見えないままタイトルに戻るのを防ぐ
constexpr uint32_t EXPLOSION_LOCK_MS = 1000;

enum class State { Title, Counting, Exploded };
enum class Event { None, Tick, Explode, BackToTitle };

struct Game {
  State state = State::Title;
  uint32_t since = 0;  // 今の状態、または今のカウントが始まった時刻
  uint32_t shown = 0;  // 表示中の数字

  Event update(uint32_t now, bool pressed) {
    const uint32_t elapsed = now - since;
    switch (state) {
      case State::Title:
        return pressed ? startCount(now) : Event::None;

      case State::Counting: {
        if (elapsed >= COUNT_MS) {
          state = State::Exploded;
          since = now;
          return Event::Explode;
        }
        if (pressed) return startCount(now);
        const uint32_t n = COUNT_SECONDS - elapsed / 1000;
        if (n == shown) return Event::None;
        shown = n;
        return Event::Tick;
      }

      case State::Exploded:
        if (!pressed || elapsed < EXPLOSION_LOCK_MS) return Event::None;
        state = State::Title;
        since = now;
        return Event::BackToTitle;
    }
    return Event::None;
  }

 private:
  Event startCount(uint32_t now) {
    state = State::Counting;
    since = now;
    shown = COUNT_SECONDS;
    return Event::Tick;
  }
};
