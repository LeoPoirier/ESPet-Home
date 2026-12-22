// Decides what the pet does and says. Plain C++ with no library, so it can be tested on a PC.
#pragma once
#include <stdio.h>
#include <string>
#include "pet_anim.h"
#include "report.h"

namespace pet_core {

using esphome::espet::Report;

enum Behaviour { COMPANION, DRAMA_QUEEN, ZEN_PLANT, BEHAVIOURS };
enum Topic { TOO_COLD, TOO_HOT, STALE, LEFT_OPEN, FIXED, NO_LINK, TOPICS };

// What it says. {room} and {value} are filled in. Edit freely.
constexpr int LINES = 3;
const char *const SAYINGS[BEHAVIOURS][TOPICS][LINES] = {
  {{"Brr, the {room} is a bit cold.", "{value} in the {room}. Blanket time?", "Could we warm up the {room}?"},
   {"Phew, the {room} is warm.", "{value} in the {room}. Some shade?", "The {room} could use a breeze."},
   {"The {room} feels stuffy.", "Shall we open a window in the {room}?", "{value} in the {room}. Fresh air?"},
   {"Something is open in the {room}.", "The {room} has been open for {value}.", "Is someone coming in? {room}!"},
   {"Much better, thank you!", "Aww, thanks!", "You're the best!"},
   {"I can't feel the house...", "Hello? Is anyone there?", "I think I'm lost."}},
  {{"The {room} is SOOO cold! I'm DYING!", "{value}?! Tell my story.", "I've seen warmer glaciers than the {room}!"},
   {"I'm MELTING! The {room} is lava!", "{value} in the {room}! Fetch my fan!", "Is the {room} on the SUN?!"},
   {"Air! I need AIR! {room}!", "The {room}... so stuffy... goodbye...", "{value}! Who breathed it all?!"},
   {"The {room} is open! We'll be ROBBED!", "Open for {value}! The SCANDAL!", "Are we heating the whole street?!"},
   {"You SAVED me!", "My hero! *swoons*", "I shall live another day!"},
   {"I can't feel my legs!", "ABANDONED! Again!", "Is this... the end?"}},
  {{"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"}, {"{room}", "{room}", "{room}"},
   {"{room}", "{room}", "{room}"}, {"", "", ""}, {"...", "...", "..."}},
};

struct Character {
  const char *name;
  int color, eyes, hat;       // default look
  float askEvery;             // seconds between two complaints about the same problem
  float liveliness;           // how often it does something by itself; 1 = normal
};
const Character CHARACTERS[BEHAVIOURS] = {
  {"companion", 0, ROUND_EYES, 3, 90, 1},
  {"drama_queen", 3, SPARKLY_EYES, 2, 40, 1.5f},
  {"zen_plant", 0, ROUND_EYES, 1, 300, 0.4f},
};

class Brain {
 public:
  Player player;
  int behaviour = COMPANION;

  // --- What it knows ---
  void setReport(const Report &r) { real_ = r; }
  void setLinked(bool linked) { linked_ = linked; }
  // Pretend something is wrong, for testing. An empty problem goes back to reality.
  void simulate(const Report &r) {
    fake_ = r;
    faking_ = !r.problem.empty();
  }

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
    rest_(now);
  }
  bool holding() const { return holding_; }

