// Backgrounds. Each one is drawn by code, so it fits any screen size. Plain C++ with no library.
#pragma once
#include "pet_draw.h"

namespace pet_core {

enum { PLAIN, ROOM, MEADOW, BEACH, SPACE, WINTER, CYBERPUNK, SAKURA, OUTSIDE, FOREST, DESERT, UNDERWATER,
       OVERWORLD, DUNGEON, INVADERS, MAZE, FALLING_BLOCKS, VOLCANO, SYNTHWAVE, CODE_RAIN, WARP_SPEED,
       TWIN_SUNS, HAUNTED_HOUSE, WIZARD_CASTLE, GIANT_APE, CANDY_LAND, AURORA, DINOSAURS, RAINY_WINDOW, FARM, BLOCK_WORLD, SCENES };

// What it is like outside, for the background of that name
struct Sky {
  float hour = 13;              // 13.5 = 13:30
  float sun = 40;               // degrees above the horizon, below 0 at night
  float clouds = 0.15f;         // 0 = a clear sky, 1 = grey all over
  bool rain = false, snow = false, storm = false, fog = false, wind = false;

  // When Home Assistant doesn't say how high the sun is
  static float usualSun(float hour) { return 5 + 45 * cosf((hour - 13.5f) / 24 * 6.2831853f); }
};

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
  // sky top, sky low, cloud, sun or moon, far hill, grass, house, stars or rain or snow. See outside()
  {"Outside", 0x3E86C6, 0x2B5531, {0x3E86C6, 0xA8D4EA, 0xF2F6FA, 0xFFD877, 0x4F8F6A, 0x4A9A4E, 0x8A5A44, 0xF7A8C4}},
  // light above, light below, far trees, near trees, bark, moss, light spot, mushroom
  {"Forest", 0x2F5D50, 0x1D3A28, {0x9CC79A, 0x4F8A6A, 0x3D7059, 0x264A3C, 0x3B2A26, 0x3F7A3C, 0xD8E9A8, 0xD9534A}},
  // sky top, sky low, sun, far dunes, dune, dune shade, cactus, cactus light
  {"Desert", 0x2D5E9E, 0x9A6238, {0x4C7FB8, 0xF6D2A0, 0xFFF0B8, 0xD99A66, 0xE3B070, 0xC98C50, 0x2F6B45, 0x4F9A5C}},
  // water top, water low, light ray, seaweed, sand, sand shade, fish, bubble
  {"Underwater", 0x1F6E9A, 0x5F6E62, {0x2F9AC0, 0x0F3F70, 0x58B8D6, 0x2E8A62, 0xC9B07C, 0xA48D60, 0xFF9A4A, 0xBDEBFA}},
  // The rest is a wink to games, films and the internet
  {"Overworld", 0x5C94FC, 0x38A838, {0x5C94FC, 0xA8CCFF, 0xFFFFFF, 0xFFC23A, 0x43B843, 0x1C5A20, 0xC8642C, 0x6A2C14}},
  {"Dungeon", 0x2A2A3E, 0x26242E, {0x2A2A3E, 0x3E3C58, 0x1A1A28, 0xFFE08A, 0xFF7A2A, 0x6A4428, 0x4A4658, 0xC8A040}},
  {"Invaders", 0x05060E, 0x1C2A1C, {0x05060E, 0x101630, 0x5BE06B, 0xE85BD0, 0x4FD8E8, 0xFF4F5E, 0x38A848, 0xFFFFFF}},
  {"Maze", 0x04040C, 0x14163A, {0x04040C, 0x14163A, 0x3346FF, 0xFFE03A, 0xFFC8A0, 0xFF4F5E, 0x4FE0F0, 0xFFFFFF}},
  {"Falling blocks", 0x10121E, 0x1B1F33, {0x10121E, 0x1D2138, 0x4FD0F0, 0xFFD23F, 0xC060F0, 0x5BD860, 0xF05060, 0xF59A3C}},
  {"Volcano", 0x2A0E1E, 0x2C1418, {0x2A0E1E, 0x8A2A20, 0x3A1C28, 0x22101A, 0xFF7A1E, 0xFFD24A, 0x5A2A2A, 0xFF4A1E}},
  {"Synthwave", 0x1A0B3A, 0x180A30, {0x1A0B3A, 0xE0387A, 0xFFC24A, 0x2A0F4A, 0x30E0F0, 0x120828, 0xFF5AA0, 0xFFFFFF}},
  {"Code rain", 0x020806, 0x04200E, {0x020806, 0x04140A, 0x0A4A20, 0x18A040, 0x6CFF8C, 0xD8FFE0, 0x062812, 0x0C3418}},
  {"Warp speed", 0x04050F, 0x14182A, {0x04050F, 0x0A1030, 0x4A6AC8, 0xA8C8FF, 0xFFFFFF, 0x2A3044, 0x4A5470, 0xFF5A4A}},
  {"Twin suns", 0xE88A5A, 0xA06A38, {0x7A5A9A, 0xFFB070, 0xFFF0C0, 0xFF9A6A, 0xB87A4A, 0xE0B070, 0xC89454, 0x5A4A5A}},
  {"Haunted house", 0x1A1030, 0x1C1826, {0x1A1030, 0x4A2A62, 0xF0E8C0, 0x0E0A18, 0xFFB43A, 0x2A2438, 0x6A6480, 0x5A8A5A}},
  {"Wizard castle", 0x0E1638, 0x141C38, {0x0E1638, 0x34406E, 0xF4EFCF, 0x1A1E3A, 0x0A0E22, 0xFFC85A, 0x22305E, 0x8A9AD8}},
  {"Giant ape", 0xE8784A, 0x3A2A40, {0x6A3A7A, 0xF59A5A, 0xFFE09A, 0x5A3A62, 0x2E2238, 0xFFD86A, 0x4A2A1E, 0xD0D4E0}},
  {"Candy land", 0xFFC4E0, 0xE88AB8, {0xFFD8EC, 0xBFE8FF, 0xFFFFFF, 0xFF5A8A, 0x8AE0B0, 0xFFB6D8, 0xB07AE8, 0xFFD85A}},
  {"Aurora", 0x081028, 0x9AB4D0, {0x081028, 0x16305A, 0x3AE0A0, 0x2A9AA8, 0x9A5AD8, 0xDCE8F6, 0xB4C8DE, 0xFFC85A}},
  {"Dinosaurs", 0x8AC0A0, 0x3A6A3A, {0x7AB8B0, 0xF4DCA0, 0x8A6A6A, 0x5A8A5A, 0x3F7A46, 0x2A5A38, 0xFF7A3A, 0x6A5A4A}},
  {"Rainy window", 0x2A2236, 0x4A3228, {0x182040, 0x3A3A6A, 0x2A2236, 0x6A4630, 0xFFC46A, 0x8AB0E0, 0x1A1826, 0x4A8A5A}},
  {"Farm", 0x7EC8F0, 0x5A8A3A, {0x7EC8F0, 0xD0ECFA, 0xFFFFFF, 0xD04A3A, 0x8A2A24, 0x6AB04A, 0x7A4E2A, 0xF0C848}},
  {"Block world", 0x78A8F0, 0x4A8A34, {0x78A8F0, 0xB4D0FA, 0xFFFFFF, 0xFFF0A0, 0x5CA83C, 0x8A5C38, 0x6A4426, 0x2E6A2A}},
};

