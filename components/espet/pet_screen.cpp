#include "pet_screen.h"
#ifdef USE_DISPLAY
#include <algorithm>
#include "esphome/core/helpers.h"

namespace esphome::espet {

// Colours as the display wants them: RGB565, high byte first
static uint16_t to_565(uint32_t c) {
  uint16_t v = (c >> 8 & 0xF800) | (c >> 5 & 0x07E0) | (c >> 3 & 0x001F);
  return convert_big_endian(v);
}

PetScreen::PetScreen(display::Display *display, int scale, bool round)
    : display_(display), width_(display->get_width()), height_(display->get_height()) {
  this->scale_ = scale > 0 ? scale : std::max(1, std::min(this->width_, this->height_) / 60);
  this->text_scale_ = std::max(1, this->scale_ / 2);
  // Round up, so the picture always covers the screen
  int w = (this->width_ + this->scale_ - 1) / this->scale_, h = (this->height_ + this->scale_ - 1) / this->scale_;
  this->renderer_ = std::make_unique<pet_core::Renderer>(w, h);
  this->bubble_ = std::make_unique<pet_core::Bubble>(this->width_ / this->text_scale_, round);
  this->background_.resize(w * h);
  this->block_.resize(this->width_ * this->scale_);
  this->brain.player.wide = w / 60.0f;
  this->brain.player.tall = this->renderer_->floor / 53.0f;
}

void PetScreen::set_scene(int scene, float size) {
  this->scene_size_ = size;
  this->scene_ = scene;
  this->scene_drawn_ = -1;
}

void PetScreen::draw(float now) {
  this->render_(now);
  this->send_();
}

void PetScreen::render_(float now) {
  pet_core::Renderer &r = *this->renderer_;
  if (this->scene_drawn_ < 0 || now - this->scene_drawn_ > 0.25f) {  // clouds and waves are slow
    this->scene_drawn_ = now;
    pet_core::Scene::setPalette(this->scene_, r);
    pet_core::Scene::draw(this->scene_, now, r.w, r.h, r.floor, this->background_.data(), this->scene_size_);
  }

  pet_core::Pose pose = this->brain.player.pose(now);
  float size = this->pet_size;
  float open = this->bubble_->openness(now);
  if (open > 0) {
    // Make room for the bubble: the pet with a hat is about 50 art pixels tall
    float needed = this->bubble_->height() * this->text_scale_ / (float) this->scale_ + 2;
    float fits = std::min(size, std::max(0.5f, (r.floor - needed) / 50));
    size += (fits - size) * open;
  }
  if (size != 1) {
    pose.zoom *= size;
    pose.x *= size;
    pose.y *= size;
    for (int i = 0; i < pose.nSprites; i++) {
      pose.sprites[i].x *= size;
      pose.sprites[i].y *= size;
      pose.sprites[i].scale *= size;
    }
    for (int i = 0; i < pose.nBars; i++) {
      pose.bars[i].x *= size;
      pose.bars[i].y *= size;
    }
  }
  r.draw(this->look, pose, this->background_.data());
  this->bubble_->draw(now, (int) ((r.center + pose.x) * this->scale_ / this->text_scale_));
}

void PetScreen::send_() {
  const pet_core::Renderer &r = *this->renderer_;
  uint16_t colors[pet_core::INKS];
  for (int i = 0; i < pet_core::INKS; i++)
    colors[i] = to_565(r.palette[i]);
  const uint16_t bubble_colors[] = {0, to_565(0x2B2540), to_565(0xFFFDF5), to_565(0x2B2540),
                                    to_565(0xFFCB4C)};

  const int w = this->width_, s = this->scale_, ts = this->text_scale_;
  for (int gy = 0; gy < r.h; gy++) {
    const uint8_t *row = r.row(gy);
    uint16_t *line = this->block_.data();
    for (int x = 0, gx = 0; x < w; gx++)
      for (int i = 0; i < s && x < w; i++)
        line[x++] = colors[row[gx]];
    const int rows = std::min(s, this->height_ - gy * s);
    for (int i = 1; i < rows; i++)
      std::copy_n(line, w, line + i * w);
    for (int i = 0; i < rows; i++) {
      const uint8_t *text = this->bubble_->row((gy * s + i) / ts);
      if (text == nullptr)
        continue;
      uint16_t *out = line + i * w;
      for (int tx = 0; tx < this->bubble_->w; tx++)
        if (text[tx] != pet_core::Bubble::CLEAR)
          std::fill_n(out + tx * ts, ts, bubble_colors[text[tx]]);
    }
    this->display_->draw_pixels_at(0, gy * s, w, rows, reinterpret_cast<const uint8_t *>(line),
                                   display::COLOR_BITNESS_565, true);
  }
}

}  // namespace esphome::espet
#endif
