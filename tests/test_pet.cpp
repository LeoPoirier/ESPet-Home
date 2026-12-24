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
  CHECK(esphome::espet::parse_report("1|9|||person;Alex;1;0|person;Sam;0;0|good_air;Office;500;0", r));
  CHECK(r.people.size() == 2 && r.people[0].home && !r.people[1].home && r.people[1].name == "Sam" && r.goodNews.size() == 1);
  CHECK(esphome::espet::parse_report("1|9|||time;;1798038600;0|silent;Kitchen;too_cold;0", r));
  CHECK(r.time == 1798038600 && r.silent.size() == 1 && r.silent[0].room == "Kitchen" && r.silent[0].kind == "too_cold");
  CHECK(r.notifications.empty() && r.goodNews.empty());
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
  for (int b = 0; b < VOICES; b++)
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

// A sentence about a room or a thing says which one, and a behaviour doesn't use the same one for two occasions
static void test_clear_sentences() {
  Bubble square(120, false), round(120, true);
  for (auto &behaviour : SAYINGS) {
    std::set<std::string> all;
    for (int topic = 0; topic < TOPICS; topic++)
      for (int i = 0; i < MAX_LINES && behaviour[topic][i] != nullptr; i++) {
        const std::string s = behaviour[topic][i];
        const bool wholeHome = topic >= NOTIFICATIONS || topic == MUCH_POWER || topic == ALL_CLOSED || topic == GOOD_BATTERIES;
        if (!wholeHome && s.find("{room}") == std::string::npos) printf("Which one? %s\n", s.c_str());
        CHECK(wholeHome || s.find("{room}") != std::string::npos);
        const bool isNew = all.insert(s).second || s == "...";      // the zen plant's silence
        if (!isNew) printf("Twice: %s\n", s.c_str());
        CHECK(isNew);
        if (topic > HELLO)
          for (auto *bubble : {&square, &round}) {
            bubble->say(s, 0, 1);
            CHECK(!bubble->truncated());
          }
      }
  }
}

static void test_seasons() {
  World w;
  w.brain.setLinked(true);
  w.brain.birthdays = {{"Alex", 314}};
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
  CHECK(w.spoken > 3 && w.seen.count(BIRTHDAY) && w.last.find("Alex") != std::string::npos);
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
  auto people = [&](bool alex, bool sam, std::vector<Notification> notifications = {}) {
    Report r = report(notifications);
    r.people = {{"Alex", alex}, {"Sam", sam}};
    w.seen.clear();
    w.last = "";
    w.brain.setReport(r, w.now);
    w.run(3);
  };
  people(true, false);
  CHECK(w.seen.count(WELCOME) == 0);             // home before the pet woke up
  w.run(400);
  people(false, true);
  CHECK(w.seen.count(WELCOME) == 1 && w.last.find("Sam") != std::string::npos && w.last.find("Alex") == std::string::npos);
  w.run(120);
  people(true, true);
  CHECK(w.seen.count(WELCOME) == 0);             // the phone lost its place for a moment
  people(false, false);
  w.run(400);
  people(true, true);
  CHECK(w.last.find("Alex & Sam") != std::string::npos);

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
        s.replace(s.find("{room}"), 6, "Alex & Sam");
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
  CHECK(hears({plant, cold}, "itchen") > 2);     // the others go on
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
  quiet.goodNews = {{"good_plant", "Fern", 60, 0}};
  w.brain.simulate(quiet, w.now);
  w.run(1);
  CHECK(!w.brain.gotIt(w.now));                  // good news isn't a request
}

