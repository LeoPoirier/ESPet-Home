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

static Report report(std::vector<Notification> notifications = {}, float hour = 15, const char *weather = "") {
  Report r;
  r.notifications = notifications;
  r.rooms = 3;
  r.hour = hour;
  r.weather = weather;
  r.outside = 12;
  return r;
}

static void test_parse() {
  Report r;
  CHECK(esphome::espet::parse_report("3|13.5|sunny|21.4|too_cold;Kitchen;14.5;1.17|chore;Laundry;0;1", r));
  CHECK(r.rooms == 3 && r.hour == 13.5f && r.weather == "sunny" && r.notifications.size() == 2);
  CHECK(r.notifications[0].room == "Kitchen" && r.notifications[0].value == 14.5f && r.notifications[1].kind == "chore");
  CHECK(esphome::espet::parse_report("1|9|||date;;1224;0|good_air;Office;500;0", r));
  CHECK(r.date == 1224 && r.goodNews.size() == 1);
  CHECK(esphome::espet::parse_report("1|9|||person;Leo;1;0|person;Aina;0;0|good_air;Office;500;0", r));
  CHECK(r.people.size() == 2 && r.people[0].home && !r.people[1].home && r.people[1].name == "Aina" && r.goodNews.size() == 1);
  CHECK(esphome::espet::parse_report("0|0.0||", r));
  CHECK(r.notifications.empty() && r.weather.empty() && std::isnan(r.outside));
  for (const char *bad : {"", "3", "3|1|x", "3|1|x|2|", "3|1|x|2|too_cold;Kitchen", "Error: oops"})
    CHECK(!esphome::espet::parse_report(bad, r));
}

static void test_notifications() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report(), w.now);
  w.run(5);
  CHECK(w.brain.player.current() == IDLE && w.spoken == 0);

  // A new notification is announced at once
  const Notification cold{"too_cold", "Kitchen", 14.5f, 1.2f}, open{"left_open", "Hall", 12, 1.2f};
  w.brain.setReport(report({cold}), w.now);
  w.run(2);
  CHECK(w.brain.player.current() == SHIVER && w.spoken == 1);
  CHECK(w.last.find('{') == std::string::npos);

  // So is a second one, and then they take turns
  w.brain.setReport(report({cold, open}), w.now);
  w.run(12);
  CHECK(w.spoken >= 2);
  std::set<int> told;
  for (int i = 0; i < 40; i++) {
    w.seen.clear();
    w.run(15);
    told.insert(w.seen.begin(), w.seen.end());
  }
  CHECK(told.count(SHIVER) && told.count(DOOR_OPEN));
  int cute = 0;
  for (int a : {LOOK_AROUND, WANDER, YAWN, JUMP, ROLL, DANCE, SNEEZE, HICCUPS, CHASE_FLY, BUBBLE_GUM, PEEKABOO}) cute += told.count(a);
  CHECK(cute >= 5);                    // it still has a life

  // One of them is fixed
  w.brain.setReport(report({open}), w.now);
  w.seen.clear();
  w.run(9);
  CHECK(w.seen.count(CELEBRATE) == 1);

  // A value that hovers around the limit doesn't make it cry and cheer all the time
  w.brain.setReport(report(), w.now);
  w.run(70);
  int before = w.spoken;
  for (int i = 0; i < 6; i++) {
    w.brain.setReport(report({cold}), w.now);
    w.run(1);
    w.brain.setReport(report(), w.now);
    w.run(1);
  }
  CHECK(w.spoken - before <= 3);
}

static void test_good_news() {
  World w;
  w.brain.setLinked(true);
  Report r = report();
  r.goodNews = {{"good_temperature", "Kitchen", 21, 0}, {"all_closed", "", 4, 0}};
  w.brain.setReport(r, w.now);
  w.run(5);
  CHECK(w.spoken == 0);                          // good news can wait
  w.run(1800);
  CHECK(w.spoken > 5 && w.seen.count(RELIEVED) == 1 && w.seen.count(CELEBRATE) == 0);
  CHECK(w.last.rfind("\xF0\x9F\x98\x8C ", 0) == 0);
  w.brain.goodNews = false;
  int before = w.spoken;
  w.run(1800);
  CHECK(w.spoken == before);
}

