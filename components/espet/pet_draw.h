// Draws the pet in a given pose on a small grid. Plain C++ with no library.
#pragma once
#include <math.h>
#include "pet_art.h"

namespace pet_core {

constexpr int RADIUS = 18;

// Everything an animation can change. The defaults are the pet at rest.
// Positions are in art pixels; y goes down, so a jump is a negative y.
struct Pose {
  float x = 0, y = 0;             // position
  float sx = 1, sy = 1;           // stretch, from the floor up
  float lean = 0;                 // sideways shift per pixel of height
  float angle = 0;                // rotation of face and hat, in radians
  float melt = 0;                 // 0 = ball, 1 = puddle
  float ripple = 0, phase = 0;    // wavy outline
  float turn = 0, lookY = 0;      // moves the face: +-5 is a glance, +-30 is facing away
  int   eyes = -1;                // -1 = the eyes chosen in Look
  float mouthW = 0, mouthH = 0;   // open mouth, only drawn when bigger than 0
  float hatX = 0, hatY = 0, hatAngle = 0;
  bool  hatUpright = false;       // the hat ignores `angle`
  float wide = 1, tall = 1;       // size of the screen, compared to 60 x 60 art pixels
  float zoom = 1;                 // size of everything: closer or further away
  float ghost = 0;                // 1 = see-through, with a ragged hem
  float twin = 0, twinTurn = 0;   // two pets, this far left and right, facing each other
  float twinHopL = 0, twinHopR = 0;
  float gum = 0;                  // radius of a chewing gum bubble
  float ring = 0;                 // radius of a washing machine window around the pet
  uint32_t tint = 0;
  float tintAmount = 0;

  // Props, placed from the middle of the floor. x, y is the middle of their top row.
  struct Sprite { const char *const *rows; float x, y, angle, scale; bool behind; };
  struct Bar { float x, y; uint8_t w, h, ink; };
  Sprite sprites[14];
  Bar    bars[36];
  int    nSprites = 0, nBars = 0;

  void sprite(const char *const *rows, float px, float py, float turned = 0, float scale = 1, bool behind = false) {
    if (nSprites < 14) sprites[nSprites++] = {rows, px, py, turned, scale, behind};
  }
  void bar(float px, float py, int w, int h, uint8_t ink) {
    if (nBars < 36) bars[nBars++] = {px, py, (uint8_t)w, (uint8_t)h, ink};
  }
  // Squash (negative) or stretch (positive) while keeping about the same volume
  void squash(float s) { sy *= 1 + s; sx *= 1 - s * 0.6f; }
};

inline int iround(float v) { return (int)floorf(v + 0.5f); }

class Renderer {
 public:
  const int w, h;             // size of the picture in art pixels
  const int center, floor;    // where the pet stands
  uint32_t  palette[INKS];
  uint32_t  backColor = 0x0B0F14, groundColor = 0x1B232C;

  ~Renderer() { delete[] px_; }
  Renderer(const Renderer &) = delete;
  Renderer(int width, int height)
      : w(width), h(height), center(width / 2), floor(height - 7), px_(new uint8_t[width * height]) {
    memset(px_, BACK, w * h);
    for (uint32_t &c : palette) c = 0;
    // Shading of the ball at rest. Poses only bend this, so no per-pixel lighting is needed.
    for (int v = -RADIUS; v <= RADIUS; v++)
      for (int u = -RADIUS; u <= RADIUS; u++) {
        float nx = u / (float)RADIUS, ny = v / (float)RADIUS, zz = 1 - nx * nx - ny * ny;
        float light = -0.48f * nx - 0.60f * ny + 0.64f * (zz > 0 ? sqrtf(zz) : 0) +
                      ((u + v + 1) & 1 ? 0.035f : -0.035f);
        shade_[v + RADIUS][u + RADIUS] = light > 0.86f ? LIGHT : light > 0.26f ? BASE : DARK;
      }
  }

  const uint8_t *row(int y) const { return px_ + y * w; }

