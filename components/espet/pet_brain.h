// Decides what the pet does and says. Plain C++ with no library, so it can be tested on a PC.
//
// Every `interval` seconds it does one thing: talk about a problem, talk about the weather, or
// something cute. In between it rests: it sleeps at night and just stands there by day.
#pragma once
#include <stdio.h>
#include <string>
#include <vector>
#include "pet_anim.h"
#include "report.h"

namespace pet_core {

using esphome::espet::Problem;
using esphome::espet::Report;

enum Behaviour { COMPANION, DRAMA_QUEEN, ZEN_PLANT, BEHAVIOURS };

enum Topic {
  // Problems, in the same order as PROBLEM_INFO
  TOO_COLD, TOO_HOT, STALE, TOO_HUMID, TOO_DRY, LEFT_OPEN, RAIN_IN, LIGHT_ON, LOW_BATTERY, CHORE,
  LEAK, SMOKE, GAS, MONOXIDE, PROBLEMS,
  // Weather, in the same order as WEATHER_INFO
  SUNNY = PROBLEMS, CLEAR_NIGHT, CLOUDY, RAINY, STORMY, SNOWY, FOGGY, WINDY, WEATHER_END,
  // The rest
  FIXED = WEATHER_END, NO_LINK, CHECKING, ALL_GOOD, TOPICS
};

struct ProblemInfo {
  const char *name;           // as sent by detect.jinja
  Anim show;
  const char *value;          // how to write {value}
};
const ProblemInfo PROBLEM_INFO[PROBLEMS] = {
  {"too_cold", SHIVER, "%.1f\xC2\xB0"}, {"too_hot", MELT, "%.1f\xC2\xB0"}, {"stale_air", STALE_AIR, "%.0f ppm"},
  {"too_humid", STALE_AIR, "%.0f%%"},     {"too_dry", FAINT, "%.0f%%"},      {"left_open", DOOR_OPEN, "%.0f min"},
  {"rain_in", RAIN, "%.0f min"},        {"light_on", DISCO, "%.0f"},       {"low_battery", YAWN, "%.0f%%"},
  {"chore", BIN_DAY, "%.0f"},           {"water_leak", STARTLED, "%.0f"},  {"smoke", STARTLED, "%.0f"},
  {"gas", STARTLED, "%.0f"},            {"carbon_monoxide", STARTLED, "%.0f"},
};

struct WeatherInfo {
  const char *name;           // a Home Assistant weather condition
  Topic topic;
};
const WeatherInfo WEATHER_INFO[] = {
  {"sunny", SUNNY}, {"clear-night", CLEAR_NIGHT}, {"cloudy", CLOUDY}, {"partlycloudy", CLOUDY},
  {"rainy", RAINY}, {"pouring", RAINY}, {"hail", RAINY}, {"lightning", STORMY}, {"lightning-rainy", STORMY},
  {"snowy", SNOWY}, {"snowy-rainy", SNOWY}, {"fog", FOGGY}, {"windy", WINDY}, {"windy-variant", WINDY},
};
const Anim WEATHER_SHOWS[] = {SUNBATHE, LOOK_AROUND, WANDER, RAIN, STARTLED, SHIVER, LOOK_AROUND, DOOR_OPEN};

// What it says. {room} and {value} are filled in; for the weather, {value} is the temperature
// outside. Edit freely.
constexpr int LINES = 3;
const char *const SAYINGS[BEHAVIOURS][TOPICS][LINES] = {
  { // Companion
   {"Brr, the {room} is a bit cold.", "{value} in the {room}. Blanket time?", "Could we warm up the {room}?"},
   {"Phew, the {room} is warm.", "{value} in the {room}. Some shade?", "The {room} could use a breeze."},
   {"The {room} feels stuffy.", "Shall we open a window in the {room}?", "{value} in the {room}. Fresh air?"},
   {"The {room} is a bit damp.", "{value} humidity in the {room}.", "Shall we air out the {room}?"},
   {"The air in the {room} is dry.", "Only {value} humidity in the {room}.", "The plants in the {room} are thirsty."},
   {"Something is open in the {room}.", "The {room} has been open for {value}.", "Is someone coming in? {room}!"},
   {"It's raining in! {room}!", "Quick, close up the {room}!", "Rain, and the {room} is open!"},
   {"We left a light on in the {room}.", "Nobody's home, but the {room} is lit.", "Shall we turn off the {room}?"},
   {"{room} is getting tired: {value}.", "New battery for {room}?", "{room} needs a battery soon."},
   {"{room}!", "Don't forget: {room}", "Shall we do this? {room}"},
   {"WATER LEAK: {room}!", "WATER LEAK: {room}!", "WATER LEAK: {room}!"},
   {"SMOKE: {room}!", "SMOKE: {room}!", "SMOKE: {room}!"},
   {"GAS: {room}!", "GAS: {room}!", "GAS: {room}!"},
   {"CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!"},
   {"{value} and sunny. Let's go out!", "What a lovely sun!", "Sunny outside, {value}."},
   {"So many stars tonight.", "A clear night, {value}.", "Can you see the moon?"},
   {"A few clouds, {value}.", "That cloud looks like me!", "{value} outside, cloudy."},
   {"Take an umbrella!", "It's raining, {value}.", "Cosy rainy day, isn't it?"},
   {"Was that thunder?", "Stay in with me, it's stormy.", "Eek, lightning!"},
   {"It's snowing!", "Snowman? {value} outside!", "Everything is white!"},
   {"I can't see far, it's foggy.", "Foggy, {value}. Careful out there.", "Where did the street go?"},
   {"Hold on to your hat!", "It's windy, {value}.", "Whoosh! Listen to that wind."},
   {"Much better, thank you!", "Aww, thanks!", "You're the best!"},
   {"I can't feel the house...", "Hello? Is anyone there?", "I think I'm lost."},
   {"Let me check...", "Having a look around...", "One moment..."},
   {"All good at home!", "Everything is fine!", "The house is happy, so am I."}},
  { // Drama queen
   {"The {room} is SOOO cold! I'm DYING!", "{value}?! Tell my story.", "I've seen warmer glaciers than the {room}!"},
   {"I'm MELTING! The {room} is lava!", "{value} in the {room}! Fetch my fan!", "Is the {room} on the SUN?!"},
   {"Air! I need AIR! {room}!", "The {room}... so stuffy... goodbye...", "{value}! Who breathed it all?!"},
   {"The {room} is a SWAMP!", "{value}! My hair is RUINED!", "I'm growing MOSS in the {room}!"},
   {"The {room} is a DESERT!", "{value}! I'm turning to DUST!", "Water... {room}... water..."},
   {"The {room} is open! We'll be ROBBED!", "Open for {value}! The SCANDAL!", "Are we heating the whole street?!"},
   {"It's raining IN the {room}!", "The {room}! We're SINKING!", "Fetch the lifeboats! {room}!"},
   {"The {room} is lit for NOBODY!", "Do we OWN the power plant?! {room}!", "A light! In the {room}! ALONE!"},
   {"{room} is DYING! {value} left!", "Farewell, sweet {room}...", "A battery! For {room}! Hurry!"},
   {"{room}! Must I do EVERYTHING?", "{room}! NOW! Please!", "I can't live like this! {room}!"},
   {"WATER LEAK: {room}!", "WATER LEAK: {room}!", "WATER LEAK: {room}!"},
   {"SMOKE: {room}!", "SMOKE: {room}!", "SMOKE: {room}!"},
   {"GAS: {room}!", "GAS: {room}!", "GAS: {room}!"},
   {"CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!"},
   {"Finally, a SPOTLIGHT worthy of me!", "{value}! My sunglasses! NOW!", "The sun came out to see ME."},
   {"The stars are jealous of me.", "{value}, and the moon is MY moon.", "I shall sing to the night!"},
   {"Clouds. How DARE they.", "{value} and grey, like my SOUL.", "Who dimmed the sky?!"},
   {"The sky weeps for ME.", "Rain! My crown will RUST!", "{value} and soaking. Tragic."},
   {"The heavens are FURIOUS!", "Thunder! Hold me!", "Was that lightning for ME?!"},
   {"SNOW! We're trapped FOREVER!", "{value}! Fetch my furs!", "White is SO my colour."},
   {"I've gone BLIND! Oh, it's fog.", "The world has VANISHED!", "How mysterious I look in fog."},
   {"The wind! My CROWN!", "I'm being blown AWAY!", "{value} and a HURRICANE!"},
   {"You SAVED me!", "My hero! *swoons*", "I shall live another day!"},
   {"I can't feel my legs!", "ABANDONED! Again!", "Is this... the end?"},
   {"Silence! I'm investigating.", "I sense... something...", "Let me consult my instincts!"},
   {"Nothing wrong?! How BORING.", "Perfection. Like me.", "All is well. Applause, please."}},
  { // Zen plant
   {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"},
   {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"},
   {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"},
   {"{room}", "{room}", "{room}"},
   {"WATER LEAK: {room}!", "WATER LEAK: {room}!", "WATER LEAK: {room}!"},
   {"SMOKE: {room}!", "SMOKE: {room}!", "SMOKE: {room}!"},
   {"GAS: {room}!", "GAS: {room}!", "GAS: {room}!"},
   {"CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!", "CARBON MONOXIDE: {room}!"},
   {"{value}", "{value}", "{value}"}, {"{value}", "{value}", "{value}"}, {"{value}", "{value}", "{value}"},
   {"{value}", "{value}", "{value}"}, {"{value}", "{value}", "{value}"}, {"{value}", "{value}", "{value}"},
   {"{value}", "{value}", "{value}"}, {"{value}", "{value}", "{value}"},
   {"", "", ""}, {"...", "...", "..."}, {"...", "...", "..."}, {"Om.", "Om.", "Om."}},
};

struct Character {
  const char *name;
  int color, eyes, hat;       // default look
  int complains, weather;     // chances in 100 to talk about a problem, or about the weather
};
const Character CHARACTERS[BEHAVIOURS] = {
  {"companion", 0, ROUND_EYES, 3, 50, 15},
  {"drama_queen", 3, SPARKLY_EYES, 2, 65, 15},
  {"zen_plant", 0, ROUND_EYES, 1, 25, 10},
};

class Brain {
 public:
  Player player;
  int behaviour = COMPANION;
  float interval = 15;                   // seconds between two things it does
  float sleepFrom = 22, sleepTo = 8;     // hours. The same twice = never sleeps

  // --- What it knows ---
  void setReport(const Report &r, float now) {
    real_ = r;
    realAt_ = now;
    if (!faking_) learn_(now);
    if (checking_) answered_ = true;
  }
  void setLinked(bool linked) { linked_ = linked; }
  // Pretend this is what Home Assistant said, for testing. stopSimulating() goes back to reality.
  void simulate(const Report &r, float now) {
    fake_ = r;
    faking_ = true;
    fakeAt_ = now;
    learn_(now);
  }
  void stopSimulating() {
    faking_ = false;
    known_ = real_.problems;             // no cheering for a problem that never was
    news_.clear();
    solved_ = false;
  }

  float hour(float now) const {
    const Report &r = active_();
    return r.hour < 0 ? -1 : fmodf(r.hour + (now - (faking_ ? fakeAt_ : realAt_)) / 3600, 24);
  }
  bool night(float now) const { return within_(hour(now), sleepFrom, sleepTo); }

  // --- What it is asked to do ---
  // Plays once, or for a few seconds if the animation is an endless one
  void play(Anim a, float now) {
    player.play(a, now);
    busyUntil_ = now + (ANIM_INFO[a].length > 0 ? ANIM_INFO[a].length : ANIM_INFO[a].in + 6);
    playing_ = true;
  }
  // Repeats one animation until release()
  void hold(Anim a, float now) {
    held_ = a;
    holding_ = true;
    player.play(a, now);
    busyUntil_ = now + repeatAfter_(a);
  }
  void release(float now) {
    if (!holding_) return;
    holding_ = false;
    playing_ = false;
    rest_(now);
  }
  bool holding() const { return holding_; }
  // "How is the house?" It looks around, then always answers. Ask Home Assistant at the same
  // time and give the answer to setReport().
  bool check(float now) {
    if (checking_) return false;         // one at a time
    checking_ = askCheck_ = true;
    answered_ = false;
    checkedAt_ = now;
    holding_ = false;
    return true;
  }

  // Call once per frame. Returns true when `say` has something new to say.
  bool update(float now, std::string &say) {
    if (nextAct_ < 0) nextAct_ = now + 6;
    if (linked_ || faking_) unlinkedAt_ = now;

    if (holding_) {
      if (now >= busyUntil_) {
        if (ANIM_INFO[held_].length > 0) player.play(held_, now);
        busyUntil_ = now + repeatAfter_(held_);
      }
      return false;
    }

    if (checking_) {
      if (askCheck_) {
        askCheck_ = false;
        return show_(LOOK_AROUND, CHECKING, {}, now, say);
      }
      float waited = now - checkedAt_;
      if (waited < ANIM_INFO[LOOK_AROUND].length || (!answered_ && waited < 8)) return false;
      checking_ = false;
      news_.clear();
      solved_ = false;
      if (!answered_) return show_(LOST, NO_LINK, {}, now, say);
      if (active_().problems.empty()) return show_(JUMP, ALL_GOOD, {}, now, say);
      turn_ = 0;
      return complain_(now, say);
    }

    // News interrupts whatever it was doing, even its sleep
    if (!news_.empty() && now >= newsUntil_) {
      Problem p = news_.front();
      news_.erase(news_.begin());
      newsUntil_ = now + 8;
      return tell_(p, now, say);
    }
    if (solved_ && now >= newsUntil_) {
      solved_ = false;
      newsUntil_ = now + 5;
      return show_(behaviour == ZEN_PLANT ? JUMP : CELEBRATE, FIXED, {}, now, say);
    }

    if (playing_ && now < busyUntil_) return false;
    playing_ = false;
    bool lost = now - unlinkedAt_ >= 45;  // a short interruption goes unnoticed
    if (lost != wasLost_) nextAct_ = lost ? now : now + interval;
    wasLost_ = lost;
    if (!lost) rest_(now);
    if (lost) {
      if (now < nextAct_) return false;
      nextAct_ = now + 60;
      player.play(LOST, now);
      say = line_(NO_LINK, {}, now);
      return true;
    }

    if (now < nextAct_) return false;
    nextAct_ = now + interval;
    return act_(now, say);
  }

 private:
  Report real_, fake_;
  float realAt_ = 0, fakeAt_ = 0;
  bool linked_ = false, faking_ = false, holding_ = false, playing_ = false;
  bool checking_ = false, askCheck_ = false, answered_ = false, wasLost_ = false;
  Anim held_ = IDLE;
  std::vector<Problem> known_, news_;     // what it already told you about, and what it still has to
  bool solved_ = false;
  size_t turn_ = 0;
  float busyUntil_ = 0, nextAct_ = -1, unlinkedAt_ = 0, checkedAt_ = 0, newsUntil_ = 0;
  uint32_t seed_ = 2463534242u;

  // When it last announced each problem, so a value that hovers around a limit isn't news every minute
  struct Told { std::string kind, room; float at; };
  std::vector<Told> told_;

  const Report &active_() const { return faking_ ? fake_ : real_; }
  static float repeatAfter_(Anim a) { return ANIM_INFO[a].length > 0 ? ANIM_INFO[a].length + 0.7f : 1e9f; }
  static bool within_(float hour, float from, float to) {
    if (hour < 0 || from == to) return false;
    return from < to ? hour >= from && hour < to : hour >= from || hour < to;
  }
  static bool has_(const std::vector<Problem> &list, const Problem &p) {
    for (auto &q : list)
      if (q.kind == p.kind && q.room == p.room) return true;
    return false;
  }

  // Compares the new report with what it knew
  void learn_(float now) {
    const std::vector<Problem> &problems = active_().problems;
    news_.clear();
    for (auto &p : problems) {
      if (topicOf_(p.kind) < 0 || has_(known_, p)) continue;
      Told *told = nullptr;
      for (auto &t : told_)
        if (t.kind == p.kind && t.room == p.room) told = &t;
      if (told != nullptr && !faking_ && p.severity < 9 && now - told->at < 600) continue;
      if (told == nullptr) {
        if (told_.size() >= 16) told_.erase(told_.begin());
        told_.push_back({p.kind, p.room, now});
      } else {
        told->at = now;
      }
      if (news_.size() < 2) news_.push_back(p);     // the rest gets its turn later
    }
    // A full list may have pushed a problem out, which doesn't mean it is fixed
    if (problems.size() < Report::MAX_PROBLEMS)
      for (auto &p : known_)
        if (topicOf_(p.kind) >= 0 && !has_(problems, p) && (faking_ || now - cheeredAt_ > 60)) {
          solved_ = true;
          cheeredAt_ = now;
        }
    known_ = problems;
  }
  float cheeredAt_ = -1000;

  // One turn: a problem, the weather, or something cute
  bool act_(float now, std::string &say) {
    const Report &r = active_();
    const Character &me = CHARACTERS[behaviour];
    if (!r.problems.empty() && r.problems[0].severity >= 9) {      // an emergency
      turn_ = 0;
      return complain_(now, say);
    }
    if (night(now) && random_(now) % 4 != 0) return false;         // mostly sleeps through
    int dice = random_(now) % 100;
    if (!r.problems.empty() && dice < me.complains) return complain_(now, say);
    int sky = weatherOf_(r.weather);
    if (sky >= 0 && dice >= 100 - me.weather) return show_(WEATHER_SHOWS[sky - SUNNY], sky, {"", "", r.outside, 0}, now, say);
    play(cute_(now), now);
    return false;
  }

  Anim cute_(float now) {
    static const Anim OFTEN[] = {LOOK_AROUND, LOOK_AROUND, WANDER, WANDER, YAWN, JUMP, ROLL, DANCE,
                                 SNEEZE, HICCUPS, CHASE_FLY, BUBBLE_GUM, BUBBLE_GUM, PEEKABOO};
    static const Anim RARE[] = {GLASS, SPLIT, SPOOKY, BALLOON, DISCO};
    float h = hour(now);
    bool meal = within_(h, 8, 9) || within_(h, 12, 14) || within_(h, 20, 21);
    if (meal && random_(now) % 4 == 0) return SNACK;
    if (random_(now) % 150 == 0) return RARE[random_(now) % 5];
    return OFTEN[random_(now) % 14];
  }

  // The problems take turns, worst first
  bool complain_(float now, std::string &say) {
    const std::vector<Problem> &problems = active_().problems;
    for (size_t i = 0; i < problems.size(); i++) {
      const Problem &p = problems[turn_++ % problems.size()];
      if (topicOf_(p.kind) >= 0) return tell_(p, now, say);
    }
    return false;
  }
  bool tell_(const Problem &p, float now, std::string &say) {
    int topic = topicOf_(p.kind);
    return show_(PROBLEM_INFO[topic].show, topic, p, now, say);
  }
  bool show_(Anim a, int topic, const Problem &p, float now, std::string &say) {
    play(a, now);
    nextAct_ = now + interval;
    say = line_(topic, p, now);
    return !say.empty();
  }

  void rest_(float now) {
    Anim rest = night(now) ? SLEEP : IDLE;
    if (player.current() != rest) player.play(rest, now);
  }
  uint32_t random_(float now) {
    seed_ ^= (uint32_t)(now * 1000);
    seed_ ^= seed_ << 13;
    seed_ ^= seed_ >> 17;
    seed_ ^= seed_ << 5;
    if (seed_ == 0) seed_ = 1;
    return seed_ >> 3;
  }
  static int topicOf_(const std::string &kind) {
    for (int i = 0; i < PROBLEMS; i++)
      if (kind == PROBLEM_INFO[i].name) return i;
    return -1;
  }
  static int weatherOf_(const std::string &name) {
    for (auto &w : WEATHER_INFO)
      if (name == w.name) return w.topic;
    return -1;
  }
  std::string line_(int topic, const Problem &p, float now) {
    int pick = random_(now) % LINES;
    // Weather without a temperature: choose a line that doesn't need one
    if (topic >= PROBLEMS && std::isnan(p.value))
      for (int i = 0; i < LINES && std::string(SAYINGS[behaviour][topic][pick]).find("{value}") != std::string::npos; i++)
        pick = (pick + 1) % LINES;
    std::string s = SAYINGS[behaviour][topic][pick];
    if (topic >= PROBLEMS && std::isnan(p.value) && s.find("{value}") != std::string::npos) return "";
    char value[24];
    if (topic == LEFT_OPEN && p.value >= 120) snprintf(value, sizeof value, "%.0f hours", p.value / 60);
    else if (topic < PROBLEMS) snprintf(value, sizeof value, PROBLEM_INFO[topic].value, p.value);
    else snprintf(value, sizeof value, "%.0f\xC2\xB0", p.value);
    replace_(s, "{room}", p.room);
    replace_(s, "{value}", value);
    return s;
  }
  static void replace_(std::string &s, const std::string &from, const std::string &to) {
    size_t at = s.find(from);
    if (at != std::string::npos) s.replace(at, from.size(), to);
  }
};

}  // namespace pet_core
