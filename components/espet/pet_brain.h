// Decides what the pet does and says. Plain C++ with no library, so it can be tested on a PC.
//
// Every `interval` seconds it does one thing: give a notification, some good news, talk about
// the weather, or something cute. In between it rests: it sleeps at night and just stands there by day.
#pragma once
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "pet_anim.h"
#include "pet_bubble.h"
#include "pet_sayings.h"
#include "pet_scene.h"
#include "report.h"

namespace pet_core {

using esphome::espet::Notification;
using esphome::espet::Report;

struct NotificationInfo {
  const char *name;           // as sent by detect.jinja
  Anim show;
  const char *value;          // how to write {value}
};
const NotificationInfo NOTIFICATION_INFO[NOTIFICATIONS] = {
  {"too_cold", SHIVER, "%.1f\xC2\xB0"}, {"too_hot", MELT, "%.1f\xC2\xB0"}, {"stale_air", STALE_AIR, "%.0f ppm"},
  {"too_humid", STALE_AIR, "%.0f%%"},     {"too_dry", FAINT, "%.0f%%"},      {"left_open", DOOR_OPEN, "%.0f min"},
  {"rain_in", RAIN, "%.0f min"},        {"light_on", DISCO, "%.0f"},       {"low_battery", YAWN, "%.0f%%"},
  {"chore", BIN_DAY, "%.0f"},           {"thirsty_plant", MELT, "%.0f%%"},
  {"left_on", STARTLED, "%.0f min"},    {"too_warm_inside", MELT, "%.0f\xC2\xB0"},
  {"rain_soon", RAIN, "%.0f min"},      {"high_power", STARTLED, "%.1f kW"},
  {"dusty_air", SNEEZE, "%.0f \xC2\xB5g"}, {"fumes", STALE_AIR, "%.0f"},
            {"water_leak", STARTLED, "%.0f"},  {"smoke", STARTLED, "%.0f"},
  {"gas", STARTLED, "%.0f"},            {"carbon_monoxide", STARTLED, "%.0f"},
  // Good news
  {"good_temperature", RELIEVED, "%.1f\xC2\xB0"}, {"good_air", RELIEVED, "%.0f ppm"},
  {"good_humidity", RELIEVED, "%.0f%%"}, {"all_closed", RELIEVED, "%.0f"}, {"good_batteries", RELIEVED, "%.0f%%"},
  {"good_plant", RELIEVED, "%.0f%%"},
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
const Anim WEATHER_SHOWS[] = {SUNBATHE, STARGAZE, CLOUD_RIDE, RAIN, THUNDER, SNOW_DAY, IN_FOG, BLOWN};

// Special days, and what the pet does then
struct Occasion {
  int from, to;               // 1224 = the 24th of December
  Topic topic;
  Anim show;
};
const Occasion OCCASIONS[] = {
  {1224, 1226, XMAS, CELEBRATE}, {1231, 1231, NEW_YEAR, CELEBRATE}, {101, 101, NEW_YEAR, CELEBRATE},
  {1031, 1031, HALLOWEEN, SPOOKY},
};
struct Birthday { std::string name; int date; };

struct Character {
  const char *name;
  int color, eyes, hat;       // default look
  int complains, goodNews, weather;   // chances in 100 to talk about each
};
const Character CHARACTERS[BEHAVIOURS] = {
  {"companion", 0, ROUND_EYES, 3, 45, 20, 15},
  {"drama_queen", 3, SPARKLY_EYES, 2, 60, 15, 15},
  {"zen_plant", 0, ROUND_EYES, 1, 25, 10, 10},
  {"varied", 0, ROUND_EYES, 3, 45, 20, 15},      // keeps the look you have
};

class Brain {
 public:
  Player player;
  int behaviour = COMPANION;
  bool goodNews = true;                  // also say when things are fine
  bool seasons = true;                   // hats and wishes on special days
  std::vector<Birthday> birthdays;
  bool welcome = true;                   // greet people who come home
  float snooze = 4 * 3600;               // how long "got it" keeps one notification quiet
  float interval = 15;                   // seconds between two things it does
  int repeatMin = 5, repeatMax = 30;     // turns before it mentions the same thing again: 5, 10, 20, 30, 30...
  bool lookAhead = true;                 // say that rain is coming when something is open
  float powerMax = 3000, powerAfter = 900;   // W, and seconds above it before it says so
  float eventTime = 8;                   // seconds that a sentence and its animation last, at least
  float sleepFrom = 22, sleepTo = 8;     // hours. The same twice = never sleeps

  // --- What it knows ---
  void setReport(const Report &r, float now) {
    real_ = r;
    realAt_ = now;
    if (!r.out) outSince_ = -1;
    else if (outSince_ < 0) outSince_ = now;
    if (!faking_) learn_(now);
    meet_(r.people, now);
    if (checking_) answered_ = true;
  }
  // Adds what Home Assistant can't tell in one answer: something is open and rain is coming, and a high power
  // use that lasts. From then on they are notifications like the others. Call it before setReport().
  void complete(Report &r, float now) {
    if (lookAhead && rainAt_ >= 0 && now - forecastAt_ < 3600 && rainAt_ - now < 5400 && !r.open.empty())
      insert_(r, {"rain_soon", r.open, rainAt_ > now ? (rainAt_ - now) / 60 : 0, 1.5f});
    if (std::isnan(r.power)) {
      r.silent.push_back({"high_power", ""});
    } else if (r.power <= powerMax) {
      powerSince_ = -1;
    } else {
      if (powerSince_ < 0) powerSince_ = now;
      if (now - powerSince_ >= powerAfter) insert_(r, {"high_power", "", r.power / 1000, 1});
    }
  }
  // From the weather forecast: minutes until it rains, or -1
  void setForecast(float minutes, float now) {
    rainAt_ = minutes < 0 ? -1 : now + minutes * 60;
    forecastAt_ = now;
  }
  // Someone rings the doorbell
  void ring(float now) { rang_ = true; rangAt_ = now; }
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
    known_ = real_.notifications;             // no cheering for a notification that never was
    repeats_.clear();
    news_.clear();
    solved_ = false;
  }

  float hour(float now) const {
    const Report &r = active_();
    return r.hour < 0 ? -1 : fmodf(r.hour + (now - (faking_ ? fakeAt_ : realAt_)) / 3600, 24);
  }
  bool night(float now) const { return within_(hour(now), sleepFrom, sleepTo); }

  // Everybody has been out for five minutes, and nothing is urgent: the screen can be off.
  // Never when that isn't sure, for example when somebody has no phone linked.
  bool nobodyHome(float now) const {
    return linked_ && !faking_ && !holding_ && !checking_ && outSince_ >= 0 && now - outSince_ >= 300 && !emergency_();
  }
  // For the background that shows the weather
  Sky sky(float now) const {
    const Report &r = active_();
    Sky sky;
    if (hour(now) >= 0) sky.hour = hour(now);
    sky.sun = std::isnan(r.sun) ? Sky::usualSun(sky.hour) : r.sun;
    switch (weatherOf_(r.weather)) {
      case CLOUDY: sky.clouds = r.weather == "cloudy" ? 0.9f : 0.45f; break;
      case RAINY: sky.clouds = 0.9f; sky.rain = true; break;
      case STORMY: sky.clouds = 1; sky.storm = true; sky.rain = r.weather == "lightning-rainy"; break;
      case SNOWY: sky.clouds = 0.85f; sky.snow = true; break;
      case FOGGY: sky.clouds = 0.8f; sky.fog = true; break;
      case WINDY: sky.clouds = 0.4f; sky.wind = true; break;
      case CLEAR_NIGHT: sky.clouds = 0.05f; break;
      default: break;
    }
    return sky;
  }
  // Night, and nothing urgent: the screen can be dimmed
  bool quiet(float now) const {
    const Report &r = active_();
    return night(now) && (r.notifications.empty() || r.notifications[0].severity < 9);
  }
  // The hat of the day, or -1 for its own
  int seasonHat() const {
    const int today = active_().date;
    if (!seasons || today == 0 || today == ownHatOn_) return -1;
    if (birthday_() != nullptr || today == 1231 || today == 101) return PARTY_HAT;
    return today >= 1201 && today <= 1226 ? SANTA_HAT : -1;
  }
  // Someone chose a hat, so it wears that one for the rest of the day
  void keepOwnHat() { ownHatOn_ = active_().date; }

  // What it has just started to do, for the log. Read it after update() and empty it.
  std::string diary;
  // How its turns were used since the start, without the ones it slept through
  enum Use { TOLD, SHARED, WEATHER, SPECIAL, CUTE, USES };
  uint32_t turns[USES] = {};

  // --- What it is asked to do ---
  // Plays once, or for a few seconds if the animation is an endless one
  void play(Anim a, float now) {
    note_("Asked to play", a);
    start_(a, now);
  }

 private:
  void note_(const char *what, Anim a, const std::string &about = "") {
    if (!diary.empty()) diary += "; ";
    diary += std::string(what) + (about.empty() ? "" : " (" + about + ")") + ": " + ANIM_INFO[a].name;
  }
  void start_(Anim a, float now) {
    player.play(a, now);
    busyUntil_ = now + (ANIM_INFO[a].length > 0 ? ANIM_INFO[a].length : ANIM_INFO[a].in + 6);
    eventUntil_ = 0;
    playing_ = true;
  }

 public:
  // "Got it!" It stops mentioning what it has just told you, for a while or until it comes back.
  // False if it wasn't telling anything, or something too important to put off.
  bool gotIt(float now) {
    const int topic = topicOf_(lastTold_.kind);
    if (topic < 0 || topic >= LEAK || lastTold_.severity >= 9 || now - toldAt_ > longer_(15, 5)) return false;
    const uint32_t key = keyOf_(lastTold_.kind, lastTold_.room);
    for (size_t i = 0; i < quiet_.size(); i++)
      if (quiet_[i].key == key) quiet_.erase(quiet_.begin() + i--);
    if (quiet_.size() >= MAX_QUIET) quiet_.erase(quiet_.begin());
    quiet_.push_back({key, clock_(now) + snooze});
    quietChanged = true;
    lastTold_ = {};
    thank_ = true;
    return true;
  }
  // What you said "got it" to, so it can be saved and given back after a restart
  struct Quiet { uint32_t key; double until; };
  static constexpr size_t MAX_QUIET = 16;
  const std::vector<Quiet> &quietList() const { return quiet_; }
  void restoreQuiet(const std::vector<Quiet> &list) { quiet_ = list; }
  bool quietChanged = false;             // true when it should be saved. Set it back to false.

  // How long to show a sentence: long enough to read it
  float sayTime(const std::string &text) const {
    const float reading = Bubble::readingTime(text);
    return reading > eventTime ? reading : eventTime;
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
      if (active_().notifications.empty()) return show_(JUMP, ALL_GOOD, {}, now, say);
      turn_ = 0;
      return complain_(now, say, true);     // you asked, so you hear everything
    }

    if (thank_) {
      thank_ = false;
      newsUntil_ = now + longer_(4);
      return show_(PETTING, GOT_IT, {}, now, say);
    }

    // The doorbell can't wait. Only an emergency is more important.
    if (rang_) {
      rang_ = false;
      if (now - rangAt_ < 20 && !emergency_()) {
        newsUntil_ = now + longer_(8);
        return show_(DOORBELL, RANG, {"", "", NAN, 0}, now, say);
      }
    }

    // Someone came home. Only an emergency is more important.
    if (!arrived_.empty() && now - arrivedAt_ > 120) arrived_.clear();      // too late to say hello
    if (!arrived_.empty() && now >= newsUntil_ && !emergency_()) {
      Notification who{"", arrived_, NAN, 0};
      arrived_.clear();
      newsUntil_ = now + longer_(ANIM_INFO[WELCOME].length + 1);
      return show_(WELCOME, HELLO, who, now, say);
    }

    // News interrupts whatever it was doing, even its sleep
    // An emergency doesn't wait, except for another one
    const bool urgent = !news_.empty() && news_.front().severity >= 9 && lastTold_.severity < 9;
    if (!news_.empty() && (now >= newsUntil_ || urgent)) {
      Notification p = news_.front();
      news_.erase(news_.begin());
      newsUntil_ = now + longer_(8);
      return tell_(p, now, say);
    }
    if (solved_ && now >= newsUntil_) {
      solved_ = false;
      newsUntil_ = now + longer_(5);
      return show_(behaviour == ZEN_PLANT ? JUMP : CELEBRATE, FIXED, {}, now, say);
    }

    if (playing_ && now < busyUntil_) return false;
    const float length = ANIM_INFO[player.current()].length;
    if (playing_ && length > 0 && now + length / 2 < eventUntil_) {      // a short one, again
      player.play(player.current(), now);
      busyUntil_ = now + length;
      return false;
    }
    playing_ = false;
    bool lost = now - unlinkedAt_ >= 45;  // a short interruption goes unnoticed
    if (lost != wasLost_) nextAct_ = lost ? now : now + interval;
    wasLost_ = lost;
    if (!lost) rest_(now);
    if (lost) {
      if (now < nextAct_) return false;
      nextAct_ = now + 60;
      note_("No answer from Home Assistant", LOST);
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
  std::vector<Notification> known_, news_;     // what it already told you about, and what it still has to
  bool solved_ = false;
  size_t turn_ = 0;
  float busyUntil_ = 0, nextAct_ = -1, unlinkedAt_ = 0, checkedAt_ = 0, newsUntil_ = 0, eventUntil_ = 0;
  uint32_t seed_ = 2463534242u;
  float outSince_ = -1;
  float rainAt_ = -1, forecastAt_ = 0;
  float powerSince_ = -1;

  // When it last announced each notification, so a value that hovers around a limit isn't news every minute
  struct Told { std::string kind, room; float at; };
  std::vector<Told> told_;

  const Report &active_() const { return faking_ ? fake_ : real_; }
  static float repeatAfter_(Anim a) { return ANIM_INFO[a].length > 0 ? ANIM_INFO[a].length + 0.7f : 1e9f; }
  static bool within_(float hour, float from, float to) {
    if (hour < 0 || from == to) return false;
    return from < to ? hour >= from && hour < to : hour >= from || hour < to;
  }
  std::vector<Quiet> quiet_;
  Notification lastTold_;
  float toldAt_ = 0;
  bool thank_ = false;
  bool rang_ = false;
  float rangAt_ = 0;
  bool isQuiet_(const Notification &p, float now) const {
    for (auto &q : quiet_)
      if (q.key == keyOf_(p.kind, p.room) && clock_(now) < q.until && p.severity < 9) return true;
    return false;
  }
  // The same after a restart, unlike millis(). Without the time from Home Assistant it just counts.
  double clock_(float now) const { return real_.time > 0 ? real_.time + (now - realAt_) : now; }
  static uint32_t keyOf_(const std::string &kind, const std::string &room) {
    uint32_t key = 2166136261u;
    for (char c : kind + ";" + room) key = (key ^ (uint8_t) c) * 16777619u;
    return key;
  }
  float longer_(float seconds, float extra = 0) const {
    return eventTime + extra > seconds ? eventTime + extra : seconds;
  }

  // How many turns each notification still has to wait before it is mentioned again
  struct Repeat { uint32_t key; int gap, left; float seen; };
  std::vector<Repeat> repeats_;
  Repeat *repeatOf_(const Notification &p) {
    for (auto &r : repeats_)
      if (r.key == keyOf_(p.kind, p.room)) return &r;
    return nullptr;
  }
  bool waits_(const Notification &p) {
    const Repeat *r = repeatOf_(p);
    return r != nullptr && r->left > 0;
  }
  void told_once_(const Notification &p, float now) {
    if (Repeat *r = repeatOf_(p)) {
      r->gap = r->gap * 2 < repeatMax ? r->gap * 2 : repeatMax;
      r->left = r->gap;
      return;
    }
    if (repeats_.size() >= 2 * Report::MAX_NOTIFICATIONS) repeats_.erase(repeats_.begin());
    repeats_.push_back({keyOf_(p.kind, p.room), repeatMin, repeatMin, now});
  }

  // No answer from its sensor, so nobody knows whether it is fixed. An emergency is told again instead.
  bool silent_(const Notification &p) const {
    if (p.severity >= 9) return false;
    for (auto &s : active_().silent)
      if (s.room == "*" || (s.kind == p.kind && s.room == p.room)) return true;
    return false;
  }

  static bool has_(const std::vector<Notification> &list, const Notification &p) {
    for (auto &q : list)
      if (q.kind == p.kind && q.room == p.room) return true;
    return false;
  }

  bool emergency_() const {
    const Report &r = active_();
    return !r.notifications.empty() && r.notifications[0].severity >= 9;
  }

  // Remembers who is out, to greet them when they are back. Five minutes at least, as a phone
  // sometimes loses its place for a moment. Someone it sees for the first time gets no greeting:
  // they were probably home before the pet woke up.
  struct Out { std::string name; float since; };
  std::vector<Out> out_;
  std::string arrived_;
  float arrivedAt_ = 0;
  void meet_(const std::vector<esphome::espet::Person> &people, float now) {
    for (auto &person : people) {
      size_t i = 0;
      while (i < out_.size() && out_[i].name != person.name) i++;
      const bool wasOut = i < out_.size();
      if (!person.home && !wasOut && out_.size() < 16) out_.push_back({person.name, now});
      if (!person.home || !wasOut) continue;
      if (welcome && now - out_[i].since >= 300) {
        arrived_ += (arrived_.empty() ? "" : " & ") + person.name;
        arrivedAt_ = now;
      }
      out_.erase(out_.begin() + i);
    }
  }

  // Compares the new report with what it knew
  void learn_(float now) {
    const std::vector<Notification> &notifications = active_().notifications;
    news_.clear();
    for (auto &p : notifications) {
      if (topicOf_(p.kind) < 0 || has_(known_, p) || isQuiet_(p, now)) continue;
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
    // A full list may have pushed a notification out, which doesn't mean it is fixed
    if (notifications.size() < Report::MAX_NOTIFICATIONS)
      for (auto &p : known_)
        if (topicOf_(p.kind) >= 0 && !has_(notifications, p) && !silent_(p) && !stillOpen_(p) && (faking_ || now - cheeredAt_ > 60)) {
          solved_ = true;
          cheeredAt_ = now;
        }
    // Once it is fixed, the next time is news again
    if (notifications.size() < Report::MAX_NOTIFICATIONS)
      for (size_t i = 0; i < quiet_.size(); i++)
        if (!hasKey_(quiet_[i].key)) {
          quiet_.erase(quiet_.begin() + i--);
          quietChanged = true;
        }
    // The same for its turns, but only after a while: a value may hover around its limit
    for (size_t i = 0; i < repeats_.size(); i++) {
      if (hasKey_(repeats_[i].key)) repeats_[i].seen = now;
      else if (now - repeats_[i].seen > 600) repeats_.erase(repeats_.begin() + i--);
    }
    // What a silent sensor said before is remembered, to cheer or not when it is back
    std::vector<Notification> known = notifications;
    for (auto &p : known_)
      if (known.size() < 2 * Report::MAX_NOTIFICATIONS && !has_(known, p) && silent_(p)) known.push_back(p);
    known_ = known;
    if (faking_)
      for (auto &p : fake_.goodNews) news_.push_back(p);
  }
  // The rain has started or isn't coming any more, but nobody closed anything
  bool stillOpen_(const Notification &p) const {
    if (p.kind != "rain_soon") return false;
    for (auto &n : active_().notifications)
      if (n.kind == "rain_in") return true;
    return !active_().open.empty();
  }
  // Worst first, like the ones from Home Assistant
  static void insert_(Report &r, const Notification &added) {
    std::vector<Notification> &list = r.notifications;
    list.push_back(added);
    for (size_t i = list.size() - 1; i > 0 && list[i - 1].severity < list[i].severity; i--) {
      const Notification less = list[i - 1];
      list[i - 1] = list[i];
      list[i] = less;
    }
  }
  bool hasKey_(uint32_t key) const {
    for (auto &p : active_().notifications)
      if (keyOf_(p.kind, p.room) == key) return true;
    for (auto &s : active_().silent)
      if (s.room == "*" || keyOf_(s.kind, s.room) == key) return true;
    return false;
  }
  float cheeredAt_ = -1000;
  uint16_t said_[VOICES][TOPICS] = {};   // one bit per sentence
  int voice_ = COMPANION;                // who spoke last

  std::string lastGood_;

  // One turn: a notification, the weather, or something cute
  bool act_(float now, std::string &say) {
    const Report &r = active_();
    const Character &me = CHARACTERS[behaviour];
    if (emergency_()) {
      turn_ = 0;
      return complain_(now, say);
    }
    if (night(now) && random_(now) % 4 != 0) {                     // mostly sleeps through
      note_("Sleeps on", SLEEP);
      return false;
    }
    for (auto &waiting : repeats_)
      if (waiting.left > 0) waiting.left--;
    if (celebrate_(now, say)) return used_(SPECIAL);
    int dice = random_(now) % 100;
    if (dice < me.complains) {
      if (complain_(now, say)) return used_(TOLD);
      // Nothing to tell now. Half of these turns go to good news, a quarter to the weather.
      const int other = random_(now) % 4;
      dice = other < 2 ? me.complains : other == 2 ? 99 : me.complains + me.goodNews;
    }
    int sky = weatherOf_(r.weather);
    if (goodNews && !r.goodNews.empty() && dice >= me.complains && dice < me.complains + me.goodNews) {
      const Notification *p = &r.goodNews[random_(now) % r.goodNews.size()];
      if (p->kind + p->room == lastGood_) p = &r.goodNews[random_(now) % r.goodNews.size()];
      lastGood_ = p->kind + p->room;
      tell_(*p, now, say);
      return used_(SHARED);
    }
    if (sky >= 0 && dice >= 100 - me.weather) {
      show_(WEATHER_SHOWS[sky - SUNNY], sky, {"", "", r.outside, 0}, now, say);
      return used_(WEATHER);
    }
    if (r.music && random_(now) % 2 == 0) {
      show_(DANCE, MUSIC, {"", "", NAN, 0}, now, say);
      return used_(CUTE);
    }
    const Anim cute = cute_(now);
    note_("Something cute", cute);
    start_(cute, now);
    turns[CUTE]++;
    return false;
  }

  bool used_(Use use) {
    turns[use]++;
    return true;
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

  int ownHatOn_ = -1;
  const Birthday *birthday_() const {
    for (auto &b : birthdays)
      if (b.date == active_().date) return &b;
    return nullptr;
  }
  // Now and then on a special day
  bool celebrate_(float now, std::string &say) {
    const int today = active_().date;
    if (!seasons || today == 0) return false;
    const Birthday *birthday = birthday_();
    const Occasion *occasion = nullptr;
    for (auto &o : OCCASIONS)
      if (today >= o.from && today <= o.to) occasion = &o;
    if ((birthday == nullptr && occasion == nullptr) || random_(now) % 5 != 0) return false;
    if (birthday != nullptr) return show_(BIRTHDAY, PARTY, {"", birthday->name, NAN, 0}, now, say);
    return show_(occasion->show, occasion->topic, {"", "", NAN, 0}, now, say);
  }

  // The notifications take turns, worst first
  bool complain_(float now, std::string &say, bool all = false) {
    const std::vector<Notification> &notifications = active_().notifications;
    for (size_t i = 0; i < notifications.size(); i++) {
      const Notification &p = notifications[turn_++ % notifications.size()];
      if (topicOf_(p.kind) >= 0 && (all || emergency_() || (!isQuiet_(p, now) && !waits_(p))))
        return tell_(p, now, say, !all);
    }
    return false;
  }
  // `counts` is false when you asked for it
  bool tell_(const Notification &p, float now, std::string &say, bool counts = true) {
    int topic = topicOf_(p.kind);
    if (topic < 0) return false;
    lastTold_ = p;
    toldAt_ = now;
    if (counts && topic < LEAK) told_once_(p, now);
    return show_(NOTIFICATION_INFO[topic].show, topic, p, now, say);
  }
  bool show_(Anim a, int topic, const Notification &p, float now, std::string &say) {
    const char *what = topic < GOOD_TEMP ? "Message" : topic < NOTIFICATIONS ? "Good news" : topic < WEATHER_END ? "The weather"
                       : topic < GOT_IT ? "Special day" : topic == GOT_IT ? "Got it" : topic == FIXED ? "Something is solved"
                       : topic == NO_LINK ? "No answer from Home Assistant" : topic == HELLO ? "Welcome home"
                       : topic == RANG ? "The doorbell" : topic == MUSIC ? "Music is playing" : "You asked how the house is";
    std::string about = p.kind + (p.kind.empty() || p.room.empty() ? "" : ", ") + p.room;
    const Repeat *repeat = topic < LEAK ? repeatOf_(p) : nullptr;
    if (repeat != nullptr) {
      char again[32];
      snprintf(again, sizeof again, ", again after %d turns", repeat->left);
      about += again;
    }
    note_(what, a, about);
    start_(a, now);
    eventUntil_ = now + eventTime;
    if (ANIM_INFO[a].length <= 0 && busyUntil_ < eventUntil_) busyUntil_ = eventUntil_;
    nextAct_ = now + (interval > eventTime + 2 ? interval : eventTime + 2);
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
    for (int i = 0; i < NOTIFICATIONS; i++)
      if (kind == NOTIFICATION_INFO[i].name) return i;
    return -1;
  }
  static int weatherOf_(const std::string &name) {
    for (auto &w : WEATHER_INFO)
      if (name == w.name) return w.topic;
    return -1;
  }
  std::string line_(int topic, const Notification &p, float now) {
    // Every sentence gets its turn before one comes back
    voice_ = behaviour == VARIED ? (voice_ + 1 + random_(now) % (VOICES - 1)) % VOICES : behaviour;   // varied: another one each time
    const char *const *lines = SAYINGS[voice_][topic];
    uint16_t &said = said_[voice_][topic];
    int fits[MAX_LINES], count = 0;
    for (int round = 0; round < 2 && count == 0; round++) {
      for (int i = 0; i < MAX_LINES && lines[i] != nullptr; i++) {
        bool needsValue = strstr(lines[i], "{value}") != nullptr;      // the weather may have none
        if (!(said >> i & 1) && !(needsValue && std::isnan(p.value))) fits[count++] = i;
      }
      if (count == 0) said = 0;
    }
    if (count == 0) return "";
    int pick = fits[random_(now) % count];
    said |= 1 << pick;
    std::string s = lines[pick];
    char value[24];
    if ((topic == LEFT_OPEN || topic == LEFT_ON) && p.value >= 120) snprintf(value, sizeof value, "%.0f hours", p.value / 60);
    else if (topic < NOTIFICATIONS) snprintf(value, sizeof value, NOTIFICATION_INFO[topic].value, p.value);
    else snprintf(value, sizeof value, "%.0f\xC2\xB0", p.value);
    if (topic <= TOO_HOT || topic == WARM_INSIDE || topic == GOOD_TEMP || topic >= NOTIFICATIONS) {      // 21.0 reads better as 21
      std::string v = value;
      replace_(v, ".0", "");
      snprintf(value, sizeof value, "%s%s", v.c_str(), "C");
    }
    replace_(s, "{room}", p.room);
    replace_(s, "{value}", value);
    if (!s.empty() && s[0] >= 'a' && s[0] <= 'z') s[0] -= 32;
    if (topic >= GOOD_TEMP && topic < NOTIFICATIONS) s = "\xF0\x9F\x98\x8C " + s;   // relieved face
    return s;
  }
  static void replace_(std::string &s, const std::string &from, const std::string &to) {
    size_t at = s.find(from);
    if (at != std::string::npos) s.replace(at, from.size(), to);
  }
};

}  // namespace pet_core
