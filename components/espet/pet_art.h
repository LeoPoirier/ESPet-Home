// The pet's drawings and colours. Plain C++ with no library, so it can move to ESPHome as is.
// Edit the hats, eyes and effects here: each letter is one pixel.
#pragma once
#include <stdint.h>
#include <string.h>

namespace pet_core {

enum Ink : uint8_t {
  BACK, GROUND, OUTLINE, DARK, BASE, LIGHT, SHINE, CHEEK, BLACK, WHITE,
  HAT_LINE, HAT_DARK, HAT_MAIN, HAT_LIGHT, HAT_ACCENT,
  RED, ICE, YELLOW, VIOLET, GREEN, GREY, PINK, ORANGE, BROWN,
  SCENE, INKS = SCENE + 10    // the last 10 belong to the background
};

// ---- Drawings: edit these freely ---------------------------------------------------
//   .  see-through    b  black          w  white
//   o  hat outline    d  hat shadow     h  hat colour    l  hat light    a  hat accent
//   r  red    i  ice blue    y  yellow    v  violet    g  sickly green    s  grey    c  cheek
//   p  pink   u  orange      n  brown
// All rows of one drawing must have the same length.

struct Eyes { const char *name; const char *rows[8]; };

const Eyes EYES[] = {
  {"Round", {
    ".bb...........bb.",
    "bwwb.........bwwb",
    "bwbb.........bwbb",
    "bbbb.........bbbb",
    "bbbb.........bbbb",
    "bbbb.........bbbb",
    ".bb...........bb."}},
  {"Sparkly", {
    ".bbbb.......bbbb.",
    "bwwbbb.....bwwbbb",
    "bwwbbb.....bwwbbb",
    "bbbbbb.....bbbbbb",
    "bbbbwb.....bbbbwb",
    "bbbbbb.....bbbbbb",
    ".bbbb.......bbbb."}},
  {"Happy", {
    ".................",
    ".bbb.........bbb.",
    "bbbbb.......bbbbb",
    "bb.bb.......bb.bb",
    "b...b.......b...b"}},
  {"Sleepy", {
    ".................",
    ".................",
    ".................",
    "b...b.......b...b",
    "bb.bb.......bb.bb",
    ".bbb.........bbb."}},
  {"Grumpy", {
    "bb.............bb",
    "bbbb.........bbbb",
    "bbbbb.......bbbbb",
    "bbwbb.......bbwbb",
    "bbbbb.......bbbbb",
    ".bbb.........bbb."}},
  {"Surprised", {
    "..bbb.......bbb..",
    ".bwwwb.....bwwwb.",
    "bwwwwwb...bwwwwwb",
    "bwwbwwb...bwwbwwb",
    "bwwwwwb...bwwwwwb",
    ".bwwwb.....bwwwb.",
    "..bbb.......bbb.."}},
  // From here on: only used by animations, not offered as a choice
  {"Closed", {
    ".................",
    ".................",
    ".................",
    "bbbb.........bbbb",
    ".bb...........bb."}},
  {"Squint", {
    ".................",
    "bb.............bb",
    "..bb.........bb..",
    "...bb.......bb...",
    "..bb.........bb..",
    "bb.............bb"}},
  {"Dizzy", {
    ".................",
    "bb.bb.......bb.bb",
    ".bbb.........bbb.",
    "..b...........b..",
    ".bbb.........bbb.",
    "bb.bb.......bb.bb"}},
  {"Sunglasses", {
    "bbbbbbb...bbbbbbb",
    "bbbbbbbbbbbbbbbbb",
    "bwwbbbb...bwwbbbb",
    "bwbbbbb...bwbbbbb",
    "bbbbbbb...bbbbbbb",
    ".bbbbb.....bbbbb."}},
  {"Huge", {
    ".bbbbb.....bbbbb.",
    "bwwwbbb...bwwwbbb",
    "bwwwbbb...bwwwbbb",
    "bwwbbbb...bwwbbbb",
    "bbbbbbb...bbbbbbb",
    "bbbbbwb...bbbbbwb",
    "bbbbbbb...bbbbbbb",
    ".bbbbb.....bbbbb."}},
};
enum { ROUND_EYES, SPARKLY_EYES, HAPPY_EYES, SLEEPY_EYES, GRUMPY_EYES, SURPRISED_EYES,
       CLOSED_EYES, SQUINT_EYES, DIZZY_EYES, SUNGLASSES, HUGE_EYES };

struct Hat {
  const char *name;
  int overlap;                                  // rows that sit over the top of the ball
  uint32_t line, dark, main, light, accent;
  const char *rows[16];
};

const Hat HATS[] = {
  {"None", 0, 0, 0, 0, 0, 0, {}},
  {"Leaf", 2, 0x1E4D2B, 0x2F8F46, 0x55C15A, 0x9BE57A, 0, {
    "...........oooo",
    ".oooo....oolllo",
    "ollhhoo.olhhhdo",
    "ohhhhhhoohhhdo.",
    ".odhhhdohhhdo..",
    "..oodddohddo...",
    "....ooohooo....",
    "......oho......",
    "......oho......",
    "......odo......"}},
  {"Crown", 4, 0x7A4A12, 0xD98E1F, 0xFFC53D, 0xFFEE9C, 0xE8436B, {
    "........o........",
    "o......olo......o",
    "oo.....oho.....oo",
    "olo...olhho...oho",
    "olho..olhho..ohdo",
    "olhhoolhhhhoohhdo",
    "olhhhhhhahhhhhhdo",
    "olhahhhaaahhhahdo",
    "olhhhhhhahhhhhhdo",
    "odddddddddddddddo",
    ".ooooooooooooooo."}},
  {"Beanie", 6, 0x5A1F33, 0xB23A54, 0xE4576E, 0xFF8E98, 0xD5DCE6, {
    ".........www.........",
    "........wwwww........",
    "........wwwwa........",
    ".........waa.........",
    "......ooooooooo......",
    "....oolllhhhhhdoo....",
    "...olllhhhhhhhhddo...",
    "..ollhhhhhhhhhhhddo..",
    "..olhhhhhhhhhhhhhdo..",
    ".owwawwawwawwawwawwo.",
    ".owwawwawwawwawwawwo.",
    ".owwawwawwawwawwawwo.",
    "..ooooooooooooooooo.."}},
  {"Top hat", 4, 0x1C2030, 0x363D5E, 0x505A88, 0x8A96C8, 0xE8436B, {
    "...ooooooooooooooo...",
    "...ollhhhhhhhhhddo...",
    "...ollhhhhhhhhhddo...",
    "....olhhhhhhhhhdo....",
    "....olhhhhhhhhhdo....",
    "....olhhhhhhhhhdo....",
    "....oaaaaaaaaaaao....",
    "....oaaaaaaaaaaao....",
    ".ooooooooooooooooooo.",
    "olllhhhhhhhhhhhhhdddo",
    "ohhhhhhhhhhhhhhhddddo",
    ".ooooooooooooooooooo."}},
  {"Party", 3, 0x3B2A78, 0x6A4FD0, 0x8E74F5, 0xBBAAFF, 0xFFD54F, {
    ".......w.......",
    ".....wwwww.....",
    "......www......",
    "......olo......",
    ".....olhdo.....",
    ".....oaado.....",
    "....olhaado....",
    "....olhhaao....",
    "...oalhhhddo...",
    "...oaahhhhdo...",
    "..olhaahhhhdo..",
    "..olhhaaahhdo..",
    ".olhhhhhaaadho.",
    ".oddddddddddao.",
    "..ooooooooooo.."}},
  {"Santa", 6, 0x6B1426, 0xB4213A, 0xE8364F, 0xFF7C84, 0xD5DCE6, {
    "........ooooo..........",
    "......oollhhhoo........",
    ".....ollhhhhhhhoo......",
    "....ollhhhhhhhhhhoo....",
    "....olhhhhhhhhhdohho...",
    "...ollhhhhhhhhhhdoddo..",
    "...olhhhhhhhhhhhdoowww.",
    "..ollhhhhhhhhhhhddwwwww",
    "..olhhhhhhhhhhhhhdwwwwa",
    ".owwwwwwwwwwwwwwwwowaa.",
    ".owwawwwwawwwwawwwo....",
    ".owaawaawaawaawaawo....",
    "..oooooooooooooooo....."}},
};

// Small effects
const char *const HEART[]  = {".rr.rr.", "rwrrrrr", "rrrrrrr", ".rrrrr.", "..rrr..", "...r...", nullptr};
const char *const FLAKE[]  = {"i.w.i", ".iwi.", "wwwww", ".iwi.", "i.w.i", nullptr};
const char *const SNOW[]   = {".w.", "wiw", ".w.", nullptr};
const char *const BIG_Z[]  = {"wwwww", "...w.", "..w..", ".w...", "wwwww", nullptr};
const char *const TINY_Z[] = {"sss", ".s.", "sss", nullptr};
const char *const BANG[]   = {"yyy", "yyy", "yyy", "yyy", ".y.", "...", "yyy", "yyy", nullptr};
const char *const PUFF[]   = {"..ss...", ".swwss.", "swwwwws", "sswwsss", ".ss.ss.", nullptr};
const char *const FUMES[]  = {".gg.", "gg..", "gg..", ".gg.", "..gg", "..gg", ".gg.", nullptr};
const char *const NOTE[]   = {"..yyy", "..y.y", "..y..", "..y..", "yyy..", "yyy..", nullptr};
const char *const DROP[]   = {".i.", "iwi", "iii", ".i.", nullptr};
const char *const STAR[]   = {"..y..", "yywyy", ".yyy.", ".y.y.", nullptr};

const char *const SUN[] = {
  ".....y.....", ".y.......y.", "...uuuuu...", "..uyyyyyu..", "..uywyyyu..", "y.uyyyyyu.y",
  "..uyyyyyu..", "..uyyyyyu..", "...uuuuu...", ".y.......y.", ".....y.....", nullptr};
const char *const SUN2[] = {
  "...y...y...", "...........", "y..uuuuu..y", "..uyyyyyu..", "..uywyyyu..", "..uyyyyyu..",
  "..uyyyyyu..", "..uyyyyyu..", "y..uuuuu..y", "...........", "...y...y...", nullptr};
const char *const BUBBLE[] = {".iii.", "iw..i", "i...i", "i...i", ".iii.", nullptr};
const char *const SUDS[]   = {".i.", "i.i", ".i.", nullptr};
const char *const BIN_SIGN[] = {
  "nnnnnnnnnnnnnnn", "nwwwwwwwwwwwwwn", "nwwwwwgggwwwwwn", "nwwgggggggggwwn", "nwwwwwwwwwwwwwn",
  "nwwwgggggggwwwn", "nwwwgwgwgwgwwwn", "nwwwgwgwgwgwwwn", "nwwwgwgwgwgwwwn", "nwwwgwgwgwgwwwn",
  "nwwwwgggggwwwwn", "nwwwwwwwwwwwwwn", "nnnnnnnnnnnnnnn", "......nnn......", "......nnn......", nullptr};
const char *const SIGN_POST[] = {"nnn", "nnn", "nnn", "nnn", "nnn", "nnn", "nnn", "nnn", "nnn",
  "nnn", "nnn", "nnn", "nnn", "nnn", nullptr};
const char *const BELL[] = {
  "....u....", "...uyu...", "..uywyu..", "..uywyu..", "..uyyyu..", ".uyyyyyu.", "uyyyyyyyu", "uuuuuuuuu", "....n....", nullptr};
const char *const UMBRELLA[] = {
  "...................w...................",
  "................wrwrwrw................",
  "..........wwrrrwwwrrrwwwrrrww..........",
  "......wwwrrrrwwwwrrrrrwwwwrrrrwww......",
  "...wwwwrrrrrwwwwrrrrrrrwwwwrrrrrwwww...",
  ".wwwwrrrrrrwwwwwrrrrrrrwwwwwrrrrrrwwww.",
  "wwwwwrrrrrwwwwwwrrrrrrrwwwwwwrrrrrwwwww",
  "ww..wrr...wwww...rrrrr...wwww...rrw..ww",
  nullptr};
const char *const QUESTION[] = {".yyy.", "yy.yy", "...yy", "..yy.", "..y..", ".....", "..y..", nullptr};
const char *const FLY[]  = {"ii...ii", ".ii.ii.", "..sss..", ".rsssr.", "..sss..", nullptr};
const char *const FLY2[] = {".......", ".......", "iisssii", "irsssri", "..sss..", nullptr};
const char *const COOKIE[] = {
  "..uuuuu..", ".uuuunuu.", "uunuuuuuu", "uuuuuuunu", "uuuunuuuu", "unuuuuuuu", "uuuuuunuu", ".uunuuuu.", "..uuuuu..", nullptr};
const char *const COOKIE2[] = {
  "...uuuu..", "...uunuu.", "..uuuuuuu", "...uuuunu", "..uunuuuu", "...uuuuuu", "..uuuunuu", "..nuuuuu.", "..uuuuu..", nullptr};
const char *const COOKIE3[] = {
  "......u..", "......uu.", ".....uuuu", "......unu", ".....uuuu", "......uuu", ".....unuu", ".....uuu.", ".....uu..", nullptr};
const char *const HIC[] = {"w.........", "w....w....", "ww.....ww.", "w.w..w.w..", "w.w..w.ww.", nullptr};
const char *const GUM[] = {
  "...pp.....p...", ".pppppp.pppp..", "pppppppppppppp", ".pppppppppppp.", "ppppppppppppp.", ".ppppppppppppp", "..ppp.pppp.pp.", "...p....p.....", nullptr};
const char *const MIRROR_BALL[] = {
  "....s....", "....s....", "..iwsis..", ".wsiwsiw.", "siwsiwsiw", "wsiwsiwsi", "iwsiwsiws", "siwsiwsiw", ".siwsiws.", "..wsiws..", nullptr};
const char *const CAKE[] = {
  "........i........", "........w........", "........i........", "........w........",
  "..ppppppppppppp..", ".ppppwppppppwppp.", ".ppwppppwpppppwp.", ".pnppnnppnnpppnp.", ".nnnnnnnnnnnnnnn.",
  ".wwwwwwwwwwwwwww.", ".nnnnnnnnnnnnnnn.", ".nnnnnnnnnnnnnnn.", "sssssssssssssssss", nullptr};
const char *const FLAME[]  = {".u.", "uyu", "uwu", ".u.", nullptr};
const char *const FLAME2[] = {"u..", ".uu", "uyu", ".u.", nullptr};
const char *const ZIG[]    = {"y..", ".y.", "y..", ".y.", nullptr};

struct Color { const char *name; uint32_t rgb; };

const Color COLORS[] = {
  {"Mint", 0x74DDB0}, {"Sky", 0x5FB8F5}, {"Lilac", 0xB59BFF}, {"Pink", 0xFF9CC4},
  {"Coral", 0xFF7F66}, {"Sun", 0xFFC94D}, {"Snow", 0xE4EBF2}, {"Night", 0x5A679E},
};

enum { PARTY_HAT = 5, SANTA_HAT };
constexpr int EYES_COUNT   = CLOSED_EYES;     // the ones you can choose
constexpr int HATS_COUNT   = sizeof HATS / sizeof *HATS;
constexpr int COLORS_COUNT = sizeof COLORS / sizeof *COLORS;

// ---- Rendering ---------------------------------------------------------------------

struct Look {
  uint32_t color = COLORS[0].rgb;   // any 0xRRGGBB, all the shades are worked out from it
  int eyes = 0;
  int hat = 0;
};

// Moves colour a towards colour b; amount from 0 to 1
inline uint32_t mix(uint32_t a, uint32_t b, float amount) {
  uint32_t out = 0;
  for (int shift = 0; shift <= 16; shift += 8) {
    int ca = (a >> shift) & 255, cb = (b >> shift) & 255;
    out |= (uint32_t)(ca + (cb - ca) * amount + 0.5f) << shift;
  }
  return out;
}

// Darker, and slightly less green than the rest so shadows stay colourful, not grey
inline uint32_t shadow(uint32_t c) {
  uint32_t r = (c >> 16 & 255) * 82 / 100, g = (c >> 8 & 255) * 70 / 100, b = (c & 255) * 86 / 100;
  return r << 16 | g << 8 | b;
}

}  // namespace pet_core