  // `background` is a picture of w * h inks, or nullptr for plain
  void draw(const Look &look, const Pose &p, const uint8_t *background = nullptr) {
    setPalette_(look, p);
    if (background) memcpy(px_, background, w * h);
    else memset(px_, BACK, w * h);

    if (p.ring > 1) ring_(p.ring);
    props_(look, p, true);
    if (p.twin > 0) {
      for (int side = -1; side <= 1; side += 2) {
        Pose q = p;
        q.x += side * p.twin;
        q.turn -= side * p.twinTurn;
        q.y -= side < 0 ? p.twinHopL : p.twinHopR;
        pet_(look, q);
      }
    } else {
      pet_(look, p);
    }
    for (int i = 0; i < p.nBars; i++) {
      const Pose::Bar &b = p.bars[i];
      for (int r = 0; r < b.h; r++)
        for (int c = 0; c < b.w; c++) plot_(center + iround(b.x) + c, floor + iround(b.y) + r, b.ink);
    }
    props_(look, p, false);
  }

 private:
  uint8_t *px_;
  uint8_t shade_[2 * RADIUS + 1][2 * RADIUS + 1];
  const Pose *p_ = nullptr;
  float cos_ = 1, sin_ = 0;

  void props_(const Look &look, const Pose &p, bool behind) {
    for (int i = 0; i < p.nSprites; i++) {
      const Pose::Sprite &s = p.sprites[i];
      if (s.rows == EYES[SUNGLASSES].rows && EYES[look.eyes].worn) continue;    // one pair is enough
      if (s.behind == behind)
        stamp_(s.rows, center + s.x, floor + s.y, strlen(s.rows[0]) / 2, 0, s.angle, false, 16, s.scale);
    }
  }

  void pet_(const Look &look, const Pose &pose) {
    Pose p = pose;
    p.sx *= p.zoom;
    p.sy *= p.zoom;
    if (p.sx < 0.1f) p.sx = 0.1f;
    if (p.sy < 0.1f) p.sy = 0.1f;
    p_ = &p;
    cos_ = cosf(p.angle);
    sin_ = sinf(p.angle);

    body_();

    static const char *const GLINT[] = {".www", "www.", "w...", nullptr};
    static const char *const CHEEKS[] = {"ccc...................ccc", "ccc...................ccc", nullptr};
    float x, y;
    place_(-9, -9, false, x, y);
    stamp_(GLINT, x, y, 2, 1, 0, true, 16, p.zoom);

    const Hat &hat = HATS[look.hat];
    if (hat.fits) wear_(hat);                  // before the face, which looks out of it

    const Eyes &chosen = EYES[look.eyes];
    int eyes = eyesFor(look.eyes, p.eyes);
    if (chosen.under >= 0) eyes = p.eyes < 0 || p.eyes == SUNGLASSES ? chosen.under : p.eyes;
    place_(p.turn, 9 + p.lookY, true, x, y);
    stamp_(CHEEKS, x, y, 12, 1, p.angle, true, 16, p.zoom);
    place_(p.turn, 2 + p.lookY, true, x, y);
    stamp_(EYES[eyes].rows, x, y, strlen(EYES[eyes].rows[0]) / 2, 3 + EYES[eyes].up, p.angle, true, 14, p.zoom);
    if (chosen.under >= 0) stamp_(chosen.rows, x, y, strlen(chosen.rows[0]) / 2, 3 + chosen.up, p.angle, true, 14, p.zoom);
    if (p.mouthW > 0.5f) mouth_(p);
    if (p.gum > 0.5f) gum_(p);

    int rows = count_(hat.rows, 44);
    if (rows && !hat.fits) {
      float a = (p.hatUpright ? 0 : p.angle) + p.hatAngle;
      place_(0, -RADIUS + hat.overlap, !p.hatUpright, x, y);
      stamp_(hat.rows, x + p.hatX, y + p.hatY, strlen(hat.rows[0]) / 2, rows, a, false, 44, p.zoom);
      if (fabsf(a) < 0.1f && p.hatY > -1) hatShadow_();
    }
  }

