// The speech bubble. It is drawn finer than the pet, so text stays readable. Plain C++, no library.
#pragma once
#include <stdlib.h>
#include <string>
#include <vector>
#include "pet_anim.h"
#include "pet_font.h"

namespace pet_core {

class Bubble {
 public:
  enum : uint8_t { CLEAR, EDGE, PAPER, INK, FACE, INKS };
  static constexpr char RELIEVED_FACE = 1;   // stands for the emoji inside a line
  static constexpr int BUBBLE_LINES = 4, PAD_X = 5, PAD_Y = 3, TAIL = 5, MARGIN = 2;
  static constexpr int MAX_H = BUBBLE_LINES * GLYPH_H + 2 * PAD_Y + TAIL + MARGIN;

  const int w;                       // width of the screen in text pixels
  ~Bubble() { delete[] px_; }
  Bubble(const Bubble &) = delete;
  // `round` keeps the bubble inside a round screen
  Bubble(int width, bool round)
      : w(width), top_(round ? width / 7 : MARGIN), h_(MAX_H - MARGIN + top_), px_(new uint8_t[width * h_]) {
    float r = width / 2.0f, up = r - top_ - 2;
    room_ = round ? (int)(2 * sqrtf(r * r - up * up)) : width - 2 * MARGIN;
  }

  void say(const std::string &text, float now, float seconds) {
    lines_.clear();
    wrap_(decode_(text));
    count_ = 0;
    for (auto &l : lines_) count_ += l.size();
    start_ = now;
    end_ = now + seconds;
    active_ = count_ > 0;
  }
  void stop(float now) {
    if (active_ && end_ > now) end_ = now;
  }

  bool truncated() const { return truncated_; }
  bool visible() const { return active_; }
  // Rows covered while it is open, from the top of the screen
  int height() const { return top_ + (int)lines_.size() * GLYPH_H + 2 * PAD_Y + TAIL; }
  // 0 = closed, 1 = open; the pet uses it to make room
  float openness(float now) const {
    return active_ ? ramp(now, start_, start_ + 0.25f) * (1 - ramp(now, end_, end_ + 0.25f)) : 0;
  }
  const uint8_t *row(int y) const { return y < h_ && active_ ? px_ + y * w : nullptr; }

  // Call once per frame. tailX is where the pet is, in text pixels
  void draw(float now, int tailX) {
    if (!active_) return;
    if (now > end_ + 0.25f) {
      active_ = false;
      return;
    }
    memset(px_, CLEAR, w * h_);
    float open = openness(now);
    if (open < 0.15f) return;

    int textW = 0;
    for (auto &l : lines_) textW = width_(l) > textW ? width_(l) : textW;
    int bw = (int)((textW + 2 * PAD_X) * (0.5f + 0.5f * open)), bh = (int)((lines_.size() * GLYPH_H + 2 * PAD_Y) * open);
    int x0 = (w - bw) / 2, x1 = x0 + bw - 1, y0 = top_, y1 = top_ + bh - 1;
    for (int y = y0; y <= y1; y++)
      for (int x = x0; x <= x1; x++) {
        int cx = x - x0 < x1 - x ? x - x0 : x1 - x, cy = y - y0 < y1 - y ? y - y0 : y1 - y;
        if (cx + cy < 2) continue;                          // rounded corners
        plot_(x, y, cx == 0 || cy == 0 || cx + cy == 2 ? EDGE : PAPER);
      }
    if (tailX < x0 + 8) tailX = x0 + 8;
    if (tailX > x1 - 8) tailX = x1 - 8;
    for (int i = 0; i < TAIL; i++)
      for (int x = -(TAIL - 1 - i); x <= TAIL - 1 - i; x++)
        plot_(tailX + x, y1 + i, abs(x) == TAIL - 1 - i ? EDGE : PAPER);

    if (open < 0.95f) return;
    int left = (int)((now - start_ - 0.2f) * 32);           // letters appear one by one
    int y = y0 + PAD_Y;
    for (auto &l : lines_) {
      int x = (w - width_(l)) / 2;
      for (uint8_t c : l) {
        if (left-- <= 0) return;
        if (c == RELIEVED_FACE) {
          static const char *const ROWS[] = {"..eeeee..", ".efffffe.", "efffffffe", "ekfkfkfke", "efkfffkfe",
                                             "efffffffe", "efkfffkfe", ".efkkkfe.", "..eeeee.."};
          for (int r = 0; r < 9; r++)
            for (int b = 0; b < 9; b++)
              if (ROWS[r][b] != '.') plot_(x + b, y + r, ROWS[r][b] == 'f' ? FACE : INK);
          x += 10;
          continue;
        }
        const Glyph &g = glyph_(c);
        for (int r = 0; r < GLYPH_H; r++)
          for (int b = 0; b < g.w; b++)
            if (g.rows[r] & (0x80 >> b)) plot_(x + b, y + r, INK);
        x += g.w + 1;
      }
      y += GLYPH_H;
    }
  }