// Every sentence fits in the bubble, and none comes back before the others had their turn
static void test_sentences() {
  Bubble square(120, false), round(120, true);
  for (int b = 0; b < BEHAVIOURS; b++)
    for (int i = 0; i < NOTIFICATIONS; i++) {
      World w;
      w.brain.behaviour = b;
      w.brain.setLinked(true);
      int count = 0;
      while (count < MAX_LINES && SAYINGS[b][i][count] != nullptr) count++;
      CHECK(count > 0);
      Report r = report();
      (i >= GOOD_TEMP ? r.goodNews : r.notifications).push_back({NOTIFICATION_INFO[i].name, "living room", 14.5f, 2});
      Report shorter = r;                        // a round screen has less room for text
      for (auto *list : {&shorter.notifications, &shorter.goodNews})
        for (auto &n : *list) n.room = "bedroom";
      std::set<std::string> said;
      for (int n = 0; n < count * 2; n++) {
        if (n == count) CHECK((int)said.size() >= count - 2);     // cute things in between may use one up
        w.brain.simulate(report(), w.now);
        w.run(20);
        w.last = "";
        bool small = n % 2;
        w.brain.simulate(small ? shorter : r, w.now);
        w.run(0.1f);
        said.insert(w.last);
        Bubble &bubble = small ? round : square;
        bubble.say(w.last, 0, 1);
        if (bubble.truncated()) printf("Too long: %s\n", w.last.c_str());
        CHECK(!bubble.truncated());
      }
    }
}

static void test_seasons() {
  World w;
  w.brain.setLinked(true);
  w.brain.birthdays = {{"Leo", 314}};
  auto day = [&](int date) {
    Report r = report();
    r.date = date;
    w.seen.clear();
    w.spoken = 0;
    w.brain.setReport(r, w.now);
    w.run(1200);
  };
  day(0);
  CHECK(w.spoken == 0 && w.brain.seasonHat() == -1);
  day(1130);
  CHECK(w.spoken == 0 && w.brain.seasonHat() == -1);
  day(1201);
  CHECK(w.spoken == 0 && w.brain.seasonHat() == SANTA_HAT);
  day(1224);
  CHECK(w.spoken > 3 && w.spoken < 40 && w.seen.count(CELEBRATE) && w.brain.seasonHat() == SANTA_HAT);
  w.brain.keepOwnHat();
  CHECK(w.brain.seasonHat() == -1);
  day(1225);
  CHECK(w.brain.seasonHat() == SANTA_HAT);
  day(1227);
  CHECK(w.spoken == 0 && w.brain.seasonHat() == -1);
  day(101);
  CHECK(w.spoken > 3 && w.brain.seasonHat() == PARTY_HAT);
  day(1031);
  CHECK(w.spoken > 3 && w.seen.count(SPOOKY));
  day(314);
  CHECK(w.spoken > 3 && w.seen.count(BIRTHDAY) && w.last.find("Leo") != std::string::npos);
  w.brain.seasons = false;
  day(1224);
  CHECK(w.spoken == 0 && w.brain.seasonHat() == -1);
  CHECK(!strcmp(HATS[PARTY_HAT].name, "Party") && !strcmp(HATS[SANTA_HAT].name, "Santa"));

  Bubble square(120, false), round(120, true);
  for (auto &behaviour : SAYINGS)
    for (int topic = XMAS; topic <= PARTY; topic++)
      for (int i = 0; i < MAX_LINES && behaviour[topic][i] != nullptr; i++)
        for (auto *bubble : {&square, &round}) {
          std::string s = behaviour[topic][i];
          if (s.find("{room}") != std::string::npos) s.replace(s.find("{room}"), 6, "Alexandra");
          bubble->say(s, 0, 1);
          CHECK(!bubble->truncated());
        }
}