  // Call once per frame. Returns true when `say` has something new to say.
  bool update(float now, std::string &say) {
    if (nextIdle_ < 0) nextIdle_ = now + 6;
    if (holding_) {
      if (now >= busyUntil_) {
        if (ANIM_INFO[held_].length > 0) player.play(held_, now);
        busyUntil_ = now + repeatAfter_(held_);
      }
      return false;
    }

    const Report &r = faking_ ? fake_ : real_;
    int topic = !faking_ && !linked_ ? NO_LINK : topicOf_(r.problem);
    if (topic != wanted_) {              // must last a moment, so a short hiccup goes unnoticed
      wanted_ = topic;
      wantedSince_ = now;
    }
    float patience = topic == NO_LINK ? 45 : faking_ ? 0 : 1;
    if (topic != topic_ && now - wantedSince_ >= patience) {
      bool solved = topic < 0 && topic_ >= 0 && topic_ != NO_LINK;
      topic_ = topic;
      nextAsk_ = now;
      playing_ = false;                  // news interrupts whatever it was doing
      if (topic < 0) {
        if (solved) {
          play(behaviour == ZEN_PLANT ? JUMP : CELEBRATE, now);
          say = line_(FIXED, r, now);
          return !say.empty();
        }
        rest_(now);
      }
    }

    if (playing_) {
      if (now < busyUntil_) return false;
      playing_ = false;
      rest_(now);
    }

    if (topic_ >= 0) {
      if (now >= nextAsk_) {
        static const Anim SHOWS[] = {SHIVER, MELT, STALE_AIR, DOOR_OPEN, IDLE, LOST};
        nextAsk_ = now + (topic_ == NO_LINK ? 60 : CHARACTERS[behaviour].askEvery);
        player.play(SHOWS[topic_], now);
        busyUntil_ = now + 16;           // then it takes a break until the next time
        playing_ = true;
        say = line_(topic_, r, now);
        return !say.empty();
      }
      return false;
    }

    if (now >= nextIdle_) {
      static const Anim OFTEN[] = {LOOK_AROUND, LOOK_AROUND, WANDER, WANDER, YAWN, JUMP, ROLL, DANCE,
                                   SNEEZE, HICCUPS, CHASE_FLY, BUBBLE_GUM, SNACK, PEEKABOO};
      static const Anim RARE[] = {GLASS, SPLIT, SPOOKY, BALLOON, DISCO};
      uint32_t dice = random_(now);
      play(dice % 100 == 0 ? RARE[dice / 100 % 5] : OFTEN[dice / 100 % 14], now);
    }
    return false;
  }

 private:
  Report real_, fake_;
  bool linked_ = false, faking_ = false, holding_ = false, playing_ = false;
  Anim held_ = IDLE;
  int topic_ = -1, wanted_ = -1;
  float wantedSince_ = 0, busyUntil_ = 0, nextAsk_ = 0, nextIdle_ = -1;
  uint32_t seed_ = 2463534242u;

  static float repeatAfter_(Anim a) { return ANIM_INFO[a].length > 0 ? ANIM_INFO[a].length + 0.7f : 1e9f; }

  void rest_(float now) {
    if (player.current() != IDLE) player.play(IDLE, now);
    nextIdle_ = now + (8 + random_(now) % 18) / CHARACTERS[behaviour].liveliness;
  }
  uint32_t random_(float now) {
    seed_ ^= (uint32_t)(now * 1000);
    seed_ ^= seed_ << 13;
    seed_ ^= seed_ >> 17;
    seed_ ^= seed_ << 5;
    return seed_ ? seed_ : (seed_ = 1);
  }
  static int topicOf_(const std::string &problem) {
    if (problem == "too_cold") return TOO_COLD;
    if (problem == "too_hot") return TOO_HOT;
    if (problem == "stale_air") return STALE;
    if (problem == "left_open") return LEFT_OPEN;
    return -1;
  }
  std::string line_(int topic, const Report &r, float now) {
    std::string s = SAYINGS[behaviour][topic][random_(now) % LINES];
    char value[24];
    if (topic == STALE) snprintf(value, sizeof value, "%.0f ppm", r.value);
    else if (topic == LEFT_OPEN && r.value >= 120) snprintf(value, sizeof value, "%.0f hours", r.value / 60);
    else if (topic == LEFT_OPEN) snprintf(value, sizeof value, "%.0f min", r.value);
    else snprintf(value, sizeof value, "%.1f\xC2\xB0", r.value);
    replace_(s, "{room}", r.room);
    replace_(s, "{value}", value);
    return s;
  }
  static void replace_(std::string &s, const std::string &from, const std::string &to) {
    size_t at = s.find(from);
    if (at != std::string::npos) s.replace(at, from.size(), to);
  }
};

}  // namespace pet_core
