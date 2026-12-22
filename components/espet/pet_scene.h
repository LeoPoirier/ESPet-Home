// Backgrounds. Each one is drawn by code, so it fits any screen size. Plain C++ with no library.
#pragma once
#include "pet_draw.h"

namespace pet_core {

enum { PLAIN, ROOM, MEADOW, BEACH, SPACE, WINTER, SCENES };

struct SceneInfo {
  const char *name;
  uint32_t back, ground;        // plain colour, and the pet's shadow
  uint32_t colors[8];
};

const SceneInfo SCENE_INFO[SCENES] = {
  {"Plain", 0x0B0F14, 0x1B232C, {}},
  // wall, stripe, skirting, floor, floor line, frame, sky, moon
  {"Room", 0x2C2742, 0x3A2620, {0x2C2742, 0x332D4D, 0x4B4468, 0x5C3D33, 0x4A3029, 0x8A6A4F, 0x16264A, 0xFFE9A8}},
  // sky top, sky low, cloud, sun, far hill, grass, blade, flower
  {"Meadow", 0x2E5C8A, 0x28502F, {0x2E5C8A, 0x5C93B5, 0xA9C9D8, 0xFFD877, 0x3D7A5A, 0x3F8A47, 0x5FAE55, 0xF7A8C4}},
  // sky top, sky low, sun, sea, foam, sand, wet sand, shell
  {"Beach", 0x3B3A78, 0xA07848, {0x3B3A78, 0xC0607A, 0xFFC867, 0x2A5F8F, 0x9CD0E0, 0xD9AE70, 0xB98C55, 0xF7E3C4}},
  // sky, faint star, bright star, planet, planet shade, ring, moon ground, crater
  {"Space", 0x080A18, 0x30334A, {0x080A18, 0x4A5078, 0xE8ECFF, 0xD98A5B, 0xA85A48, 0xE8C99A, 0x4B4F6B, 0x3B3E57}},
  // sky top, sky low, star, far hill, tree, trunk, snow, snow shade
  {"Winter", 0x14203F, 0x8FA6C6, {0x14203F, 0x35507E, 0xDCE8FF, 0x5B78A6, 0x1F4A48, 0x3C2E33, 0xC9DAEE, 0xA5BCDA}},
};

// Draws into a picture of w * h inks. `t` moves clouds, waves and stars.
class Scene {
 public:
  static void draw(int scene, float t, int w, int h, int floor, uint8_t *px) {
    Scene s{w, h, floor, px, t};
    switch (scene) {
      case ROOM:   s.room_(); break;
      case MEADOW: s.meadow_(); break;
      case BEACH:  s.beach_(); break;
      case SPACE:  s.space_(); break;
      case WINTER: s.winter_(); break;
      default:     s.fill_(0, h, BACK); break;
    }
  }

  static void setPalette(int scene, Renderer &r) {
    const SceneInfo &info = SCENE_INFO[scene];
    r.backColor = info.back;
    r.groundColor = info.ground;
    for (int i = 0; i < 8; i++) r.palette[SCENE + i] = info.colors[i];
    r.palette[SCENE + 8] = mix(info.colors[0], info.colors[1], 0.33f);    // in-between tones for the sky
    r.palette[SCENE + 9] = mix(info.colors[0], info.colors[1], 0.67f);
  }

  int w, h, floor;
  uint8_t *px;
  float t;