  // A hat that goes around the ball: every screen pixel looks up its place on the resting ball, so the hat is
  // squashed, melted and rolled in the same way
  void wear_(const Hat &hat) {
    const Pose &p = *p_;
    const int rows = count_(hat.rows, 44), cols = strlen(hat.rows[0]);
    const float top = -RADIUS + hat.overlap - rows, lift = p.hatY * 0.35f;
    const bool turned = fabsf(sin_) > 0.02f || cos_ < 0;
    const float c = turned ? cos_ : 1, sn = turned ? sin_ : 0;
    for (int y = 0; y < h; y++) {
      const float v = (y - floor - iround(p.y + lift)) / p.sy + RADIUS;
      if (!turned && (v < top - 1 || v > top + rows + 1)) continue;
      const float wide = p.sx * flare_(v < -RADIUS ? -RADIUS : v);
      const int mid = center + rowShift_(y) + iround(p.hatX * 0.35f), reach = (int)((turned ? rows : cols / 2 + 1) * wide) + 1;
      const int from = mid - reach < 0 ? 0 : mid - reach, to = mid + reach < w ? mid + reach : w - 1;
      // Column and row in the drawing, in steps of 1/65536: only additions for each pixel
      const float u = (from - mid) / wide;
      int32_t col = (int32_t)((u * c + v * sn + cols / 2 + 0.5f) * 65536), row = (int32_t)((v * c - u * sn - top + 0.5f) * 65536);
      const int32_t colStep = (int32_t)(c / wide * 65536), rowStep = (int32_t)(-sn / wide * 65536);
      for (int x = from; x <= to; x++, col += colStep, row += rowStep) {
        if (col < 0 || row < 0 || col >> 16 >= cols || row >> 16 >= rows) continue;
        const char letter = hat.rows[row >> 16][col >> 16];
        if (letter != '.') at_(x, y) = ink_(letter);
      }
    }
  }

  void ring_(float radius) {
    const int outer = (int)(radius * radius), inner = radius > 2 ? (int)((radius - 2) * (radius - 2)) : 0;
    for (int y = 0; y < h; y++) {
      const int dy = y - (floor - 27);
      for (int x = 0; x < w; x++) {
        const int d = (x - center) * (x - center) + dy * dy;
        if (d <= outer) at_(x, y) = d > inner ? GREY : GROUND;
      }
    }
  }

  void gum_(const Pose &p) {
    float x, y;
    place_(p.turn, 10 + p.lookY, true, x, y);
    int r = iround(p.gum), cx = iround(x), cy = iround(y) + r / 4;
    for (int dy = -r; dy <= r; dy++)
      for (int dx = -r; dx <= r; dx++) {
        float d = sqrtf(dx * dx + dy * dy);
        if (d > r + 0.4f) continue;
        bool shine = r > 3 && dx + dy * 2 < -r && d < r - 1.5f && d > r - 3.2f;
        plot_(cx + dx, cy + dy, d > r - 0.7f ? RED : shine ? WHITE : PINK);
      }
  }

  void setPalette_(const Look &look, const Pose &p) {
    const Hat &hat = HATS[look.hat];
    uint32_t c = mix(look.color, p.tint, p.tintAmount);
    palette[BACK]       = backColor;
    palette[GROUND]     = groundColor;
    palette[OUTLINE]    = mix(c, 0x1A1238, 0.68f);
    palette[DARK]       = shadow(c);
    palette[BASE]       = c;
    palette[LIGHT]      = mix(c, 0xFFFBE0, 0.42f);   // lights lean warm
    palette[SHINE]      = 0xFFFFFF;
    for (int i = OUTLINE; i <= SHINE; i++)           // a ghost lets some background through
      palette[i] = mix(palette[i], palette[BACK], 0.12f * p.ghost);
    palette[CHEEK]      = mix(c, 0xFF4F7B, 0.50f);
    palette[BLACK]      = 0x15131F;
    palette[WHITE]      = 0xFFFFFF;
    palette[HAT_LINE]   = hat.line;
    palette[HAT_DARK]   = hat.dark;
    palette[HAT_MAIN]   = hat.main;
    palette[HAT_LIGHT]  = hat.light;
    palette[HAT_ACCENT] = hat.accent;
    palette[RED]        = 0xFF4F6D;
    palette[ICE]        = 0x8FD8FF;
    palette[YELLOW]     = 0xFFD54F;
    palette[VIOLET]     = 0xB48CFF;
    palette[GREEN]      = 0x9DBB4A;
    palette[GREY]       = 0x9AA7B3;
    palette[PINK]       = 0xFF9ECF;
    palette[ORANGE]     = 0xF2A03D;
    palette[BROWN]      = 0x8A5530;
    palette[SCARLET]    = 0xFF1830;
    palette[CYAN]       = 0x00D0FF;
  }