// Draws into a picture of w * h inks. `t` moves clouds, waves and stars.
class Scene {
 public:
  static void draw(int scene, float t, int w, int h, int floor, uint8_t *px, float size = 1,
                   const Sky &sky = Sky()) {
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
      case OUTSIDE: s.outside_(sky); break;
      case FOREST: s.forest_(); break;
      case DESERT: s.desert_(); break;
      case UNDERWATER: s.underwater_(); break;
      case OVERWORLD: s.overworld_(); break;
      case DUNGEON: s.dungeon_(); break;
      case INVADERS: s.invaders_(); break;
      case MAZE: s.maze_(); break;
      case FALLING_BLOCKS: s.falling_blocks_(); break;
      case VOLCANO: s.volcano_(); break;
      case SYNTHWAVE: s.synthwave_(); break;
      case CODE_RAIN: s.code_rain_(); break;
      case WARP_SPEED: s.warp_speed_(); break;
      case TWIN_SUNS: s.twin_suns_(); break;
      case HAUNTED_HOUSE: s.haunted_house_(); break;
      case WIZARD_CASTLE: s.wizard_castle_(); break;
      case GIANT_APE: s.giant_ape_(); break;
      case CANDY_LAND: s.candy_land_(); break;
      case AURORA: s.aurora_(); break;
      case DINOSAURS: s.dinosaurs_(); break;
      case RAINY_WINDOW: s.rainy_window_(); break;
      case FARM: s.farm_(); break;
      case BLOCK_WORLD: s.block_world_(); break;
      default:     s.fill_(0, h, BACK); break;
    }
  }

  // The colours of the real sky: night, dawn, day or dusk, and greyer with clouds
  static SceneInfo outside(const Sky &sky) {
    SceneInfo info = SCENE_INFO[OUTSIDE];
    auto part = [](float v, float from, float to) {
      const float k = (v - from) / (to - from);
      return k < 0 ? 0.0f : k > 1 ? 1.0f : k;
    };
    const float day = part(sky.sun, -9, 9);                                       // 0 = night
    const float glow = (1 - part(fabsf(sky.sun), 3, 14)) * (1 - 0.75f * sky.clouds);   // red sky
    const bool morning = sky.hour < 13;
    uint32_t *c = info.colors;
    c[0] = mix(0x0B1030, c[0], day);
    c[1] = mix(0x24305C, c[1], day);
    const uint32_t grey = sky.storm ? 0x4A5262 : 0x8C98A6;
    c[0] = mix(c[0], mix(0x10131F, grey, day), sky.clouds * 0.85f);
    c[1] = mix(c[1], mix(0x232838, mix(grey, 0xFFFFFF, 0.25f), day), sky.clouds * 0.85f);
    c[0] = mix(c[0], morning ? 0x6A6FB0 : 0x57407F, glow * 0.6f);
    c[1] = mix(c[1], morning ? 0xFFC3A0 : 0xFF8A55, glow * 0.85f);
    c[2] = mix(mix(0x2C3454, c[2], day), mix(0x1C2030, mix(grey, 0xFFFFFF, sky.storm ? 0.05f : 0.4f), day), sky.clouds);
    c[2] = mix(c[2], morning ? 0xFFD9C8 : 0xFFA890, glow * 0.5f);
    c[3] = mix(0xF4EFCF, mix(c[3], 0xFF9A4A, glow), part(sky.sun, -3, 0));
    const uint32_t hill = sky.snow ? 0xB9CBDD : c[4], grass = sky.snow ? 0xE6EEF6 : c[5];
    const float dark = 0.72f * (1 - day) + 0.25f * sky.clouds * day;
    c[4] = mix(hill, 0x0E1428, dark);
    c[5] = mix(grass, 0x0E1428, dark);
    c[6] = mix(c[6], 0x0E1428, dark);
    c[7] = sky.snow ? 0xFFFFFF : sky.rain ? mix(0x6F8FC0, 0xBFD8F2, day) : mix(0xDCE8FF, c[7], day);
    info.back = c[0];
    info.ground = mix(c[5], 0x0E1428, 0.4f);
    return info;
  }

  static void setPalette(int scene, Renderer &r, const Sky &sky = Sky()) {
    const SceneInfo info = scene == OUTSIDE ? outside(sky) : SCENE_INFO[scene];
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

  // The weather and the time of day of your home
  void outside_(const Sky &sky) {
    const int horizon = floor - h / 7;
    const bool night = sky.sun < -3;
    sky_(0, horizon);
    if (night && sky.clouds < 0.8f) stars_((int)(w * h / 90 * (1 - sky.clouds)), horizon - 4, ink_(8), ink_(7));

    // The sun crosses the sky from left to right, and the moon after it
    if (sky.clouds < 0.8f) {
      const float r = h / 13.0f;
      const float along = night ? fmodf(sky.hour + 7, 24) / 14 : (sky.hour - 6) / 15;          // from 17:00 or 6:00
      const int x = (int)(w * (0.1f + 0.8f * (along < 0 ? 0 : along > 1 ? 1 : along)));
      const float up = sky.sun > 45 ? 1 : sky.sun / 45;
      const int y = night ? h / 6 : (int)(horizon - 2 - up * (horizon - h / 6));
      disc_(x, y, r, ink_(3));
      if (night) disc_(x + (int)(r * 0.6f), y - 1, r * 0.8f, ink_(0));                   // a crescent
    }

    const int clouds = (int)((1 + w / 24) * sky.clouds * 2 + 0.5f);
    const float speed = sky.wind || sky.storm ? 5 : 0.7f;
    for (int i = 0; i < clouds; i++) {
      const float span = w + 28, x = fmodf(i * span / clouds + rnd_(i) * 9 + t * speed, span) - 14;
      cloud_((int)x, (int)(h * (0.09f + 0.17f * rnd_(i + 5))), 3 + i % 2, ink_(2));
    }
    // Lightning, now and then
    if (sky.storm && fmodf(t, 7) < 0.5f) {
      int x = (int)(w * (0.2f + 0.6f * rnd_((int)(t / 7) + 3)));
      for (int y = h / 5; y < horizon; y++) {
        rect_(x, y, 2, 1, ink_(3));
        x += y % 7 < 4 ? 1 : -2;
      }
    }

    fill_(horizon, h, ink_(4));
    hills_(horizon + 5, h / 5.0f, 6, 2.2f, ink_(4));
    hills_(floor, h / 13.0f, 5, 0.6f, ink_(5));
    // A small house. Its lights are on when it is dark.
    const int size = h / 10 + 1, hx = ox + cw - cw / 5, hy = floor - 4 - size;
    rect_(hx, hy, size + 2, size, ink_(2));
    for (int i = 0; i <= size / 2; i++) rect_(hx - 1 + i, hy - 1 - i, size + 4 - 2 * i, 1, ink_(sky.snow ? 5 : 6));
    rect_(hx + 2, hy + 2, 2, 2, ink_(sky.sun < 3 ? 3 : 6));
    rect_(hx + size - 1, hy + 2, 2, 2, ink_(sky.sun < 3 ? 3 : 6));

    if (!night && !sky.rain && !sky.snow)                                                // flowers
      for (int i = 0; i < w / 7; i++) plot_((int)(rnd_(i + 20) * w), floor + 2 + (int)(rnd_(i + 90) * (h - floor - 2)), ink_(7));
    if (sky.fog)
      for (int i = 0; i < 6; i++) {
        const int y = horizon - h / 4 + i * h / 11, x = (int)(6 * sine_(t * 0.3f + i * 2));
        for (int xx = i % 2 - 8; xx < w + 8; xx += 2) plot_(xx + x, y, ink_(2)), plot_(xx + x + 1, y + 1, ink_(2)), plot_(xx + x, y + 2, ink_(2));
      }
    if (sky.rain)
      for (int i = 0; i < w * 2 / 3; i++) {
        const int y = (int)(fmodf(rnd_(i + 40) + t * (1.1f + 0.4f * rnd_(i + 12)), 1) * (h + 4)) - 3;
        rect_((int)(rnd_(i) * (w + 8)) - y * (sky.wind || sky.storm ? 2 : 1) / 8, y, 1, 3, ink_(7));
      }
    if (sky.snow)
      for (int i = 0; i < w * 2 / 3; i++) {
        const float f = fmodf(rnd_(i + 40) + t * (0.10f + 0.06f * rnd_(i + 12)), 1);
        plot_((int)(rnd_(i) * w + 2.5f * sine_(t + i)), (int)(f * h), ink_(7));
      }
  }

  void forest_() {
    sky_(0, floor);
    for (int i = 0; i < 3 + w / 12; i++) {                                             // far trees
      const int x = (int)((i + rnd_(i + 4) * 0.7f) * w / (3 + w / 12));
      rect_(x, 0, 2 + i % 2, floor, ink_(2));
    }
    hills_(floor - 2, h / 9.0f, 7, 1.3f, ink_(2));
    for (int side = 0; side < 2; side++) {                                                // near trees, left and right
      const int tw = w / 11 + side, x = side ? ox + cw - tw - 1 : ox + 1;
      rect_(x, 0, tw, floor + 1, ink_(4));
      rect_(x - 1, floor - 1, tw + 2, 3, ink_(4));
      for (int y = 3; y < floor; y += 7) rect_(x + 1 + y % 3, y, 1, 3, ink_(3));
    }
    for (int i = 0; i < 4 + w / 7; i++)                                                  // leaves overhead
      disc_((int)(rnd_(i + 31) * w), (int)(rnd_(i + 61) * h / 14), h / 13.0f, ink_(i % 3 ? 3 : 5));
    fill_(floor - 1, h, ink_(5));
    for (int i = 0; i < w / 4; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 2, 1, ink_(3));
    const int mx = ox + cw / 5;                                                           // a mushroom
    rect_(mx, floor - 1, 2, 3, ink_(6));
    rect_(mx - 1, floor - 2, 4, 1, ink_(7));
    rect_(mx, floor - 3, 2, 1, ink_(7));
    for (int i = 0; i < 3 + w / 20; i++) {                                              // fireflies
      if (sine_(t * 1.1f + i * 2.1f) < 0) continue;
      plot_((int)(rnd_(i + 14) * w + 4 * sine_(t * 0.4f + i)), (int)(h * (0.35f + 0.4f * rnd_(i + 24)) + 3 * sine_(t * 0.5f + i * 3)), ink_(6));
    }
  }

  void cactus_(int x, int foot, int tall) {
    rect_(x, foot - tall, 3, tall, ink_(6));
    rect_(x + 1, foot - tall, 1, tall, ink_(7));
    rect_(x - 3, foot - tall * 2 / 3, 3, 1, ink_(6));
    rect_(x - 3, foot - tall * 2 / 3 - 3, 1, 3, ink_(6));
    rect_(x + 3, foot - tall / 2, 3, 1, ink_(6));
    rect_(x + 5, foot - tall / 2 - 4, 1, 4, ink_(6));
  }
  void desert_() {
    const int horizon = floor - h / 7;
    sky_(0, horizon);
    disc_(w / 4, h / 5, h / 11.0f, ink_(2));
    fill_(horizon, h, ink_(3));
    hills_(horizon + 5, h / 5.0f, 5, 4.1f, ink_(3));
    hills_(floor + 1, h / 8.0f, 4, 1.2f, ink_(4));
    fill_(floor, h, ink_(4));
    for (int i = 0; i < w / 6; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 3, 1, ink_(5));
    cactus_(ox + cw - cw / 7, floor + 1, h / 4);
    cactus_(ox + cw / 9, floor - 1, h / 7);
    // A tumbleweed rolls by, sometimes
    const float f = fmodf(t, 30);
    if (f < 8) {
      const int x = (int)(f / 8 * (w + 12)) - 6, y = floor - 3 - (int)(3 * fabsf(sine_(f * 4)));
      for (int i = 0; i < 9; i++) plot_(x + iround(2.6f * sine_(i * 2.4f + f * 5)), y + iround(2.6f * sine_(i * 2.4f + f * 5 + 1.6f)), ink_(i % 2 ? 5 : 3));
    }
  }

  void fish_(float x, int y, bool left, uint8_t ink) {
    const int d = left ? -1 : 1, at = (int)x;
    rect_(at - 2, y - 1, 5, 3, ink);
    plot_(at + 3 * d, y, ink);
    rect_(at - 4 * d, y - 1, 1, 3, ink);
    plot_(at - 3 * d, y, ink);
    plot_(at + 1 * d, y - 1, ink_(1));
  }
  void underwater_() {
    sky_(0, floor);
    for (int i = 0; i < 3; i++)                                                           // rays of light
      for (int y = 0; y < h / 2; y++) {
        const int x = (int)(w * (0.2f + 0.3f * i) + 2 * sine_(t * 0.4f + i * 2)) - y / 3;
        for (int xx = x; xx < x + 3 + y / 8; xx++)
          if ((xx + y) % 3 == 0) plot_(xx, y, ink_(2));
      }
    fill_(floor - 1, h, ink_(4));
    for (int i = 0; i < w / 4; i++) rect_((int)(rnd_(i + 8) * w), floor + (int)(rnd_(i + 80) * (h - floor)), 2, 1, ink_(5));
    for (int i = 0; i < 3 + w / 15; i++) {                                              // seaweed, away from the middle
      const float side = rnd_(i + 3) * 0.28f;
      const int x = (int)(w * (i % 2 ? 1 - side : side)), tall = h / 6 + (int)(rnd_(i + 9) * h / 5);
      for (int y = 0; y < tall; y++) rect_(x + iround((1 + y * 0.06f) * sine_(y * 0.35f + t * 0.9f + i)), floor - y, 2 - (y > tall / 2), 1, ink_(3));
    }
    for (int i = 0; i < 1 + w / 30; i++) {
      const float span = w + 20, x = fmodf(rnd_(i + 6) * span + t * (2.5f + i), span) - 10;
      fish_(i % 2 ? w - x : x, (int)(h * (0.16f + 0.3f * rnd_(i + 16))) + iround(sine_(t + i)), i % 2, ink_(i % 3 == 1 ? 7 : 6));
    }
    for (int i = 0; i < w / 8; i++) {
      const float f = fmodf(rnd_(i + 70) + t * (0.06f + 0.05f * rnd_(i + 50)), 1);
      plot_((int)(rnd_(i + 25) * w + 1.5f * sine_(t * 2 + i)), (int)((1 - f) * floor), ink_(7));
    }
  }

  // A small picture: 0 to 9 are the colours of the background, a dot is see-through
  void art_(const char *const *rows, int x, int y, bool flip = false) {
    for (int r = 0; rows[r] != nullptr; r++)
      for (int c = 0, n = strlen(rows[r]); c < n; c++)
        if (rows[r][c] != '.') plot_(x + (flip ? n - 1 - c : c), y + r, ink_(rows[r][c] - '0'));
  }
  // Something that comes by from time to time: 0 to 1 while it does, below 0 when it isn't there
  float visit_(float every, float lasts, float later = 0) const {
    const float f = fmodf(t + later, every);
    return f < lasts ? f / lasts : -1;
  }

  void overworld_() {
    sky_(0, floor);
    for (int i = 0; i < 1 + w / 40; i++) {
      const float span = w + 24, x = fmodf(i * span / (1 + w / 40) + 8 + t * 0.7f, span) - 12;
      cloud_((int)x, h / 9 + i % 2 * 5, 3, ink_(2));
    }
    const int left = ox + cw / 8, right = ox + cw - 10;
    disc_(left, floor + 3, h / 5.0f, ink_(5));                                          // a round hill that looks at you
    disc_(left, floor + 4, h / 5.0f, ink_(4));
    rect_(left - 2, floor - h / 9, 1, 3, ink_(5));
    rect_(left + 1, floor - h / 9, 1, 3, ink_(5));
    static const char *const BOX[] = {"7777777", "7332237", "7323327", "7333237", "7332337", "7333337", "7332337", "7777777", nullptr};
    const int by = h / 3;
    const float hop = visit_(6, 1);
    art_(BOX, ox + 2, by - (hop >= 0 && hop < 0.3f));
    for (int i = 0; i < 2; i++) {
      rect_(ox + cw - 8 + i * 7, by, 7, 7, ink_(7));
      rect_(ox + cw - 8 + i * 7, by, 6, 3, ink_(6));
      rect_(ox + cw - 11 + i * 7, by + 4, 6, 2, ink_(6));
    }
    if (hop >= 0) {                                                                       // a coin
      const int width = (int)(t * 8) % 2 ? 3 : 1;
      rect_(ox + 5 - width / 2, by - 6 - (int)(9 * hop * (2 - hop)), width, 5, ink_(3));
    }
    rect_(right, floor - h / 5, 9, h / 5, ink_(5));                                        // a pipe
    rect_(right + 1, floor - h / 5, 7, h / 5, ink_(4));
    rect_(right - 1, floor - h / 5 - 4, 11, 5, ink_(5));
    rect_(right, floor - h / 5 - 3, 9, 3, ink_(4));
    rect_(right + 2, floor - h / 5 - 3, 1, h / 5 + 2, ink_(1));
    fill_(floor - 1, h, ink_(6));
    fill_(floor - 1, floor, ink_(7));
    for (int y = floor + 3; y < h; y += 4) fill_(y, y + 1, ink_(7));
    for (int x = 0; x < w; x += 8) rect_(x, floor, 1, 3, ink_(7)), rect_(x + 4, floor + 4, 1, 3, ink_(7));
  }

  void dungeon_() {
    fill_(0, h, ink_(2));
    const int lx = ox + cw / 9, rx = ox + cw - 1 - cw / 9, ty = h * 2 / 5;
    const int glow = (int)((h / 5 + 2 * sine_(t * 5)) * (h / 5 + 2 * sine_(t * 5)));
    for (int y = 0, n = 0; y < floor - 1; y += 5, n++)
      for (int x = n & 1 ? -5 : 0; x < w; x += 10) {
        const int dl = (x + 4 - lx) * (x + 4 - lx) + (y + 2 - ty) * (y + 2 - ty), dr = (x + 4 - rx) * (x + 4 - rx) + (y + 2 - ty) * (y + 2 - ty);
        rect_(x, y, 9, 4, ink_(dl < glow || dr < glow ? 1 : 0));
      }
    for (int x : {lx, rx}) {
      rect_(x, ty + 3, 1, 7, ink_(5));
      rect_(x - 1, ty + 2, 3, 2, ink_(7));
      const int f = (int)(t * 6 + x) % 3;
      rect_(x - 1, ty - 1, 3, 3, ink_(4));
      rect_(x - (f == 0), ty - 3, 2 - (f == 1), 2, ink_(4));
      plot_(x + (f == 2), ty - 4, ink_(4));
      rect_(x, ty - (f == 1), 1, 2, ink_(3));
    }
    fill_(floor - 1, h, ink_(6));
    for (int x = 0; x < w; x += 9) rect_(x + 3, floor - 1, 1, h, ink_(2));
    fill_(floor + 3, floor + 4, ink_(2));
    static const char *const CHEST[] = {".5555555.", "575555575", "575555575", "777737777", "575373575", "575555575", "555555555", nullptr};
    art_(CHEST, ox + 1, floor - 5);
    static const char *const SLIME[] = {"..444..", ".44444.", "4244424", "4444444", nullptr};
    art_(SLIME, ox + cw - 10 + (int)(2 * sine_(t)), floor - 2 - ((int)(t * 2) % 2));
  }

  void invaders_() {
    fill_(0, h, ink_(0));
    stars_(w * h / 150, floor, ink_(1), ink_(1));
    static const char *const A[2][8] = {{"..2..2..", "..2222..", ".222222.", "22.22.22", "22222222", "2.2..2.2", nullptr},
                                        {"..2..2..", "2.2222.2", "22222222", "22.22.22", ".222222.", ".2....2.", nullptr}};
    static const char *const B[2][8] = {{"...33...", "..3333..", ".333333.", "33.33.33", "33333333", ".3.33.3.", nullptr},
                                        {"...33...", "..3333..", ".333333.", "33.33.33", "33333333", "3.3..3.3", nullptr}};
    const int step = (int)(t * 2), at = step % 12 < 6 ? step % 12 : 12 - step % 12;
    for (int row = 0; row < 4; row++)
      for (int x = at - 6; x < w; x += 12) art_(row % 2 ? B[step & 1] : A[step & 1], x + (row / 2) * 3, 8 + row * 9);
    const float ship = visit_(15, 5);                                                    // the flying saucer
    if (ship >= 0) {
      static const char *const SAUCER[] = {"...5555...", ".55555555.", "5.55.55.55", "..5....5..", nullptr};
      art_(SAUCER, (int)(ship * (w + 12)) - 11, 2);
    }
    for (int x : {ox + 1, ox + cw - 10}) {
      static const char *const SHIELD[] = {"..66666..", ".6666666.", "666666666", "666...666", "66.....66", nullptr};
      art_(SHIELD, x, floor - 6);
    }
    const float shot = visit_(2, 1.4f);
    if (shot >= 0) rect_(ox + 5 + (int)(rnd_((int)(t / 2)) * 4) * (cw - 12) / 3, (int)((1 - shot) * floor), 1, 4, ink_(7));
    fill_(floor + 4, floor + 5, ink_(6));
  }

  void maze_() {
    fill_(0, h, ink_(0));
    auto box = [&](int x, int y, int bw, int bh) {
      rect_(x + 1, y, bw - 2, 1, ink_(2));
      rect_(x + 1, y + bh - 1, bw - 2, 1, ink_(2));
      rect_(x, y + 1, 1, bh - 2, ink_(2));
      rect_(x + bw - 1, y + 1, 1, bh - 2, ink_(2));
    };
    const int lane = h / 9;
    fill_(lane - 6, lane - 5, ink_(2));
    fill_(lane + 6, lane + 7, ink_(2));
    fill_(floor + 4, floor + 5, ink_(2));
    for (int y = lane + 10; y < floor - 8; y += 12)
      for (int x : {ox - 4, ox + cw - 9}) box(x, y, 13, 9);
    for (int y = lane + 9; y < floor; y += 4) plot_(ox + 11, y, ink_(4)), plot_(ox + cw - 12, y, ink_(4));
    // It eats its way through, and then the ghosts have to run
    const float f = fmodf(t, 16) / 8;
    const bool back = f >= 1;
    const float k = back ? 2 - f : f;
    const int x = (int)(k * (w + 50)) - 10;
    for (int px0 = 3; px0 < w; px0 += 5)
      if (!back && px0 > x) rect_(px0, lane, 1 + (px0 % 25 == 3), 1 + (px0 % 25 == 3), ink_(4));
    const int mouth = (int)(t * 4) % 2;
    for (int dy = -4; dy <= 4; dy++)
      for (int dx = -4; dx <= 4; dx++) {
        if (dx * dx + dy * dy > 18) continue;
        const int front = back ? -dx : dx;
        if (mouth && front > 0 && abs(dy) <= front) continue;
        plot_(x + dx, lane + dy, ink_(3));
      }
    for (int i = 0; i < 3; i++) {
      static const char *const GHOST[] = {"..555..", ".55555.", "5775775", "5725725", "5555555", "5555555", "5.5.5.5", nullptr};
      static const char *const OTHER[] = {"..666..", ".66666.", "6776776", "6726726", "6666666", "6666666", "6.6.6.6", nullptr};
      static const char *const AFRAID[] = {"..222..", ".22222.", "2242422", "2222222", "2424242", "2222222", "2.2.2.2", nullptr};
      art_(back ? AFRAID : i % 2 ? OTHER : GHOST, x - 18 - i * 10, lane - 3 + ((int)(t * 4 + i) & 1));
    }
  }

  void falling_blocks_() {
    fill_(0, h, ink_(0));
    for (int x = ox % 4; x < w; x += 4) rect_(x, 0, 1, h, ink_(1));
    // Seven shapes of 4 x 2 cells
    static const uint8_t SHAPES[] = {0x0F, 0x33, 0x72, 0x36, 0x63, 0x71, 0x74};
    auto cell = [&](int col, int y, int color) { rect_(col * 4 + 1, y, 3, 3, ink_(2 + color % 6)); };
    const int columns = w / 4 + 1;
    for (int c = 0; c < columns; c++) {
      const int side = abs(c * 2 - columns) * 5 / columns, tall = 1 + (int)(rnd_(c / 2 + 3) * 2) + side * h / 240;
      for (int i = 0; i < tall; i++) cell(c, floor + 3 - i * 4, (int)(rnd_(c / 2 * 7 + i / 2 * 3) * 6));
    }
    for (int i = 0; i < 2 + w / 20; i++) {
      const float fall = rnd_(i + 9) * 3 + t * (0.10f + 0.03f * (i % 3));
      const int turn = (int)fall, shape = (int)(rnd_(turn * 5 + i) * 7), col = i * (columns - 2) / (1 + w / 20);
      const int y = (int)((fall - turn) * (floor + 8) / 4) * 4 - 8;
      if (y > floor - 12) continue;
      for (int b = 0; b < 8; b++)
        if (SHAPES[shape] >> b & 1) cell(col + b % 4 % 4, y + b / 4 * 4, shape);
    }
  }

  void volcano_() {
    const int horizon = floor - 2;
    sky_(0, horizon);
    const int top = h / 4, mx = w * 3 / 4;
    for (int i = 0; i < 4; i++) {                                                          // smoke
      const float f = fmodf(i * 0.25f + t * 0.06f, 1);
      disc_(mx + (int)(f * 14 + 2 * sine_(t * 0.5f + i)), top - 2 - (int)(f * top), 2 + 4 * f, ink_(2));
    }
    for (int y = top; y < horizon; y++) {
      const int half = 4 + (y - top) * (y - top) / 60 + (y - top) / 3;
      rect_(mx - half, y, half * 2 + 1, 1, ink_(3));
      const int river = mx + (int)(2.5f * sine_(y * 0.25f)) - (y - top) / 6;
      rect_(river, y, 2 + (y - top) / 14, 1, ink_((y - (int)(t * 5)) % 7 == 0 ? 5 : 4));
    }
    rect_(mx - 4, top, 9, 2, ink_(4));
    for (int i = 0; i < 7; i++) {                                                          // sparks
      const float f = fmodf(rnd_(i) + t * 0.5f, 1);
      plot_(mx + (int)((rnd_(i + 9) - 0.5f) * 34 * f), top - (int)(56 * f * (0.8f - f)), ink_(i % 2 ? 5 : 4));
    }
    hills_(horizon + 2, h / 6.0f, 9, 0.4f, ink_(3));
    fill_(horizon + 1, h, ink_(6));
    for (int i = 0; i < w / 5; i++) {
      const int x = (int)(rnd_(i + 8) * w), y = floor + (int)(rnd_(i + 80) * (h - floor));
      rect_(x, y, 4, 1, ink_(sine_(t + i * 2) > 0 ? 4 : 7));
    }
  }

  void synthwave_() {
    const int horizon = floor - h / 5, cx = w / 2;
    sky_(0, horizon);
    stars_(w * h / 120, horizon / 2, ink_(7), ink_(7));
    const int r = h * 2 / 5;
    for (int y = -r; y <= 0; y++) {                                                         // the sun, in slices
      if (y > -r * 2 / 3 && (y + r) % 5 < 1 + (y + r) / 9) continue;
      int half = r;
      while (half * half + y * y > r * r) half--;
      rect_(cx - half, horizon + y, half * 2 + 1, 1, ink_(y < -r / 2 ? 2 : 6));
    }
    for (int x = 0; x < w; x++) {                                                           // mountains with a neon edge
      const int far = abs(x - cx) * 2 / (w / 6 + 1), peak = far * (3 + (int)(4 * rnd_(x / 7)) * (7 - abs(x % 14 - 7)) / 7);
      if (peak <= 0) continue;
      rect_(x, horizon - peak, 1, peak, ink_(3));
      plot_(x, horizon - peak, ink_(4));
    }
    fill_(horizon, h, ink_(5));
    fill_(horizon, horizon + 1, ink_(4));
    for (int i = 0; i < 6; i++) {
      const float k = (i + fmodf(t * 0.8f, 1)) / 6;
      fill_(horizon + (int)(k * k * (h - horizon)), horizon + (int)(k * k * (h - horizon)) + 1, ink_(6));
    }
    for (int i = -7; i <= 7; i++)
      for (int y = horizon; y < h; y++) plot_(cx + i * (3 + (y - horizon) * 2 / 3) * w / 60, y, ink_(6));
  }

  void code_rain_() {
    fill_(0, h, ink_(0));
    for (int c = 0; c * 4 < w; c++)
      for (int layer = 0; layer < 2; layer++) {
        const int rows = h / 5 + 1, tail = 5 + (int)(rnd_(c + layer * 50) * 7);
        const int head = (int)(rnd_(c * 3 + layer * 31) * 40 + t * (3 + 4 * rnd_(c + 77 + layer * 9))) % (rows + tail + 4);
        for (int i = 0; i < tail; i++) {
          const int row = head - i;
          if (row < 0 || row >= rows) continue;
          uint32_t glyph = (uint32_t)(c * 131 + row * 17 + (i == 0 || (row + c) % 5 == 0 ? (int)(t * 3) : 0)) * 2654435761u;
          glyph ^= glyph >> 13;
          const uint8_t ink = ink_(i == 0 ? 5 : i < 3 ? 4 : i < tail * 2 / 3 ? 3 : 2);
          for (int b = 0; b < 12; b++)
            if (glyph >> b & 1) plot_(c * 4 + b % 3, row * 5 + b / 3, ink);
        }
      }
    for (int x = 0; x < w; x += 2) plot_(x, floor + 3, ink_(3));
  }

  void warp_speed_() {
    fill_(0, h, ink_(0));
    const int cx = w / 2, cy = h * 2 / 5;
    for (int i = 0; i < w * 3 / 4; i++) {
      const float a = rnd_(i) * TAU_, f = fmodf(rnd_(i + 300) + t * (0.35f + 0.3f * rnd_(i + 100)), 1);
      const float c = sine_(a + TAU_ / 4), s = sine_(a), far = 6 + f * f * w * 0.75f;
      const int length = 1 + (int)(f * f * 13);
      for (int k = 0; k < length; k++) plot_(cx + (int)(c * (far + k)), cy + (int)(s * (far + k)), ink_(f < 0.35f ? 2 : k > length / 2 ? 4 : 3));
    }
    fill_(floor - 2, h, ink_(5));                                                          // the bridge of the ship
    fill_(floor - 2, floor - 1, ink_(6));
    for (int y = 0; y < floor; y++) rect_(ox + (floor - y) / 14 - 2, y, 2, 1, ink_(6)), rect_(ox + cw - (floor - y) / 14, y, 2, 1, ink_(6));
    for (int i = 0; i < w / 5; i++) {
      const int blink = (int)(t * 2 + rnd_(i) * 9) % 4;
      rect_(i * 5 + 2, floor + 3, 2, 1, ink_(blink == 0 ? 7 : blink == 1 ? 3 : 6));
    }
  }

  void twin_suns_() {
    const int horizon = floor - h / 7;
    sky_(0, horizon);
    disc_(w * 3 / 4, h / 4, h / 10.0f, ink_(2));
    disc_(w * 9 / 10, h * 2 / 5, h / 14.0f, ink_(3));
    fill_(horizon, h, ink_(6));
    hills_(horizon + 4, h / 7.0f, 5, 2.5f, ink_(4));
    hills_(floor, h / 10.0f, 4, 0.5f, ink_(5));
    fill_(floor - 1, h, ink_(5));
    const int x = ox + cw / 8, y = floor - 3;                                              // a round house
    disc_(x, y, h / 9.0f, ink_(2));
    rect_(x - h / 8, y + 1, h / 4, h / 9 + 1, ink_(5));
    rect_(x - 1, y - 3, 3, 4, ink_(7));
    rect_(x + h / 9 - 1, y - h / 5, 1, h / 5, ink_(7));
    rect_(x + h / 9 - 2, y - h / 5, 3, 1, ink_(7));
    const float roll = visit_(24, 11, 8);                                                  // a small droid
    if (roll >= 0) {
      static const char *const DROID[] = {"..222..", ".22722.", ".22222.", "..777..", ".23332.", "2322232", "2233322", ".22222.", nullptr};
      art_(DROID, w + 2 - (int)(roll * (w + 12)), floor - 7);
    }
    for (int i = 0; i < w / 6; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 3, 1, ink_(6));
  }

  void bat_(int x, int y, uint8_t ink) {
    const int flap = (int)(t * 6 + x / 4) % 2;
    rect_(x - 1, y, 3, 2, ink);
    for (int side = -1; side <= 1; side += 2) {
      plot_(x + side * 2, y - flap, ink);
      plot_(x + side * 3, y - flap * 2 + (flap ? 0 : 1), ink);
    }
  }
  void haunted_house_() {
    sky_(0, floor);
    disc_(w / 4, h / 5, h / 9.0f, ink_(2));
    const int x = ox + cw - cw / 4 - 1, y = floor - h / 2;
    rect_(x, y + 8, cw / 4 - 1, h / 2, ink_(3));                                           // the house
    for (int i = 0; i < 8; i++) rect_(x - 1 + i, y + 8 - i, cw / 4 + 1 - i * 2 > 1 ? cw / 4 + 1 - i * 2 : 1, 1, ink_(3));
    rect_(x + cw / 4 - 5, y - 1, 3, 9, ink_(3));
    const bool flicker = sine_(t * 9) > -0.8f || fmodf(t, 6) < 4.5f;
    for (int i = 0; i < 4; i++) rect_(x + 3 + i % 2 * 6, y + 12 + i / 2 * 8, 3, 4, ink_(i == 1 && !flicker ? 5 : i == 2 ? 5 : 4));
    fill_(floor - 2, h, ink_(5));
    for (int i = 0; i < 2; i++) {                                                          // graves
      const int gx = ox + 2 + i * 8;
      rect_(gx, floor - 5 + i * 2, 5, 6, ink_(6));
      rect_(gx + 1, floor - 6 + i * 2, 3, 1, ink_(6));
      rect_(gx + 2, floor - 4 + i * 2, 1, 3, ink_(5));
      rect_(gx + 1, floor - 3 + i * 2, 3, 1, ink_(5));
    }
    for (int i = 0; i < 3; i++) bat_((int)(fmodf(rnd_(i) * w + t * (5 + i * 2), w + 12)) - 6, h / 8 + i * 5 + (int)(3 * sine_(t * 2 + i)), ink_(3));
    const float boo = visit_(17, 6);
    if (boo >= 0) {
      static const char *const SPIRIT[] = {"..666..", ".66666.", "6366366", "6666666", "6663666", "6666666", "66.6.66", nullptr};
      art_(SPIRIT, ox + 2, floor - 6 - (int)(boo * floor));
    }
    for (int i = 0; i < w / 4; i++) plot_((int)(rnd_(i + 9) * w), floor + (int)(rnd_(i + 60) * (h - floor)), ink_(7));
  }

  void tower_(int x, int foot, int tw, int tall, int seed) {
    rect_(x, foot - tall, tw, tall, ink_(3));
    for (int i = 0; i <= tw / 2 + 1; i++) rect_(x - 1 + i, foot - tall - 1 - i * 2, tw + 2 - i * 2, 2, ink_(4));
    for (int i = 0; i < tall / 5; i++)
      if (rnd_(seed + i) > 0.25f) plot_(x + 1 + (int)(rnd_(seed + i + 20) * (tw - 2)), foot - tall + 2 + i * 5, ink_(5)), plot_(x + 1 + (int)(rnd_(seed + i + 20) * (tw - 2)), foot - tall + 3 + i * 5, ink_(5));
  }
  void wizard_castle_() {
    const int lake = floor - 4;
    sky_(0, lake);
    stars_(w * h / 110, h / 2, ink_(7), ink_(2));
    const int mx = w / 4, my = h / 6;
    disc_(mx, my, h / 10.0f, ink_(2));
    hills_(lake + 1, h / 5.0f, 6, 1.9f, ink_(6));
    tower_(ox + cw - 6, lake, 5, h / 3, 3);
    tower_(ox + cw - 14, lake, 6, h * 6 / 11, 11);
    tower_(ox + cw - 20, lake, 5, h / 3, 23);
    tower_(ox + 1, lake, 6, h / 3, 31);
    tower_(ox + 8, lake, 4, h / 5, 41);
    fill_(lake, h, ink_(4));
    for (int i = 0; i < w / 3; i++)
      if (sine_(t + i * 1.9f) > 0) rect_((int)(rnd_(i + 5) * w), lake + 1 + (int)(rnd_(i + 45) * (h - lake - 1)), 2 + i % 2, 1, ink_(i % 3 ? 6 : 5));
    const float ride = visit_(20, 9, 3);                                                   // someone on a broom
    if (ride >= 0) {
      static const char *const BROOM[] = {"....44...", "...444...", "..4444.4.", "555444444", "555......", nullptr};
      art_(BROOM, (int)(ride * (w + 14)) - 12, my - 2 + (int)(3 * sine_(t * 1.5f)));
    }
  }

  void giant_ape_() {
    sky_(0, floor);
    disc_(w / 5, h * 2 / 5, h / 9.0f, ink_(2));
    towers_(8, floor, 0.35f, 5, ink_(3), false);
    const int x = ox + cw - cw / 5, top = h / 3;
    rect_(x, top, cw / 6, floor - top, ink_(4));                                            // the tall one
    rect_(x + 2, top - 3, cw / 6 - 4, 3, ink_(4));
    for (int y = top + 3; y < floor - 2; y += 4)
      for (int xx = x + 1; xx < x + cw / 6 - 1; xx += 2) plot_(xx, y, ink_((xx * 7 + y * 3) % 5 < 3 ? 5 : 3));
    const bool angry = (int)(t * 2) % 2;
    static const char *const APE[2][12] = {
      {"6.........6", "66..666..66", ".6.62626.6.", ".666666666.", "...66666...", "..6666666..", "..6666666..", "...66.66...", nullptr},
      {"....666....", "...62626...", ".666666666.", "66.66666.66", "6..66666..6", "66666666666", "..6666666..", "...66.66...", nullptr}};
    art_(APE[angry], x + cw / 12 - 6, top - 11);
    towers_(5, floor, 0.22f, 33, ink_(4), false);
    fill_(floor - 1, h, ink_(4));
    for (int xx = 3; xx < w; xx += 10) rect_(xx, floor + 3, 5, 1, ink_(5));
    for (int i = 0; i < 2; i++) {                                                          // planes
      static const char *const PLANE[] = {"7....77..", "77777777.", "777777777", "....77...", nullptr};
      const float f = fmodf(t * 0.09f + i * 0.45f, 1);
      art_(PLANE, i ? w + 4 - (int)(f * (w + 16)) : (int)(f * (w + 16)) - 10, h / 12 + i * 9 + (int)(2 * sine_(t + i * 2)), i);
    }
  }

  void candy_land_() {
    sky_(0, floor);
    for (int i = 0; i < 1 + w / 40; i++) cloud_((int)(fmodf(i * 40 + t * 0.6f, w + 24)) - 12, h / 8 + i % 2 * 6, 3 + i % 2, ink_(2));
    disc_(w / 3, floor + h / 6, h / 3.0f, ink_(4));
    disc_(w * 3 / 4, floor + h / 5, h / 2.6f, ink_(6));
    for (int i = 0; i < 2; i++) {                                                          // lollipops that turn
      const int x = i ? ox + cw - 8 : ox + 8, y = h * 2 / 5 + i * 5, r = h / 9;
      rect_(x, y, 1, floor - y, ink_(2));
      disc_(x, y, r, ink_(i ? 7 : 3));
      for (int k = 0; k < r * 4; k++) {
        const float a = k * 0.42f + t, d = k * 0.25f;
        plot_(x + iround(d * sine_(a + TAU_ / 4)), y + iround(d * sine_(a)), ink_(2));
      }
    }
    const int c = ox + cw - 3;                                                             // a candy cane
    for (int y = floor - h / 4; y < floor; y++) rect_(c, y, 2, 1, ink_(y / 2 % 2 ? 3 : 2));
    rect_(c - 4, floor - h / 4 - 1, 5, 2, ink_(3));
    rect_(c - 5, floor - h / 4, 2, 3, ink_(2));
    fill_(floor - 1, h, ink_(5));
    for (int x = 0; x < w; x++) plot_(x, floor - 2 + (int)(rnd_(x / 4) * 2), ink_(2));
    for (int i = 0; i < w / 2; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 1 + i % 2, 1, ink_(3 + i % 5));
  }

  void aurora_() {
    const int horizon = floor - 3;
    sky_(0, horizon);
    stars_(w * h / 80, horizon - 6, ink_(5), ink_(2));
    for (int band = 0; band < 2; band++)
      for (int x = ox; x < ox + cw; x++) {
        const float a = x * 0.11f + t * (0.35f + band * 0.15f) + band * 2;
        const int y = (int)(h * (0.13f + band * 0.14f) + 4 * sine_(a) + 2 * sine_(a * 2.3f)), tall = h / 6 + (int)(3 * sine_(x * 0.5f + t));
        for (int k = 0; k < tall; k++)
          if (k < 2 || (x * 3 + k * 5) % 7 > k * 7 / tall) plot_(x, y - k + tall / 2, ink_(k < tall / 3 ? 2 : k < tall * 2 / 3 ? 3 : 4));
      }
    hills_(horizon + 2, h / 6.0f, 6, 3.1f, ink_(6));
    fill_(horizon, h, ink_(5));
    const int x = ox + cw - cw / 7, r = h / 9;                                              // an igloo
    for (int y = -r; y <= 0; y++) {
      int half = r;
      while (half * half + y * y > r * r) half--;
      rect_(x - half, floor - 1 + y, half * 2 + 1, 1, ink_(y == -r || (y + r) % 3 == 2 ? 1 : 5));
    }
    rect_(x - 2, floor - 4, 4, 4, ink_(7));
    static const char *const PENGUIN[] = {".000.", "05050", "00700", "05550", "05550", "05550", ".7.7.", nullptr};
    art_(PENGUIN, ox + 3 + ((int)(t * 1.5f) % 2), floor - 6);
    for (int i = 0; i < w / 6; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 3, 1, ink_(6));
  }

  void dinosaurs_() {
    const int horizon = floor - 4;
    sky_(0, horizon);
    const int mx = w / 5, top = h / 3;
    for (int y = top; y < horizon; y++) rect_(mx - 2 - (y - top) * 2 / 3, y, 5 + (y - top) * 4 / 3, 1, ink_(y < top + 3 ? 6 : 2));
    for (int i = 0; i < 3; i++) {
      const float f = fmodf(i / 3.0f + t * 0.05f, 1);
      disc_(mx + (int)(f * 8), top - 2 - (int)(f * h / 4), 1.5f + 3 * f, ink_(7));
    }
    hills_(horizon + 2, h / 6.0f, 7, 0.9f, ink_(3));
    // A long neck reaches over the trees
    const int bx = ox + cw - 5, by = horizon - 4, nod = (int)(2 * sine_(t * 0.7f));
    disc_(bx + 2, by, h / 8.0f, ink_(7));
    for (int i = 0; i < h / 3; i++) rect_(bx - 4 - i / 5 + (i > h / 5 ? nod / 2 : 0), by - 2 - i, 4 - (i > h / 6), 1, ink_(7));
    rect_(bx - 10 - h / 18 + nod / 2, by - 3 - h / 3 + (nod > 1), 8, 4, ink_(7));
    plot_(bx - 6 - h / 18 + nod / 2, by - 2 - h / 3 + (nod > 1), ink_(1));
    const float fly = visit_(18, 9);
    if (fly >= 0) {
      const int x = (int)(fly * (w + 20)) - 10, y = h / 9 + (int)(2 * sine_(t)), flap = (int)(t * 3) % 2;
      rect_(x - 2, y, 7, 1, ink_(5));
      rect_(x + 4, y - 1, 3, 1, ink_(5));
      for (int k = 1; k < 5; k++) rect_(x, flap ? y - k : y + k, 4 - k / 2, 1, ink_(5));
    }
    fill_(floor - 1, h, ink_(4));
    for (int side = 0; side < 2; side++)                                                    // ferns
      for (int leaf = 0; leaf < 5; leaf++)
        for (int k = 0; k < h / 7; k++) {
          const int x = side ? ox + cw - 3 : ox + 3;
          plot_(x + (leaf - 2) * k / 2, floor + 1 - k * (6 - abs(leaf - 2)) / 5 + (abs(leaf - 2) * k * k) / 40, ink_(5));
          plot_(x + (leaf - 2) * k / 2 + 1, floor + 1 - k * (6 - abs(leaf - 2)) / 5 + (abs(leaf - 2) * k * k) / 40, ink_(5));
        }
    for (int i = 0; i < w / 4; i++) rect_((int)(rnd_(i + 8) * w), floor + 1 + (int)(rnd_(i + 80) * (h - floor - 1)), 2, 1, ink_(5));
  }

  // Beats to relax to
  void rainy_window_() {
    const int x0 = ox + 3, y0 = 3, ww = cw - 6, wh = floor - 14;
    fill_(0, h, ink_(2));
    sky_(y0, y0 + wh);
    rect_(0, y0, x0, wh, ink_(2));
    rect_(x0 + ww, y0, w, wh, ink_(2));
    for (int i = 0; i < 7; i++) {
      const int bw = ww / 7 + 1, tall = 6 + (int)(rnd_(i + 3) * wh / 2), x = x0 + i * ww / 7;
      rect_(x, y0 + wh - tall, bw < x0 + ww - x ? bw : x0 + ww - x, tall, ink_(6));
      for (int k = 0; k < tall / 3; k++)
        if (rnd_(i * 9 + k) > 0.45f) plot_(x + 1 + (int)(rnd_(i * 5 + k) * (bw - 2)), y0 + wh - tall + 2 + k * 3, ink_(4));
    }
    for (int i = 0; i < ww * 2 / 3; i++) {
      const int y = (int)(fmodf(rnd_(i + 40) + t * (0.7f + 0.5f * rnd_(i + 12)), 1) * wh);
      rect_(x0 + (int)(rnd_(i) * ww), y0 + y, 1, y + 2 < wh ? 2 : 1, ink_(5));
    }
    rect_(x0 - 1, y0 - 1, ww + 2, 1, ink_(3));
    rect_(x0 - 1, y0, 1, wh, ink_(3));
    rect_(x0 + ww, y0, 1, wh, ink_(3));
    rect_(x0 + ww / 2, y0, 1, wh, ink_(3));
    const int sill = y0 + wh;
    rect_(x0 - 3, sill, ww + 6, 2, ink_(3));
    static const char *const CAT[] = {"4...4..", "44444..", "46464..", "44444..", ".44444.", ".444444", ".444444", nullptr};
    art_(CAT, ox + 4, sill - 7);
    const int tail = (int)(2 * sine_(t * 1.2f));
    rect_(ox + 10, sill - 1, 3, 1, ink_(4));
    plot_(ox + 13, sill - 1 - (tail > 0), ink_(4));
    plot_(ox + 14, sill - 2 - tail, ink_(4));
    const int px0 = ox + cw - 10;                                                           // a plant
    rect_(px0, sill - 4, 5, 4, ink_(4));
    for (int k = 0; k < 7; k++) plot_(px0 + 2, sill - 4 - k, ink_(7)), plot_(px0 + 2 - k / 2, sill - 5 - k, ink_(7)), plot_(px0 + 2 + k / 2, sill - 4 - k, ink_(7));
    fill_(floor - 2, h, ink_(3));
    fill_(floor + 2, floor + 3, ink_(2));
  }

  void farm_() {
    const int horizon = floor - 5;
    sky_(0, horizon);
    for (int i = 0; i < 1 + w / 40; i++) cloud_((int)(fmodf(i * 38 + 10 + t * 0.6f, w + 24)) - 12, h / 8 + i % 2 * 5, 3, ink_(2));
    disc_(ox + 7, h / 7, h / 14.0f, ink_(7));
    hills_(horizon + 3, h / 6.0f, 6, 1.6f, ink_(5));
    const int bw = cw / 4, x = ox + cw - bw, y = floor - h / 4 - 3;                          // the barn
    rect_(x, y, bw, floor - y, ink_(3));
    for (int i = 0; i < 6; i++) rect_(x - 1 + i, y - 1 - i, bw + 2 - 2 * i > 1 ? bw + 2 - 2 * i : 1, 1, ink_(4));
    rect_(x + bw / 2 - 4, floor - 9, 8, 8, ink_(4));
    for (int i = 0; i < 8; i++) plot_(x + bw / 2 - 4 + i, floor - 9 + i, ink_(2)), plot_(x + bw / 2 + 3 - i, floor - 9 + i, ink_(2));
    for (int xx = ox - 1; xx < x - 1; xx += 5) rect_(xx, horizon - 2, 1, 6, ink_(2));             // a fence
    rect_(ox, horizon - 1, x - ox - 1, 1, ink_(2));
    rect_(ox, horizon + 1, x - ox - 1, 1, ink_(2));
    fill_(floor - 1, h, ink_(6));
    for (int xx = 1; xx < w; xx += 5) {
      const int grown = (int)(rnd_(xx) * 3) + 1;
      rect_(xx + 1, floor + 5 - grown, 1, grown, ink_(5));
      rect_(xx, floor + 5 - grown, 3, 1, ink_(xx % 3 ? 5 : 7));
    }
    static const char *const HEN[2][8] = {{"..22...", ".7223..", "..2222.", "..22222", "...222.", "...7.7.", nullptr},
                                          {".......", "..22...", ".7223..", "..22222", "..2222.", "..7.7..", nullptr}};
    const float walk = fmodf(t * 0.04f, 2);
    art_(HEN[(int)(t * 2) % 2], walk < 1 ? w - (int)(walk * (w + 8)) : (int)((walk - 1) * (w + 8)) - 8, floor - 4, walk >= 1);
  }

  void block_world_() {
    sky_(0, floor);
    rect_(w * 3 / 4, h / 10, h / 8, h / 8, ink_(3));                                       // everything is square here
    for (int i = 0; i < 1 + w / 30; i++) {
      const int x = (int)(fmodf(i * 34 + t * 0.6f, w + 30)) - 15;
      rect_(x, h / 9 + i % 2 * 8, 13, 3, ink_(2));
      rect_(x + 3, h / 9 + i % 2 * 8 - 2, 8, 2, ink_(2));
    }
    auto block = [&](int x, int y) {
      rect_(x, y, 5, 5, ink_(5));
      rect_(x, y, 5, 2, ink_(4));
      plot_(x + 1, y + 2, ink_(4));
      plot_(x + 3, y + 3, ink_(6));
      plot_(x + 1, y + 4, ink_(6));
    };
    const float peek = visit_(19, 6, 6);                                                   // who is that?
    if (peek >= 0) {
      static const char *const FACE[] = {"44444444", "47444474", "47744774", "44477444", "44777744", "44777744", "44744744", "44444444", nullptr};
      const int up = (int)(8 * sine_(peek * TAU_ / 2));
      art_(FACE, ox + 1, floor - 11 - up + 2);
    }
    for (int x = ox % 5 - 5, n = 0; x < w; x += 5, n++) {
      const int side = abs(x + 2 - w / 2), high = side > cw * 2 / 5 ? 2 : side > cw / 3 ? 1 : 0;
      for (int k = high; k >= 0; k--) {
        if (k == high) block(x, floor - 1 - k * 5);
        else rect_(x, floor - 1 - k * 5, 5, 5, ink_(5)), plot_(x + 2, floor - k * 5, ink_(6));
      }
      rect_(x, floor + 4, 5, h - floor - 4, ink_(5));
      plot_(x + n % 4, floor + 5, ink_(6));
    }
    const int tx = ox + cw - 6, foot = floor - 11;                                           // a tree
    rect_(tx, foot - 8, 3, 8, ink_(6));
    rect_(tx - 5, foot - 16, 13, 9, ink_(7));
    rect_(tx - 2, foot - 20, 7, 4, ink_(7));
    for (int i = 0; i < 12; i++) plot_(tx - 5 + (int)(rnd_(i) * 13), foot - 16 + (int)(rnd_(i + 30) * 9), ink_(4));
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