 private:
  static uint8_t ink_(int i) { return SCENE + i; }
  static float rnd_(int seed) {
    float v = sinf(seed * 12.9898f) * 43758.547f;
    return v - floorf(v);
  }
  void plot_(int x, int y, uint8_t ink) {
    if (x >= 0 && x < w && y >= 0 && y < h) px[y * w + x] = ink;
  }
  void rect_(int x, int y, int rw, int rh, uint8_t ink) {
    for (int yy = y; yy < y + rh; yy++)
      for (int xx = x; xx < x + rw; xx++) plot_(xx, yy, ink);
  }
  void fill_(int y0, int y1, uint8_t ink) { rect_(0, y0, w, y1 - y0, ink); }
  void disc_(int cx, int cy, float r, uint8_t ink) {
    for (int y = (int)-r; y <= (int)r; y++)
      for (int x = (int)-r; x <= (int)r; x++)
        if (x * x + y * y <= r * r + 0.5f) plot_(cx + x, cy + y, ink);
  }
  // The sky, from colour 0 to colour 1 in small steps, softened with a dot pattern
  void sky_(int y0, int y1) {
    const uint8_t tones[] = {ink_(0), ink_(8), ink_(9), ink_(1), ink_(1)};
    static const uint8_t BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    for (int y = y0; y < y1; y++) {
      int level = (y - y0) * 48 / (y1 - y0), tone = level / 16;
      for (int x = 0; x < w; x++) plot_(x, y, tones[tone + (BAYER[y & 3][x & 3] < level % 16)]);
    }
  }
  void hills_(float base, float height, float stretch, float shift, uint8_t ink) {
    for (int x = 0; x < w; x++) {
      float a = x * stretch / w + shift;
      int top = iround(base - height * (0.5f + 0.32f * sinf(a) + 0.18f * sinf(a * 2.3f + 1)));
      for (int y = top; y < h; y++) plot_(x, y, ink);
    }
  }
  void cloud_(int x, int y, int size, uint8_t ink) {
    disc_(x, y, size, ink);
    disc_(x - size - 1, y + 1, size * 0.65f, ink);
    disc_(x + size + 1, y + 1, size * 0.75f, ink);
    rect_(x - size * 2, y + size / 2 + 1, size * 4 + 1, size / 2 + 1, ink);
  }
  void stars_(int count, int bottom, uint8_t faint, uint8_t bright) {
    for (int i = 0; i < count; i++) {
      bool on = sinf(t * (0.8f + rnd_(i + 70)) + i * 2.4f) > -0.2f;
      plot_((int)(rnd_(i) * w), (int)(rnd_(i + 200) * bottom), i % 3 == 0 && on ? bright : faint);
    }
  }

  void room_() {
    int skirt = floor - 5;
    fill_(0, skirt, ink_(0));
    for (int x = 3; x < w; x += 8) rect_(x, 0, 3, skirt, ink_(1));
    fill_(skirt, skirt + 2, ink_(2));
    fill_(skirt + 2, h, ink_(3));
    for (int y = skirt + 5, n = 0; y < h; y += 4, n++) {
      fill_(y, y + 1, ink_(4));
      for (int x = n & 1 ? 6 : 15; x < w; x += 19) rect_(x, y - 3, 1, 3, ink_(4));
    }
    // Window with a moon, and a small picture
    int ww = w * 3 / 10, wh = h * 3 / 10, wx = w / 16 + 1, wy = h / 9;
    rect_(wx, wy, ww, wh, ink_(5));
    rect_(wx + 1, wy + 1, ww - 2, wh - 2, ink_(6));
    disc_(wx + ww * 2 / 3, wy + wh / 3, wh / 7.0f, ink_(7));
    for (int i = 0; i < 6; i++)
      if (sinf(t + i * 2) > -0.6f) plot_(wx + 2 + (int)(rnd_(i) * (ww - 4)), wy + 2 + (int)(rnd_(i + 9) * (wh - 4)), ink_(7));
    rect_(wx + ww / 2, wy, 1, wh, ink_(5));
    rect_(wx, wy + wh / 2, ww, 1, ink_(5));
    rect_(wx - 1, wy + wh, ww + 2, 1, ink_(5));
    int pw = w / 6, px0 = w - w / 12 - pw;
    rect_(px0, wy + 2, pw, pw, ink_(5));
    rect_(px0 + 1, wy + 3, pw - 2, pw - 2, ink_(2));
    disc_(px0 + pw / 2, wy + 2 + pw / 2, pw / 5.0f, ink_(7));
  }

