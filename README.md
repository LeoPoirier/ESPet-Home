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
  laundry, a warm freezer, low batteries, the doorbell and [more](docs/notifications.md). It has good news too.
- **Takes "got it" for an answer.** Press the button and it leaves you alone about that for 4 hours.
- **Has a character**: `companion`, `drama_queen`, `zen_plant` or a mix of them (`varied`), with its own
  patience and sentences.
- **Has a day of its own.** It sleeps at night, snacks at mealtimes, talks about the weather, greets
  people who come home, and dresses up on special days.
- **Looks the way you like**: 37 animations that work with every colour, eyes, hat and background.

![Eight of the animations, with different colours, hats and backgrounds](pictures/animations.gif)

## Three characters

The same home, told in three ways:

| | `companion` | `drama_queen` | `zen_plant` |
|---|---|---|---|
| **In short** | Kind and a little silly | Everything is about her | Few words, no hurry |
| **The bedroom is cold** | "Socks on! The bedroom is at 16°C." | "PENGUINS! In the bedroom!" | "Bedroom. Even stones shiver." |
| **The office is stuffy** | "Yawn... the office needs some air." | "This air has been used TWICE! Office!" | "Office. A pond without wind." |
| **A plant is thirsty** | "Fern looks a bit droopy." | "Fern is a SALAD by tomorrow!" | "Fern bows. Not from respect." |
| **It rains** | "Rain outside, tea inside?" | "The sky weeps for ME." | "Rain. No hurry." |
| **You solved it** | "I knew I could count on you." | "I'll put you in my will!" | *(a happy jump, in silence)* |
| **You come home** | "Alex! Tell me everything!" | "Alex! I aged a THOUSAND years!" | "Shoes off. Breathe, Alex." |
| **All is well** | "The house is purring." | "Nothing wrong?! How BORING." | "Nothing to add." |

**Can't choose?** `varied` mixes all three: you never know who will answer. It keeps the look you chose.

They also differ in patience: the drama queen brings up problems the most often, the zen plant the least.
Emergencies use the same clear words for all three. Everything they can say is in
[`pet_sayings.h`](components/espet/pet_sayings.h).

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
| **[Backgrounds, hats and eyes](docs/looks.md)** | See them all |
| **[Options](docs/options.md)** | Looks, daily rhythm and limits |
| **[Automations](docs/automations.md)** | Make it say something, or use what it knows in Home Assistant |
| **[Development](docs/development.md)** | How the code is organised, tests, and running it on a computer |
| **[Roadmap](docs/roadmap.md)** | What may come next |

## What's next

A pet that is easier to live with, and more to see and to say. See the [roadmap](docs/roadmap.md).

Ideas and problems are welcome in the [issues](https://github.com/LeoPoirier/ESPet-Home/issues).

## Licence

[MIT](LICENSE). The bubble font is in the public domain.