  // How long a text should stay up
  static float readingTime(const std::string &text) { return 2.5f + text.size() * 0.07f; }

 private:
  int top_, h_, room_, count_ = 0;
  uint8_t *px_;
  std::vector<std::string> lines_;    // Latin-1
  float start_ = 0, end_ = 0;
  bool active_ = false, truncated_ = false;

  void plot_(int x, int y, uint8_t v) {
    if (x >= 0 && x < w && y >= 0 && y < h_) px_[y * w + x] = v;
  }
  static const Glyph &glyph_(uint8_t c) {
    if (c >= 160) return GLYPHS[95 + c - 160];
    return GLYPHS[c >= 32 && c < 127 ? c - 32 : '?' - 32];
  }
  static int width_(const std::string &l) {
    int n = 0;
    for (uint8_t c : l) n += c == RELIEVED_FACE ? 10 : glyph_(c).w + 1;
    return n ? n - 1 : 0;
  }

  // UTF-8 to Latin-1
  static std::string decode_(const std::string &s) {
    std::string out;
    for (size_t i = 0; i < s.size();) {
      uint8_t c = s[i++];
      if (c < 0x80) {
        out += c;
        continue;
      }
      int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
      uint32_t code = more == 3 ? c & 7 : more == 2 ? c & 15 : c & 31;
      while (more-- > 0 && i < s.size() && (s[i] & 0xC0) == 0x80) code = code << 6 | (s[i++] & 63);
      if (code >= 160 && code < 256) out += (char)code;
      else if (code == 0x2018 || code == 0x2019) out += '\'';
      else if (code == 0x201C || code == 0x201D) out += '"';
      else if (code == 0x2013 || code == 0x2014) out += '-';
      else if (code == 0x2026) out += "...";
      else if (code == 0x153) out += "oe";
      else if (code == 0x1F60C) out += RELIEVED_FACE;
      else if (code != 0xFE0F) out += '?';
    }
    return out;
  }

  void wrap_(const std::string &text) {
    const int room = room_ - 2 * PAD_X;
    std::string line;
    size_t i = 0;
    while (i < text.size()) {
      if (text[i] == ' ' || text[i] == '\n') {
        if (text[i++] == '\n' && !line.empty()) push_(line);
        continue;
      }
      size_t end = text.find_first_of(" \n", i);
      std::string word = text.substr(i, end == std::string::npos ? end : end - i);
      while (word.size() > 1 && width_(word) > room) word.pop_back();     // too long for any line: split it
      std::string longer = line.empty() ? word : line + " " + word;
      if (width_(longer) > room) push_(line), longer = word;
      line = longer;
      i += word.size();
    }
    if (!line.empty()) push_(line);
    truncated_ = lines_.size() > BUBBLE_LINES;
    if (truncated_) {
      lines_.resize(BUBBLE_LINES);
      std::string &last = lines_.back();
      while (!last.empty() && width_(last + "...") > room) last.pop_back();
      last += "...";
    }
  }
  void push_(std::string &line) {
    lines_.push_back(line);
    line.clear();
  }
};

}  // namespace pet_core