  void meadow_() {
    int horizon = floor - h / 6;
    sky_(0, horizon);
    disc_(w * 5 / 6, h / 7, h / 14.0f, ink_(3));
    for (int i = 0; i < 1 + w / 40; i++) {
      float span = w + 24, x = fmodf(i * span / (1 + w / 40) + rnd_(i) * 9 + t * 0.6f, span) - 12;
      cloud_((int)x, (int)(h * (0.13f + 0.16f * rnd_(i + 5))), 2 + i % 2, ink_(2));
    }
    hills_(horizon + 4, h / 5.0f, 7, 0.6f, ink_(4));
    hills_(floor - 1, h / 14.0f, 5, 2.4f, ink_(5));
    for (int i = 0; i < w * (h - floor + 6) / 26; i++) {
      int x = (int)(rnd_(i + 20) * w), y = floor + 1 - 2 + (int)(rnd_(i + 90) * (h - floor + 1));
      plot_(x, y, ink_(6));
      plot_(x, y - 1, i % 5 == 0 ? ink_(7) : ink_(6));
    }
  }

  void beach_() {
    int sea = h / 2, shore = floor - 5;
    sky_(0, sea);
    disc_(w * 3 / 4, sea - 1, h / 8.0f, ink_(2));
    fill_(sea, shore, ink_(3));
    for (int i = 0; i < w / 5; i++) {                      // glitter under the sun
      int y = sea + 1 + (int)(rnd_(i) * (shore - sea - 3));
      int x = w * 3 / 4 + (int)((rnd_(i + 30) - 0.5f) * w / 3 + 1.5f * sinf(t * 1.5f + i));
      rect_(x, y, 2, 1, i % 3 ? ink_(4) : ink_(2));
    }
    for (int x = 0; x < w; x++) {
      int y = shore + iround(1.2f * sinf(x * 0.22f + t * 0.5f) + 1.4f * sinf(t * 0.8f));
      for (int yy = shore - 3; yy < h; yy++)
        if (yy >= y) plot_(x, yy, yy < y + 1 ? ink_(4) : yy < y + 3 ? ink_(6) : ink_(5));
        else plot_(x, yy, ink_(3));
    }
    for (int i = 0; i < 1 + w / 30; i++) plot_((int)(rnd_(i + 60) * w), h - 2 - i % 2, ink_(7));
  }

  void space_() {
    fill_(0, h, ink_(0));
    stars_(w * h / 80, h, ink_(1), ink_(2));
    int x = w * 5 / 6 - 1, y = h / 5;
    float r = h / 10.0f;
    disc_(x, y, r, ink_(4));
    for (int yy = (int)-r; yy <= (int)r; yy++)
      for (int xx = (int)-r; xx <= (int)r; xx++)
        if (xx * xx + yy * yy <= r * r + 0.5f && (xx + 2) * (xx + 2) + (yy + 1) * (yy + 1) <= r * r) plot_(x + xx, y + yy, ink_(3));
    for (int i = (int)(-r * 1.8f); i <= (int)(r * 1.8f); i++) plot_(x + i, y + iround(-i * 0.35f) + 1, ink_(5));
    hills_(floor + 1, h / 14.0f, 4, 1.1f, ink_(6));
    for (int i = 0; i < 2 + w / 16; i++) {
      int cx = (int)(rnd_(i + 11) * w), cy = floor + 1 + (int)(rnd_(i + 44) * (h - floor));
      rect_(cx - 1 - i % 2, cy, 3 + i % 2 * 2, 1, ink_(7));
    }
  }

  void winter_() {
    int horizon = floor - h / 8;
    sky_(0, horizon);
    stars_(w * h / 160, h / 2, ink_(2), ink_(2));
    hills_(horizon + 5, h / 4.0f, 6, 3.6f, ink_(3));
    for (int i = 0; i < 2 + w / 22; i++) {                 // pine trees, away from the middle
      float side = (i + 0.5f) / (2 + w / 22);
      int x = (int)(side * w), size = h / 6 + (int)(rnd_(i + 3) * h / 8), foot = floor - 2;
      rect_(x, foot - 2, 1, 4, ink_(5));
      for (int y = 0; y < size; y++) {
        int half = (y % 4 + 1) * (y + size / 2) / size * 5 / 4;
        rect_(x - half, foot - 2 - size + y, half * 2 + 1, 1, ink_(y % 4 == 0 ? 6 : 4));
      }
    }
    hills_(floor, h / 16.0f, 5, 0.4f, ink_(6));
    for (int i = 0; i < w / 5; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor)), 2, 1, ink_(7));
  }
};

}  // namespace pet_core
