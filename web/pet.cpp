// The pet in a web page: the same code as on the board, built by web/build.sh.
#include "../components/espet/pet_brain.h"
#include "../components/espet/pet_bubble.h"
#include "../components/espet/pet_scene.h"
#include <stdarg.h>

using namespace pet_core;

// ---- The library: only what the pet needs, see std/ ----------------------------------
extern "C" {
void *memcpy(void *to, const void *from, size_t n) {
  for (size_t i = 0; i < n; i++) ((char *) to)[i] = ((const char *) from)[i];
  return to;
}
void *memmove(void *to, const void *from, size_t n) {
  if (to < from) return memcpy(to, from, n);
  while (n--) ((char *) to)[n] = ((const char *) from)[n];
  return to;
}
void *memset(void *to, int value, size_t n) {
  for (size_t i = 0; i < n; i++) ((char *) to)[i] = value;
  return to;
}
size_t strlen(const char *s) {
  size_t n = 0;
  while (s[n]) n++;
  return n;
}
int strcmp(const char *a, const char *b) {
  while (*a && *a == *b) a++, b++;
  return (uint8_t) *a - (uint8_t) *b;
}
const char *strstr(const char *s, const char *what) {
  for (;; s++) {
    size_t i = 0;
    while (what[i] && s[i] == what[i]) i++;
    if (!what[i]) return s;
    if (!*s) return nullptr;
  }
}
int snprintf(char *out, size_t size, const char *format, ...) {
  va_list args;
  va_start(args, format);
  size_t n = 0;
  auto put = [&](char c) { if (n + 1 < size) out[n++] = c; };
  auto whole = [&](long v) {
    char digits[12];
    int count = 0;
    do digits[count++] = '0' + v % 10; while (v /= 10);
    while (count) put(digits[--count]);
  };
  for (const char *f = format; *f; f++) {
    if (*f != '%') { put(*f); continue; }
    int decimals = 0;
    if (*++f == '.') decimals = f[1] - '0', f += 2;
    if (*f == 's') {
      for (const char *s = va_arg(args, const char *); *s; s++) put(*s);
    } else if (*f == 'f' || *f == 'd') {
      double v = *f == 'f' ? va_arg(args, double) : va_arg(args, int);
      long scale = 1;
      for (int i = 0; i < decimals; i++) scale *= 10;
      long rounded = (long) ((v < 0 ? -v : v) * scale + 0.5);
      if (v < 0 && rounded) put('-');
      whole(rounded / scale);
      if (decimals) put('.');
      for (long d = scale / 10; d; d /= 10) put('0' + rounded / d % 10);
    } else {
      put(*f);
    }
  }
  va_end(args);
  if (size) out[n] = 0;
  return n;
}
}
float strtof(const char *, char **) { return 0; }      // only for Home Assistant's answers
double strtod(const char *, char **) { return 0; }
int atoi(const char *) { return 0; }

// Memory in blocks of 16, 32, 64... bytes. A freed block is used again for the same size.
extern "C" char __heap_base;
static char *top = nullptr;
static void *spare[32];
static size_t class_of(size_t size) {
  size_t k = 4;
  while ((size_t) 1 << k < size + 16) k++;
  return k;
}
void *operator new(size_t size) {
  const size_t k = class_of(size);
  if (spare[k]) {
    void *p = spare[k];
    spare[k] = *(void **) p;
    return p;
  }
  if (!top) top = (char *) (((size_t) &__heap_base + 15) & ~15ul);
  char *p = top;
  top += (size_t) 1 << k;
  const size_t have = __builtin_wasm_memory_size(0) * 65536;
  if ((size_t) top > have) __builtin_wasm_memory_grow(0, ((size_t) top - have + 65535) / 65536);
  *(size_t *) p = k;
  return p + 16;
}
void operator delete(void *p) noexcept {
  if (!p) return;
  const size_t k = *(size_t *) ((char *) p - 16);
  *(void **) p = spare[k];
  spare[k] = p;
}
void operator delete(void *p, size_t) noexcept { operator delete(p); }
void *operator new[](size_t size) { return operator new(size); }
void operator delete[](void *p) noexcept { operator delete(p); }
void operator delete[](void *p, size_t) noexcept { operator delete(p); }
extern "C" int __cxa_atexit(void (*)(void *), void *, void *) { return 0; }
extern "C" void __cxa_pure_virtual() { __builtin_trap(); }