  static int count_(const char *const *rows, int maxRows) {
    int n = 0;
    while (n < maxRows && rows[n]) n++;
    return n;
  }

  uint8_t &at_(int x, int y) { return px_[y * w + x]; }

  void plot_(int x, int y, uint8_t ink) {
    if (x >= 0 && x < w && y >= 0 && y < h) at_(x, y) = ink;
  }

  float flare_(float v) const {                 // a melting ball spreads towards the floor
    float k = (v / RADIUS + 1) / 2;
    return 1 + p_->melt * 0.35f * k * k;
  }
  int rowShift_(float y) const {                // sideways shift of one screen row
    const Pose &p = *p_;
    float above = floor + p.y - y;
    return iround(p.x + p.lean * above + (p.ripple ? p.ripple * sinf(y * 0.55f + p.phase) : 0));
  }

  // From a point on the resting ball (relative to its middle) to the screen
  void place_(float u, float v, bool rotate, float &x, float &y) const {
    if (rotate) {
      float r = u * cos_ - v * sin_;
      v = u * sin_ + v * cos_;
      u = r;
    }
    y = floor + p_->y - (RADIUS - v) * p_->sy;
    x = center + rowShift_(y) + u * p_->sx * flare_(v);
  }

  // Half the width of the ball on a screen row, or -1 above and below it
  float halfWidth_(int y, float &v) const {
    const Pose &p = *p_;
    v = (y - floor - iround(p.y)) / p.sy + RADIUS;
    const float r = RADIUS + 0.4f;
    if (v < -r || v > r) return -1;
    float bend = v > 0 ? v * (1 - 0.6f * p.melt) * (1 - 0.9f * p.ghost) : v;   // puddles and ghosts have a flat bottom
    return sqrtf(r * r - bend * bend) * p.sx * flare_(v);
  }

  // The ragged lower edge of a ghost: how far it is cut off in a column
  int hem_(int dx) const { return iround(2.5f + 2.2f * sinf(dx * 0.62f + p_->phase)); }

  void body_() {
    const Pose &p = *p_;

    // Shadow on the floor, smaller when the pet is in the air
    float air = 1 + p.y / 34;
    if (air > 1) air = 1;
    if (air > 0.2f && p.y < 1.5f && p.ghost < 0.5f) {
      float rx = 15 * p.sx * flare_(RADIUS) * air;
      for (int dy = -2; dy <= 2; dy++) {
        int reach = (int)(rx * sqrtf(1 - dy * dy / 5.76f));
        for (int x = -reach; x <= reach; x++) plot_(center + iround(p.x) + x, floor + dy, GROUND);
      }
    }

    float v, vNext, vPrev;
    int prevL = 1, prevR = 0;                               // empty span
    float half = halfWidth_(0, v);
    int mid = center + rowShift_(0);
    for (int y = 0; y < h; y++) {
      float wNext = halfWidth_(y + 1, vNext);
      int midNext = center + rowShift_(y + 1);
      int nl = midNext - (int)wNext, nr = midNext + (int)wNext;
      if (wNext < 0) { nl = 1; nr = 0; }
      if (y == 0) {                                         // the ball may start above the grid
        float wp = halfWidth_(-1, vPrev);
        if (wp >= 0) { prevL = mid - (int)wp; prevR = mid + (int)wp; }
      }
      int l = 1, r = 0;
      if (half >= 0) {
        l = mid - (int)half;
        r = mid + (int)half;
        int row = iround(v) + RADIUS;
        row = row < 0 ? 0 : row > 2 * RADIUS ? 2 * RADIUS : row;
        int32_t step = (int32_t)(65536 / (p.sx * flare_(v)));
        for (int x = l < 0 ? 0 : l; x <= r && x < w; x++) {
          bool clear = false;
          if (p.ghost > 0.3f) {
            int hem = floor + iround(p.y) - hem_(x - mid);
            if (y > hem) continue;
            clear = y == hem || y > floor + iround(p.y) - hem_(x - mid - 1) || y > floor + iround(p.y) - hem_(x - mid + 1);
          }
          bool edge = clear || x == l || x == r || x < prevL || x > prevR || x < nl || x > nr;
          int col = (((x - mid) * step + 32768) >> 16) + RADIUS;
          col = col < 0 ? 0 : col > 2 * RADIUS ? 2 * RADIUS : col;
          at_(x, y) = edge ? (uint8_t)OUTLINE : shade_[row][col];
        }
      }
      prevL = l; prevR = r;
      half = wNext; v = vNext; mid = midNext;
    }
  }

