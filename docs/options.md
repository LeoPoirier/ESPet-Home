# Options

[Back to the README](../README.md)

- [How it spends its day](#how-it-spends-its-day)
- [All options](#all-options)
- [Dimming at night](#dimming-at-night)
- [Actions](#actions) and [sensors](#sensors) for your own automations

## How it spends its day

Every `animation_interval` (15 seconds by default) it has a turn, and does one thing. The chances depend on the
behaviour; these are the companion's:

| | A message is due | Nothing to tell, or it waits |
|---|---|---|
| **Give a notification**. They take turns, so you hear about all of them. | 45% | |
| **Share good news** 😌: "The kitchen is 21°C, the perfect temperature" | 20% | 42% |
| **Talk about the weather**, if Home Assistant has a weather entity | 15% | 26% |
| **Something cute**: wander, roll, blow a bubble, chase a fly... | 20% | 31% |

Without good news or a weather entity, those turns become something cute as well.

**What is it doing?** The log, on its web page or in the Device Builder, has a line for everything it does and why,
such as `Something cute: Bubble gum` or `Message (thirsty_plant, Fern, again after 10 turns): Melt`. Every 20 turns it
adds how all its turns were used.

- **It doesn't nag.** After it told you something, it skips that for 5 turns, then 10, then 20, and never
  more than 30. That is about 1 to 8 minutes, plus a little luck. Change it with `repeat`.
- **New notifications** don't wait for their turn: it tells you at once, and cheers when it's fixed.
- **Good news** can be switched off in the settings.
- **Someone comes home** after five minutes or more: it runs up to say hello, within a minute. This needs a
  person with a linked phone in **Settings > People**.
- **From 22:00 to 8:00 it sleeps**, and only gets up for about one turn in four.
- **While it sleeps the screen is dimmed**. Change how much with `night_brightness`, see [Dimming at night](#dimming-at-night).
- **On special days** it joins in: a Santa hat from 1 to 26 December, and wishes at Christmas, New Year,
  Halloween and on the `birthdays` you give it. Choose another hat and it keeps yours for the rest of
  the day. `seasons: false` switches all of this off.
- **At mealtimes** (8 to 9, 12 to 14 and 20 to 21) it often has a snack.
- **"Ask Home Assistant now"** makes it look around, then always answer, even when nothing changed.
- **Emergencies** (smoke, gas, carbon monoxide, water) wake it up and it repeats them every turn, with
  the same clear words for every behaviour. It is a pet, **not a safety device**: never rely on it
  instead of a real alarm.

## All options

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
  backlight: backlight     # the id of your backlight, to dim it at night. See below
  night_brightness: 40%
  round: false             # true keeps the speech bubble inside a round screen

  good_news: true          # also say when things are fine
  seasons: true            # hats and wishes on special days, see above
  birthdays:               # month-day
    Alex: "03-14"
  welcome: true            # greet people by their first name when they come home
  snooze: 4h               # how long "got it" lasts, also after a restart
  repeat: {min: 5, max: 30}  # turns before it says the same thing again. It doubles each time, up to max
  event_time: 8s           # how long a sentence and its animation last, at least. 30s at most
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

## Dimming at night

Give the pet the light that is your backlight, and it dims it while it sleeps:

```yaml
espet:
  backlight: backlight       # the id of a light
  night_brightness: 40%      # 100% = no change
```

An emergency at night wakes it up. If you switched the light off yourself, it stays off.

For something else, such as a lamp in the room, use `on_sleep` and `on_wake`.

## Actions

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

## Sensors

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
