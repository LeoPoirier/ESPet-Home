# Options

[Back to the README](../README.md)

- [How it spends its day](#how-it-spends-its-day)
- [All options](#all-options)
- [The outside background](#the-outside-background)
- [Dimming at night](#dimming-at-night)
- [Screen off when everybody is out](#screen-off-when-everybody-is-out)
- [Actions and sensors](#actions-and-sensors) for your own automations

## How it spends its day

Every `animation_interval` (15 seconds by default) it has a turn, and does one thing. The chances depend on the
behaviour; these are the companion's:

| | A message is due | Nothing to tell, or it waits |
|---|---|---|
| **Give a notification**. They take turns, so you hear about all of them. | 45% | |
| **Share good news** 😌: "The kitchen is 21°C, the perfect temperature" | 20% | 42% |
| **Talk about the weather**, with an animation for each kind (a cloud ride, a snowman, thunder...), if Home Assistant has a weather entity | 15% | 26% |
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
- **Someone rings**: with `doorbell` set, it tells you at once, even while it sleeps.
- **Music is playing**: it dances on some of the turns for something cute.
- **It looks ahead**: when something is open and rain is coming within an hour and a half, that is a notification
  like the others. Switch it off with **Look ahead** on its web page, or `look_ahead: false`.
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
  behaviour: companion     # companion, drama_queen, zen_plant, or varied: a mix of the three
  background: plain        # plain, room, meadow, beach, space, winter, cyberpunk, sakura,
                           # forest, desert, underwater, outside, and 19 more: see looks.md

  # Each behaviour has its own look, except varied, which keeps yours. Change it with:
  color: mint              # mint, sky, lilac, pink, coral, sun, snow, night, or "#RRGGBB"
  eyes: round              # round, sparkly, happy, sleepy, grumpy, surprised, and 22 more: see looks.md
  hat: beanie              # none, leaf, crown, beanie, top_hat, party, santa, and 38 more: see looks.md

  pet_size: 100%           # 50% to 150%. Hats may leave the screen when it is very big
  background_size: 100%    # 100% to 200%
  scale: 4                 # screen pixels per art pixel; chosen for you if left out
  backlight: backlight     # the id of your backlight, to dim it at night. See below
  night_brightness: 40%
  off_when_away: false     # true = screen off when everybody is out. See below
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
  dust: {max: 35}          # fine dust (PM2.5) in µg/m³; one and a half times that for PM10
  voc: {max: 3000}         # fumes in µg/m³; 1 ppb counts as 4.5
  battery: {min: 10}
  plants: {min: 15}        # soil moisture in %
  openings: {after: 10min}
  appliances: {after: 60min}
  look_ahead: true         # say that rain is coming when something is open
  power: {max: 3000, after: 15min}   # W. Needs the label espet_power, see Notifications
  doorbell: event.front_door   # the event or binary_sensor of your doorbell, or a list
  weather: auto            # the first weather entity it finds, one of yours, or none
  ignore_label: espet_ignore
  chore_label: espet_chore
  on_report:               # runs after every answer, with the worst notification, room and value
    - logger.log:
        format: "%s in %s (%.1f)"
        args: [notification.c_str(), room.c_str(), value]
```

What you change on the web page wins over the look in your YAML, until you change the YAML.

## The outside background

With `background: outside` the pet stands in front of what it is like outside: clouds, rain, snow, fog, wind or
thunder from your weather entity, and the sun or the moon where they are at that time. The colours of dawn and dusk
follow the real sunrise and sunset, from Home Assistant's `sun.sun`. There is nothing to set up.

## Dimming at night

Give the pet the light that is your backlight, and it dims it while it sleeps:

```yaml
espet:
  backlight: backlight       # the id of a light
  night_brightness: 40%      # 100% = no change
```

An emergency at night wakes it up. If you switched the light off yourself, it stays off.

For something else, such as a lamp in the room, use `on_sleep` and `on_wake`.

## Screen off when everybody is out

```yaml
espet:
  backlight: backlight
  off_when_away: true
```

The screen goes off five minutes after the last person left, and on again when someone is back, within a minute.
An emergency switches it on too.

It only does this when it is sure. **Every** person in **Settings > People** needs a linked phone or another
tracker: with nobody there, or with one person whose state is `unknown`, the screen stays on. Guests and children
who aren't in that list don't count, so leave this off if they are often home alone.

## Actions and sensors

Tell the pet to say or do something, and use what it knows about your home in your own automations. Both have
their own page, with examples: [Automations](automations.md).