  static int ink_(char c) {
    switch (c) {
      case 'b': return BLACK;
      case 'w': return WHITE;
      case 'o': return HAT_LINE;
      case 'd': return HAT_DARK;
      case 'h': return HAT_MAIN;
      case 'l': return HAT_LIGHT;
      case 'a': return HAT_ACCENT;
      case 'r': return RED;
      case 'i': return ICE;
      case 'y': return YELLOW;
      case 'v': return VIOLET;
      case 'g': return GREEN;
      case 's': return GREY;
      case 'c': return CHEEK;
      case 'p': return PINK;
      case 'u': return ORANGE;
      case 'n': return BROWN;
      case 'e': return SCARLET;
      case 'q': return CYAN;
      default:  return -1;
    }
  }

  // Draws a drawing with its pivot (column, row) at x, y, turned by `angle`
  void stamp_(const char *const *rows, float x, float y, int pivotC, int pivotR, float angle,
              bool onBody, int maxRows = 16, float scale = 1) {
    int rowsN = count_(rows, maxRows), colsN = strlen(rows[0]);
    int cx = iround(x), cy = iround(y);
    if (scale < 0.05f) return;
    bool turned = fabsf(angle) > 0.04f || fabsf(scale - 1) > 0.02f;
    int x0 = cx - pivotC, x1 = x0 + colsN - 1, y0 = cy - pivotR, y1 = y0 + rowsN - 1;
    float c = 1, s = 0;
    if (turned) {
      int reach = (int)((colsN + rowsN) * scale) + 1;
      x0 = cx - reach; x1 = cx + reach; y0 = cy - reach; y1 = cy + reach;
      c = cosf(angle) / scale;
      s = sinf(angle) / scale;
    }
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    const int32_t ci = (int32_t)(c * 65536), si = (int32_t)(s * 65536);
    for (int yy = y0; yy <= y1; yy++)
      for (int xx = x0; xx <= x1; xx++) {
        int dx = xx - cx, dy = yy - cy;
        int col = ((dx * ci + dy * si + 32768) >> 16) + pivotC;
        int row = ((dy * ci - dx * si + 32768) >> 16) + pivotR;
        if (col < 0 || col >= colsN || row < 0 || row >= rowsN) continue;
        int ink = ink_(rows[row][col]);
        if (ink < 0 || (onBody && (at_(xx, yy) < DARK || at_(xx, yy) > WHITE))) continue;
        at_(xx, yy) = ink;
      }
  }

  void mouth_(const Pose &p) {
    float x, y;
    place_(p.turn, 11 + p.lookY, true, x, y);
    int cx = iround(x), cy = iround(y), mw = iround(p.mouthW * p.zoom), mh = iround(p.mouthH * p.zoom);
    if (mh < 1) mh = 1;
    for (int dy = -mh; dy <= mh; dy++)
      for (int dx = -mw; dx <= mw; dx++) {
        float a = dx / (mw + 0.4f), b = dy / (mh + 0.4f);
        int xx = cx + dx, yy = cy + dy;
        if (a * a + b * b > 1 || xx < 0 || xx >= w || yy < 0 || yy >= h) continue;
        if (at_(xx, yy) >= DARK && at_(xx, yy) <= WHITE) at_(xx, yy) = dy > mh / 2 ? RED : BLACK;
      }
  }

  void hatShadow_() {
    for (int x = 0; x < w; x++)
      for (int y = h - 1; y > 0; y--)
        if (at_(x, y - 1) == HAT_LINE) {
          if (at_(x, y) >= BASE && at_(x, y) <= SHINE) at_(x, y) = DARK;
          break;
        }
  }
};

}  // namespace pet_core
