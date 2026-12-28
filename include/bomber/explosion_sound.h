#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

constexpr uint32_t EXPLOSION_RATE = 16000;
constexpr size_t EXPLOSION_SAMPLES = EXPLOSION_RATE * 3 / 2;  // 1.5秒

// 爆発音を合成する。ノイズを、だんだんこもらせながら小さくしていく。
inline void makeExplosion(int16_t* out) {
  uint32_t rnd = 2463534242u;
  float low = 0;
  for (size_t i = 0; i < EXPLOSION_SAMPLES; ++i) {
    rnd ^= rnd << 13;
    rnd ^= rnd >> 17;
    rnd ^= rnd << 5;
    const float noise = (int32_t)rnd / 2147483648.0f;
    const float t = (float)i / EXPLOSION_RATE;
    const float cutoff = 0.08f + 0.6f * expf(-t * 6);
    low += (noise - low) * cutoff;
    const float fade = 1.0f - (float)i / EXPLOSION_SAMPLES;
    float v = low * 5.0f * expf(-t * 2) * fade;
    if (v > 1) v = 1;
    if (v < -1) v = -1;
    out[i] = v * 32000;
  }
}
