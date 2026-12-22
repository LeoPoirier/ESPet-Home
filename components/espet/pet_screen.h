#pragma once
#include "esphome/core/defines.h"
#ifdef USE_DISPLAY
#include <memory>
#include <string>
#include <vector>
#include "esphome/components/display/display.h"
#include "pet_brain.h"
#include "pet_bubble.h"
#include "pet_scene.h"

namespace esphome::espet {

/// Draws the pet, its background and its speech bubble, and sends them to an ESPHome display.
class PetScreen {
 public:
  /// scale = screen pixels per art pixel, or 0 to choose it from the size of the screen
  PetScreen(display::Display *display, int scale, bool round);

  void draw(float now);
  void say(const std::string &text, float now, float seconds) { this->bubble_->say(text, now, seconds); }
  /// size 1 = the whole scene, 2 = twice as big, cropped around the pet
  void set_scene(int scene, float size = 1);

  pet_core::Brain brain;
  pet_core::Look look;
  float pet_size{1};
  uint32_t background_us{0}, draw_us{0}, send_us{0};   // time spent, for the log

  int get_scale() const { return this->scale_; }

 protected:
  void render_(float now);
  void send_();

  display::Display *display_;
  int width_, height_, scale_, text_scale_;
  int scene_{pet_core::PLAIN};
  float scene_size_{1};
  float scene_drawn_{-1};
  std::unique_ptr<pet_core::Renderer> renderer_;
  std::unique_ptr<pet_core::Bubble> bubble_;
  std::vector<uint8_t> background_;
  std::vector<uint16_t> block_;
  // What is on the display now, to send only what changed
  std::vector<uint8_t> sent_;
  std::vector<uint32_t> sent_text_;
  uint16_t sent_colors_[pet_core::INKS]{};
  bool all_{true};
};

}  // namespace esphome::espet
#endif