// After a notification it waits 5 turns, then 10, 20, 30 and 30
static void test_repeats() {
  auto gaps = [](std::vector<Notification> list, float seconds) {
    World w;
    w.brain.setLinked(true);
    w.brain.setReport(report(list), w.now);
    std::vector<float> at;
    for (int before = 0; w.now < seconds;) {
      w.run(1);
      if (w.spoken > before) at.push_back(w.now / w.brain.interval);
      before = w.spoken;
    }
    std::vector<float> turns;
    for (size_t i = 1; i < at.size(); i++) turns.push_back(at[i] - at[i - 1]);
    return turns;
  };
  const Notification cold{"too_cold", "Kitchen", 14.5f, 1.2f};
  auto turns = gaps({cold}, 4 * 3600);
  CHECK(turns.size() > 12 && turns.size() < 40);
  const float least[] = {5, 10, 20, 30};
  for (size_t i = 0; i < turns.size(); i++) {
    CHECK(turns[i] >= least[i < 3 ? i : 3] - 1);
    CHECK(turns[i] < least[i < 3 ? i : 3] + 30);           // its turn has come, now it needs some luck
  }
  CHECK(gaps({{"smoke", "Attic", 0, 10}}, 600).size() > 30);  // emergencies don't wait
  // Several things to say: they are all told, and there is time left for the rest
  auto many = gaps({cold, {"left_open", "Hall", 12, 1.2f}, {"chore", "Laundry", 0, 1}, {"stale_air", "Office", 1600, 1}}, 4 * 3600);
  CHECK(many.size() > turns.size() * 2);
}

// Waiting for a turn must not turn into cute animations all day
static void test_shares() {
  auto shares = [](std::vector<Notification> list) {
    World w;
    w.brain.setLinked(true);
    Report r = report(list, 14, "cloudy");
    r.goodNews = {{"good_temperature", "Office", 21, 0}, {"good_plant", "Ivy", 40, 0}};
    for (int i = 0; i < 1000; i++) {
      w.brain.setReport(r, w.now);
      w.run(15);
      w.brain.diary.clear();
    }
    uint32_t all = 0;
    for (uint32_t n : w.brain.turns) all += n;
    CHECK(all > 900);
    CHECK(w.brain.turns[Brain::SHARED] * 100 / all >= 30 && w.brain.turns[Brain::WEATHER] * 100 / all >= 18);
    return w.brain.turns[Brain::CUTE] * 100 / all;
  };
  const uint32_t none = shares({}), one = shares({{"thirsty_plant", "Fern", 22, 0.8f}});
  CHECK(none >= 24 && none <= 37);
  CHECK(one >= 22 && one <= 35);
}

static void test_diary() {
  World w;
  w.brain.setLinked(true);
  w.brain.setReport(report({{"thirsty_plant", "Fern", 22, 0.8f}}), w.now);
  w.run(1);
  CHECK(w.brain.diary == "Message (thirsty_plant, Fern, again after 5 turns): Melt");
  w.brain.diary.clear();
  w.brain.play(PETTING, w.now);
  CHECK(w.brain.diary == "Asked to play: Petting");
}

static void test_event_time() {
  World w;
  w.brain.setLinked(true);
  w.brain.eventTime = 12;
  w.brain.setReport(report({{"left_on", "Oven", 75, 2}}), w.now);
  w.run(1);
  CHECK(w.brain.player.current() == STARTLED);   // 1.6 seconds, so it is played again
  w.run(9);
  CHECK(w.brain.player.current() == STARTLED && w.spoken == 1);
  w.run(4);
  CHECK(w.brain.player.current() != STARTLED);
  CHECK(w.brain.sayTime("Hi") == 12 && w.brain.sayTime(std::string(200, 'x')) > 12);
  w.brain.eventTime = 30;
  w.brain.setReport(report({{"left_on", "Iron", 75, 2}}), w.now);
  w.run(1);
  w.brain.setReport(report({{"smoke", "Attic", 0, 10}}), w.now);
  w.run(1);
  CHECK(w.last == "SMOKE: Attic!");              // doesn't wait for the end of the other one
}

static void test_silent_sensors() {
  const Notification battery{"low_battery", "Door sensor", 4, 0.5f};
  World w;
  w.brain.setLinked(true);
  auto answer = [&](std::vector<Notification> list, std::vector<esphome::espet::Silent> silent = {}) {
    Report r = report(list);
    r.silent = silent;
    w.seen.clear();
    w.last = "";
    w.brain.setReport(r, w.now);
    w.run(12);
  };
  answer({battery});
  w.run(100);
  for (const char *room : {"Door sensor", "*"}) {
    answer({}, {{"low_battery", room}});
    CHECK(!w.seen.count(CELEBRATE) && w.last.empty());       // empty, not replaced
    w.run(300);
    CHECK(!w.seen.count(CELEBRATE));
    answer({battery});
    CHECK(w.last.empty() || !w.seen.count(CELEBRATE));
  }
  answer({}, {{"low_battery", "Another one"}});
  CHECK(w.seen.count(CELEBRATE));

  answer({{"smoke", "Attic", 0, 10}});
  w.run(100);
  answer({}, {{"smoke", "Attic"}});
  answer({{"smoke", "Attic", 0, 10}});
  CHECK(w.last == "SMOKE: Attic!");
}