// ---- The pet ------------------------------------------------------------------------
static int width, height, art, text_size;      // screen pixels, and how many of them make a pixel of the pet and of the text
static uint32_t *picture;
static Renderer *renderer;
static Bubble *bubble;
static std::vector<uint8_t> *background;
static Brain *brain;
static Look look;
static int scene = ROOM;
static float hour = 15;
static int notification = -1;
static const char *weather = "sunny";
static const char *const WEATHER[] = {"sunny", "partlycloudy", "rainy", "lightning-rainy", "snowy", "fog", "windy"};
static std::string *room, *said;
static char input[256];

enum Kind { K_BEHAVIOUR, K_COLOR, K_EYES, K_HAT, K_BACKGROUND, K_ANIMATION, K_NOTIFICATION, K_WEATHER };

static void tell(float now) {
  Report r;
  r.hour = hour;
  r.rooms = 1;
  r.weather = weather;
  r.outside = 24;
  if (notification >= 0) {
    // In the order of NOTIFICATION_INFO; the rest needs no value
    static const float VALUES[] = {14.5f, 29, 1600, 82, 21, 25, 5, 2, 6, 0, 14, 45, 9, 40, 4.2f, 80, 4000};
    const bool good = strstr(NOTIFICATION_INFO[notification].name, "good_") || notification == ALL_CLOSED;
    const float value = notification == GOOD_TEMP ? 21 : notification == GOOD_AIR ? 560 : good ? 60
                        : notification < LEAK ? VALUES[notification] : 0;
    (good ? r.goodNews : r.notifications).push_back({NOTIFICATION_INFO[notification].name, *room, value, good ? 0.0f : 2.0f});
  }
  brain->simulate(r, now);
}

#define EXPORT(name) extern "C" __attribute__((export_name(#name)))

