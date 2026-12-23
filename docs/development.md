# Development

[Back to the README](../README.md)

## The code

The pet is plain C++ in [`components/espet`](../components/espet), so it also runs on a computer:

| File | What is in it |
|---|---|
| `pet_art.h` | hats, eyes, colours and props, drawn with letters |
| `pet_anim.h` | the animations, with their speeds in the table at the top |
| `pet_scene.h` | the backgrounds |
| `pet_sayings.h` | everything it says, up to 12 sentences for each occasion |
| `pet_brain.h` | the behaviours, and when they do what |
| `detect.jinja` | the questions it asks Home Assistant |

The rest of the repository:

| Folder | What is in it |
|---|---|
| [`boards`](../boards) | one file per board and screen, with the wiring |
| [`packages`](../packages) | the parts a board file is made of: pet, web page, button, debug tools |
| [`examples`](../examples) | what you install, and versions that use the code in this folder |
| [`web`](../web) | the simulator |
| [`tests`](../tests), [`tools`](../tools) | the tests, and scripts for the pictures and the font |

## Try your changes

**In a window on your computer.** This needs SDL2:

```sh
esphome run examples/host.yaml
```

**On a board**, with your Wi-Fi in `examples/secrets.yaml`:

```sh
esphome run examples/esp32-c3.yaml
```

**In the simulator.** This needs clang and lld. Then open http://localhost:8000.

```sh
web/build.sh && python3 -m http.server -d web
```

It uses the pet's own code, so new hats, backgrounds and sentences show up there by themselves. If the pet
starts using a new function of the C++ library, `web/std` may need it too. GitHub publishes the
[simulator](https://leopoirier.github.io/ESPet-Home/) after every change on `main`.

## Tests

```sh
g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined tests/test_pet.cpp -o /tmp/test_pet
/tmp/test_pet                                 # the pet
python3 tests/test_names.py /tmp/test_pet     # names are the same everywhere
python3 tests/test_detect.py                  # detect.jinja on pretend homes, needs jinja2
```

GitHub runs all of them, and builds the firmware for both screens, on every pull request.

## Pictures and font

The pictures in the README are drawn by the same code. After a change, make them again with
`python3 tools/make_pictures.py`. This needs g++ and Pillow.

The text font is the public domain 6x10 "misc-fixed" from
[Markus Kuhn's collection](https://www.cl.cam.ac.uk/~mgk25/ucs-fonts.html).
