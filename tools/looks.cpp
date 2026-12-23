// Draws every background, hat and eyes for docs/looks.md. Used by make_looks.sh.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include "../components/espet/pet_brain.h"
using namespace pet_core;

int main(int argc, char **argv) {
  if (argc < 4) return 1;
  const char *what = argv[1];
  const int i = atoi(argv[2]), size = 60, zoom = 3;
  const bool scenes = !strcmp(what, "backgrounds"), hats = !strcmp(what, "hats");
  if (i >= (scenes ? (int)SCENES : hats ? HATS_COUNT : EYES_COUNT)) return 2;
  puts(scenes ? SCENE_INFO[i].name : hats ? HATS[i].name : EYES[i].name);
  Renderer r(size, size);
  std::vector<uint8_t> background(size * size);
  const int scene = scenes ? i : PLAIN;
  Scene::setPalette(scene, r);
  Scene::draw(scene, 3, size, size, r.floor, background.data());
  Look look;
  if (!scenes) look.color = COLORS[i * 3 % COLORS_COUNT].rgb;
  if (hats) look.hat = i;
  else if (!scenes) look.eyes = i;
  Player player;
  player.wide = 1;
  r.draw(look, player.pose(0.1f), background.data());
  FILE *f = fopen(argv[3], "wb");
  if (f == nullptr) return 1;
  fprintf(f, "P6 %d %d 255\n", size * zoom, size * zoom);
  for (int y = 0; y < size * zoom; y++)
    for (int x = 0; x < size * zoom; x++) {
      const uint32_t c = r.palette[r.row(y / zoom)[x / zoom]];
      for (int shift = 16; shift >= 0; shift -= 8) fputc(c >> shift & 255, f);
    }
  fclose(f);
}
