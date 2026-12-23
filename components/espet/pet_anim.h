// The pet's animations. Each one is a formula that fills in a Pose, so they take almost no
// memory and work with every colour, eyes and hat. Plain C++ with no library.
#pragma once
#include "pet_draw.h"

namespace pet_core {

enum Anim {
  IDLE, LOOK_AROUND, WANDER, SLEEP, YAWN, JUMP, PETTING, CELEBRATE, STARTLED, SULK,
  SHIVER, MELT, STALE_AIR, DOOR_OPEN, FAINT, DANCE, SNEEZE, ROLL,
  SUNBATHE, LAUNDRY, BIN_DAY, DOORBELL, RAIN, LOST, WELCOME, BUBBLE_GUM, CHASE_FLY, SNACK,
  HICCUPS, PEEKABOO, GLASS, SPLIT, SPOOKY, BALLOON, DISCO, BIRTHDAY, RELIEVED,
  CLOUD_RIDE, STARGAZE, THUNDER, SNOW_DAY, IN_FOG, BLOWN, ANIMS
};

struct AnimInfo {
  const char *name;
  float in, length, out;    // seconds. length 0 = goes on until another animation is asked for
};

// Tune the speeds here
const AnimInfo ANIM_INFO[ANIMS] = {
  {"Idle", 0, 0, 0},          {"Look around", 0, 3.4f, 0}, {"Wander", 0, 6.4f, 0},
  {"Sleep", 1.2f, 0, 0.5f},   {"Yawn", 0, 2.8f, 0},        {"Jump", 0, 1.7f, 0},
  {"Petting", 0, 3.0f, 0},    {"Celebrate", 0, 3.6f, 0},   {"Startled", 0, 1.6f, 0},
  {"Sulk", 0.6f, 0, 0.6f},    {"Shiver", 0.5f, 0, 0.6f},   {"Melt", 2.6f, 0, 0.9f},
  {"Stale air", 1.0f, 0, 0.8f}, {"Door open", 0.6f, 0, 0.8f}, {"Faint", 0, 5.4f, 0},
  {"Dance", 0.3f, 0, 0.4f},   {"Sneeze", 0, 3.2f, 0},      {"Roll", 0, 3.6f, 0},
  {"Sunbathe", 0.9f, 0, 0.7f}, {"Laundry", 0.8f, 0, 0.8f}, {"Bin day", 0.6f, 0, 0.5f},
  {"Doorbell", 0, 3.6f, 0},   {"Umbrella", 0.7f, 0, 0.6f}, {"Lost", 0.6f, 0, 0.5f},
  {"Welcome home", 0, 4.2f, 0}, {"Bubble gum", 0, 5.0f, 0}, {"Chase a fly", 0, 6.6f, 0},
  {"Snack", 0, 4.6f, 0},      {"Hiccups", 0, 4.6f, 0},     {"Peekaboo", 0, 6.0f, 0},
  {"Press the glass", 0, 5.0f, 0}, {"Split", 0, 6.0f, 0},  {"Ghost", 1.0f, 0, 0.8f},
  {"Balloon", 0, 6.4f, 0},    {"Disco", 0.4f, 0, 0.5f},    {"Birthday", 0, 7.0f, 0},
  {"Relieved", 0, 4.4f, 0},
  {"Cloud ride", 0.9f, 0, 0.7f}, {"Stargazing", 0.8f, 0, 0.6f}, {"Thunder", 0.5f, 0, 0.6f},
  {"Snow day", 0.8f, 0, 0.7f}, {"Foggy", 1.0f, 0, 0.8f},  {"Windy", 0.6f, 0, 0.6f},
};

constexpr float TAU = 6.2831853f;
inline float clamp01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
inline float part(float t, float from, float to) { return clamp01((t - from) / (to - from)); }
inline float smooth(float k) { return k * k * (3 - 2 * k); }
inline float ramp(float t, float from, float to) { return smooth(part(t, from, to)); }
inline float bump(float k) { return sinf(clamp01(k) * TAU / 2); }              // 0 -> 1 -> 0
inline float arc(float k) { k = clamp01(k); return 4 * k * (1 - k); }          // a throw
inline float wobble(float t, float speed, float decay) {                       // jelly settling
  return t < 0 ? 0 : cosf(t * speed) * expf(-t * decay);
}
inline float fract(float v) { return v - floorf(v); }
inline float rnd(int seed) { return fract(sinf(seed * 12.9898f) * 43758.547f); }

// A colour of the rainbow, h from 0 to 1
inline uint32_t rainbow(float h) {
  uint32_t out = 0;
  for (int i = 0; i < 3; i++) out = out << 8 | (uint32_t)(150 + 105 * cosf(TAU * (h - i / 3.0f)));
  return out;
}
inline void confetti(Pose &p, float t, int amount) {
  const uint8_t inks[] = {RED, YELLOW, ICE, VIOLET};
  for (int i = 0; i < amount; i++) {
    float f = t - 1.1f * rnd(i + 40);
    if (f > 0 && f < 1.9f)
      p.bar((-28 + 56 * rnd(i)) * p.wide + 2 * sinf(f * 6 + i), -52 + 30 * f, 1 + ((int)(f * 8) + i) % 2, 1 + i % 2, inks[i % 4]);
  }
}

// Hops from one place to another
inline void hop(Pose &p, float k, float from, float to, int hops, float height) {
  if (k <= 0 || k >= 1) return;
  float h = fabsf(sinf(k * hops * TAU / 2));
  p.x += from + (to - from) * k;
  p.y -= height * h;
  p.squash(h < 0.35f ? -0.16f * (1 - h / 0.35f) : 0.05f);
  p.hatY -= h > 0.6f ? 1 : 0;
}

// t = seconds since the start, k = strength from 0 to 1 (fades the endless ones in and out)
inline void animate(Anim a, float t, float k, Pose &p) {
  // Breathing and blinking go on underneath everything
  float breath = sinf(t * TAU / 2.6f);
  if (a <= WANDER || a > ROLL) p.squash(0.028f * breath);
  float b = fract(t / 3.7f) * 3.7f;
  bool blink = (b > 2.9f && b < 3.03f) || ((int)(t / 3.7f) % 3 == 1 && b > 3.18f && b < 3.3f);
  if (blink) p.eyes = CLOSED_EYES;

  switch (a) {
    case IDLE:
      p.x += 1.2f * sinf(t * TAU / 7.3f);
      p.turn = p.x;
      break;

    case LOOK_AROUND:
      p.turn = -6 * (ramp(t, 0.2f, 0.45f) - ramp(t, 1.3f, 1.6f)) +
               6 * (ramp(t, 1.3f, 1.6f) - ramp(t, 2.7f, 3.0f));
      p.lookY = -2 * bump(part(t, 1.5f, 2.8f));
      p.lean = p.turn * 0.008f;
      break;

    case WANDER: {
      const float D = 30 * p.wide - 20 > 10 ? 30 * p.wide - 20 : 10;
      hop(p, part(t, 0.3f, 1.3f), 0, -D, 2, 5);
      if (t >= 1.3f && t < 2.4f) p.x = -D;
      hop(p, part(t, 2.4f, 4.0f), -D, D, 4, 5);
      if (t >= 4.0f && t < 5.1f) p.x = D;
      hop(p, part(t, 5.1f, 6.1f), D, 0, 2, 5);
      p.turn = -5 * (ramp(t, 0.1f, 0.3f) - ramp(t, 1.8f, 2.1f)) +
               5 * (ramp(t, 2.1f, 2.4f) - ramp(t, 4.4f, 4.7f)) -
               5 * (ramp(t, 4.8f, 5.1f) - ramp(t, 6.1f, 6.4f));
      break;
    }

    case SLEEP:
      p.squash(-0.12f * k + 0.05f * k * sinf(t * TAU / 4.2f));
      p.lookY = 2 * k;
      p.eyes = k > 0.4f ? (int)SLEEPY_EYES : (int)CLOSED_EYES;
      if (k > 0.8f)
        for (int i = 0; i < 3; i++) {
          float z = fract(t / 3.6f + i / 3.0f);
          if (z > 0.04f && z < 0.92f)
            p.sprite(z < 0.4f ? TINY_Z : BIG_Z, 15 + 9 * z + 2 * sinf(z * 9), -28 - 21 * z);
        }
      break;

    case YAWN: {
      float up = ramp(t, 0.2f, 1.0f) - ramp(t, 1.8f, 2.1f);
      p.squash(0.17f * up - 0.10f * wobble(t - 2.1f, 14, 6));
      p.lookY = -2 * up;
      if (t > 0.35f && t < 2.2f) p.eyes = CLOSED_EYES;
      p.mouthW = 3.4f * up;
      p.mouthH = 4.4f * up;
      break;
    }

    case JUMP: {
      float air = part(t, 0.32f, 0.95f);
      p.squash(-0.24f * bump(part(t, 0, 0.36f)) - 0.26f * wobble(t - 0.95f, 17, 5.5f));
      if (air > 0 && air < 1) {
        p.y = -11 * arc(air);
        p.squash(0.12f * fabsf(1 - 2 * air));
      }
      p.hatY = -5 * bump(part(t, 0.66f, 1.12f));      // the hat lands a bit after the pet
      break;
    }

    case RELIEVED: {                                    // a deep breath in, and a long sigh
      float in = ramp(t, 0.2f, 1.1f) - ramp(t, 1.3f, 2.3f), out = ramp(t, 1.3f, 2.0f) - ramp(t, 3.7f, 4.2f);
      p.squash(0.12f * in - 0.10f * out);
      p.lookY = out;
      p.lean = 0.04f * out * sinf(t * TAU / 2.2f);
      if (t > 0.3f && t < 4.0f) p.eyes = SLEEPY_EYES;
      if (t > 1.3f && t < 2.2f) p.mouthW = p.mouthH = 1.3f;
      for (int i = 0; i < 2; i++) {
        float f = part(t, 1.4f + i * 0.35f, 2.6f + i * 0.35f);
        if (f > 0 && f < 1) p.sprite(PUFF, 8 + 20 * f, -16 - 7 * f, 0, 0.6f + 0.5f * f);
      }
      break;
    }

    case PETTING: {
      float on = ramp(t, 0, 0.3f) - ramp(t, 2.5f, 2.9f);
      p.lean = 0.13f * on * sinf(t * TAU / 1.1f);
      p.squash(-0.07f * on + 0.03f * on * sinf(t * TAU / 0.55f));
      if (on > 0.2f) p.eyes = HAPPY_EYES;
      for (int i = 0; i < 4; i++) {
        float h = part(t, 0.3f + i * 0.5f, 1.5f + i * 0.5f);
        if (h > 0 && h < 1) p.sprite(HEART, (i & 1 ? 1 : -1) * (15 + 5 * rnd(i)) + 2 * sinf(h * 7), -26 - 24 * h);
      }
      break;
    }

    case CELEBRATE: {
      for (int j = 0; j < 3; j++) {
        float air = part(t, 0.25f + j, 0.95f + j);
        if (air > 0 && air < 1) {
          p.y = -12 * arc(air);
          if (j != 1) {                                 // full turn: the face leaves and comes back
            p.turn = air < 0.5f ? 60 * air : -60 * (1 - air);
          }
        }
        if (t < 3.3f) p.squash(-0.18f * bump(part(t, 0.95f + j, 1.25f + j)));
        p.hatY += -5 * bump(part(t, 0.6f + j, 1.05f + j));
      }
      p.squash(-0.12f * bump(part(t, 0, 0.25f)));
      if (t > 0.1f && t < 3.3f) p.eyes = HAPPY_EYES;
      confetti(p, t - 0.35f, 22);
      break;
    }

    case STARTLED: {
      float air = part(t, 0.08f, 0.42f);
      if (air > 0 && air < 1) { p.y = -8 * arc(air); p.squash(0.14f); }
      p.hatY = -6 * bump(part(t, 0.12f, 0.52f));
      p.squash(-0.18f * wobble(t - 0.42f, 20, 7));
      if (t > 0.05f && t < 1.35f) {
        p.eyes = SURPRISED_EYES;
        p.mouthW = 1.5f;
        p.mouthH = 1.5f;
        p.sprite(BANG, 23, -44);
        if (t > 0.5f) p.x = sinf(t * 70) > 0 ? 0.6f : -0.6f;
      }
      break;
    }

    case SULK: {
      float huff = bump(part(fract(t / 3.0f), 0.55f, 0.75f));
      p.squash((-0.15f + 0.08f * huff) * k);
      p.turn = 10 * k;
      p.lookY = 2 * k;
      if (k > 0.2f) p.eyes = GRUMPY_EYES;
      p.tint = 0x59606E;
      p.tintAmount = 0.18f * k;
      float puff = part(fract(t / 3.0f), 0.72f, 0.95f);
      if (k > 0.9f && puff > 0 && puff < 1) p.sprite(PUFF, 23 + 4 * puff, -14 - 5 * puff);
      break;
    }

    case SHIVER: {
      float shake = sinf(t * TAU * 11);
      bool burst = fract(t / 1.7f) < 0.72f;             // shakes in bursts, it reads better
      if (burst) p.x = (shake > 0 ? 1 : -1) * (k > 0.3f ? 1 : 0);
      p.squash(-0.09f * k);
      p.ripple = burst ? 0.8f * k : 0;
      p.phase = t * 40;
      p.tint = 0x7FC8FF;
      p.tintAmount = 0.48f * k;
      if (k > 0.3f) p.eyes = SQUINT_EYES;
      p.hatX = burst ? -p.x : 0;
      if (k > 0.5f)
        for (int i = 0; i < 6; i++) {
          float f = fract(t / 3.4f + i / 6.0f);
          int lane = (int)floorf(t / 3.4f + i / 6.0f) * 7 + i;
          p.sprite(i & 1 ? SNOW : FLAKE, (-26 + 52 * rnd(lane)) * p.wide + 3 * sinf(f * 8 + i), (-54 + 54 * f) * p.tall);
        }
      break;
    }

    case MELT: {
      p.melt = k;
      p.sy *= 1 - 0.58f * k;
      p.sx *= 1 + 0.17f * k;
      p.ripple = 0.9f * bump(k) + 0.35f * k;
      p.phase = t * 3;
      p.tint = 0xFF8A4A;
      p.tintAmount = 0.25f * k;
      if (k > 0.35f && !blink) p.eyes = k > 0.75f ? (int)SLEEPY_EYES : -1;
      p.hatAngle = 0.16f * k * sinf(t * 1.3f);
      for (int i = 0; i < 2; i++) {
        float f = fract(t / 1.6f + i * 0.5f);
        if (k > 0.15f && f < 0.7f) p.sprite(DROP, (i ? 1 : -1) * (17 + 8 * k + 3 * f), -30 + 20 * k + 22 * f * (1 - 0.6f * k));
      }
      break;
    }

    case STALE_AIR: {
      float c = fract(t / 2.6f) * 2.6f;                 // one double cough per cycle
      float cough = bump(part(c, 1.3f, 1.5f)) + bump(part(c, 1.65f, 1.85f));
      p.lean = 0.10f * k * sinf(t * TAU / 3.4f);
      p.squash(-0.05f * k - 0.15f * k * cough);
      p.tint = 0x93B24A;
      p.tintAmount = 0.66f * k;
      if (k > 0.3f) p.eyes = cough > 0.1f ? (int)SQUINT_EYES : (int)SLEEPY_EYES;
      if (cough > 0.1f) { p.mouthW = 2; p.mouthH = 2; }
      float f1 = part(c, 1.35f, 2.1f), f2 = part(c, 1.7f, 2.45f);
      if (k > 0.7f && f1 > 0 && f1 < 1) p.sprite(PUFF, 14 + 11 * f1, -12 - 5 * f1);
      if (k > 0.7f && f2 > 0 && f2 < 1) p.sprite(PUFF, 14 + 10 * f2, -9 - 9 * f2);
      if (k > 0.5f)
        for (int i = 0; i < 3; i++) {
          float f = fract(t / 3.0f + i / 3.0f);
          p.sprite(FUMES, (i - 1) * 23 + (i == 1 ? 19 : 0) + 1.5f * sinf(f * 9), -20 - 32 * f);
        }
      break;
    }

    case DOOR_OPEN: {
      float gust = 0.75f + 0.25f * sinf(t * 2.3f) * sinf(t * 1.1f + 1);
      p.lean = 0.24f * k * gust;
      p.x = -3 * k + 2 * k * sinf(t * 2.3f);
      p.ripple = 0.7f * k;
      p.phase = t * 13;
      if (k > 0.3f) p.eyes = SQUINT_EYES;
      p.hatAngle = k * (0.12f + 0.12f * sinf(t * 19));
      if (k > 0.2f)
        for (int i = 0; i < 9; i++) {
          float f = fract(t * (0.9f + 0.5f * rnd(i)) + rnd(i + 9));
          p.bar((-44 + 88 * f) * p.wide, -50 + 5.6f * i, 5 + i % 4 * 2, 1, i % 3 ? GREY : ICE);
        }
      break;
    }

    case FAINT: {
      float fall = part(t, 1.1f, 1.55f), up = ramp(t, 4.2f, 4.9f);
      float down = fall * fall * (1 - up);
      p.angle = 0.12f * sinf(t * 9) * ramp(t, 0, 0.5f) * (1 - part(t, 0.9f, 1.1f)) + 1.45f * down;
      p.x = -6 * down;
      if (t < 1.1f) p.lean = 0.10f * sinf(t * 9) * ramp(t, 0, 0.5f);
      if (t > 1.55f && t < 4.2f) p.squash(-0.16f * wobble(t - 1.55f, 16, 5));
      p.squash(-0.12f * bump(part(t, 4.9f, 5.3f)));
      if (t > 0.25f && t < 4.9f) p.eyes = DIZZY_EYES;
      if (t > 1.7f && t < 4.4f)
        for (int i = 0; i < 3; i++) {
          float o = t * 3 + i * TAU / 3;
          p.sprite(STAR, -6 + 16 * cosf(o), -45 + 4 * sinf(o));
        }
      break;
    }

    case DANCE: {
      float beat = t * 2.1f;                            // beats per second
      float side = sinf(beat * TAU / 4), up = fabsf(cosf(beat * TAU / 4));
      p.x = 7 * k * side;
      p.y = -4 * k * up;
      p.lean = -0.13f * k * side;
      p.squash(-0.13f * k * (1 - up));
      p.turn = 3 * k * side;
      p.hatY = up > 0.8f ? -1.4f * k : 0;
      if ((int)(beat / 8) & 1) p.eyes = HAPPY_EYES;
      if (k > 0.5f)
        for (int i = 0; i < 2; i++) {
          float f = fract(t / 2.2f + i * 0.5f);
          if (f < 0.9f) p.sprite(NOTE, (i ? 1 : -1) * (22 + 2 * sinf(f * 9)), -20 - 30 * f);
        }
      break;
    }

    case SNEEZE: {
      float swell = 0.33f * (ramp(t, 0.2f, 0.45f) + ramp(t, 0.6f, 0.85f) + ramp(t, 1.0f, 1.25f));
      float boom = part(t, 1.45f, 1.52f);
      float s = 1 + 0.16f * swell * (1 - boom);
      p.sx *= s;
      p.sy *= s;
      p.squash(-0.30f * boom * wobble(t - 1.52f, 13, 4));
      p.lookY = -3 * swell * (1 - boom);
      if (t > 0.2f && t < 2.1f) p.eyes = boom > 0 ? (int)SQUINT_EYES : (int)CLOSED_EYES;
      if (t > 0.6f && t < 1.45f) { p.mouthW = 1 + swell; p.mouthH = 1 + swell; }
      if (boom > 0 && t < 1.85f) { p.mouthW = 3; p.mouthH = 2; }
      float fly = part(t, 1.47f, 2.55f);
      if (fly > 0 && fly < 1) {
        p.hatY = -20 * arc(fly);
        p.hatAngle = TAU * fly;
      }
      p.hatY -= 2 * bump(part(t, 2.55f, 2.75f));
      for (int i = 0; i < 6; i++) {
        float f = part(t, 1.47f, 2.0f + 0.3f * rnd(i));
        if (f > 0 && f < 1) {
          float dir = i & 1 ? 1 : -1;
          if (i < 2) p.sprite(PUFF, dir * (6 + 20 * f), -7 - 3 * f);
          else p.bar(dir * (4 + 26 * f * (0.6f + 0.6f * rnd(i))), -8 - 10 * rnd(i + 5) * f, 1, 1, ICE);
        }
      }
      break;
    }

    case ROLL: {
      const float AWAY = 30 * p.wide + RADIUS + 8;         // out on the right, back in from the left
      float go = part(t, 0.35f, 1.6f), back = 1 - part(t, 2.0f, 3.2f);
      p.x = t < 1.8f ? AWAY * go * go : -AWAY * back * back;
      p.angle = p.x / RADIUS;
      p.hatUpright = true;                              // the hat rides on top
      if (go > 0 && back > 0) p.hatY = -1 - fabsf(sinf(p.x * 0.35f));
      if (t < 0.35f) p.squash(-0.12f * bump(t / 0.35f));
      p.squash(-0.10f * wobble(t - 3.2f, 16, 9));
      break;
    }

    case SUNBATHE: {
      p.sprite(fract(t * 1.2f) < 0.5f ? SUN : SUN2, -22, -52 - 14 * (1 - k), 0, 1, true);
      p.tint = 0xFFC860;
      p.tintAmount = 0.20f * k;
      p.squash(-0.07f * k);
      p.lean = 0.05f * k * sinf(t * TAU / 4.5f);
      float drop = part(k, 0.1f, 0.75f);
      if (k > 0.75f) p.eyes = SUNGLASSES;
      else if (drop > 0) p.sprite(EYES[SUNGLASSES].rows, 0, -60 + 41 * drop);
      break;
    }

    case LAUNDRY: {
      p.ring = 26 * k;
      p.zoom = 1 - 0.34f * k;
      p.x = 5 * k * sinf(t * 3.4f);
      p.y = -14 * k + 3 * k * cosf(t * 3.4f);
      p.angle = 2.8f * k * sinf(t * 1.7f);              // turns one way, then the other
      if (k > 0.3f) p.eyes = DIZZY_EYES;
      if (k > 0.6f)
        for (int i = 0; i < 7; i++) {
          float f = fract(t / 2.4f + i / 7.0f);
          p.sprite(i & 1 ? SUDS : BUBBLE, (-20 + 40 * rnd(i)) * (1 - 0.3f * f) + 2 * sinf(f * 9 + i), -10 - 40 * f);
        }
      break;
    }

    case BIN_DAY: {
      float bob = fabsf(sinf(t * TAU / 1.4f));
      p.x = -10 * k;
      p.turn = 5 * k * (fract(t / 2.8f) < 0.6f ? 1 : -0.2f);
      p.squash(-0.07f * k * bob);
      float y = 16 - 47 * k + 2 * bob;
      p.sprite(BIN_SIGN, 19, y);
      p.sprite(SIGN_POST, 19, y + 15);
      break;
    }

    case DOORBELL: {
      bool ringing = (t > 0.1f && t < 1.0f) || (t > 1.4f && t < 2.2f);
      float in = ramp(t, 0, 0.15f) - ramp(t, 3.1f, 3.4f);
      p.sprite(BELL, 20, -52 - 12 * (1 - in), ringing ? 0.24f * sinf(t * 28) : 0);
      if (ringing && fract(t * 5) < 0.6f) {
        p.sprite(ZIG, 12, -48);
        p.sprite(ZIG, 28, -48);
      }
      float air = part(t, 0.2f, 0.5f);
      if (air > 0 && air < 1) p.y = -6 * arc(air);
      p.squash(-0.14f * wobble(t - 0.5f, 18, 6));
      if (t > 0.15f && t < 1.0f) p.eyes = SURPRISED_EYES;
      p.turn = 8 * (ramp(t, 0.9f, 1.15f) - ramp(t, 2.9f, 3.2f));
      p.lookY = -2 * (ramp(t, 0.9f, 1.15f) - ramp(t, 2.9f, 3.2f));
      hop(p, part(t, 2.2f, 3.0f), 0, 0, 2, 4);
      if (t > 2.2f && t < 3.1f) p.eyes = HAPPY_EYES;
      break;
    }

    case RAIN: {
      p.zoom = 1 - 0.2f * k;
      p.x = -5 * k;
      p.tint = 0x6FA8D8;
      p.tintAmount = 0.12f * k;
      p.lookY = -1.5f * k;
      p.turn = 3 * k * sinf(t * 1.1f);
      float sway = 0.05f * sinf(t * 1.7f);
      p.sprite(UMBRELLA, 1, -52 + 8 * (1 - k), sway, k);
      if (k > 0.3f) p.bar(12, -45, 1, (int)(34 * k), GREY);        // the handle
      if (k > 0.3f)
        for (int i = 0; i < 26; i++) {
          float s = t * (1.5f + 0.5f * rnd(i)) + rnd(i + 30), f = fract(s);
          float x = (-30 + 60 * rnd((int)floorf(s) * 11 + i)) * p.wide, y = (-54 + 56 * f) * p.tall;
          bool sheltered = fabsf(x - 1) < 20;
          if (sheltered && y > -51) continue;
          p.bar(x, y, 1, 3, i % 3 ? ICE : GREY);
        }
      break;
    }

    case LOST: {
      float s = sinf(t * TAU / 3.2f);
      p.turn = 9 * k * clamp01(fabsf(s) * 2.5f) * (s > 0 ? 1 : -1);
      p.lookY = -1.5f * k;
      p.lean = p.turn * 0.006f;
      p.tint = 0x7C8794;
      p.tintAmount = 0.35f * k;
      if (k > 0.5f) {
        float f = fract(t / 1.6f);
        bool right = (int)(t / 1.6f) & 1;
        if (f < 0.85f) p.sprite(QUESTION, right ? 22 : -22, -38 - 9 * smooth(clamp01(f * 2)), right ? 0.2f : -0.2f);
        if (fract(t / 4.8f) < 0.3f) { p.mouthW = 1; p.mouthH = 1; }
      }
      break;
    }

    case WELCOME: {
      float near = ramp(t, 0.35f, 0.85f) - ramp(t, 3.5f, 3.9f);
      p.squash(-0.18f * bump(part(t, 0, 0.35f)));
      p.zoom = 1 + 0.28f * near;
      p.y = 2 * near;
      if (t > 0.85f && t < 3.5f) {
        float b = fabsf(sinf((t - 0.85f) * TAU * 1.13f));
        p.y -= 4 * b;
        p.squash(-0.10f * (1 - b));
        p.lean = 0.05f * sinf(t * 7);
      }
      p.squash(-0.10f * wobble(t - 3.9f, 16, 9));
      if (t > 0.2f && t < 3.6f) p.eyes = t > 2.4f ? (int)HAPPY_EYES : (int)HUGE_EYES;
      for (int i = 0; i < 9; i++) {
        float h = part(t, 0.7f + i * 0.27f, 1.8f + i * 0.27f);
        if (h > 0 && h < 1) p.sprite(HEART, (i & 1 ? 1 : -1) * (17 + 9 * rnd(i)) + 2 * sinf(h * 7), -16 - 36 * h);
      }
      break;
    }

    case BUBBLE_GUM: {
      const float POP = 3.1f;
      if (t < 1.1f) {                                   // chewing
        float chew = fabsf(sinf(t * TAU * 1.4f));
        p.squash(-0.05f * chew);
        p.mouthW = 2;
        p.mouthH = 0.4f + 1.1f * chew;
      }
      if (t >= 1.1f && t < POP) {
        float g = part(t, 1.1f, POP);
        p.gum = 1 + 11 * g + 0.7f * sinf(t * 9);
        p.lookY = -2 * g;
        if (g > 0.65f) p.eyes = SURPRISED_EYES;
      }
      if (t >= POP) {
        p.squash(-0.16f * wobble(t - POP, 20, 6));
        if (t < POP + 0.12f) p.sprite(STAR, 0, -14, 0, 4);
        if (t < 4.3f) {
          p.eyes = t < 3.9f ? (int)CLOSED_EYES : (int)SQUINT_EYES;
          p.sprite(GUM, 0, -15 + 2 * part(t, POP, 4.0f), 0, 1.25f * (1 - ramp(t, 3.95f, 4.3f)));
        } else if (t < 4.8f) {
          p.eyes = HAPPY_EYES;
        }
      }
      break;
    }

    case CHASE_FLY: {
      float in = 1 - ramp(t, 0, 0.7f), out = ramp(t, 5.0f, 5.8f);
      float leap1 = part(t, 1.9f, 2.5f), leap2 = part(t, 3.6f, 4.2f);
      float fx = 21 * sinf(t * 1.9f) + 4 * sinf(t * 7) + 34 * in + 40 * out;
      float fy = -40 + 7 * sinf(t * 3.1f) + 2 * sinf(t * 11) - 9 * (bump(leap1) + bump(leap2)) - 18 * out;
      p.turn = fx * 0.28f;
      if (p.turn > 7) p.turn = 7;
      if (p.turn < -7) p.turn = -7;
      p.turn *= 1 - ramp(t, 5.9f, 6.3f);
      p.lookY = -3 * (ramp(t, 0.3f, 0.6f) - ramp(t, 5.6f, 6.0f));
      p.squash(-0.20f * (bump(part(t, 1.55f, 1.95f)) + bump(part(t, 3.25f, 3.65f))));
      float to1 = -8, to2 = 9;
      p.x = to1 * (ramp(t, 1.9f, 2.5f) - ramp(t, 2.9f, 3.2f)) + to2 * (ramp(t, 3.6f, 4.2f) - ramp(t, 4.8f, 5.2f));
      p.y = -10 * (arc(leap1) + arc(leap2));
      p.hatY = -4 * (bump(part(t, 2.2f, 2.65f)) + bump(part(t, 3.9f, 4.35f)));
      p.squash(-0.18f * (wobble(t - 2.5f, 18, 7) + wobble(t - 4.2f, 18, 7)));
      if (t > 4.4f && t < 5.9f) p.eyes = GRUMPY_EYES;
      if ((leap1 > 0 && leap1 < 1) || (leap2 > 0 && leap2 < 1)) { p.mouthW = 2.5f; p.mouthH = 2; }
      p.sprite(fract(t * 12) < 0.5f ? FLY : FLY2, fx, fy);
      break;
    }

    case SNACK: {
      float slide = 1 - ramp(t, 0.1f, 0.6f);
      int bites = (t > 1.15f) + (t > 1.95f) + (t > 2.75f);
      const char *const *left[] = {COOKIE, COOKIE2, COOKIE3};
      p.x = -7 * (ramp(t, 0.1f, 0.6f) - ramp(t, 3.0f, 3.4f));
      if (bites < 3) p.sprite(left[bites], 21 + 20 * slide, -17);
      p.turn = 5 * (ramp(t, 0.1f, 0.4f) - ramp(t, 2.9f, 3.2f));
      for (int i = 0; i < 3; i++) {
        float bite = 1.15f + 0.8f * i;
        float lunge = bump(part(t, bite - 0.25f, bite + 0.12f));
        p.x += (7 + 2 * i) * lunge;
        p.lean += 0.10f * lunge;
        if (t > bite - 0.25f && t < bite) { p.mouthW = 3; p.mouthH = 3; }
        if (t > bite + 0.05f && t < bite + 0.5f) {      // munching
          float m = fabsf(sinf((t - bite) * TAU * 2.6f));
          p.mouthW = 2;
          p.mouthH = 0.3f + m;
          p.squash(-0.05f * m);
          p.eyes = HAPPY_EYES;
        }
        for (int c = 0; c < 4; c++) {
          float f = t - bite;
          if (f > 0 && f < 0.5f) p.bar(13 + c * 3 + 8 * f * (rnd(c) - 0.3f), -13 - 8 * f * rnd(c + i) + 50 * f * f, 1, 1, ORANGE);
        }
      }
      if (t > 3.3f && t < 4.4f) {
        p.eyes = HAPPY_EYES;
        p.lean = 0.12f * sinf((t - 3.3f) * TAU * 1.82f);
        p.sprite(HEART, 19, -32 - 14 * part(t, 3.3f, 4.4f));
      }
      break;
    }

    case HICCUPS: {
      const float when[] = {0.4f, 1.3f, 1.75f, 2.9f, 3.7f};
      for (int i = 0; i < 5; i++) {
        float h = t - when[i];
        if (h < 0 || h > 0.6f) continue;
        p.y -= 4 * arc(h / 0.2f);
        p.hatY -= 3 * arc(part(h, 0.08f, 0.32f));
        p.squash(h < 0.2f ? 0.10f : -0.12f * wobble(h - 0.2f, 22, 9));
        if (h < 0.26f) { p.eyes = SURPRISED_EYES; p.mouthW = 1; p.mouthH = 1; }
        if (h < 0.5f) p.sprite(HIC, i & 1 ? -20 : 21, -34 - 8 * h, 0);
      }
      if (t > 2.1f && t < 2.8f) { p.turn = 6; p.lookY = 2; }    // hopes nobody noticed
      break;
    }

    case PEEKABOO: {
      const float DEEP = 58;
      p.squash(-0.15f * bump(part(t, 0, 0.3f)));
      float hide = ramp(t, 0.25f, 0.65f) * DEEP;
      if (t < 1.2f) p.y = hide;
      else if (t < 2.7f) {                              // peeks out on the left
        p.x = -11;
        p.y = DEEP - (DEEP - 13) * (ramp(t, 1.2f, 1.6f) - ramp(t, 2.4f, 2.6f));
        p.turn = 5 * sinf((t - 1.6f) * 5);
      } else if (t < 4.2f) {                            // then on the right
        p.x = 11;
        p.y = DEEP - (DEEP - 13) * (ramp(t, 2.9f, 3.2f) - ramp(t, 3.8f, 4.0f));
        p.turn = -5 * ramp(t, 3.3f, 3.5f);
      } else {
        float up = part(t, 4.3f, 4.95f);
        p.y = up < 1 ? DEEP * (1 - up) * (1 - up) - 22 * arc(up) * up : 0;
        p.squash(up < 1 ? 0.12f : -0.22f * wobble(t - 4.95f, 17, 5.5f));
        if (t < 5.8f) { p.eyes = HAPPY_EYES; p.mouthW = 3; p.mouthH = 2.5f; }
        p.hatY = -4 * bump(part(t, 4.7f, 5.15f));
      }
      break;
    }

    case GLASS: {
      float close = ramp(t, 0.45f, 0.7f) - ramp(t, 3.7f, 4.1f);
      p.squash(-0.16f * bump(part(t, 0, 0.45f)));
      p.zoom = 1 + 0.62f * close;
      p.y = 4 * close;
      if (t > 0.7f && t < 3.9f) {
        p.squash(-0.10f * wobble(t - 0.7f, 22, 6));
        float slide = ramp(t, 1.6f, 3.4f);              // slowly slides down the glass
        p.y += 7 * slide * close;
        p.lookY = -1 - 2 * slide;
        p.eyes = t < 1.3f ? (int)SQUINT_EYES : blink ? (int)CLOSED_EYES : (int)HUGE_EYES;
        p.mouthW = 4;
        p.mouthH = 0.6f + 0.6f * fabsf(sinf(t * 2.2f));
        if (t > 1.3f && t < 3.6f) p.sprite(PUFF, 15, -13 + 7 * slide, 0, 1 + 0.8f * bump(part(fract(t / 1.2f), 0, 1)));
      }
      p.squash(-0.18f * wobble(t - 4.1f, 16, 6));
      break;
    }

    case SPLIT: {
      float apart = ramp(t, 0.5f, 1.2f) - ramp(t, 4.6f, 5.2f);
      p.squash(-0.16f * bump(part(t, 0, 0.5f)));
      p.sx *= 1 + 0.12f * bump(part(t, 0.3f, 0.9f));
      p.zoom = 1 - 0.40f * apart;
      p.twin = 14 * apart;
      if (t > 1.5f && t < 4.6f) {
        p.twinTurn = 5 * (ramp(t, 1.5f, 1.8f) - ramp(t, 4.3f, 4.6f));
        p.twinHopL = 6 * (arc(part(t, 2.0f, 2.35f)) + arc(part(t, 3.0f, 3.3f)) + arc(part(t, 3.6f, 3.9f)));
        p.twinHopR = 6 * (arc(part(t, 2.5f, 2.85f)) + arc(part(t, 3.0f, 3.3f)) + arc(part(t, 3.6f, 3.9f)));
        if (t > 2.9f) p.eyes = HAPPY_EYES;
        float h = part(t, 2.9f, 4.4f);
        if (h > 0 && h < 1) p.sprite(HEART, 0, -30 - 16 * h);
      } else if (t < 1.5f && t > 0.4f) {
        p.eyes = SURPRISED_EYES;
      }
      p.squash(-0.16f * wobble(t - 5.2f, 16, 6));
      break;
    }

    case SPOOKY: {
      p.ghost = k;
      p.phase = t * 4;
      p.ripple = 0.5f * k;
      p.y = (-6 + 3 * sinf(t * TAU / 2.8f)) * k;
      p.x = 6 * k * sinf(t * TAU / 5.1f);
      p.turn = p.x * 0.7f;
      p.tint = 0xE9F1FF;
      p.tintAmount = 0.82f * k;
      p.hatY = -2 * k + sinf(t * TAU / 2.8f - 0.8f) * k;
      if (k > 0.5f && fract(t / 3.5f) < 0.4f) { p.mouthW = 2; p.mouthH = 3; p.eyes = SURPRISED_EYES; }
      break;
    }

    case BALLOON: {
      const float LEAK = 3.4f, LAND = 5.1f;
      float air = (ramp(t, 0.2f, 0.5f) + ramp(t, 0.8f, 1.1f) + ramp(t, 1.4f, 1.7f)) / 3;
      if (t < LEAK) {
        p.zoom = 1 + 0.26f * air;
        p.y = -7 * ramp(t, 1.6f, 2.4f) + 1.5f * sinf(t * 3) * ramp(t, 1.7f, 2.4f);
        p.x = 3 * sinf(t * 1.8f) * ramp(t, 1.7f, 2.4f);
        if (t > 0.2f) p.eyes = t > 2.6f ? (int)SURPRISED_EYES : (int)CLOSED_EYES;
        if (t > 0.2f && t < 1.7f) { p.mouthW = 1; p.mouthH = 1; }
      } else if (t < LAND) {                            // pffffft
        float f = part(t, LEAK, LAND), wild = bump(f);
        p.zoom = 1.26f - 0.72f * ramp(f, 0, 0.6f);
        p.x = 22 * wild * sinf(f * 17);
        p.y = -7 * (1 - f) - 24 * wild * fabsf(cosf(f * 11));
        p.angle = 2 * TAU * smooth(f);
        p.eyes = DIZZY_EYES;
        for (int i = 1; i < 5; i++) {                   // puffs along the path behind it
          float g = f - i * 0.035f;
          if (g > 0) p.sprite(PUFF, 22 * bump(g) * sinf(g * 17), -7 * (1 - g) - 24 * bump(g) * fabsf(cosf(g * 11)) - 9, 0, 1 - i * 0.15f, true);
        }
      } else {
        p.zoom = 0.54f + 0.46f * ramp(t, 5.4f, 5.75f);
        p.squash(-0.2f * wobble(t - LAND, 18, 7) - 0.15f * wobble(t - 5.75f, 18, 7));
        if (t < 5.7f) p.eyes = DIZZY_EYES;
      }
      break;
    }

    case DISCO: {
      float beat = t * 2.2f, up = fabsf(sinf(beat * TAU / 2)), side = sinf(beat * TAU / 4);
      p.sprite(MIRROR_BALL, -22, -53 - 12 * (1 - k), 0, 1, true);
      p.tint = rainbow(fract(t * 0.35f));
      p.tintAmount = 0.85f * k;
      p.x = 5 * k * side;
      p.y = -5 * k * up;
      p.lean = 0.12f * k * side;
      p.squash(-0.12f * k * (1 - up));
      if (k > 0.5f) p.eyes = SUNGLASSES;
      const uint8_t inks[] = {RED, YELLOW, ICE, VIOLET, PINK, GREEN};
      if (k > 0.5f)
        for (int i = 0; i < 14; i++) {
          float a = t * 0.9f + i * TAU / 14, r = 24 + 6 * rnd(i);
          p.bar(r * 1.15f * cosf(a), -27 + r * sinf(a), 2, 2, inks[((int)beat + i) % 6]);
        }
      break;
    }

    case BIRTHDAY: {
      const float BLOW = 2.7f;
      float in = ramp(t, 0.1f, 0.7f) - ramp(t, 6.2f, 6.7f);
      p.x = -10 * in;
      p.turn = 5 * (ramp(t, 0.2f, 0.5f) - ramp(t, 3.3f, 3.6f));
      float cakeX = 18 + 24 * (1 - in);
      p.sprite(CAKE, cakeX, -12);
      if (t < BLOW + 0.15f) p.sprite(fract(t * 6) < 0.5f ? FLAME : FLAME2, cakeX + (t > BLOW ? 1 : 0), -16);
      else if (t < 4.2f) p.sprite(SUDS, cakeX + 2 * sinf(t * 5), -17 - 14 * part(t, BLOW, 4.2f));
      float breath_in = ramp(t, 1.8f, 2.5f) - ramp(t, BLOW - 0.1f, BLOW);
      p.squash(0.13f * breath_in);
      if (t > 1.0f && t < 2.0f) p.eyes = SPARKLY_EYES;
      if (t > 1.9f && t < BLOW) { p.eyes = CLOSED_EYES; p.mouthW = 1.5f; p.mouthH = 1.5f; }
      if (t >= BLOW && t < 3.1f) {
        p.lean = 0.12f * bump(part(t, BLOW, 3.1f));
        p.mouthW = 1.5f;
        p.mouthH = 1;
        p.eyes = SQUINT_EYES;
        for (int i = 0; i < 3; i++) p.bar(5 + 14 * part(t, BLOW, 2.95f) - i * 3, -13 - i, 3, 1, WHITE);
      }
      if (t > 3.3f && t < 6.1f) {
        float b = fabsf(sinf((t - 3.3f) * TAU * 0.893f));
        p.eyes = HAPPY_EYES;
        p.y = -6 * b;
        p.squash(-0.10f * (1 - b));
        p.hatY = b > 0.7f ? -1.5f : 0;
      }
      confetti(p, t - 3.2f, 30);
      break;
    }

    // The weather. Sunny is SUNBATHE and rain is RAIN, above.
    case CLOUD_RIDE: {                                  // drifts by on a cloud of its own
      const float bob = sinf(t * TAU / 3.2f), drift = sinf(t * TAU / 7.5f);
      p.zoom = 1 - 0.15f * k;
      p.x = 7 * k * drift;
      p.y = (-12 + 1.5f * bob) * k;
      p.turn = 4 * k * cosf(t * TAU / 7.5f);            // looks where it's going
      p.squash(-0.05f * k * bob);
      if (k > 0.6f && fract(t / 7.5f) > 0.8f) p.eyes = HAPPY_EYES;
      p.sprite(FLUFF, p.x, -14 + 1.5f * bob + 24 * (1 - k));
      for (int i = 0; i < 3; i++) {                     // the small ones it passes
        const float f = fract(t * 0.09f + i / 3.0f);
        if (k > 0.5f) p.sprite(PUFF, (34 - 68 * f) * p.wide, (-50 + 9 * i) * p.tall, 0, 1, true);
      }
      break;
    }

    case STARGAZE: {
      const float wish = fract(t / 5.0f);               // a shooting star every 5 seconds
      p.tint = 0x2C3A78;
      p.tintAmount = 0.32f * k;
      p.lookY = -4 * k;
      p.turn = wish < 0.22f ? (-7 + 14 * wish / 0.22f) * k : 7 * k * (1 - ramp(wish, 0.22f, 0.5f)) - 7 * k * ramp(wish, 0.7f, 1);
      if (k > 0.4f) p.eyes = wish > 0.24f && wish < 0.42f ? (int)HAPPY_EYES : (int)SPARKLY_EYES;
      if (k > 0.5f) {
        for (int i = 0; i < 20; i++) {
          const float glow = sinf(t * (1.5f + 2 * rnd(i + 50)) + i * 2);
          const float x = (-28 + 56 * rnd(i)) * p.wide, y = (-52 + 30 * rnd(i + 20)) * p.tall;
          if (glow < -0.6f || (fabsf(x) < 21 && y > -42)) continue;
          p.bar(x, y, 1, 1, i % 4 ? WHITE : YELLOW);
          if (glow > 0.8f && i % 3 == 0) { p.bar(x - 1, y, 3, 1, WHITE); p.bar(x, y - 1, 1, 3, WHITE); }
        }
        if (wish < 0.22f) {
          const float f = wish / 0.22f, x = (-32 + 64 * f) * p.wide, y = (-53 + 11 * f) * p.tall;
          for (int i = 1; i < 6; i++) p.bar(x - i * 3, y - i * 0.55f + 1, 3, 1, i < 3 ? YELLOW : ICE);
          p.sprite(STAR, x, y);
        }
      }
      break;
    }

    case THUNDER: {
      const float f = fract(t / 2.6f) * 2.6f;           // seconds since the last flash
      const bool flash = k > 0.5f && t > 0.6f && (f < 0.09f || (f > 0.16f && f < 0.28f));
      const float fright = k * (1 - ramp(f, 0.5f, 1.8f));
      const float side = (int)(t / 2.6f) & 1 ? 1 : -1;
      p.zoom = 1 - 0.12f * k;
      p.tint = flash ? 0xFFF6C0 : 0x3A4468;
      p.tintAmount = flash ? 0.75f : 0.30f * k;
      p.squash(-0.20f * fright);
      p.y = f > 0.05f && f < 0.35f ? -5 * k * bump(part(f, 0.05f, 0.35f)) : 0;
      p.x = -2 * side * k + (f > 0.35f && f < 1.5f ? (sinf(t * 60) > 0 ? 0.8f : -0.8f) * k : 0);
      p.hatY = f < 0.45f ? -5 * k * bump(part(f, 0.05f, 0.45f)) : 0;
      if (k > 0.4f) p.eyes = f < 0.4f ? (int)SURPRISED_EYES : f < 1.5f ? (int)SQUINT_EYES : -1;
      if (f > 1.5f) p.lookY = -3 * k, p.turn = 5 * k * side;     // is it over?
      p.sprite(STORM_CLOUD, 15 * p.wide, -53 - 12 * (1 - k), 0, 1, true);
      p.sprite(STORM_CLOUD, -15 * p.wide, -55 - 12 * (1 - k), 0, 1, true);
      if (flash) p.sprite(LIGHTNING, 23 * p.wide * side, -46, 0, 1.6f, true);
      if (k > 0.5f)
        for (int i = 0; i < 16; i++) {
          const float s = t * (1.7f + 0.5f * rnd(i)) + rnd(i + 30), x = (-29 + 58 * rnd((int)floorf(s) * 11 + i)) * p.wide;
          const float y = -46 + 47 * fract(s);
          if (fabsf(x) > 19 || y < -38) p.bar(x, y, 1, 3, ICE);
        }
      break;
    }

    case SNOW_DAY: {                                    // it snows until the pet has a hat of it, and then...
      const float f = fract(t / 6.0f) * 6, shake = ramp(f, 4.6f, 4.8f) - ramp(f, 5.4f, 5.6f);
      const float pile = k * part(f, 0.6f, 4.4f) * (f < 4.8f);
      p.zoom = 1 - 0.18f * k;
      p.x = -10 * k * p.wide + 2.5f * shake * sinf(t * 45);
      p.ripple = 0.8f * shake;
      p.phase = t * 40;
      p.lookY = -3 * k * (1 - shake);
      p.turn = 4 * k * sinf(t * 0.9f);
      if (shake > 0.3f) p.eyes = SQUINT_EYES;
      else if (k > 0.5f && f < 4.6f && fract(f / 2.3f) > 0.55f) { p.mouthW = 2.4f; p.mouthH = 2.4f; p.eyes = CLOSED_EYES; }   // catches one
      p.sprite(SNOWMAN, 19 * p.wide, -13 + 16 * (1 - k));
      const float top = -36 * p.zoom;
      for (int i = 0; i < 4; i++)
        if (pile * 4 > i) p.bar(p.x - 7 + i * 1.5f, top + 1 - i, 15 - i * 3, 1, WHITE);
      if (f > 4.8f && f < 5.7f)
        for (int i = 0; i < 10; i++) {
          const float g = f - 4.8f;
          p.bar(p.x + (rnd(i) - 0.5f) * 90 * g, top - 24 * g * rnd(i + 9) + 50 * g * g, 2, 2, WHITE);
        }
      if (k > 0.4f) {
        for (int i = 0; i < 9; i++) {
          const float s = t * 0.28f + i / 9.0f, g = fract(s);
          p.sprite(i % 3 ? SNOW : FLAKE, (-29 + 58 * rnd((int)floorf(s) * 7 + i)) * p.wide + 3 * sinf(g * 8 + i), (-56 + 55 * g) * p.tall, 0, 1, i & 1);
        }
        for (int i = 0; i < 10; i++) p.bar((-30 + 6 * i) * p.wide, 0, 6 * p.wide + 1, 1 + i % 2, WHITE);
      }
      break;
    }

    case IN_FOG: {                                      // looks for its way with a lantern
      const float walk = sinf(t * TAU / 8);
      p.zoom = 1 - 0.12f * k;
      p.x = 8 * k * walk;
      p.y = -1.5f * k * fabsf(sinf(t * 3.2f));
      p.turn = 6 * k * cosf(t * TAU / 8);
      p.tint = 0xAEB9C6;
      p.tintAmount = 0.38f * k;
      if (k > 0.5f && fract(t / 4.0f) > 0.75f) p.eyes = SURPRISED_EYES;
      p.sprite(LANTERN, p.x + (p.turn > 0 ? 17 : -17) * k, -17 + p.y + 20 * (1 - k), 0.15f * sinf(t * 3.2f));
      for (int i = 0; i < 15; i++) {                    // banks of fog, in front of everything
        const float f = fract(rnd(i) + t * (0.03f + 0.04f * rnd(i + 30)) * (i & 1 ? 1 : -1) + 4);
        const int length = (int)((14 + 16 * rnd(i + 60)) * k);
        const float x = (-46 + 92 * f) * p.wide - length / 2, y = (-50 + 3.7f * i) * p.tall;
        p.bar(x, y, length, 1, i % 3 ? GREY : WHITE);
        p.bar(x + 4, y + 1, length * 2 / 3, 1, i % 3 ? WHITE : GREY);
      }
      break;
    }

    case BLOWN: {
      const float f = fract(t / 4.2f) * 4.2f;           // pushed back, then hops to its place again
      const float gust = ramp(f, 0.3f, 0.9f) - ramp(f, 2.4f, 2.8f), pushed = 6 * p.wide * (ramp(f, 0.4f, 2.3f) - ramp(f, 2.9f, 3.9f));
      const float flutter = sinf(t * 21);
      p.zoom = 1 - 0.1f * k;
      p.x = k * pushed;
      p.lean = k * (0.08f + 0.20f * gust);
      p.turn = -5 * k;
      p.ripple = 0.7f * k * gust;
      p.phase = t * 24;
      if (f > 2.9f && f < 3.9f) p.y = -5 * k * fabsf(sinf((f - 2.9f) * TAU * 1.5f));
      p.hatY = -k * gust * (4 + flutter);               // hold on to your hat!
      p.hatX = k * gust * 5;
      p.hatAngle = k * gust * (0.45f + 0.10f * flutter);
      if (gust > 0.3f && k > 0.5f) p.eyes = SQUINT_EYES;
      if (k > 0.4f) {
        for (int i = 0; i < 12; i++) {
          const float s = t * (0.9f + 0.7f * rnd(i)) + rnd(i + 20), g = fract(s);
          p.bar((-44 + 88 * g) * p.wide, (-52 + 50 * rnd((int)floorf(s) * 5 + i)) * p.tall, 6 + i % 3 * 3, 1, i % 3 ? ICE : WHITE);
        }
        for (int i = 0; i < 6; i++) {
          const float s = t * (0.45f + 0.25f * rnd(i + 5)) + i / 6.0f, g = fract(s);
          p.sprite(i & 1 ? BLOWN_LEAF : BLOWN_LEAF2, (-36 + 72 * g) * p.wide, (-46 + 40 * rnd((int)floorf(s) * 3 + i)) * p.tall + 5 * sinf(g * 11 + i), g * 9, 1, i % 3 == 0);
        }
      }
      break;
    }

    default: break;
  }
}

// Plays animations: fades the endless ones in and out and returns to Idle when done
class Player {
 public:
  float wide = 1, tall = 1;     // see Pose

