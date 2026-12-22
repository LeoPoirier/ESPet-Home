# ESPet-Home

A small pet for your home, made with [ESPHome](https://esphome.io) and
[Home Assistant](https://www.home-assistant.io). It lives on a little screen and
feels how your home is doing: it shivers when the kitchen is cold, coughs when the
office is stuffy, and gets blown about when a door is left open.

Everything stays on your local network. No cloud and no AI.

> **Status: early.** Tested on a PC with ESPHome 2026.12.2 and Home Assistant 2026.12.3.
> The ESP32-C3 firmware compiles, but this version has not been run on a board yet.

## What it does

- **Finds problems by itself.** You don't list your sensors: Home Assistant looks through
  its areas and tells the pet which room needs attention.
- **36 animations**, calculated rather than stored, so they work with every colour, eyes and hat.
- **Three behaviours**: `companion`, `drama_queen` and `zen_plant`. Each has its own
  look, patience and phrases.
- **A speech bubble**, with accents and a typing effect.
- **Backgrounds** that adapt to the screen: `plain`, `room`, `meadow`, `beach`, `space`, `winter`.
- **Any colour screen** that ESPHome supports, square, tall, wide or round.

## Quick start

1. In Home Assistant, assign your sensors (or their devices) to **areas**.
2. Start from an example and adapt the pins:
   - [`examples/esp32-c3.yaml`](examples/esp32-c3.yaml): 240x240 ST7789
   - [`examples/round-gc9a01.yaml`](examples/round-gc9a01.yaml): round 1.28" GC9A01
3. Create `examples/secrets.yaml` with `wifi_ssid` and `wifi_password`, then run
   `esphome run examples/esp32-c3.yaml`.
4. In Home Assistant, open **Settings > Devices & services > ESPHome**, add the device, then
   in its options **allow it to perform Home Assistant actions**. Without this the pet gets
   no answers and looks lost.

To use it in your own configuration:

```yaml
external_components:
  - source: github://LeoPoirier/ESPet-Home@main
    components: [espet]

espet:
  id: pet
  display_id: screen
```

## Testing without waiting for a cold kitchen

Add the debug package to try every animation, look, background and problem by hand:

```yaml
packages:
  debug: github://LeoPoirier/ESPet-Home/packages/debug.yaml@main

web_server:        # optional: the same controls at http://espet.local
  version: 3
```

The controls appear in Home Assistant and on the web page. Choose an animation to repeat it, or
`Auto` to let the pet decide. "Pretend problem" plays a whole situation: the animation, what
the pet says, and its reaction when you choose `ok`. The page has no password by default, so
remove the package and `web_server:` when you are done, or
[protect the page](https://esphome.io/components/web_server.html).

## Options

```yaml
espet:
  id: pet
  display_id: screen       # without a display, only the sensors below work
  behaviour: companion     # companion, drama_queen, zen_plant
  background: plain        # plain, room, meadow, beach, space, winter

  # Each behaviour has its own look. Change it with:
  color: mint              # mint, sky, lilac, pink, coral, sun, snow, night, or "#RRGGBB"
  eyes: round              # round, sparkly, happy, sleepy, grumpy, surprised
  hat: beanie              # none, leaf, crown, beanie, top_hat, party

  round: false             # true keeps the speech bubble inside a round screen
  scale: 4                 # screen pixels per art pixel; chosen for you if left out

  update_interval: 60s     # how often to ask Home Assistant
  temperature:
    min: 18                # always in °C
    max: 25
  co2:
    max: 1000
  openings:
    after: 10min
  ignore_label: espet_ignore
  on_report:               # runs after every answer: problem, room, value
    - logger.log:
        format: "%s in %s (%.1f)"
        args: [problem.c_str(), room.c_str(), value]
```

The pet draws on the display by itself, so the display needs `update_interval: never` and no
`lambda` or `pages`.

### Actions

```yaml
on_...:
  - espet.play: birthday
  - espet.say: "Dinner is ready!"
  - espet.say:
      message: !lambda return "It is " + id(outside).state;
      duration: 10s
```

Animations: `idle`, `look_around`, `wander`, `sleep`, `yawn`, `jump`, `petting`, `celebrate`,
`startled`, `sulk`, `shiver`, `melt`, `stale_air`, `door_open`, `faint`, `dance`, `sneeze`, `roll`,
`sunbathe`, `laundry`, `bin_day`, `doorbell`, `umbrella`, `lost`, `welcome_home`, `bubble_gum`,
`chase_a_fly`, `snack`, `hiccups`, `peekaboo`, `press_the_glass`, `split`, `ghost`, `balloon`,
`disco`, `birthday`.

### Sensors

```yaml
text_sensor:
  - platform: espet
    problem:               # ok, too_cold, too_hot, stale_air, left_open
      name: Problem
    room:
      name: Room

sensor:
  - platform: espet
    value:                 # °C, ppm or minutes, depending on the problem
      name: Value
    severity:              # 0 is fine, 1 is annoying, 2 and up is bad
      name: Severity
    rooms:                 # rooms with at least one usable sensor
      name: Rooms watched
```

## How it finds problems

| Problem | Sensors used | Default limit |
|---|---|---|
| `too_cold`, `too_hot` | `temperature` | below 18 °C, above 25 °C |
| `stale_air` | `carbon_dioxide` | above 1000 ppm |
| `left_open` | `door`, `window`, `garage_door`, `opening` | open for 10 minutes |

Paste [`tools/preview.jinja`](tools/preview.jinja) into **Developer Tools > Template** to see
which sensors it would use. It changes nothing.

Temperatures outside 5 to 45 °C are ignored, so a fridge or freezer won't worry the pet. When a
room has several sensors of one kind, it uses the median. To hide something, such as a garden,
a wine cooler or an inside door, give the entity, device or area the label `espet_ignore`.

## Making it yours

The pet's code is plain C++ in [`components/espet`](components/espet):

| File | What is in it |
|---|---|
| `pet_art.h` | hats, eyes, colours and props, drawn with letters |
| `pet_anim.h` | the animations, with their speeds in the table at the top |
| `pet_scene.h` | the backgrounds |
| `pet_brain.h` | the behaviours, what they say, and when |

Try your changes on a computer, in a window. This needs SDL2:

```sh
esphome run examples/host.yaml
```

Run the tests:

```sh
g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined tests/test_pet.cpp -o /tmp/test_pet
/tmp/test_pet && python3 tests/test_names.py /tmp/test_pet
```

The text font is the public domain 6x10 "misc-fixed" from
[Markus Kuhn's collection](https://www.cl.cam.ac.uk/~mgk25/ucs-fonts.html).

## Roadmap

- [x] Find the room that needs attention
- [x] Moods and a face, for square and round screens
- [x] Three behaviours, speech bubble and backgrounds
- [ ] Sleep at night
- [ ] Accept a request with a button, such as turning off a light
- [ ] Chores, such as finished laundry