// "Got it" survives a restart: what matters is the time from Home Assistant
static void test_got_it_after_a_restart() {
  const Notification plant{"thirsty_plant", "Monstera", 5, 2};
  auto at = [&](double time) {
    Report r = report({plant});
    r.time = time;
    return r;
  };
  const double start = 1798038600;
  World before;
  before.brain.setLinked(true);
  before.brain.setReport(at(start), before.now);
  before.run(2);
  CHECK(before.brain.gotIt(before.now) && before.brain.quietChanged && before.brain.quietList().size() == 1);

  auto restarted = [&](double time, bool gone = false) {
    World w;
    w.brain.restoreQuiet(before.brain.quietList());
    w.brain.setLinked(true);
    if (gone) {
      Report r = at(time - 30);
      r.notifications.clear();
      r.silent = {{"thirsty_plant", "Monstera"}};            // still starting up
      w.brain.setReport(r, w.now);
      w.run(30);
    }
    w.brain.setReport(at(time), w.now);
    w.run(900);
    return w.spoken;
  };
  CHECK(restarted(start + 3600) == 0);
  CHECK(restarted(start + 3600, true) == 0);
  CHECK(restarted(start + 4 * 3600 + 60) > 0);
  CHECK(restarted(start + 4 * 3600 - 300) > 0);              // it ends while it is running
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

  // Each weather has its own animation, which is never "something cute" or a notification
  const std::pair<const char *, Anim> shows[] = {{"sunny", SUNBATHE}, {"clear-night", STARGAZE}, {"partlycloudy", CLOUD_RIDE},
    {"rainy", RAIN}, {"lightning", THUNDER}, {"snowy", SNOW_DAY}, {"fog", IN_FOG}, {"windy", BLOWN}};
  for (auto &now : shows) {
    World v;
    v.brain.setLinked(true);
    v.brain.setReport(report({}, 14, now.first), v.now);
    v.run(1800);
    for (auto &other : shows) CHECK(v.seen.count(other.second) == (other.second == now.second));
  }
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

// Varied uses the sentences of all three
static void test_varied() {
  World w;
  w.brain.behaviour = VARIED;
  w.brain.setLinked(true);
  int times[VOICES] = {};
  for (int n = 0; n < 60; n++) {
    w.brain.simulate(report(), w.now);
    w.run(20);
    w.last = "";
    w.brain.simulate(report({{"too_cold", "Office", 14, 2}}), w.now);
    w.run(0.1f);
    int voice = -1;
    for (int b = 0; b < VOICES; b++)
      for (int i = 0; i < MAX_LINES && SAYINGS[b][TOO_COLD][i] != nullptr; i++) {
        std::string s = SAYINGS[b][TOO_COLD][i];
        if (s.find("{room}") != std::string::npos) s.replace(s.find("{room}"), 6, "Office");
        if (s.find("{value}") != std::string::npos) s.replace(s.find("{value}"), 7, "14\xC2\xB0" "C");
        if (s == w.last) voice = b;
      }
    CHECK(voice >= 0);
    if (voice >= 0) times[voice]++;
  }
  for (int t : times) CHECK(t >= 8);
}

// It answers the doorbell at once, even asleep, but not during an emergency
static void test_doorbell_and_music() {
  for (float hour : {15.0f, 3.0f}) {
    World w;
    w.brain.setLinked(true);
    w.brain.setReport(report({}, hour), w.now);
    w.run(30);
    w.seen.clear();
    w.last = "";
    w.brain.ring(w.now);
    w.run(0.2f);
    CHECK(!w.last.empty());
    w.run(2);                                    // it takes a moment to get up
    CHECK(w.seen.count(DOORBELL));
    w.brain.setReport(report({{"smoke", "Kitchen", 0, 10}}, hour), w.now);
    w.run(1);
    w.seen.clear();
    w.brain.ring(w.now);
    w.run(5);
    CHECK(!w.seen.count(DOORBELL));
  }
  World w;
  w.brain.setLinked(true);
  Report r = report();
  r.music = true;
  w.brain.setReport(r, w.now);
  w.run(600);
  CHECK(w.seen.count(DANCE) && w.spoken > 3 && w.spoken < 30);
  // A battery that is only "low" gets the sentences without a number
  for (int i = 0; i < 20; i++) {
    w.brain.simulate(report(), w.now);
    w.run(20);
    w.brain.simulate(report({{"low_battery", "Remote", NAN, 0.5f}}), w.now);
    w.run(0.1f);
    CHECK(w.last.find("Remote") != std::string::npos && w.last.find("nan") == std::string::npos);
  }
  CHECK(esphome::espet::parse_report("3|13.5||21|music;;1;0|low_battery;Remote;nan;0.5", r));
  CHECK(r.music && std::isnan(r.notifications[0].value));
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

// All rows of a drawing have the same length and known colours, and a hat that fits follows the ball
static void test_art() {
  for (auto &hat : HATS)
    for (int r = 0; r < 44 && hat.rows[r] != nullptr; r++) {
      CHECK(strlen(hat.rows[r]) == strlen(hat.rows[0]));
      CHECK(strspn(hat.rows[r], ".bwodhlariyvgscpuneq") == strlen(hat.rows[r]));
    }
  for (auto &eyes : EYES)
    for (int r = 0; r < 14 && eyes.rows[r] != nullptr; r++) CHECK(strlen(eyes.rows[r]) == strlen(eyes.rows[0]));

  Look look;
  while (strcmp(HATS[look.hat].name, "Astronaut")) look.hat++;
  CHECK(HATS[look.hat].fits);
  auto height = [&](float stretch) {
    Renderer r(60, 60);
    Pose p;
    p.sy = stretch;
    r.draw(look, p);
    int n = 0;
    for (int y = 0; y < r.h; y++) {
      bool any = false;
      for (int x = 0; x < r.w; x++) any |= r.row(y)[x] >= HAT_LINE && r.row(y)[x] <= HAT_ACCENT;
      n += any;
    }
    return n;
  };
  CHECK(height(0.5f) < height(1) * 6 / 10 && height(0.5f) > height(1) * 4 / 10);
}

// Animations change the eyes, but glasses stay on and a cyclops never grows a second eye
static void test_worn_eyes() {
  CHECK(!strcmp(EYES[CYCLOPS_LOOK].name, "Cyclops") && !strcmp(EYES[CLOSED_EYES].name, "Closed"));
  int worn = 0;
  for (int chosen = 0; chosen < EYES_COUNT; chosen++) {
    worn += EYES[chosen].worn;
    for (int a = 0; a < ANIMS; a++) {
      Player player;
      player.play((Anim) a, 0);
      for (float now = 0; now < 8; now += 0.05f) {
        const int asked = player.pose(now).eyes, shown = eyesFor(chosen, asked);
        if (EYES[chosen].worn) CHECK(shown == chosen);
        else if (chosen == CYCLOPS_LOOK) CHECK(shown == chosen || shown == CYCLOPS_CLOSED);
        else CHECK(shown == (asked < 0 ? chosen : asked));
      }
    }
  }
  CHECK(worn == 7);
}

// The background that shows the weather, and the screen that goes off when everybody is out
static void test_outside() {
  World w;
  w.brain.setLinked(true);
  const char *const all[] = {"", "sunny", "clear-night", "partlycloudy", "cloudy", "rainy", "pouring", "lightning", "lightning-rainy", "snowy", "fog", "windy"};
  const int sizes[][2] = {{60, 60}, {67, 120}, {80, 60}, {30, 20}};
  for (auto &size : sizes) {
    Renderer r(size[0], size[1]);
    std::vector<uint8_t> background(size[0] * size[1]);
    for (auto *weather : all)
      for (float hour = -1; hour < 24; hour += 2.5f) {
        w.brain.setReport(report({}, hour, weather), w.now);
        const Sky sky = w.brain.sky(w.now);
        Scene::setPalette(OUTSIDE, r, sky);
        for (float t = 0; t < 8; t += 0.4f) Scene::draw(OUTSIDE, t, r.w, r.h, r.floor, background.data(), 1 + (int)t % 2, sky);
        for (uint8_t ink : background) CHECK(ink >= SCENE && ink < INKS);
      }
  }
  Report r = report({}, 17, "snowy");
  r.sun = -3;
  w.brain.setReport(r, w.now);
  CHECK(w.brain.sky(w.now).sun == -3 && w.brain.sky(w.now).snow && !w.brain.sky(w.now).rain);
  CHECK(Sky::usualSun(13) > 30 && Sky::usualSun(1) < -30);
}

// Rain that is coming and a high power use are notifications like the others
static void test_looking_ahead() {
  World w;
  w.brain.setLinked(true);
  Report dry = report();
  dry.open = "Bedroom";
  std::string kinds;
  auto live = [&](Report r, float minutes, float rain) {
    int told = 0;
    w.seen.clear();
    for (float t = 0; t < minutes; t++) {
      Report now = r;
      w.brain.setForecast(rain, w.now);
      w.brain.complete(now, w.now);
      w.brain.setReport(now, w.now);
      kinds = now.notifications.empty() ? "" : now.notifications[0].kind;
      w.brain.diary.clear();
      w.run(60);
      for (size_t at = 0; (at = w.brain.diary.find("Message (", at)) != std::string::npos; at++) told++;
    }
    return told;
  };
  CHECK(live(dry, 30, -1) == 0);                 // no rain
  CHECK(live(dry, 30, 110) == 0);                // too early
  CHECK(live(report(), 30, 40) == 0);            // nothing is open
  w.brain.lookAhead = false;
  CHECK(live(dry, 30, 40) == 0);
  w.brain.lookAhead = true;
  int told = live(dry, 60, 40);
  CHECK(kinds == "rain_soon" && told >= 3 && told <= 12);       // after 5, 10, 20, 30 turns...
  live(dry, 2, -1);
  CHECK(!w.seen.count(CELEBRATE));               // the rain went elsewhere, nobody closed it
  live(dry, 20, 40);
  live(report({{"rain_in", "Bedroom", 3, 4}}), 2, 0);
  CHECK(!w.seen.count(CELEBRATE));               // it came in
  live(report(), 20, -1);
  live(dry, 20, 40);
  live(report(), 2, 40);
  CHECK(w.seen.count(CELEBRATE));                // closed in time

  Report much = report(), kettle = report();
  much.power = 4200;
  kettle.power = 900;
  CHECK(live(much, 10, -1) == 0);                // a kettle is no news
  live(kettle, 5, -1);
  told = live(much, 75, -1);
  CHECK(kinds == "high_power" && told >= 3 && told <= 12);
  live(report(), 2, -1);
  CHECK(!w.seen.count(CELEBRATE));               // the meter stopped answering
  live(kettle, 2, -1);
  CHECK(w.seen.count(CELEBRATE));
}

static void test_nobody_home() {
  World w;
  w.brain.setLinked(true);
  auto out = [&](bool out, std::vector<Notification> list = {}) {
    Report r = report(list);
    r.out = out;
    w.brain.setReport(r, w.now);
  };
  out(false);
  w.run(400);
  CHECK(!w.brain.nobodyHome(w.now));
  out(true);
  w.run(200);
  CHECK(!w.brain.nobodyHome(w.now));             // a phone may lose its place for a moment
  out(true);
  w.run(110);
  CHECK(w.brain.nobodyHome(w.now));
  out(true, {{"smoke", "Attic", 0, 10}});
  CHECK(!w.brain.nobodyHome(w.now));
  out(true);
  w.brain.setLinked(false);
  CHECK(!w.brain.nobodyHome(w.now));
  w.brain.setLinked(true);
  CHECK(w.brain.nobodyHome(w.now));
  out(false);
  CHECK(!w.brain.nobodyHome(w.now));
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
  test_clear_sentences();
  test_seasons();
  test_welcome();
  test_got_it();
  test_repeats();
  test_shares();
  test_diary();
  test_event_time();
  test_silent_sensors();
  test_got_it_after_a_restart();
  test_emergency();
  test_lost_link();
  test_day();
  test_night();
  test_check();
  test_manual();
  test_doorbell_and_music();
  test_zen();
  test_varied();
  test_drawing();
  test_worn_eyes();
  test_art();
  test_outside();
  test_nobody_home();
  test_looking_ahead();
  printf(failures ? "%d checks failed\n" : "All good\n", failures);
  return failures ? 1 : 0;
}
