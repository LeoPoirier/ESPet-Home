# ESPet-Home

A small pet for your home, made with [ESPHome](https://esphome.io) and
[Home Assistant](https://www.home-assistant.io). It lives on a little screen and feels how your home
is doing: it shivers when the kitchen is cold, coughs when the office is stuffy, and gets blown about
when a door is left open.

![The three behaviours in a cold kitchen: the companion, the drama queen and the zen plant](pictures/behaviours.gif)

**[Try it in your browser](https://leopoirier.github.io/ESPet-Home/)** · **[Install it](docs/install.md)**

Everything stays on your local network. No cloud and no AI.

## What it does

- **Finds what to tell you by itself.** There is no list of sensors to fill in: it looks through the
  areas of your Home Assistant.
- **Tells you what needs attention**: cold or stuffy rooms, open doors, thirsty plants, finished
  laundry, a warm freezer, low batteries and [more](docs/notifications.md). It has good news too.
- **Takes "got it" for an answer.** Press the button and it leaves you alone about that for 4 hours.
- **Has a character**: `companion`, `drama_queen` or `zen_plant`, each with its own look, patience and
  sentences.
- **Has a day of its own.** It sleeps at night, snacks at mealtimes, talks about the weather, greets
  people who come home, and dresses up on special days.
- **Looks the way you like**: 37 animations that work with every colour, eyes, hat and background.

![Eight of the animations, with different colours, hats and backgrounds](pictures/animations.gif)

## What you need

- Home Assistant, with the ESPHome Device Builder
- An ESP32. The install files are for the ESP32-C3.
- A colour screen: a square ST7789 or a round GC9A01 of 240x240 are ready to use, and
  [others](docs/install.md#other-boards-and-screens) need a few lines of YAML

> **Status: early.** Developed with ESPHome 2026.12.2 and Home Assistant 2026.12.3, on an ESP32-C3 with
> the square screen. The round one compiles, but nobody has tried it on a real screen yet.

![On a round screen](pictures/round.gif)

It is a pet, **not a safety device**. It repeats smoke, gas and water alarms from Home Assistant, but
never rely on it instead of a real alarm.

## Documentation

| | |
|---|---|
| **[Install](docs/install.md)** | Wiring, flashing, connecting it to Home Assistant, updates, problems |
| **[Notifications](docs/notifications.md)** | What it tracks, and how to set up plants, chores, appliances... |
| **[Options](docs/options.md)** | Looks, daily rhythm, limits, actions and sensors for your automations |
| **[Development](docs/development.md)** | How the code is organised, tests, and running it on a computer |

## To do

- [ ] **More customisation**: more to choose from, for its look and its character
- [ ] **More hardware**: try other microcontrollers and screens
- [ ] **More scenarios**: more situations it notices and reacts to, such as energy use
- [ ] **Sensors on the pet**: let it feel the room it is in, with a sensor connected to the board

Ideas and problems are welcome in the [issues](https://github.com/LeoPoirier/ESPet-Home/issues).

## Licence

[MIT](LICENSE). The bubble font is in the public domain.
