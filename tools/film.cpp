// Draws the pet on a computer with its real code, for tools/make_pictures.py.
// Writes raw RGB frames to the standard output, 15 per second:
//   film WIDTH HEIGHT ROUND BEHAVIOUR COLOR EYES HAT BACKGROUND ANIMATION START SECONDS [SENTENCE]
// The names are numbers here, in the order of the lists in pet_*.h. -1 = the behaviour's own look.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include "../components/espet/pet_brain.h"
#include "../components/espet/pet_bubble.h"
#include "../components/espet/pet_scene.h"

using namespace pet_core;

int main(int argc, char **argv) {
  if (argc < 12) return 1;
  auto number = [&](int i) { return atoi(argv[i]); };
  const int width = number(1), height = number(2), scale = std::max(1, std::min(width, height) / 60), fine = std::max(1, scale / 2);
  const bool round = number(3);
  const Character &me = CHARACTERS[number(4)];
  Look look;
  look.color = COLORS[number(5) < 0 ? me.color : number(5)].rgb;
  look.eyes = number(6) < 0 ? me.eyes : number(6);
  look.hat = number(7) < 0 ? me.hat : number(7);
  const int scene = number(8);
  const float start = atof(argv[10]), seconds = atof(argv[11]);

  Renderer r((width + scale - 1) / scale, (height + scale - 1) / scale);
  std::vector<uint8_t> background(r.w * r.h), line(width * 3);
  Bubble bubble(width / fine, round);
  Player player;
  player.wide = r.w / 60.0f;
  player.tall = r.floor / 53.0f;
  player.play((Anim) number(9), 0);
  if (argc > 12) bubble.say(argv[12], start + 0.3f, seconds - 0.9f);
  Scene::setPalette(scene, r);

  for (int frame = 0; frame < (start + seconds) * 15; frame++) {
    const float now = frame / 15.0f;
    Pose pose = player.pose(now);
    if (now < start) continue;
    Scene::draw(scene, now, r.w, r.h, r.floor, background.data());
    float open = bubble.openness(now), size = 1;       // the same as PetScreen::render_()
    if (open > 0) {
      float needed = bubble.height() * fine / (float) scale + 2;
      size += (std::min(1.0f, std::max(0.5f, (r.floor - needed) / 50)) - 1) * open;
      pose.zoom *= size, pose.x *= size, pose.y *= size;
      for (int i = 0; i < pose.nSprites; i++) pose.sprites[i].x *= size, pose.sprites[i].y *= size, pose.sprites[i].scale *= size;
      for (int i = 0; i < pose.nBars; i++) pose.bars[i].x *= size, pose.bars[i].y *= size;
    }
    r.draw(look, pose, background.data());
    bubble.draw(now, (int) ((r.center + pose.x) * scale / fine));
    static const uint32_t PAPER[] = {0, 0x2B2540, 0xFFFDF5, 0x2B2540, 0xFFCB4C};
    for (int y = 0; y < height; y++) {
      const uint8_t *text = bubble.row(y / fine);
      for (int x = 0; x < width; x++) {
        uint32_t c = r.palette[r.row(y / scale)[x / scale]];
        if (text && x / fine < bubble.w && text[x / fine] != Bubble::CLEAR) c = PAPER[text[x / fine]];
        const float dx = x + 0.5f - width / 2.0f, dy = y + 0.5f - height / 2.0f;
        if (round && dx * dx + dy * dy > width * width / 4.0f) c = 0xFF00FF;      // see-through
        for (int i = 0; i < 3; i++) line[x * 3 + i] = c >> (16 - 8 * i);
      }
      fwrite(line.data(), 1, line.size(), stdout);
    }
  }
}
