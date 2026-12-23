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

struct Eyes {
  const char *name;
  const char *rows[8];
  bool worn = false;            // glasses and the like: animations don't change them
};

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
  {"Hearts", {
    ".rr.rr.....rr.rr.",
    "rwrrrrr...rwrrrrr",
    "rrrrrrr...rrrrrrr",
    ".rrrrr.....rrrrr.",
    "..rrr.......rrr..",
    "...r.........r..."}},
  {"Stars", {
    "...y.........y...",
    "...y.........y...",
    "yyywyyy...yyywyyy",
    ".yyyyy.....yyyyy.",
    ".yyyyy.....yyyyy.",
    ".yy.yy.....yy.yy."}},
  {"Dots", {
    ".................",
    ".................",
    ".bb...........bb.",
    "bbbb.........bbbb",
    "bbbb.........bbbb",
    ".bb...........bb."}},
  {"Cat", {
    ".yyyy.......yyyy.",
    "yyybyy.....yyybyy",
    "yybbyy.....yybbyy",
    "yybbyy.....yybbyy",
    "yybbyy.....yybbyy",
    "yybbyy.....yybbyy",
    ".yyyy.......yyyy."}},
  {"Button", {
    ".bbbb.......bbbb.",
    "bnnnnb.....bnnnnb",
    "bnbnbn.....bnbnbn",
    "bnnnnb.....bnnnnb",
    "bnbnbb.....bnbnbb",
    "bnnnnb.....bnnnnb",
    ".bbbb.......bbbb."}},
  {"Crosses", {
    "bb...bb...bb...bb",
    ".bb.bb.....bb.bb.",
    "..bbb.......bbb..",
    "..bbb.......bbb..",
    ".bb.bb.....bb.bb.",
    "bb...bb...bb...bb"}},
  {"Wink", {
    ".................",
    ".bb..............",
    "bwwb.............",
    "bwbb.........bbb.",
    "bbbb........bb.bb",
    "bbbb........b...b",
    ".bb.............."}},
  {"Money", {
    "...g.........g...",
    ".ggggg.....ggggg.",
    "gg.g......gg.g...",
    ".ggggg.....ggggg.",
    "...g.gg......g.gg",
    ".ggggg.....ggggg.",
    "...g.........g..."}},
  {"Googly", {
    ".wwwww.....wwwww.",
    "wwwwwww...wwwwwww",
    "wbbwwww...wwwwwww",
    "wbbwwww...wwwwbbw",
    "wwwwwww...wwwwbbw",
    "wwwwwww...wwwwwww",
    ".wwwww.....wwwww."}},
  {"Hypno", {
    ".bbbbb.....bbbbb.",
    "bwwwwwb...bwwwwwb",
    "bwbbbwb...bwbbbwb",
    "bwbwbwb...bwbwbwb",
    "bwbwwwb...bwbwwwb",
    "bwbbbbb...bwbbbbb",
    ".bwwww.....bwwww."}},
  {"Anime", {
    ".bbbbb.....bbbbb.",
    "bbbbbbb...bbbbbbb",
    "bwwvvbb...bwwvvbb",
    "bwwvvvb...bwwvvvb",
    "bvvvvvb...bvvvvvb",
    "bvvpwpb...bvvpwpb",
    ".vppppv....vppppv",
    "..bbb.......bbb.."}},
  {"Cyclops", {
    "......bbbbb......",
    ".....bwwwwwb.....",
    "....bwwiiiwwb....",
    "....bwibwbiwb....",
    "....bwibbbiwb....",
    "....bwwiiiwwb....",
    ".....bwwwwwb.....",
    "......bbbbb......"}},
  {"Red ninja", {
    ".bbbbb.....bbbbb.",
    "brrrrrb...brrrrrb",
    "brrbrrb...brrbrrb",
    "brbrbrb...brbrbrb",
    "brrrrrb...brrrrrb",
    "brrbrrb...brrbrrb",
    ".bbbbb.....bbbbb."}},
  {"Ghost", {
    ".wwww.......wwww.",
    "wwwwww.....wwwwww",
    "wwwvvw.....wwwvvw",
    "wwwvvw.....wwwvvw",
    "wwwwww.....wwwwww",
    ".wwww.......wwww."}},
  {"Tired", {
    ".................",
    ".................",
    "bbbbbb.....bbbbbb",
    "wwbbww.....wwbbww",
    ".bbbb.......bbbb.",
    ".vvvv.......vvvv.",
    "..vv.........vv.."}},
  {"Glasses", {
    "bbbbbbb...bbbbbbb",
    "bwwwwwbbbbbwwwwwb",
    "bwbbwwb...bwbbwwb",
    "bwbbwwb...bwbbwwb",
    "bwwwwwb...bwwwwwb",
    "bbbbbbb...bbbbbbb"}, true},
  {"Cool", {
    "bbbbbbbbbbbbbbbbb",
    "bbbbbbbbbbbbbbbbb",
    ".bwbwbbb.bwbwbbb.",
    ".bbwbwbb.bbwbwbb.",
    "..bbbbb...bbbbb..",
    "...bbb.....bbb..."}, true},
  {"3D glasses", {
    "wwwwwwwwwwwwwwwww",
    "wrrrrrrwwwiiiiiiw",
    "wrrwwrrw.wiiwwiiw",
    "wrrrrrrw.wiiiiiiw",
    "wrrrrrrw.wiiiiiiw",
    "wwwwwwww.wwwwwwww"}, true},
  {"Eye patch", {
    "b...............b",
    ".bbbbbbb.........",
    "..bbbbbb.....bb..",
    "..bbbbbb....bwwb.",
    "..bbbbbb....bwbb.",
    "...bbbb.....bbbb.",
    "....bb......bbbb.",
    ".............bb.."}, true},
  {"Robot", {
    "bbbbbbbbbbbbbbbbb",
    "bbbbbbbbbbbbbbbbb",
    "bbiiibbbbbbbiiibb",
    "bbiwibbbbbbbiwibb",
    "bbiiibbbbbbbiiibb",
    "bbbbbbbbbbbbbbbbb",
    "bbbbbbbbbbbbbbbbb"}, true},
  {"Visor", {
    "sssssssssssssssss",
    "sbbbbbbbbbbbbbbbs",
    "sbbbrrrrrrwwrrbbs",
    "sbbbbbbbbbbbbbbbs",
    "sssssssssssssssss"}, true},
  {"Monocle", {
    "...........yyyyy.",
    "..........ywwwwwy",
    ".bb.......yiwwbby",
    "bwwb......ywwwbby",
    "bwbb......ywwwbby",
    "bbbb.......yyyyy.",
    "bbbb...........y.",
    ".bb............y."}, true},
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
  {"Cyclops, closed", {
    ".................",
    ".................",
    ".................",
    "....b.......b....",
    "....bb.....bb....",
    ".....bbbbbbb....."}},
};
enum { ROUND_EYES, SPARKLY_EYES, HAPPY_EYES, SLEEPY_EYES, GRUMPY_EYES, SURPRISED_EYES,
       CYCLOPS_LOOK = SURPRISED_EYES + 12, CLOSED_EYES = SURPRISED_EYES + 23, SQUINT_EYES, DIZZY_EYES, SUNGLASSES, HUGE_EYES, CYCLOPS_CLOSED };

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
  {"Plumber", 5, 0x5E0F1A, 0xB01E30, 0xE8364F, 0xFF7C84, 0xFFFFFF, {
    "..........ooooooo..........",
    ".......ooollhhhddooo.......",
    "......ollhhhhhhhhhddo......",
    ".....ollhhhhwwwhhhhddo.....",
    "....ollhhhhwrrrwhhhhddo....",
    "...ollhhhhhwwrwwhhhhhddo...",
    "...ollhhhhhwwrwwhhhhhddo...",
    "...ollhhhhhhwwwhhhhhhddo...",
    "..ollhhhhhhhhhhhhhhhhhddo..",
    "...ohlllhhhhhhhhhhhhhddddo.",
    "...ohhhhhhhhhhhhhhhhhddddo.",
    "....ooooooooooooooooooooo.."}},
  {"Forest hero", 6, 0x173F22, 0x2C7A3A, 0x4FB04E, 0x93DE78, 0xE8C860, {
    "..........ooooooooooo..........",
    "........oollhhhhhhhddooo.......",
    "......oollhhhhhhhhhhhhddooo....",
    ".....ollhhhhhhhhhhhhhhhhhddoo..",
    "....ollhhhhhhhhhhhhhhhhhhhhddo.",
    "...ollhhhhhhhhhhhhhhhhhohddoo..",
    "...ollhhhhhhhhhhhhhhhhhoohhddo.",
    "..ollhhhhhhhhhhhhhhhhho..oddo..",
    ".ollhhhhhhhhhhhhhhhhhhho..oddo.",
    "ollhhhhhhhhhhhhhhhhhhhhho.oddo.",
    "onnnnnnnnnnnnnnnnnnnnnnno..oddo",
    "onnnnnnnnnnnnnnnnnnnnnnno...oo.",
    ".ooooooooooooooooooooooo......."}},
  {"Mystery block", 2, 0x5A3208, 0xC47818, 0xF5B02E, 0xFFE08A, 0, {
    ".ooooooooooooooo.",
    "olllllllllllllldo",
    "olhhhhhhhhhhhhhdo",
    "olhdhhhhhhhhhdhdo",
    "olhhhhwwwhhhhhhdo",
    "olhhhwwwwwhhhhhdo",
    "olhhhwwhwwhhhhhdo",
    "olhhhhhwwwhhhhhdo",
    "olhhhhhwwhhhhhhdo",
    "olhhhhhhhhhhhhhdo",
    "olhhhhhwwhhhhhhdo",
    "olhhhhhhhhhhhhhdo",
    "olhdhhhhhhhhhdhdo",
    "olhhhhhhhhhhhhhdo",
    "odddddddddddddddo",
    ".ooooooooooooooo."}},
  {"Mushroom", 2, 0x5E0F1A, 0xB01E30, 0xE8364F, 0xFF7C84, 0xFFFFFF, {
    ".......ooooohooooo.......",
    ".....oolhhhwwwhhhdoo.....",
    "...oolhhhhwwwwwhhhhdoo...",
    "..olhhhhhwwwwwwwhhhhhdo..",
    "..olhhhhhhwwwwwhhhhhhdo..",
    ".olwwwwhhhhwwwhhhhwwwwdo.",
    ".olwwwwhhhhhhhhhhhwwwwdo.",
    "olhwwwwhhhhhhhhhhhwwwwhdo",
    ".olhhhhhhhhhhhhhhhhhhhdo.",
    "..ooodddddddddddddddooo..",
    ".....ooowwbwwwbwwooo.....",
    ".......owwbwwwbwwo.......",
    ".......owwwwwwwwwo.......",
    "........ooooooooo........"}},
  {"Invader", 0, 0, 0, 0x6BE06B, 0, 0, {
    "..h.....h..",
    "...h...h...",
    "..hhhhhhh..",
    ".hh.hhh.hh.",
    "hhhhhhhhhhh",
    "h.hhhhhhh.h",
    "h.h.....h.h",
    "...hh.hh..."}},
  {"Green gem", -1, 0x1E6E2A, 0x2FA03C, 0x5BDC4E, 0xC0FF9A, 0, {
    ".....h.....",
    ".....h.....",
    "....lhh....",
    "...llhhh...",
    "...llhhh...",
    "..lllhhhh..",
    ".llllhhhhh.",
    "llllldddddd",
    ".hhhhddddd.",
    "..hhhdddd..",
    "...hhddd...",
    "...hhddd...",
    "....hdd....",
    ".....d.....",
    ".....d....."}},
  {"Super hair", 5, 0x8A5A00, 0xE8A818, 0xFFD93B, 0xFFF6B0, 0, {
    ".............oho.........",
    "........o...ohhho........",
    ".......olo.olldddoo......",
    ".......oloollhhhdddo.....",
    "......olllhhhhdhdddo.....",
    "....oolllhhhhhdhhdddo....",
    "...olllhhhdhhhdhhhdddoo..",
    "...olllhhhdhhhdhhhdhdddo.",
    "..olllhhhdhhhhdhhhdhdddo.",
    "..olllhhhdhhhhdhhhdhhdddo",
    ".olllhhhhdhhhhdhhdhhhdddo",
    "olllhhhhdhhhhhdhhdhhhhddd",
    "olllhhhhdhhhhhhhhdhhhhddd",
    "olllhhhhhhhhhhhhhhhhhhddd",
    ".oooooooooooooooooooooooo"}},
  {"Wizard", 3, 0x1C1A4A, 0x2F3488, 0x4A55C8, 0x8E9BFF, 0xFFD54F, {
    "..............oooho..........",
    ".............olldodo.........",
    ".............ohhhoo..........",
    "............ollhddo..........",
    "...........oylhhhddo.........",
    "..........oyyyhhhhddo........",
    ".........ollyhhhhhhddo.......",
    "......ooollhhhhhhyhhddo......",
    ".....ollhhyhhhhhhhhhhddo.....",
    ".....ollhhhhhhhhhhhhhddo.....",
    "..ooolaaaaaaaaaaaaaaaaadooo..",
    ".ollhhhhhhhhhhhhhhhhhhhhhddo.",
    "ollhhhhhhhhhhhhhhhhhhhhhhhddo",
    ".ollhhhhhhhhhhhhhhhhhhhhhddo.",
    "..ooooooooooooooooooooooooo.."}},
  {"Witch", 3, 0x14101E, 0x2A2238, 0x43395A, 0x75689A, 0, {
    "..................oohhho.......",
    "..............oooohhoooo.......",
    ".............ollhhhhhhddo......",
    "............ollhhhddoooo.......",
    "...........ollhhhhhddo.........",
    "..........ollhhhhhhhddo........",
    "........oollhhhhhhhhhddo.......",
    ".......ollhhhhhhhhhhhddo.......",
    "......ollhhhhhhhhhhhhhddo......",
    "......ollhhhhhyyyyhhhhddo......",
    "..ooooovvvvvvvybbyvvvvvvooooo..",
    ".ollhhhhhhhhhhyyyyhhhhhhhhhddo.",
    "ollhhhhhhhhhhhhhhhhhhhhhhhhhddo",
    ".ollhhhhhhhhhhhhhhhhhhhhhhhddo.",
    "..ooooooooooooooooooooooooooo.."}},
  {"Fez", 3, 0x4A0E18, 0x96202E, 0xC8323F, 0xF07078, 0, {
    "........bbb......",
    "...oooooboobby...",
    "..ollhhhhhhhdyo..",
    "..ollhhhhhhhdyo..",
    ".ollhhhhhhhhhdyo.",
    ".ollhhhhhhhhhdyo.",
    ".ollhhhhhhhhhdyo.",
    "ollhhhhhhhhhhhddo",
    "ollhhhhhhhhhhhddo",
    "ollhhhhhhhhhhhddo",
    "ollhhhhhhhhhhhddo",
    ".ooooooooooooooo."}},
  {"Straw hat", 4, 0x7A4E12, 0xD9A23A, 0xF5CE64, 0xFFEDA8, 0, {
    "...............ooooooo...............",
    ".............oolllhdddoo.............",
    "...........oolllhhhhhdddoo...........",
    "..........olllhhhhhhhhhdddo..........",
    "..........olllhhhhhhhhhdddo..........",
    ".........olllhhhhhhhhhhhdddo.........",
    ".........olllhhhhhhhhhhhdddo.........",
    "........orrrrrrrrrrrrrrrrrrro........",
    "........orrrrrrrrrrrrrrrrrrro........",
    "...ooooolllhhhhhhhhhhhhhhhdddooooo...",
    ".oolllhhhhhhhhhhhhhhhhhhhhhhhhhdddoo.",
    "ollldhhhhdhhhhdhhhhdhhhhdhhhhdhhhdddo",
    ".oolllhhhhhhhhhhhhhhhhhhhhhhhhhdddoo.",
    "...ooooolllhhhhhhhhhhhhhhhdddooooo...",
    "........ooooooooooooooooooooo........"}},
  {"Galaxy buns", 9, 0x2A170E, 0x4A2C1A, 0x6E4428, 0xA87448, 0, {
    "...............ooooohooooo...............",
    ".............oohhhhhhhhhhhoo.............",
    "...........oohhhhhhhhhhhhhhhoo...........",
    "..........ohhhhhhhhhhhhhhhhhhho..........",
    "...oooo..ohhhhhhhhhhhhhhhhhhhhho.oooo....",
    "..ohhhho..ooooooooooooooooooooo.ohhhhoo..",
    ".ohhhhhho.......................ohhhhhho.",
    "ohhhdhhhho.....................ohhhhdhhho",
    "hhdddddhho.....................ohhdddddhh",
    "hhdllldhho.....................ohhdllldhh",
    "hhdllldhho.....................ohhdllldhh",
    "ohdddddhho.....................ohhdddddho",
    ".ohhdhhho.......................ohhhdhho.",
    "..ohhhho........................ohhhhoo..",
    "...oooo..........................oooo...."}},
  {"Detective", 4, 0x3A2A18, 0x8A6A44, 0xC09A68, 0xE4C898, 0xE84F5A, {
    "............aaaaraaaa............",
    "..........ooaaaaraaaaoo..........",
    ".........olllhhhhhhhdddo.........",
    "........nlllnhhhnhhhndddn........",
    ".......onllhnhhhnhhhnhddno.......",
    "......olnlhhnhhhnhhhnhhdndo......",
    "......onnnnnnnnnnnnnnnnnnno......",
    "......olnlhhnhhhnhhhnhhdndo......",
    ".....ollnhhhnhhhnhhhnhhhnddo.....",
    "..ooooolnlhhnhhhnhhhnhhdndooooo..",
    "oolllhhhhhhhhhhhhhhhhhhhhhhhdddoo",
    "lllhhhhhhhhhhhhhhhhhhhhhhhhhhhddd",
    "oolllhhhhooooooooooooooohhhhdddoo",
    "..ooooooo...............ooooooo.."}},
  {"Adventurer", 4, 0x2E1C10, 0x6A4526, 0x94663A, 0xC29560, 0x2E1C10, {
    "............ooooooooo............",
    "..........oolllhhhdddoo..........",
    ".........olllhhhhhhhdddo.........",
    "........olllhhhhhhhhhdddo........",
    ".......olllhhhhhhhhhhhdddo.......",
    ".......olllhhhhhhhhhhhdddo.......",
    "......olaaaaaaaaaaaaaaaaado......",
    "...oooooaaaaaaaaaaaaaaaaaooooo...",
    "..olllhhhhhhhhhhhhhhhhhhhhhdddo..",
    "..olllhhhhhhhhhhhhhhhhhhhhhdddo..",
    "...oodddddddddddddddddddddddoo...",
    ".....ooooooooooooooooooooooo....."}},
  {"Dark helmet", 7, 0x08080E, 0x181824, 0x2E2E40, 0x62627E, 0, {
    "...........o...........",
    ".......ooodddooo.......",
    ".....oolllddddddoo.....",
    "....olllhhdddhhdddo....",
    "...olllhhhdddhhhdddo...",
    "..olllhhhhdddhhhhdddo..",
    "..olllhhhhdddhhhhdddo..",
    ".olllhhhhhhhhhhhhhdddo.",
    ".ollbsssssssssssssbddo.",
    ".ollbbbwbbbbbbbbbbbddo.",
    ".ollbbwbbbbbbbbbbbbddo.",
    ".ollbbbbbbbbbbbbbbbddo.",
    ".ollbbbbbbbbbbbbbbbddo.",
    ".olllhhhhhhhhhhhhhdddo.",
    "..ooooooooooooooooooo.."}},
  {"Astronaut", 6, 0x3A4658, 0xA8B4C6, 0xF0F4FA, 0xFFFFFF, 0xE8364F, {
    "...........ooooooo...........",
    ".........oolllhdddoo.........",
    ".......oolllhhhhhdddoo.......",
    "......olllhhhhhhhhhdddo......",
    ".....olllhhhhhhhhhhhdddo.....",
    "....olllyyyyyyyyyyyyydddo....",
    "....ollyyyyywwyyyyyyyyddo....",
    "..oolllyyyywwyyyyyyyyydddoo..",
    ".oaaallyyywwyyyyyyyyyyddaaao.",
    ".oaaallyywwyyyyyyyyyyyddaaao.",
    ".oaaallyyyyyyyyyyyyyyyddaaao.",
    ".oaaalluuuuuuuuuuuuuuuddaaao.",
    ".oaaallluuuuuuuuuuuuudddaaao.",
    "..ooooooooooooooooooooooooo.."}},
  {"Pirate", 4, 0x0E0E16, 0x20202E, 0x34344A, 0x6A6A88, 0, {
    "............ooooooooo............",
    "..........oolllhhhdddoo..........",
    ".........olllhhhhhhhdddo.........",
    "........olllwwwwwwwhhdddo........",
    ".......olllhwbbwbbwhhhdddo.......",
    "......olllhhwbbwbbwhhhhdddo......",
    "......olllhhhwwwwwhhhhhdddo......",
    "......olllhhhwbwbwhhhhhdddo......",
    "...ooolllhhhhhhhhhhhhhhhdddooo...",
    "..olllyyyyyyyyyyyyyyyyyyyyydddo..",
    ".olllhhhhhhhhhhhhhhhhhhhhhhhdddo.",
    "..oolllhhhhhhhhhhhhhhhhhhhdddoo..",
    "....ooooooooooooooooooooooooo...."}},
  {"Cowboy", 3, 0x3A2010, 0x8A5426, 0xB87838, 0xE4AC6C, 0x5A2A14, {
    "...........oooo.......oooo...........",
    ".........oolllhoo...oohdddoo.........",
    "........olllhhhhho.ohhhhhdddo........",
    "........olllhhhhhooohhhhhdddo........",
    "ooo....olllhhhhhhyhhhhhhhhdddo...oooo",
    "lllo...ohhhhhhhhhyhhhhhhhhhhho..ohddd",
    "lllho..ohhhhhhhhhhhhhhhhhhhhho..ohddd",
    "ollloooooaaaaaaaaaaaaaaaaaaaooooodddo",
    "olllhhhhhhhhhhhhhhhhhhhhhhhhhhhhhdddo",
    ".olllhhhhhhhhhhhhhhhhhhhhhhhhhhhdddo.",
    "..oolllhhhhhhhhhhhhhhhhhhhhhhhdddoo..",
    "....ooooooooooooooooooooooooooooo...."}},
  {"Viking", 5, 0x3A3E48, 0x767E8E, 0xA8B2C2, 0xE0E8F2, 0xD9A23A, {
    ".ww...............................ww.",
    "..wwo.............o.............oww..",
    "..wwwo........oooaaaooo........owww..",
    "...wwwo.....oolllaaadddoo.....owww...",
    "...wwwwo...olllhhaaahhdddo...owwww...",
    "....wwwwwwolllhhhaaahhhdddowwwwww....",
    ".....wwwwwlllhhhhaaahhhhdddwwwww.....",
    "......wwwwlllhhhhaaahhhhdddwwww......",
    "........olllhhhhhaaahhhhhdddo........",
    "........olllhhhhhaaahhhhhdddo........",
    "........olllhhhhhaaahhhhhdddo........",
    ".......oaaaaaaaaaaaaaaaaaaaaao.......",
    "........aaaaaaaaaaaaaaaaaaaaa........",
    ".........ooooooooooooooooooo........."}},
  {"Chef", 3, 0x8A94A6, 0xC8D2E0, 0xFFFFFF, 0xFFFFFF, 0, {
    "......o..ooohooo..o......",
    "...ooohoohhhhhhhoohooo...",
    "..ohhhhhhhhhhhhhhhhhhho..",
    ".ohhhhhhhhhhhhhhhhhhhhho.",
    ".ohhhhhhhhhhhhhhhhhhhhho.",
    ".ohhhhhhhhhhhhhhhhhhhhho.",
    "ohhhhhhhhhhhhhhhhhhhhhhho",
    ".ohhhhhhhhhhdhhhhhhhhhho.",
    ".ohhhhhhdhhhdhhhdhhhhhho.",
    ".ohhhhhhdhhhdhhhdhhhhhho.",
    "..ohhhhhdhhhdhhhdhhhhho..",
    "...odddddddddddddddddo...",
    "...ohhhhhhhhhhhhhhhddo...",
    "...ohhhhhhhhhhhhhhhddo...",
    "....ooooooooooooooooo...."}},
  {"Sombrero", 3, 0x6A3A10, 0xC48830, 0xEBB552, 0xFFE09A, 0xE8364F, {
    "................ooooo................",
    "..............oolldddoo..............",
    ".............olllhhhdddo.............",
    "............olllhhhhhdddo............",
    "............olllhhhhhdddo............",
    "...........olllhhhhhhhdddo...........",
    "...........olllhhhhhhhdddo...........",
    "...........olllhhhhhhhdddo...........",
    "..........oaaaaaaaaaaaaaaao..........",
    "......oooooaaaaaaaaaaaaaaaooooo......",
    "..oooolllhhhhhhhhhhhhhhhhhhhdddoooo..",
    ".olllhhhhhhhhhhhhhhhhhhhhhhhhhhhdddo.",
    "ollrrhhgghhyyhhiihhrrhhgghhyyhhiidddo",
    ".olllhhhhhhhhhhhhhhhhhhhhhhhhhhhdddo.",
    "..oooolllhhhhhhhhhhhhhhhhhhhdddoooo..",
    "......ooooooooooooooooooooooooo......"}},
  {"Graduate", 4, 0x0E0E18, 0x1E2032, 0x30344E, 0x50567A, 0, {
    ".........oooohhhoooo.........",
    ".....oooohhhhhhhhhhhoooo.....",
    ".oooohhhhhhhhhhhhhhhhhhhoooo.",
    "ohhhhhhhhhhhhhyyyyyyhhhhhhhho",
    ".oooohhhhhhhhhhhhhhhyyyyyyoo.",
    ".....oooohhhhhhhhhhhoooo.y...",
    ".....odddddddddddddddddo.y...",
    ".....odddddddddddddddddo.y...",
    ".....odddddddddddddddddo.y...",
    ".....odddddddddddddddddoyyy..",
    "......ooooooooooooooooo.yyy..",
    "........................yyy.."}},
  {"Propeller", 4, 0x2A2A44, 0x4A6AD8, 0xFF4F6D, 0xFFD54F, 0, {
    "....rrrrrrrryiiiiiiii....",
    "....rrrrrrrryiiiiiiii....",
    "............b............",
    "........ooooboooo........",
    "......ooyyyyyiiiioo......",
    ".....orryyyyyiiiiivo.....",
    "....orrryyyyyiiiiivvo....",
    "...orrrryyyyyiiiiivvvo...",
    "...orrrryyyyyiiiiivvvo...",
    "...orrrryyyyyiiiiivvvo...",
    "..orrrrryyyyyiiiiivvvvo..",
    "..odddddddddddddddddddo..",
    "...ooooooooooooooooooo..."}},
  {"Bunny ears", 3, 0x8C8CA4, 0xD8D8E8, 0xFFFFFF, 0xFFFFFF, 0, {
    ".....oho.........oho.....",
    "....ohhho.......ohhho....",
    "...ohhhhho.....ohhhhho...",
    "...ohhphho.....ohhphho...",
    "..ohhhphhho...ohhhphhho..",
    "..ohhppphho...ohhppphho..",
    "..ohhppphho...ohhppphho..",
    "..ohhppphho...ohhppphho..",
    "..ohhppphho...ohhppphho..",
    "..ohhppphho...ohhppphho..",
    "..ohhppphho...ohhppphho..",
    "...ohpppho.....ohpppho...",
    "...ohhphho.....ohhphho...",
    "....ohpho.......ohpho....",
    ".....oho.........oho.....",
    "......o...........o......"}},
  {"Cat ears", 6, 0x2A2230, 0x4A3E54, 0x6A5A76, 0x9484A2, 0, {
    "..oho.....................oho..",
    "..ohho...................ohho..",
    "..ohhho.................ohhho..",
    "..ohhpho...............ohphho..",
    "..ohhppho.............ohpphho..",
    "..ohhpppho...........ohppphho..",
    "..ohhppppho.........ohpppphho..",
    "..ohhpppppho.......ohppppphho..",
    "..ohhhhhhhhho.....ohhhhhhhhho..",
    "...ooooooooo.......ooooooooo..."}},
  {"Frog", 5, 0x1E5A2A, 0x3C9A3E, 0x68CC50, 0xB0F088, 0, {
    "...ooohooo.........ooohooo...",
    "..ohhhhhhho.......ohhhhhhho..",
    ".ohhhwwwhhho.....ohhhwwwhhho.",
    ".ohhwwwwwhho.....ohhwwwwwhho.",
    ".ohwwwbbwwho.....ohwwwbbwwho.",
    "ohhwwbbbwwhho.o.ohhwwbbbwwhho",
    ".ohwwbbbwwhooohooohwwbbbwwho.",
    ".ohhwwwwwhhhhhhhhhhhwwwwwhho.",
    ".ohhhwwwhhhhhhhhhhhhhwwwhhho.",
    "..ohhhhhhhhhhhhhhhhhhhhhhho..",
    ".ohhhhhhhhhhhhhhhhhhhhhhhhho.",
    "ohhhhhhhhhhhhhhhhhhhhhhhhhhho",
    ".ooooooooooooooooooooooooooo."}},
  {"Rubber duck", 2, 0x8A5A0A, 0xEBB022, 0xFFD93B, 0xFFF3A0, 0, {
    ".............o.......",
    "...........oohoo.....",
    "..........ohhhhho....",
    ".........ohhhhbhho...",
    ".........ohhhhbhho...",
    "........ohhhhhhhuuuu.",
    "..oo.....ohhhhhhuuuu.",
    ".ohhooooohhhhhhhho...",
    ".ohhhhhhhhhhhhhho....",
    ".ohhhllllhhhhhhho....",
    ".ohhhdddddddhhhhho...",
    "ohhhdddddddddhhhhho..",
    ".ohhhdddddddhhhhho...",
    "..ohhhhhdhhhhhhho....",
    "...ohhhhhhhhhhho.....",
    "....ooooohooooo......"}},
  {"Flower", 1, 0x8A2458, 0xE0609A, 0xFF9ECF, 0xFFFFFF, 0, {
    "........ohhho........",
    ".....ooohhhhhooo.....",
    "....ohhohhhhhhhho....",
    "...ohhhhhhhhhhhhho...",
    "..ohhhhhhhhhhhhhho...",
    "...ohhhhhyyyhhhhho...",
    "...ohhhhyyyyyhhho....",
    "...ohhhhyyyyyhhhho...",
    "...ohhhhhyyyhhhhhho..",
    "...ohhhhhhhhhhhhhho..",
    "...ohhhhhhhhhhhhho...",
    "....oohohhghhoooo....",
    "......oohhggggo......",
    "........ooghoo.......",
    "..........oo........."}},
  {"Unicorn", 2, 0x8A6AA0, 0xE8B8F0, 0xFFE9A8, 0xFFC4E8, 0xBFE4FF, {
    "...oho...",
    "...oho...",
    "...olo...",
    "...olo...",
    "..oaaao..",
    "..oaaao..",
    "..ohhho..",
    "..ohhho..",
    ".olllllo.",
    ".olllllo.",
    ".oaaaaao.",
    ".oaaaaao.",
    "ohhhhhhho",
    "ohhhhhhho",
    "olllllllo",
    ".ooooooo."}},
  {"Pumpkin", 2, 0x6A2A08, 0xD0641A, 0xF58A2C, 0xFFC070, 0, {
    "...........gggg..........",
    "...........ggg...........",
    "...........ggg...........",
    "......o...ogggo...o......",
    "...ooohooohhhhhooohooo...",
    "..ohhhhhdhhhhhhhdhhhhho..",
    ".ohhhhhhdhhhhhhhdhhhhhho.",
    ".ohllhhhdhhhhhhhdhhhhhho.",
    ".ohllhhhdhhhhhhhdhhhhhho.",
    "ohhllhhhdhhhhhhhdhhhhhhho",
    ".ohhhhhdhhhhhhhhhdhhhhho.",
    ".ohhhhhdhhhhhhhhhdhhhhho.",
    ".ohhhhhdhhhhhhhhhdhhhhho.",
    "..ohhhhdhhhhhhhhhdhhhho..",
    "...ooohooohhhhhooohooo..."}},
  {"Alien antennae", 2, 0x2A5A3A, 0x3CA060, 0x7CF08C, 0xE0FFD8, 0, {
    "...ooo...........ooo...",
    "..ohhho.........ohhho..",
    ".ohlhhho.......ohlhhho.",
    ".ohhhhho.......ohhhhho.",
    ".ohhhhho.......ohhhhho.",
    "..ohhoo.........oohho..",
    "...oooo.........oooo...",
    ".....ooo.......ooo.....",
    ".....ooo.......ooo.....",
    ".....ooo.......ooo.....",
    "......ooo.....ooo......",
    "......ooo.....ooo......",
    "......ooo.....ooo......",
    ".......ooo...ooo.......",
    ".......ooo...ooo.......",
    "........o.....o........"}},
  {"Halo", -3, 0xC89A20, 0xE8B830, 0xFFE36A, 0xFFF9D0, 0, {
    ".....ddddddddddddddd.....",
    "..dddhllllllhhhhhhhhddd..",
    ".dhhhhhdddddddddddhhhhhd.",
    "dhhhddd...........dddhhhd",
    ".dhhhhhdddddddddddhhhhhd.",
    "..dddhhhhhhhhhhhhhhhddd..",
    ".....ddddddddddddddd....."}},
  {"Headphones", 14, 0x16161F, 0x2A2A3A, 0x44445E, 0x8A8AAA, 0xFF4F6D, {
    "....................o....................",
    "..............oooooohoooooo..............",
    "............oohhhhhhhhhhhhhoo............",
    "..........oohhhhhhhhohhhhhhhhoo..........",
    ".........ohhhhhooooo.ooooohhhhho.........",
    ".......oohhhooo...........ooohhhoo.......",
    "......ohhhho.................ohhhho......",
    ".....ohhhoo...................oohhho.....",
    "oooooohho.......................ohhoooooo",
    "aaaaahho.........................ohhaaaaa",
    "awaaahho.........................ohhawaaa",
    "awaaaho...........................ohawaaa",
    "awaaao.............................oawaaa",
    "awaaao.............................oawaaa",
    "awaaao.............................oawaaa",
    "aaaaao.............................oaaaaa"}},
  {"Traffic cone", 2, 0x7A2A08, 0xD85A14, 0xFF7F2E, 0xFFB27A, 0, {
    ".........ooo.........",
    "........ohhho........",
    "........ohhho........",
    ".......olhhhdo.......",
    ".......owwwwwo.......",
    "......owwwwwwwo......",
    "......olhhhhhdo......",
    ".....olhhhhhhhdo.....",
    ".....owwwwwwwwwo.....",
    "....owwwwwwwwwwwo....",
    "....olhhhhhhhhhdo....",
    ".ooolhhhhhhhhhhhdooo.",
    "olhhhhhhhhhhhhhhhhhdo",
    "olhhhhhhhhhhhhhhhhhdo",
    ".ooooooooooooooooooo."}},
  {"Fried egg", 3, 0xA8A8B8, 0xD8D8E4, 0xFFFFFF, 0xFFFFFF, 0, {
    ".......ooooooooooooo.......",
    "....ooowwwwwwyyywwwwooo....",
    "..oowwwwwwwywwwyyywwwwwoo..",
    ".owwwwwwwwyyyyyyyyywwwwwwo.",
    "owwwwwwwwwwyyyyyyywwwwwwwwo",
    "owwwwwwwwwwwwyyywwwwwwwwwo.",
    ".owwwwwwwwwwwwwwwwwwwwwoo..",
    "..owwwwwwwwwwwwwwwwwooo....",
    "...ooowooooooooooooo......."}},
  {"Arrow", 13, 0, 0, 0, 0, 0, {
    "r.r....................................s.....",
    "rr.rr..................................ss....",
    ".rr.rr.................................ssss..",
    "nnnnnnnnn...........................nnnsssss.",
    ".rr.rr.................................ssss..",
    "rr.rr..................................ss....",
    "r.r....................................s....."}},
  {"Ninja", 12, 0x101828, 0x20304E, 0x34507E, 0x5478B0, 0, {
    "....ooooooooooooooooooooooooooooooooooo....",
    "...olllllllllllssssssssssssslllllllllllo...",
    "...ohhhhhhhhhhhssssbsssssssshhhhhhhhhhho...",
    "..hhhhhhhhhhhhhssbbbbbbbbbsshhhhhhhhhhho...",
    ".hhohhhhhhhhhhhssssssssbsssshhhhhhhhhhho...",
    "hh.odddddddddddsssssssssssssdddddddddddo...",
    "h...ooooooooooooooooooooooooooooooooooo...."}},
  {"Toast", 2, 0x5A3010, 0xB06A2A, 0xD08A40, 0xFFE2A8, 0, {
    "......ooo.....ooo......",
    "....oolhhoo.oohhdoo....",
    "...olhhhhhhohhhhhhdo...",
    "...olhhhhhhohhhhhhdo...",
    "..olhlllllllllllllhdo..",
    "..olhlllllllllllllhdo..",
    "..olhllbblllllbbllhdo..",
    "..olhllbblllllbbllhdo..",
    "..olhlllllllllllllhdo..",
    "..olhpllllbbbllllphdo..",
    "..olhlllllllllllllhdo..",
    "..olhlllllllllllllhdo..",
    "..olhlllllllllllllhdo..",
    "..olhhhhhhhhhhhhhhhdo..",
    "...ooooooooooooooooo..."}},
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

