#pragma once
// Plain C++ on purpose: no ESPHome in here, so the pet's brain can be tested on a PC.
#include <cstdlib>
#include <string>

namespace esphome::espet {

// What Home Assistant answered: the room with the biggest problem right now
struct Report {
  std::string problem;  // ok, too_cold, too_hot, stale_air, left_open
  std::string room;     // empty when everything is ok
  float value{0};       // degrees C, ppm, or minutes left open
  float severity{0};    // 0 = fine, 1 = annoying, 2 and up = bad
  int rooms{0};         // rooms that have at least one usable sensor
};

// Parses "problem|room|value|severity|rooms"
inline bool parse_report(const std::string &text, Report &out) {
  std::string part[5];
  size_t start = 0;
  for (int i = 0; i < 5; i++) {
    size_t end = text.find('|', start);
    if ((end == std::string::npos) != (i == 4))
      return false;
    part[i] = text.substr(start, end == std::string::npos ? end : end - start);
    start = end + 1;
  }
  if (part[0].empty())
    return false;
  out.problem = part[0];
  out.room = part[1];
  out.value = strtof(part[2].c_str(), nullptr);
  out.severity = strtof(part[3].c_str(), nullptr);
  out.rooms = atoi(part[4].c_str());
  return true;
}

}  // namespace esphome::espet
