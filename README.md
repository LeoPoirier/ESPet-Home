# ESPet-Home

A small pet for your home, made with [ESPHome](https://esphome.io) and
[Home Assistant](https://www.home-assistant.io). It lives on a little screen and
feels how your home is doing: it shivers when the kitchen is cold, coughs when the
office is stuffy, and gets blown about when a door is left open.

Everything stays on your local network. No cloud and no AI.

> **Status: early.** Developed with ESPHome 2026.12.2 and Home Assistant 2026.12.3, on an
> ESP32-C3 with a 240x240 ST7789 screen. The round GC9A01 version compiles but is untested.

## What it does

- **Finds what to tell you by itself.** You don't list your sensors: Home Assistant looks through
  its areas and tells the pet which rooms need attention.
- **37 animations**, calculated rather than stored, so they work with every colour, eyes and hat.
- **Three behaviours**: `companion`, `drama_queen` and `zen_plant`. Each has its own
  look, patience and phrases.
- **A speech bubble**, with accents and a typing effect, and hundreds of sentences that
  take turns.
- **Backgrounds** that adapt to the screen: `plain`, `room`, `meadow`, `beach`, `space`, `winter`,
  `cyberpunk`, `sakura`. The pet and the background can be resized.
- **A day of its own**: it sleeps at night, snacks at mealtimes and talks about the weather.
- **Any colour screen** that ESPHome supports, square, tall, wide or round.

## Install

### 1. Flash it

You need an ESP32-C3 and one of these screens. The wiring is at the top of each board file:

- [`boards/esp32c3-st7789.yaml`](boards/esp32c3-st7789.yaml): 240x240 ST7789
- [`boards/esp32c3-gc9a01.yaml`](boards/esp32c3-gc9a01.yaml): round 1.28" GC9A01

In the **ESPHome Device Builder**, create a device, replace its YAML with
[`examples/install.yaml`](examples/install.yaml), and press **Install**. That's all: everything
else comes from GitHub. Keep the `api:` encryption key and `ota:` password the builder made for you
if you want them.

Without the Device Builder, download that same file and run `esphome run install.yaml`, with
your `wifi_ssid` and `wifi_password` in a `secrets.yaml` next to it.

### 2. Connect it

1. In Home Assistant, open **Settings > Devices & services**, and add the ESPHome device.
2. In its options, **allow it to perform Home Assistant actions**. Without this the pet gets no
   answers and looks lost.
3. Assign your sensors (or their devices) to **areas**. The pet only sees those.

### 3. Make it yours

Open **http://espet.local**. The **Settings** drawer has the behaviour, background, colour, eyes, hat,
sizes and rhythm. They are remembered. The **Debug** drawer, closed at first, plays any animation,
notification, weather or hour of the day.

The same controls exist in Home Assistant but are **disabled by default** to keep it tidy: enable
the ones you want on the device's page. If you had an older version, delete the device there and
add it again, as Home Assistant remembers what was enabled.

The page has no password by default. You can [add one](https://esphome.io/components/web_server.html).

### Special sensors

Labels in Home Assistant do it, with nothing to flash:

| Label | Put it on | Effect |
|---|---|---|
| `espet_ignore` | an entity, device or area | the pet never looks at it: a garden, a wine cooler, an inside door |
| `espet_chore` | anything that can be `on`, `done`, `finished`... | the pet reminds you by its name: laundry, dishwasher, a bin day calendar |

### The BOOT button

Press to pet it, press twice to ask "how is the house?", hold for the next animation.

### In your own configuration

```yaml
external_components:
  - source: github://LeoPoirier/ESPet-Home@main
    components: [espet]

espet:
  id: pet
  display_id: screen
```

The pet draws on the display by itself, so the display needs `update_interval: never` and no
`lambda` or `pages`. [`packages/pet.yaml`](packages/pet.yaml) adds the settings and
[`packages/web.yaml`](packages/web.yaml) the web page.

## How it spends its day

Every `animation_interval` (15 seconds by default) it does one thing. The chances depend on the
behaviour; these are the companion's:

| | Chance |
|---|---|
| **Give a notification**, if there is one. They take turns, so you hear about all of them. | 45% |
| **Share good news** 😌: "The kitchen is 21°C, the perfect temperature" | 20% |
| **Talk about the weather**, if Home Assistant has a weather entity | 15% |
| **Something cute**: wander, roll, blow a bubble, chase a fly... | the rest |

- **New notifications** don't wait for their turn: it tells you at once, and cheers when it's fixed.
- **Good news** can be switched off in the settings.
- **From 22:00 to 8:00 it sleeps**, and only gets up for about one turn in four.
- **At mealtimes** (8 to 9, 12 to 14 and 20 to 21) it often has a snack.
- **"Ask Home Assistant now"** makes it look around, then always answer, even when nothing changed.
- **Emergencies** (smoke, gas, carbon monoxide, water) wake it up and it repeats them every turn, with
  the same clear words for every behaviour. It is a pet, **not a safety device**: never rely on it
  instead of a real alarm.

## Options

```yaml
espet:
  id: pet
  display_id: screen       # without a display, only the sensors below work
  behaviour: companion     # companion, drama_queen, zen_plant
  background: plain        # plain, room, meadow, beach, space, winter, cyberpunk, sakura

  # Each behaviour has its own look. Change it with:
  color: mint              # mint, sky, lilac, pink, coral, sun, snow, night, or "#RRGGBB"
  eyes: round              # round, sparkly, happy, sleepy, grumpy, surprised
  hat: beanie              # none, leaf, crown, beanie, top_hat, party

  pet_size: 100%           # 50% to 150%. Hats may leave the screen when it is very big
  background_size: 100%    # 100% to 200%
  scale: 4                 # screen pixels per art pixel; chosen for you if left out
  round: false             # true keeps the speech bubble inside a round screen

  good_news: true          # also say when things are fine
  animation_interval: 15s
  sleep: {from: 22, to: 8} # hours. The same twice = never sleeps

  update_interval: 60s     # how often to ask Home Assistant
  temperature: {min: 18, max: 25}    # always in °C
  humidity: {min: 30, max: 70}
  co2: {max: 1000}
  battery: {min: 10}
  openings: {after: 10min}
  weather: auto            # the first weather entity it finds, one of yours, or none
  ignore_label: espet_ignore
  chore_label: espet_chore
  on_report:               # runs after every answer, with the worst notification, room and value
    - logger.log:
        format: "%s in %s (%.1f)"
        args: [notification.c_str(), room.c_str(), value]
```

What you change on the web page wins over the look in your YAML, until you change the YAML.

### Actions

```yaml
on_...:
  - espet.check: pet        # "how is the house?"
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
`disco`, `birthday`, `relieved`.

### Sensors

```yaml
text_sensor:
  - platform: espet
    notification:          # the worst one, or ok
      name: Notification
    room:
      name: Room

sensor:
  - platform: espet
    value:                 # °C, %, ppm or minutes, depending on the notification
      name: Value
    severity:              # 0 is fine, 1 is annoying, 2 and up is bad
      name: Severity
    rooms:                 # rooms with at least one usable sensor
      name: Rooms watched
```

## Notifications

| Notification | Looks at | Default limit | Severity |
|---|---|---|---|
| `too_cold`, `too_hot` | `temperature`, or the thermostat if there is none | below 18 °C, above 25 °C | 1 per 3 °C, up to 5 |
| `stale_air` | `carbon_dioxide` | above 1000 ppm | 1 per 500 ppm, up to 5 |
| `too_humid`, `too_dry` | `humidity` | above 70%, below 30% | 1 per 10% |
| `left_open` | `door`, `window`, `garage_door`, `opening` | open for 10 minutes | 1, slowly up to 3 |
| `rain_in` | the same, when it rains | at once | 4 |
| `light_on` | lights, when every person is away | at once | 0.8 |
| `low_battery` | `battery` | below 10% | 0.5 |
| `chore` | anything labelled `espet_chore` | at once | 1 |
| `water_leak` | `moisture` | at once | 9 |
| `smoke`, `gas`, `carbon_monoxide` | the sensors of that name | at once | 10 |

Home Assistant sends up to 8 of them, worst first.

When all is well there is good news instead: `good_temperature`, `good_air`, `good_humidity`,
`all_closed` and `good_batteries`. They use the same sensors and limits. If your rooms are cooler than
most, lower `temperature: min`, or it will call them cold.

Paste [`tools/preview.jinja`](tools/preview.jinja) into **Developer Tools > Template** to see
which sensors it would use. It changes nothing.

Temperatures outside 5 to 45 °C are ignored, so a fridge or freezer won't worry the pet. When a
room has several sensors of one kind, it uses the median. Sensors that belong to a weather service are
skipped, even if that service is assigned to a room.

## Changing the code

The pet's code is plain C++ in [`components/espet`](components/espet):

| File | What is in it |
|---|---|
| `pet_art.h` | hats, eyes, colours and props, drawn with letters |
| `pet_anim.h` | the animations, with their speeds in the table at the top |
| `pet_scene.h` | the backgrounds |
| `pet_sayings.h` | everything it says, up to 12 sentences for each occasion |
| `pet_brain.h` | the behaviours, and when they do what |
| `detect.jinja` | the questions it asks Home Assistant |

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
- [x] Sleep at night, snack at mealtimes, talk about the weather
- [x] All notifications in turn, not only the worst one
- [x] Settings and debug drawers on the web page
- [x] Chores, such as finished laundry
- [x] Install from GitHub with one short file
- [ ] Accept a request with a button, such as turning off a light
- [ ] Ready-made firmware to flash from the browser, without the Device Builder
- [x] Good news, and sentences that don't repeat
- [ ] More notifications: energy use, a forgotten oven or iron, freezer too warm, plants to water