static void test_welcome() {
  World w;
  w.brain.setLinked(true);
  auto people = [&](bool leo, bool aina, std::vector<Notification> notifications = {}) {
    Report r = report(notifications);
    r.people = {{"Leo", leo}, {"Aina", aina}};
    w.seen.clear();
    w.last = "";
    w.brain.setReport(r, w.now);
    w.run(3);
  };
  people(true, false);
  CHECK(w.seen.count(WELCOME) == 0);             // home before the pet woke up
  w.run(400);
  people(false, true);
  CHECK(w.seen.count(WELCOME) == 1 && w.last.find("Aina") != std::string::npos && w.last.find("Leo") == std::string::npos);
  w.run(120);
  people(true, true);
  CHECK(w.seen.count(WELCOME) == 0);             // the phone lost its place for a moment
  people(false, false);
  w.run(400);
  people(true, true);
  CHECK(w.last.find("Leo & Aina") != std::string::npos);

  people(false, true);
  w.run(400);
  w.brain.setReport(report(), w.now);            // Home Assistant restarts and knows nobody
  w.run(60);
  people(false, true);
  CHECK(w.seen.count(WELCOME) == 0);
  people(true, true, {{"smoke", "Attic", 0, 10}});
  CHECK(w.seen.count(WELCOME) == 0 && w.last == "SMOKE: Attic!");      // not now!

  people(false, true);
  w.run(400);
  w.brain.welcome = false;
  people(true, true);
  CHECK(w.seen.count(WELCOME) == 0);

  Bubble square(120, false), round(120, true);
  for (auto &behaviour : SAYINGS)
    for (int i = 0; i < MAX_LINES && behaviour[HELLO][i] != nullptr; i++)
      for (auto *bubble : {&square, &round}) {
        std::string s = behaviour[HELLO][i];
        s.replace(s.find("{room}"), 6, "Leo & Aina");
        bubble->say(s, 0, 1);
        CHECK(!bubble->truncated());
      }
}

static void test_got_it() {
  World w;
  w.brain.setLinked(true);
  const Notification plant{"thirsty_plant", "Monstera", 5, 2}, cold{"too_cold", "Kitchen", 14, 1};
  auto hears = [&](std::vector<Notification> list, const char *name, float seconds = 1800) {
    int count = 0;
    for (float t = 0; t < seconds; t += 10) {
      w.brain.setReport(report(list), w.now);
      w.last = "";
      w.run(10);
      count += w.last.find(name) != std::string::npos;
    }
    return count;
  };
  CHECK(!w.brain.gotIt(w.now));                  // nothing to put off
  w.brain.setReport(report({plant}), w.now);
  w.run(2);
  CHECK(w.brain.gotIt(w.now));
  w.run(1);
  CHECK(w.brain.player.current() == PETTING && w.spoken == 2);
  CHECK(!w.brain.gotIt(w.now));                  // only once
  w.run(20);
  CHECK(hears({plant, cold}, "Monstera") == 0);
  CHECK(hears({plant, cold}, "itchen") > 5);     // the others go on
  w.brain.check(w.now);                          // but you hear it when you ask
  w.brain.setReport(report({plant}), w.now);
  w.last = "";
  w.run(5);
  CHECK(w.last.find("Monstera") != std::string::npos);
  CHECK(hears({plant}, "Monstera", 4 * 3600) > 0);         // four hours later

  hears({}, "x", 60);                            // watered
  hears({plant}, "x", 10);
  w.brain.check(w.now);
  w.brain.setReport(report({plant}), w.now);
  w.run(5);
  CHECK(w.brain.gotIt(w.now));
  hears({}, "x", 700);
  CHECK(hears({plant}, "Monstera", 600) > 0);              // dry again is news

  w.brain.setReport(report({{"water_leak", "Cellar", 0, 9}}), w.now);
  w.run(2);
  CHECK(!w.brain.gotIt(w.now));                  // not this one
  w.brain.setReport(report({cold}), w.now);
  w.run(120);
  w.brain.check(w.now);
  w.brain.setReport(report({cold}), w.now);
  w.run(4);
  w.run(16);
  Report quiet = report();
  quiet.goodNews = {{"good_plant", "Ronron", 60, 0}};
  w.brain.simulate(quiet, w.now);
  w.run(1);
  CHECK(!w.brain.gotIt(w.now));                  // good news isn't a request
}