// For the weather
const char *const FLUFF[] = {
  "...........wwwww.......................",
  ".........wwwwwwwww......wwwww..........",
  "...wwww.wwwwwwwwwwww..wwwwwwwww........",
  "..wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww....",
  ".wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww...",
  "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww..",
  "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww.",
  ".wiwwwwwiiwwwwwwwwiiwwwwwwwwiiwwwwwwwi.",
  "..iiiiiiiiiiiwiiiiiiiiiiiiiiiiiiiiiii..",
  "....iiiiiii...iiiiiii....iiiiiiiiii....", nullptr};
const char *const STORM_CLOUD[] = {
  "............sssss..........", "...ssss...sssssssss........", "..ssssssssssssssssssssss...",
  ".ssssssssssssssssssssssss..", "ssssssssssssssssssssssssss.", "sssssssssssssssssssssssssss",
  ".bsssbbsssssbbbssssssbbsss.", "...bbbbbbbbbbbbbbbbbbbbb...", nullptr};
const char *const LIGHTNING[] = {
  "....yyy", "...yyy.", "...yyy.", "..yyy..", "..yywyy", ".yyyyyy", "....yy.", "...yy..", "...yy..", "..yy...",
  "..y....", ".yy....", ".y.....", nullptr};
const char *const SNOWMAN[] = {
  "...bbbb...", "...bbbb...", "..bbbbbb..", "...wwww...", "..wbwwbw..", "..wwuuuw..", "...wwww...", "..rrrrrr..",
  "..wwwwrw..", ".wwwbwrww.", "nwwwwwwwwn", ".wwwbwwww.", ".wwwwwwww.", "..iiiiii..", nullptr};
