// Tests the pet without ESPHome or a screen:
//   g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined tests/test_pet.cpp -o /tmp/test_pet && /tmp/test_pet
#include <cstdio>
#include <cstdlib>
#include <set>
#include <vector>
#include "../components/espet/pet_brain.h"
#include "../components/espet/pet_bubble.h"
#include "../components/espet/pet_scene.h"

using namespace pet_core;

static int failures = 0;
#define CHECK(what) \
  do { \
    if (!(what)) { \
      printf("FAILED line %d: %s\n", __LINE__, #what); \
      failures++; \
    } \
  } while (0)

struct World {
  Brain brain;
  float now = 0;
  int spoken = 0;
  std::string last;
  std::set<int> seen;

  void run(float seconds) {
    for (float end = now + seconds; now < end; now += 0.033f) {
      std::string line;
      if (brain.update(now, line)) {
        spoken++;
        last = line;
      }
      brain.player.pose(now);
      seen.insert(brain.player.current());
    }
  }
};

static Report report(const char *problem, const char *room = "", float value = 0) {
  Report r;
  r.problem = problem;
  r.room = room;
  r.value = value;
  return r;
}

static void test_moods() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report("ok"));
  w.run(5);
  CHECK(w.brain.player.current() == IDLE && w.spoken == 0);

  w.brain.setReport(report("too_cold", "Kitchen", 14.5f));
  w.run(3);
  CHECK(w.brain.player.current() == SHIVER);
  CHECK(w.spoken == 1 && w.last.find("itchen") != std::string::npos && w.last.find('{') == std::string::npos);
  w.run(60);
  CHECK(w.spoken == 1);  // it doesn't nag
  w.run(60);
  CHECK(w.spoken == 2);

  w.brain.setReport(report("left_open", "Hall", 12));  // changes straight to another problem
  w.run(4);
  CHECK(w.brain.player.current() == DOOR_OPEN && w.spoken == 3);

  w.brain.setReport(report("ok"));
  w.seen.clear();
  w.run(5);
  CHECK(w.seen.count(CELEBRATE) == 1 && w.spoken == 4);
}

static void test_lost_link() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report("ok"));
  w.run(5);
  w.brain.setLinked(false);
  w.run(30);
  CHECK(w.seen.count(LOST) == 0);  // a short interruption goes unnoticed
  w.run(20);
  CHECK(w.seen.count(LOST) == 1);
  w.brain.setLinked(true);
  w.seen.clear();
  w.run(3);
  CHECK(w.brain.player.current() != LOST && w.seen.count(CELEBRATE) == 0);
}

static void test_idle_life() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report("ok"));
  w.run(2 * 3600);
  CHECK(w.spoken == 0);
  for (int a : {LOOK_AROUND, WANDER, YAWN, JUMP, ROLL, DANCE, SNEEZE, HICCUPS, CHASE_FLY, BUBBLE_GUM, SNACK, PEEKABOO})
    CHECK(w.seen.count(a) == 1);
  for (int a : {SHIVER, MELT, STALE_AIR, DOOR_OPEN, LOST, FAINT})
    CHECK(w.seen.count(a) == 0);
}

static void test_manual() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report("too_hot", "Attic", 31));
  w.run(5);
  w.brain.hold(DISCO, w.now);
  w.run(5);
  CHECK(w.brain.player.current() == DISCO);
  w.run(300);
  CHECK(w.brain.player.current() == DISCO);
  w.brain.hold(JUMP, w.now);
  w.seen.clear();
  w.run(20);
  CHECK(w.seen.count(JUMP) == 1);
  w.brain.release(w.now);
  w.run(100);
  CHECK(w.seen.count(MELT) == 1);

  w.brain.simulate(report("stale_air", "Office", 1600));
  w.run(3);
  CHECK(w.last.find("Office") != std::string::npos || w.last.find("1600") != std::string::npos);
  w.brain.play(PETTING, w.now);
  w.run(1);
  CHECK(w.brain.player.current() == PETTING);
}

static void test_zen() {
  World w;
  w.brain.behaviour = ZEN_PLANT;
  w.brain.setLinked(true);
  w.brain.setReport(report("too_cold", "Kitchen", 14));
  w.run(5);
  CHECK(w.last == "Kitchen");
  w.brain.setReport(report("ok"));
  w.run(5);
  CHECK(w.spoken == 1);  // says nothing when it is fixed
}

// Every animation, hat and background on several screens; the sanitizers find bad memory access
static void test_drawing() {
  const int sizes[][2] = {{60, 60}, {60, 80}, {80, 60}, {67, 120}, {57, 107}, {30, 20}};
  for (auto &size : sizes) {
    Renderer r(size[0], size[1]);
    std::vector<uint8_t> background(size[0] * size[1]);
    Bubble bubble(size[0] * 2, size[0] == size[1]);
    bubble.say("Supercalifragilisticexpialidocious \xC3\xA9t\xC3\xA9 \xF0\x9F\x98\x80 14.5\xC2\xB0 and more than three lines of text", 0, 1e6f);
    for (int a = 0; a < ANIMS; a++) {
      Scene::setPalette(a % SCENES, r);
      Player player;
      player.wide = size[0] / 60.0f;
      player.tall = r.floor / 53.0f;
      player.play((Anim) a, 0);
      for (int f = 0; f < 80; f++) {
        float now = f * 0.1f;
        if (f % 20 == 0) Scene::draw(a % SCENES, now, r.w, r.h, r.floor, background.data());
        Look look;
        look.hat = (a + f) % HATS_COUNT;
        r.draw(look, player.pose(now), background.data());
        bubble.draw(now, f * 3 - 40);
      }
    }
    for (int y = 0; y < r.h; y++)
      for (int x = 0; x < r.w; x++) CHECK(r.row(y)[x] < INKS);
  }
}

int main(int argc, char **) {
  if (argc > 1) {  // print the names, for test_names.py
    for (auto &a : ANIM_INFO) printf("ANIMATIONS %s\n", a.name);
    for (auto &c : COLORS) printf("COLORS %s\n", c.name);
    for (int i = 0; i < EYES_COUNT; i++) printf("EYES %s\n", EYES[i].name);
    for (auto &h : HATS) printf("HATS %s\n", h.name);
    for (auto &s : SCENE_INFO) printf("BACKGROUNDS %s\n", s.name);
    for (auto &c : CHARACTERS) printf("BEHAVIOURS %s\n", c.name);
    return 0;
  }
  test_moods();
  test_lost_link();
  test_idle_life();
  test_manual();
  test_zen();
  test_drawing();
  printf(failures ? "%d checks failed\n" : "All good\n", failures);
  return failures ? 1 : 0;
}