static void test_emergency() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({}, 3), w.now);       // in the middle of the night
  w.run(30);
  CHECK(w.brain.player.current() == SLEEP && w.brain.quiet(w.now));
  w.brain.setReport(report({{"smoke", "Attic", 0, 10}}, 3), w.now);
  w.run(2);
  CHECK(w.last == "SMOKE: Attic!");
  CHECK(!w.brain.quiet(w.now));                  // the screen lights up
  int before = w.spoken;
  w.run(60);
  CHECK(w.spoken - before >= 3);                 // and it doesn't let go
}

static void test_lost_link() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report(), w.now);
  w.run(5);
  w.brain.setLinked(false);
  w.run(30);
  CHECK(w.seen.count(LOST) == 0);  // a short interruption goes unnoticed
  w.run(30);
  CHECK(w.seen.count(LOST) == 1 && w.spoken == 1);
  w.run(60);
  CHECK(w.brain.player.current() == LOST && w.spoken == 2);
  w.brain.setLinked(true);
  w.seen.clear();
  w.run(3);
  CHECK(w.brain.player.current() != LOST && w.seen.count(CELEBRATE) == 0);
}

static void test_day() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({}, 14.5f), w.now);
  w.run(2 * 3600);
  CHECK(w.spoken == 0);                          // no weather, nothing to say
  for (int a : {LOOK_AROUND, WANDER, YAWN, JUMP, ROLL, DANCE, SNEEZE, HICCUPS, CHASE_FLY, BUBBLE_GUM, PEEKABOO})
    CHECK(w.seen.count(a) == 1);
  for (int a : {SHIVER, MELT, STALE_AIR, DOOR_OPEN, LOST, FAINT, SLEEP, SNACK}) CHECK(w.seen.count(a) == 0);

  w.brain.setReport(report({}, 12), w.now);      // lunch
  w.run(3600);
  CHECK(w.seen.count(SNACK) == 1);

  w.brain.setReport(report({}, 14, "sunny"), w.now);
  w.run(1800);
  CHECK(w.spoken > 3 && w.seen.count(SUNBATHE) == 1);
}

static void test_night() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({}, 21.9f), w.now);
  w.run(60);
  CHECK(w.seen.count(SLEEP) == 0);
  w.run(600);                                    // its own clock passes 22:00
  CHECK(w.seen.count(SLEEP) == 1);
  float asleep = 0;
  for (int i = 0; i < 1800; i++) {
    w.run(1);
    asleep += w.brain.player.current() == SLEEP;
  }
  CHECK(asleep > 1200 && asleep < 1795);         // sleeps, but gets up now and then
  w.brain.setReport(report({}, 7.99f), w.now);
  w.run(120);
  CHECK(w.brain.player.current() != SLEEP);
  w.brain.sleepFrom = w.brain.sleepTo = 0;
  w.brain.setReport(report({}, 2), w.now);
  w.seen.clear();
  w.run(300);
  CHECK(w.seen.count(SLEEP) == 0);
}