const char *const LANTERN[] = {".sss.", "s...s", "nnnnn", "nyyyn", "nywyn", "nyyyn", "nnnnn", nullptr};
const char *const BLOWN_LEAF[]  = {".gg.", "gggu", ".gu.", nullptr};
const char *const BLOWN_LEAF2[] = {"u..", "uuu", ".uu", nullptr};

struct Color { const char *name; uint32_t rgb; };

const Color COLORS[] = {
  {"Mint", 0x74DDB0}, {"Sky", 0x5FB8F5}, {"Lilac", 0xB59BFF}, {"Pink", 0xFF9CC4},
  {"Coral", 0xFF7F66}, {"Sun", 0xFFC94D}, {"Snow", 0xE4EBF2}, {"Night", 0x5A679E},
};

enum { PARTY_HAT = 5, SANTA_HAT };
constexpr int EYES_COUNT   = CLOSED_EYES;     // the ones you can choose
constexpr int HATS_COUNT   = sizeof HATS / sizeof *HATS;
constexpr int COLORS_COUNT = sizeof COLORS / sizeof *COLORS;

// Which eyes to draw when an animation asks for others (-1 = it doesn't)
inline int eyesFor(int chosen, int asked) {
  if (asked < 0 || EYES[chosen].worn) return chosen;
  if (chosen != CYCLOPS_LOOK) return asked;
  return asked == CLOSED_EYES || asked == SLEEPY_EYES || asked == HAPPY_EYES || asked == SQUINT_EYES ? (int)CYCLOPS_CLOSED : chosen;
}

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