  void play(Anim a, float now) {
    if (length_() == 0 && current_ != IDLE && !ending_) {   // let the current one fade out first
      ending_ = true;
      endStart_ = now;
      next_ = a;
    } else if (ending_) {
      next_ = a;
    } else {
      begin_(a, now);
    }
  }

  Anim current() const { return current_; }

  Pose pose(float now) {
    const AnimInfo &info = ANIM_INFO[current_];
    if (ending_ && now - endStart_ >= info.out) begin_(next_, now);
    else if (info.length > 0 && now - start_ >= info.length) begin_(IDLE, now);

    const AnimInfo &i = ANIM_INFO[current_];
    float t = now - start_;
    float k = i.in > 0 ? ramp(t, 0, i.in) : 1;
    if (ending_) k *= 1 - ramp(now - endStart_, 0, i.out);
    Pose p;
    p.wide = wide;
    p.tall = tall;
    animate(current_, t, k, p);
    return p;
  }

 private:
  Anim  current_ = IDLE, next_ = IDLE;
  float start_ = 0, endStart_ = 0;
  bool  ending_ = false;

  float length_() const { return ANIM_INFO[current_].length; }
  void begin_(Anim a, float now) {
    current_ = a;
    start_ = now;
    ending_ = false;
  }
};

}  // namespace pet_core