static void test_check() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({{"too_hot", "Attic", 31, 2}}), w.now);
  w.run(12);
  int before = w.spoken;
  CHECK(w.brain.check(w.now));
  CHECK(!w.brain.check(w.now));
  w.run(1);
  CHECK(w.spoken == before + 1);
  w.brain.setReport(report({{"too_hot", "Attic", 31, 2}}), w.now);
  w.run(5);
  CHECK(w.spoken == before + 2 && w.brain.player.current() == MELT);   // same answer, still shown
  w.brain.setReport(report(), w.now);
  w.run(10);
  before = w.spoken;
  w.brain.check(w.now);
  w.run(1);
  w.brain.setReport(report(), w.now);
  w.run(5);
  CHECK(w.spoken == before + 2);                 // "all good" is an answer too
  w.run(10);
  w.seen.clear();
  w.brain.check(w.now);
  w.run(10);
  CHECK(w.seen.count(LOST) == 1);                // nobody answers
}

static void test_manual() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({{"too_hot", "Attic", 31, 2}}), w.now);
  w.run(5);
  w.brain.hold(DISCO, w.now);
  w.run(300);
  CHECK(w.brain.player.current() == DISCO);
  w.brain.hold(JUMP, w.now);
  w.seen.clear();
  w.run(20);
  CHECK(w.seen.count(JUMP) == 1);
  w.brain.release(w.now);
  w.run(300);
  CHECK(w.seen.count(MELT) == 1);

  // Every notification, weather and behaviour has something to show
  for (int b = 0; b < BEHAVIOURS; b++) {
    w.brain.behaviour = b;
    for (auto &info : NOTIFICATION_INFO) {
      w.brain.simulate(report({{info.name, "Office", 21, 2}}), w.now);
      w.seen.clear();
      w.run(12);
      CHECK(w.seen.count(info.show) == 1);
      CHECK(w.last.find('{') == std::string::npos && w.last.size() < 60);
    }
  }
  w.brain.stopSimulating();
  w.brain.play(PETTING, w.now);
  w.run(1);
  CHECK(w.brain.player.current() == PETTING);
}

static void test_zen() {
  World w;
  w.brain.behaviour = ZEN_PLANT;
  w.brain.setLinked(true);
  w.brain.setReport(report({{"too_cold", "Kitchen", 14, 1}}), w.now);
  w.run(3);
  CHECK(w.last.find("Kitchen") == 0 || w.last.find("14") == 0);
  w.run(8);
  int before = w.spoken;
  w.brain.setReport(report(), w.now);
  w.run(3);
  CHECK(w.spoken == before);                     // says nothing when it is fixed
}

// Every animation, hat and background on several screens; the sanitizers find bad memory access
static void test_drawing() {
  const int sizes[][2] = {{60, 60}, {60, 80}, {80, 60}, {67, 120}, {57, 107}, {30, 20}};
  for (auto &size : sizes) {
    Renderer r(size[0], size[1]);
    std::vector<uint8_t> background(size[0] * size[1]);
    Bubble bubble(size[0] * 2, size[0] == size[1]);
    bubble.say("Supercalifragilisticexpialidocious \xC3\xA9t\xC3\xA9 \xF0\x9F\x98\x80 14.5\xC2\xB0 and more than four lines of text, which is quite a lot for a pet to say in one go", 0, 1e6f);
    for (int a = 0; a < ANIMS; a++) {
      Scene::setPalette(a % SCENES, r);
      Player player;
      player.wide = size[0] / 60.0f;
      player.tall = r.floor / 53.0f;
      player.play((Anim) a, 0);
      for (int f = 0; f < 80; f++) {
        float now = f * 0.1f;
        if (f % 20 == 0) Scene::draw(a % SCENES, now, r.w, r.h, r.floor, background.data(), 1 + a % 3 * 0.5f);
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
    for (auto &p : NOTIFICATION_INFO) printf("NOTIFICATIONS %s\n", p.name);
    return 0;
  }
  test_parse();
  test_notifications();
  test_good_news();
  test_sentences();
  test_seasons();
  test_welcome();
  test_got_it();
  test_emergency();
  test_lost_link();
  test_day();
  test_night();
  test_check();
  test_manual();
  test_zen();
  test_drawing();
  printf(failures ? "%d checks failed\n" : "All good\n", failures);
  return failures ? 1 : 0;
}
