// Backgrounds. Each one is drawn by code, so it fits any screen size. Plain C++ with no library.
#pragma once
#include "pet_draw.h"

namespace pet_core {

enum { PLAIN, ROOM, MEADOW, BEACH, SPACE, WINTER, CYBERPUNK, SAKURA, SCENES };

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
  // sky top, sky low, far towers, near towers, pink neon, cyan neon, yellow light, wet street
  {"Cyberpunk", 0x120B2E, 0x0B0A1C, {0x120B2E, 0x6B1F6E, 0x2A1A52, 0x150F30, 0xFF3D9A, 0x2EE6F0, 0xFFD45C, 0x1C1838}},
  // sky top, sky low, mountain, snow cap, trunk, dark blossom, blossom, grass
  {"Sakura", 0x7FA6D6, 0x4E7F4B, {0x7FA6D6, 0xF6CBD6, 0x7D86B0, 0xF4F1FA, 0x5A3B3A, 0xE27FA6, 0xFFB7CF, 0x6FA45E}},
};

// Draws into a picture of w * h inks. `t` moves clouds, waves and stars.
class Scene {
 public:
  static void draw(int scene, float t, int w, int h, int floor, uint8_t *px, float size = 1) {
    // A bigger scene is drawn on a bigger canvas, of which the bottom middle is shown
    int cw = w, ch = h;
    w = iround(w * size);
    h = iround(h * size);
    Scene s{w, h, floor + h - ch, px, t, cw, ch, (w - cw) / 2, h - ch};
    switch (scene) {
      case ROOM:   s.room_(); break;
      case MEADOW: s.meadow_(); break;
      case BEACH:  s.beach_(); break;
      case SPACE:  s.space_(); break;
      case WINTER: s.winter_(); break;
      case CYBERPUNK: s.cyberpunk_(); break;
      case SAKURA: s.sakura_(); break;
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
  int cw, ch, ox, oy;           // the visible part

 private:
  static uint8_t ink_(int i) { return SCENE + i; }
  // Chips like the ESP32-C3 have no hardware for float maths, so this keeps it to a minimum
  static float rnd_(int seed) {
    uint32_t v = (uint32_t)seed * 2654435761u;
    v = (v ^ v >> 15) * 2246822519u;
    return (v >> 16) * (1 / 65536.0f);
  }
  static float sine_(float a) {
    static int8_t table[256];
    static bool ready = false;
    if (!ready)
      for (int i = 0; i < 256; i++) table[i] = (int8_t)iround(127 * sinf(i * TAU_ / 256));
    ready = true;
    return table[(int)(a * (256 / TAU_)) & 255] * (1 / 127.0f);
  }
  static constexpr float TAU_ = 6.2831853f;

  void plot_(int x, int y, uint8_t ink) {
    x -= ox;
    y -= oy;
    if (x >= 0 && x < cw && y >= 0 && y < ch) px[y * cw + x] = ink;
  }
  void rect_(int x, int y, int rw, int rh, uint8_t ink) {
    int x0 = x - ox, x1 = x0 + rw, y0 = y - oy, y1 = y0 + rh;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > cw) x1 = cw;
    if (y1 > ch) y1 = ch;
    for (; y0 < y1 && x0 < x1; y0++) memset(px + y0 * cw + x0, ink, x1 - x0);
  }
  void fill_(int y0, int y1, uint8_t ink) { rect_(0, y0, w, y1 - y0, ink); }
  void disc_(int cx, int cy, float r, uint8_t ink) {
    const int n = (int)r, limit = (int)(r * r + 0.5f);
    for (int y = -n; y <= n; y++) {
      int half = n;
      while (half >= 0 && half * half + y * y > limit) half--;
      rect_(cx - half, cy + y, half * 2 + 1, 1, ink);
    }
  }
  // The sky, from colour 0 to colour 1 in small steps, softened with a dot pattern
  void sky_(int y0, int y1) {
    const uint8_t tones[] = {ink_(0), ink_(8), ink_(9), ink_(1), ink_(1)};
    static const uint8_t BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    for (int y = y0; y < y1; y++) {
      int level = (y - y0) * 48 / (y1 - y0), tone = level / 16;
      if (y < oy || y >= oy + ch) continue;
      uint8_t four[4], *row = px + (y - oy) * cw;
      for (int i = 0; i < 4; i++) four[i] = tones[tone + (BAYER[y & 3][(ox + i) & 3] < level % 16)];
      for (int x = 0; x < cw; x++) row[x] = four[x & 3];
    }
  }
  void hills_(float base, float height, float stretch, float shift, uint8_t ink) {
    for (int x = ox; x < ox + cw; x++) {
      float a = x * stretch / w + shift;
      int top = iround(base - height * (0.5f + 0.32f * sine_(a) + 0.18f * sine_(a * 2.3f + 1)));
      rect_(x, top, 1, h - top, ink);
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
      bool on = sine_(t * (0.8f + rnd_(i + 70)) + i * 2.4f) > -0.2f;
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
      if (sine_(t + i * 2) > -0.6f) plot_(wx + 2 + (int)(rnd_(i) * (ww - 4)), wy + 2 + (int)(rnd_(i + 9) * (wh - 4)), ink_(7));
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
      int x = w * 3 / 4 + (int)((rnd_(i + 30) - 0.5f) * w / 3 + 1.5f * sine_(t * 1.5f + i));
      rect_(x, y, 2, 1, i % 3 ? ink_(4) : ink_(2));
    }
    for (int x = 0; x < w; x++) {
      int y = shore + iround(1.2f * sine_(x * 0.22f + t * 0.5f) + 1.4f * sine_(t * 0.8f));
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

  void towers_(int count, int foot, float tall, int seed, uint8_t wall, bool lit) {
    for (int i = 0; i < count; i++) {
      int bw = w / count + 1 + (int)(rnd_(seed + i) * 4), x = i * w / count - 1;
      int bh = (int)(h * tall * (0.55f + 0.45f * rnd_(seed + i + 50))), top = foot - bh;
      rect_(x, top, bw - 1, bh, wall);
      if (i % 3 == 1) rect_(x + bw / 2, top - 4, 1, 4, wall);                 // antenna
      for (int y = top + 2; y < foot - 2; y += 3)
        for (int xx = x + 1; xx < x + bw - 2; xx += 2) {
          uint32_t v = (uint32_t)(xx * 7 + y * 31 + seed) * 2654435761u;
          int r = (v ^ v >> 15) * 2246822519u >> 25;                            // 0 to 127
          if (r > (lit ? 92 : 110) && !(r > 124 && ((int)t + r + x) % 3 == 0)) plot_(xx, y, ink_(r > 118 ? 5 : 6));
        }
    }
  }
  void cyberpunk_() {
    int street = floor - 3;
    sky_(0, street);
    disc_(w * 2 / 3, h / 4, h / 6.0f, ink_(4));                               // a big sun in slices
    for (int i = 0; i < 4; i++) rect_(w * 2 / 3 - h / 5, h / 4 + i * 3, h * 2 / 5 + 1, 1, ink_(8));
    towers_(7, street, 0.52f, 3, ink_(2), false);
    towers_(5, street, 0.36f, 21, ink_(3), true);
    // Neon signs. One of them has a loose contact.
    bool on = sine_(t * 1.3f) > -0.85f && !(fmodf(t, 5) > 4.2f && sine_(t * 23) > 0);
    int sx = ox + cw / 14, sy = street - h * 2 / 5;
    rect_(sx - 1, sy - 1, 6, h / 5 + 2, ink_(3));
    for (int y = 0; y < h / 5; y += 4) {
      rect_(sx, sy + y, 4, 1, ink_(on ? 4 : 2));
      rect_(sx + (y / 4 % 2 ? 0 : 3), sy + y + 1, 1, 2, ink_(on ? 4 : 2));
    }
    int bx = ox + cw - cw / 6;
    rect_(bx, street - h / 3, cw / 7, 7, ink_(5));
    rect_(bx + 1, street - h / 3 + 1, cw / 7 - 2, 5, ink_(3));
    rect_(bx + 2, street - h / 3 + 3, 1 + (int)(fmodf(t, 3) / 3 * (cw / 7 - 4)), 1, ink_(5));
    // A flying car
    float cx = fmodf(t * 5, w + 30.0f) - 15;
    rect_((int)cx, oy + ch / 7, 5, 1, ink_(3));
    plot_((int)cx + 5, oy + ch / 7, ink_(6));
    plot_((int)cx - 1, oy + ch / 7, ink_(4));
    // The wet street mirrors the lights
    fill_(street, h, ink_(7));
    fill_(street, street + 1, ink_(5));
    for (int i = 0; i < w / 3; i++) {
      int x = (int)(rnd_(i + 33) * w), y = street + 2 + (int)(rnd_(i + 71) * (h - street - 2));
      if (sine_(t * 1.5f + i * 1.7f) > -0.3f) rect_(x, y, 2 + i % 3, 1, ink_(i % 3 == 0 ? 4 : i % 3 == 1 ? 5 : 2));
    }
  }

  void blossom_(int x, int y, float r) {
    disc_(x, y + 1, r, ink_(5));
    disc_(x, y - 1, r - 0.5f, ink_(6));
    for (int i = 0; i < r * 2; i++)                                            // some texture
      plot_(x + (int)((rnd_(i + x) - 0.5f) * r * 1.6f), y - 1 + (int)((rnd_(i + y + 40) - 0.5f) * r * 1.4f), ink_(i % 3 ? 5 : 3));
  }
  void sakura_() {
    sky_(0, floor);
    // A snow-capped mountain
    int peak = h / 4, mx = w * 3 / 4, tall = floor - peak;
    for (int y = 0; y < tall; y++) {
      int half = 2 + (int)(y * 0.62f + 0.008f * y * y);
      if (y >= tall / 5 + 4) {
        rect_(mx - half, peak + y, half * 2 + 1, 1, ink_(2));
        continue;
      }
      for (int x = -half; x <= half; x++)
        plot_(mx + x, peak + y, ink_(y < tall / 5 + abs((x + 300) % 8 - 4) ? 3 : 2));
    }
    hills_(floor, h / 9.0f, 5, 0.9f, ink_(7));
    fill_(floor - 1, h, ink_(7));
    // The tree on the left, with a branch reaching over
    int tx = ox + cw / 9, top = oy + ch / 5;
    for (int y = top; y < floor + 1; y++) rect_(tx + iround(1.5f * sine_(y * 0.12f)) - (y > floor - 4), y, 3 + (y > floor - 4) * 2, 1, ink_(4));
    for (int i = 0; i < cw / 3; i++) rect_(tx + 2 + i, top + 6 - i / 4, 1, 2, ink_(4));
    float sway = 0.8f * sine_(t * 0.7f);
    blossom_(tx - 1, top + 2, h / 9.0f);
    blossom_(tx + cw / 8 + iround(sway), top - 3, h / 8.0f);
    blossom_(tx + cw / 4 + iround(sway), top + 1, h / 10.0f);
    blossom_(tx + cw * 3 / 8 + iround(sway), top - 2, h / 13.0f);
    // Fallen and falling petals
    for (int i = 0; i < w / 4; i++) plot_((int)(rnd_(i + 15) * w), floor + 1 + (int)(rnd_(i + 95) * (h - floor - 1)), ink_(i % 3 ? 6 : 5));
    for (int i = 0; i < w / 5; i++) {
      float f = rnd_(i + 7) + t * (0.05f + 0.04f * rnd_(i + 27));
      f -= floorf(f);
      float x = rnd_(i + 57) * w + 14 * f + 3 * sine_(t + i);
      rect_((int)x % w, (int)(f * floor), 1 + i % 2, 1, ink_(i % 3 ? 6 : 3));
    }
  }
};

}  // namespace pet_core
