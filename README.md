# ESPet-Home

A small pet for your home, made with [ESPHome](https://esphome.io) and
[Home Assistant](https://www.home-assistant.io). It lives on a little screen and
feels how your home is doing: it shivers when the kitchen is cold, coughs when the
office is stuffy, and gets blown about when a door is left open.

![The three behaviours in a cold kitchen: the companion, the drama queen and the zen plant](pictures/behaviours.gif)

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
- **A warm welcome**: it greets people by name when they come home.
- **A day of its own**: it sleeps at night, snacks at mealtimes and talks about the weather.
- **Any colour screen** that ESPHome supports, square, tall, wide or round.

![Eight of the animations, with different colours, hats and backgrounds](pictures/animations.gif)

![On a round screen](pictures/round.gif)

## Install

The easy way: [try the pet and install it from your browser](https://leopoirier.github.io/ESPet-Home/), with Chrome
or Edge on a computer. Or do it yourself:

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

### 4. Choose what it watches

It finds sensors by itself, so there is no list to fill in. See
[What it tracks](#what-it-tracks) and [Setting up specific things](#setting-up-specific-things).

### The BOOT button

Press while it tells you about something, and it knows you're **on it**: it won't mention that again for 4 hours,
unless you ask how the house is. Emergencies can't be put off. "Got it" does the same on the web page and in
Home Assistant.

At other times, press to pet it. Press twice to ask "how is the house?", hold for the next animation.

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
- **Someone comes home** after five minutes or more: it runs up to say hello, within a minute. This needs a
  person with a linked phone in **Settings > People**.
- **From 22:00 to 8:00 it sleeps**, and only gets up for about one turn in four.
- **While it sleeps the screen is dimmed**. Change how much with `night_brightness`, see [Options](#options).
- **On special days** it joins in: a Santa hat from 1 to 26 December, and wishes at Christmas, New Year,
  Halloween and on the `birthdays` you give it. Choose another hat and it keeps yours for the rest of
  the day. `seasons: false` switches all of this off.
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
  hat: beanie              # none, leaf, crown, beanie, top_hat, party, santa

  pet_size: 100%           # 50% to 150%. Hats may leave the screen when it is very big
  background_size: 100%    # 100% to 200%
  scale: 4                 # screen pixels per art pixel; chosen for you if left out
  round: false             # true keeps the speech bubble inside a round screen

  good_news: true          # also say when things are fine
  seasons: true            # hats and wishes on special days, see below
  birthdays:               # month-day
    Alex: "03-14"
  welcome: true            # greet people by their first name when they come home
  snooze: 4h               # how long "got it" lasts
  animation_interval: 15s
  sleep: {from: 22, to: 8} # hours. The same twice = never sleeps

  update_interval: 60s     # how often to ask Home Assistant
  temperature: {min: 18, max: 25}    # always in °C
  humidity: {min: 30, max: 70}
  co2: {max: 1000}
  battery: {min: 10}
  plants: {min: 25}        # soil moisture in %
  openings: {after: 10min}
  appliances: {after: 60min}
  weather: auto            # the first weather entity it finds, one of yours, or none
  ignore_label: espet_ignore
  chore_label: espet_chore
  on_report:               # runs after every answer, with the worst notification, room and value
    - logger.log:
        format: "%s in %s (%.1f)"
        args: [notification.c_str(), room.c_str(), value]
```

What you change on the web page wins over the look in your YAML, until you change the YAML.

The board files dim the screen while the pet sleeps. In your own file, change how much with:

```yaml
substitutions:
  night_brightness: 40%    # 100% = no change
```

They use `on_sleep` and `on_wake`, which you can use too, for example for a lamp. An emergency at night
also counts as waking up.

### Actions

```yaml
on_...:
  - espet.check: pet        # "how is the house?"
  - espet.press: pet        # "got it", like the button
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
    all_notifications:     # the whole list, up to 255 letters
      name: All notifications
    all_good_news:
      name: All good news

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

A notification is something the pet tells you about your home, with an animation and a speech bubble.
They are shown on the pet only: nothing is sent to your phone. There are three kinds:

- **Something needs attention**: "The kitchen is a bit cold." New ones are announced at once, then they
  take turns.
- **Good news** 😌: "The kitchen is 21°C, the perfect temperature." Now and then, when things are fine.
- **Emergencies**: smoke, gas, carbon monoxide, water. First, repeated, and even at night.

### What it tracks

Everything comes from Home Assistant, about once a minute. A sensor counts when it is in an
**area** and has the right **type** (its device class, "Show as" in the entity's settings).

| It tells you | Sensor type | When | Good news |
|---|---|---|---|
| `too_cold`, `too_hot` | `temperature`, or a thermostat if the room has none | below 18 °C, above 25 °C | `good_temperature` |
| `stale_air` | `carbon_dioxide` | above 1000 ppm | `good_air`, below 800 ppm |
| `too_humid`, `too_dry` | `humidity` | above 70%, below 30% | `good_humidity` |
| `left_open` | `door`, `window`, `garage_door`, `opening` | open for 10 minutes | `all_closed` |
| `rain_in` | the same ones | open while it rains | |
| `light_on` | any light | on while every person is away | |
| `low_battery` | `battery` | below 10% | `good_batteries`, all above 20% |
| `thirsty_plant` | soil sensors: `moisture` in %, or `humidity` if there is only that and the entity name has "soil" | below 25% | `good_plant` |
| `left_on` | anything labelled `espet_appliance` | on for an hour, or at once when everybody is out | |
| `too_warm_inside` | a `temperature` labelled `espet_freezer` or `espet_fridge` | above -12 °C, above 9 °C | |
| `chore` | anything labelled `espet_chore` | see below | |
| `water_leak` | `moisture`, wet or dry | at once | |
| `smoke`, `gas`, `carbon_monoxide` | the type of that name | at once | |

It also uses the **weather** entity, the **time**, and whether **people** are home.

It does not look at locks, covers and blinds, switches, power use, motion or cameras. For anything
that is not in the table, use a chore.

**Is a sensor missing?** On http://espet.local, open the Debug drawer and press **List all sensors**. The
log on the right shows every sensor that could be used, and why the others are not: no room, no
type, ignored, unavailable... "All notifications" and "All good news" show what the pet has to say.
Few notifications is a good sign: only things that are wrong count.

You can also paste [`tools/preview.jinja`](tools/preview.jinja) into **Developer Tools > Template**.
It changes nothing.

### Setting up specific things

| You want | Do this |
|---|---|
| **A room's temperature** | Assign the sensor, or its device, to the room's area. |
| **The outside temperature** | It comes from your weather entity, and so does the weather itself. The first one is used; to choose, add `weather: weather.my_town` under `espet:`. A thermometer of your own is better, see the next line. |
| **An outdoor thermometer** | Give the device the label `espet_outside`. The pet then uses it when it talks about the weather, and no longer thinks it is a cold room. It uses the median if there are several. |
| **The entrance door** | Assign its sensor to an area called "Entrance", and check that its type is `door`. The pet says the name of the area: "Something is open in the Entrance." |
| **An inside door that may stay open** | Give it the label `espet_ignore`. |
| **More or less time before an open door counts** | `openings: {after: 5min}` under `espet:`. It applies to all doors and windows. |
| **Other limits** | `temperature: {min: 16, max: 24}` and so on, see [Options](#options). They apply to all rooms. |
| **A plant to water** | Assign its soil sensor to an area. The pet uses the device's name without "soil": rename the device "Monstera soil" and it says "Your Monstera is thirsty!" Change the limit with `plants: {min: 30}`. |
| **Laundry, dishwasher, bin day** | Give the entity the label `espet_chore`. The pet reminds you, by the entity's name, while its state is `on`, `done`, `finished`, `complete`, `end` or `full`. A calendar is `on` during an event, so it works for bin day. |
| **A forgotten oven or iron** | Give its switch, or the `power` sensor of its smart plug, the label `espet_appliance`. It counts after an hour, change that with `appliances: {after: 30min}`. When everybody is out it counts at once. A power sensor (above 10 W) only counts when everybody is out. |
| **A fridge or freezer** | Give its thermometer the label `espet_fridge` or `espet_freezer`. |
| **Lights left on** | Assign the lights to areas, and link a phone to your person in **Settings > People**. While its state is `unknown`, the pet assumes someone is home. |
| **Anything it should not mention** | The label `espet_ignore`, on an entity, a device or a whole area. |

Create a label in **Settings > Areas, labels & zones > Labels**, then add it in the settings of the entity or
device. Labels and areas work within a minute. Options in the YAML need a new install, which goes
over Wi-Fi.

### Details

- When a room has several sensors of one kind, it uses the median.
- Temperatures outside 5 to 45 °C are ignored, so a fridge or freezer won't worry the pet.
- Sensors that belong to a weather service are skipped, even if it is assigned to a room. So is the
  pet's own backlight, and the temperature of a soil sensor, unless it measures the soil and the air separately.
- The order depends on severity: 1 per 3 °C or 500 ppm over the limit (5 at most), 1 per 10% humidity,
  1 to 3 for an open door, 4 for rain coming in, 1 for a chore, 0.5 and up for a plant, 0.8 for a light, 0.5 for a battery,
  2 to 5 for a fridge, 2 for an appliance, or 4 when everybody is out,
  9 for a leak, 10 for smoke, gas and carbon monoxide.
- Home Assistant sends up to 20 notifications, worst first, and up to 30 pieces of good news.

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

The web page is in [`web`](web). `web/build.sh` makes `pet.wasm` from the same code with clang, so new hats,
backgrounds and sentences show up there by themselves. If the pet starts using a new function of the C++
library, `web/std` may need it too. To see the page, run `web/build.sh`, then `python3 -m http.server -d web`.

Run the tests:

```sh
g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined tests/test_pet.cpp -o /tmp/test_pet
/tmp/test_pet && python3 tests/test_names.py /tmp/test_pet
python3 tests/test_detect.py     # needs jinja2
```

The last one renders `detect.jinja` on pretend homes. GitHub runs all of them, and builds the firmware
for both screens, on every pull request.
The pictures on this page are drawn by the same code. After a change, make them again with
`python3 tools/make_pictures.py` (needs g++ and Pillow).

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
- [x] Accept a request with the button
- [x] Ready-made firmware to flash from the browser, without the Device Builder
- [x] Good news, and sentences that don't repeat
- [x] Thirsty plants
- [ ] More notifications: energy use

## Licence

[MIT](LICENSE). The bubble font is in the public domain.
