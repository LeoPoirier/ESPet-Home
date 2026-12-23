#pragma once
// Plain C++ on purpose: no ESPHome in here, so the pet's brain can be tested on a PC.
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

namespace esphome::espet {

struct Notification {
  std::string kind;   // too_cold, stale_air... see NOTIFICATION_INFO in pet_brain.h
  std::string room;   // or the name of the chore or device
  float value{0};     // degrees C, ppm, %, minutes left open...
  float severity{0};  // 0 = good news, 1 = annoying, 2 and up = bad, 9 and up = an emergency
};

struct Person {
  std::string name;
  bool home{false};
};

// A sensor that doesn't answer: Home Assistant can't tell whether this notification is still true
struct Silent {
  std::string kind, room;
};

// What Home Assistant answered
struct Report {
  static constexpr size_t MAX_NOTIFICATIONS = 20;  // the template sends no more than this
  std::vector<Notification> notifications;             // worst first, empty when all is well
  std::vector<Notification> goodNews;        // what is fine, in any order
  std::vector<Person> people;                // the ones it knows the place of
  std::vector<Silent> silent;                // what it can't tell now. One with the room "*" = everything
  int rooms{0};                              // rooms that have at least one usable sensor
  float hour{-1};                            // local time, 13.5 = 13:30. -1 = unknown
  int date{0};                               // 1224 = the 24th of December. 0 = unknown
  double time{0};                            // seconds since 1970. 0 = unknown
  std::string weather;                       // a Home Assistant weather condition, or empty
  float outside{NAN};                        // degrees C
  float sun{NAN};                            // degrees above the horizon
  float power{NAN};                          // W, of what has the label espet_power
  std::string open;                          // a room with something open while it is dry
  bool music{false};                         // music is playing somewhere
  bool out{false};                           // everybody is out. False if that isn't sure
};

inline std::vector<std::string> split(const std::string &text, char by) {
  std::vector<std::string> parts;
  size_t start = 0, end;
  while ((end = text.find(by, start)) != std::string::npos) {
    parts.push_back(text.substr(start, end - start));
    start = end + 1;
  }
  parts.push_back(text.substr(start));
  return parts;
}

// Parses "rooms|hour|weather|outside" followed by any number of "|kind;room;value;severity".
// The date comes the same way: "|date;;1224;0"
// So does the exact time: "|time;;1798038600;0"
// "|sun;;-12.5;0" is how high the sun is, "|out;;1;0" means that everybody is out.
// "|music;;1;0" means that music is playing.
// "|power;;1250;0" is in W, "|open;Bedroom;5;0" has something open while it is dry.
// "|silent;Kitchen;too_cold;0" has the name of a notification in place of the value.
// People come the same way: "|person;Alex;1;0" is home, "|person;Alex;0;0" is away.
inline bool parse_report(const std::string &text, Report &out) {
  auto parts = split(text, '|');
  if (parts.size() < 4 || parts[0].empty() || parts[1].empty())
    return false;
  Report report;
  report.rooms = atoi(parts[0].c_str());
  report.hour = strtof(parts[1].c_str(), nullptr);
  report.weather = parts[2];
  if (!parts[3].empty())
    report.outside = strtof(parts[3].c_str(), nullptr);
  for (size_t i = 4; i < parts.size(); i++) {
    auto field = split(parts[i], ';');
    if (field.size() != 4 || field[0].empty())
      return false;
    if (field[0] == "date") {
      report.date = atoi(field[2].c_str());
      continue;
    }
    if (field[0] == "time") {
      report.time = strtod(field[2].c_str(), nullptr);
      continue;
    }
    if (field[0] == "sun") {
      report.sun = strtof(field[2].c_str(), nullptr);
      continue;
    }
    if (field[0] == "power") {
      report.power = strtof(field[2].c_str(), nullptr);
      continue;
    }
    if (field[0] == "open") {
      report.open = field[1];
      continue;
    }
    if (field[0] == "out") {
      report.out = field[2] == "1";
      continue;
    }
    if (field[0] == "music") {
      report.music = field[2] == "1";
      continue;
    }
    if (field[0] == "silent") {
      report.silent.push_back({field[2], field[1]});
      continue;
    }
    if (field[0] == "person") {
      report.people.push_back({field[1], field[2] == "1"});
      continue;
    }
    Notification n{field[0], field[1], strtof(field[2].c_str(), nullptr), strtof(field[3].c_str(), nullptr)};
    (n.severity > 0 ? report.notifications : report.goodNews).push_back(n);
  }
  out = report;
  return true;
}

}  // namespace esphome::espet