// Call it again for another screen: the pet goes on with what it was doing
EXPORT(start) void start(int w, int h, int round, float now) {
  if (w != width || h != height) {                    // the same sizes as in PetScreen
    width = w, height = h;
    const int shortest = w < h ? w : h;
    art = shortest < 120 ? 1 : shortest / 60;
    text_size = art < 4 ? 1 : art / 2;
    const int across = (w + art - 1) / art, down = (h + art - 1) / art;
    delete[] picture;
    delete renderer;
    delete background;
    picture = new uint32_t[w * h];
    renderer = new Renderer(across, down);
    background = new std::vector<uint8_t>((size_t) (across * down));
  }
  if (!brain) {
    brain = new Brain;
    room = new std::string("kitchen");
    said = new std::string;
    tell(now);
  }
  delete bubble;
  bubble = new Bubble(width / text_size, round);
}
EXPORT(count) int count(int kind) {
  const int counts[] = {BEHAVIOURS, COLORS_COUNT, EYES_COUNT, HATS_COUNT, SCENES, ANIMS, NOTIFICATIONS, 7};
  return counts[kind];
}
EXPORT(name) const char *name(int kind, int i) {
  switch (kind) {
    case K_BEHAVIOUR: return CHARACTERS[i].name;
    case K_COLOR: return COLORS[i].name;
    case K_EYES: return EYES[i].name;
    case K_HAT: return HATS[i].name;
    case K_BACKGROUND: return SCENE_INFO[i].name;
    case K_ANIMATION: return ANIM_INFO[i].name;
    case K_WEATHER: return WEATHER[i];
    default: return NOTIFICATION_INFO[i].name;
  }
}
EXPORT(get) int get(int kind) {
  int color = 0;
  while (color < COLORS_COUNT && COLORS[color].rgb != look.color) color++;
  const int now[] = {brain->behaviour, color, look.eyes, look.hat, scene, -1, notification};
  return now[kind];
}
EXPORT(text) char *text() { return input; }          // the page writes here before room_is() and say()
EXPORT(room_is) void room_is() { *room = input; }
EXPORT(say) void say(float now) { bubble->say(input, now, Bubble::readingTime(input)); }
EXPORT(set) void set(int kind, int i, float now) {
  switch (kind) {
    case K_BEHAVIOUR:                                 // comes with its own look, as on the board
      brain->behaviour = i;
      if (i != VARIED) look = {COLORS[CHARACTERS[i].color].rgb, CHARACTERS[i].eyes, CHARACTERS[i].hat};
      break;
    case K_COLOR: look.color = COLORS[i].rgb; break;
    case K_EYES: look.eyes = i; break;
    case K_HAT: look.hat = i; break;
    case K_BACKGROUND: scene = i; break;
    case K_ANIMATION: brain->play((Anim) i, now); break;
    case K_WEATHER: weather = WEATHER[i]; tell(now); break;
    default: {                                        // a fresh mind reacts at once
      const int behaviour = brain->behaviour;
      *brain = Brain();
      brain->behaviour = behaviour;
      bubble->stop(now);
      notification = i;
      tell(now);
    }
  }
}
EXPORT(clock) void clock(float h, float now) {
  hour = h;
  tell(now);
}
EXPORT(speech) const char *speech() { return said->c_str(); }

EXPORT(pixel) int pixel() { return art; }

// Draws one frame and returns width x height pixels
EXPORT(draw) uint32_t *draw(float now) {
  brain->setLinked(true);
  brain->player.wide = renderer->w / 60.0f;
  brain->player.tall = renderer->floor / 53.0f;
  std::string line;
  if (brain->update(now, line)) {
    *said = line;
    bubble->say(line, now, brain->sayTime(line));
  }
  Renderer &r = *renderer;
  const Sky sky = brain->sky(now);
  Scene::setPalette(scene, r, sky);
  Scene::draw(scene, now, r.w, r.h, r.floor, background->data(), 1, sky);
  Pose pose = brain->player.pose(now);
  const float open = bubble->openness(now);
  if (open > 0) {                                     // the same as PetScreen::render_()
    float fits = (r.floor - (bubble->height() * text_size / (float) art + 2)) / 50;
    fits = fits < 0.5f ? 0.5f : fits > 1 ? 1 : fits;
    const float size = 1 + (fits - 1) * open;
    pose.zoom *= size, pose.x *= size, pose.y *= size;
    for (int i = 0; i < pose.nSprites; i++) pose.sprites[i].x *= size, pose.sprites[i].y *= size, pose.sprites[i].scale *= size;
    for (int i = 0; i < pose.nBars; i++) pose.bars[i].x *= size, pose.bars[i].y *= size;
  }
  r.draw(look, pose, background->data());
  bubble->draw(now, (int) ((r.center + pose.x) * art / text_size));
  static const uint32_t PAPER[] = {0, 0x2B2540, 0xFFFDF5, 0x2B2540, 0xFFCB4C};
  for (int y = 0; y < height; y++) {
    const uint8_t *text = bubble->row(y / text_size);
    for (int x = 0; x < width; x++) {
      const int tx = x / text_size;
      uint32_t c = r.palette[r.row(y / art)[x / art]];
      if (text && tx < bubble->w && text[tx] != Bubble::CLEAR) c = PAPER[text[tx]];
      picture[y * width + x] = 0xFF000000 | (c & 255) << 16 | (c & 0xFF00) | c >> 16;
    }
  }
  return picture;
}
