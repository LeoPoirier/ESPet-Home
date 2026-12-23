# Automations

[Back to the README](../README.md)

**You don't need this page to use the pet.** It is for connecting it to the rest of your home, in two directions:

| | What it is | Example |
|---|---|---|
| **[Actions](#actions-tell-the-pet-to-do-something)** | Something you tell the pet to do | When the doorbell rings, it says "Someone is at the door!" |
| **[Sensors](#sensors-use-what-the-pet-knows)** | Something the pet tells Home Assistant | When a room is stuffy, a lamp turns orange |

## Actions: tell the pet to do something

### From Home Assistant

The easiest way. The pet's device page has these controls, disabled at first: open **Settings > Devices &
services > ESPHome > ESPet**, look under "entities not shown", and enable the ones you want.

| Control | What it does |
|---|---|
| **Say** | It says the text you write in it |
| **Animation** | It repeats that animation, until you choose `Auto` |
| **Got it** | The same as pressing its button |
| **Ask Home Assistant now** | It checks the house and tells you the result |

Then use them in an automation, like any other entity. For a doorbell there is an easier way, the
[`doorbell` option](notifications.md#setting-up-specific-things). This example does it by hand, with your own words:

```yaml
# In Home Assistant: Settings > Automations > Create > Edit in YAML
alias: The pet announces the doorbell
triggers:
  - trigger: state
    entity_id: binary_sensor.doorbell      # yours
    to: "on"
actions:
  - action: text.set_value
    target:
      entity_id: text.espet_say            # look up its name on the pet's device page
    data:
      value: Someone is at the door!
```

### From the pet's own YAML

For things connected to the pet itself, such as a button. An action goes under an ESPHome trigger, a line that
starts with `on_`:

```yaml
# In the ESPHome Device Builder
binary_sensor:
  - platform: gpio
    name: Dinner button
    pin: {number: GPIO20, mode: INPUT_PULLUP, inverted: true}
    on_press:
      - espet.say: "Dinner is ready!"
      - espet.play: snack
```

| Action | What it does |
|---|---|
| `espet.press: pet` | The button: "got it" while it tells you something, otherwise you pet it |
| `espet.check: pet` | "How is the house?" It asks Home Assistant and always answers |
| `espet.say: "Hello!"` | It says this |
| `espet.play: birthday` | It plays this animation once, or for a few seconds if it is an endless one |

`pet` is the name (`id`) of the pet, so leave it as it is. `espet.say` also takes a duration, and text that is
made on the spot:

```yaml
    on_press:
      - espet.say:
          message: !lambda return "I have been awake for " + to_string(millis() / 3600000) + " hours";
          duration: 10s
```

The animations: `idle`, `look_around`, `wander`, `sleep`, `yawn`, `jump`, `petting`, `celebrate`,
`startled`, `sulk`, `shiver`, `melt`, `stale_air`, `door_open`, `faint`, `dance`, `sneeze`, `roll`,
`sunbathe`, `laundry`, `bin_day`, `doorbell`, `umbrella`, `lost`, `welcome_home`, `bubble_gum`,
`chase_a_fly`, `snack`, `hiccups`, `peekaboo`, `press_the_glass`, `split`, `ghost`, `balloon`,
`disco`, `birthday`, `relieved`, `cloud_ride`, `stargazing`, `thunder`, `snow_day`, `foggy`, `windy`.

## Sensors: use what the pet knows

The pet looks through your whole home and decides what matters most. Its sensors give that result to Home
Assistant, so you can use it without making a list of rooms and limits yourself. They already exist, but are
disabled: enable them on the pet's device page, like the controls above.

| Sensor | What is in it | Example |
|---|---|---|
| **Notification** | The most important problem now, or `ok`. The names are in [Notifications](notifications.md#what-it-tracks). | `stale_air` |
| **Room** | Where that is. For a plant, battery or chore, its name. | `Office` |
| **Value** | The number that goes with it: °C, %, ppm, µg/m³, kW or minutes. Empty for a battery that is just "low" | `1600` |
| **Severity** | How bad it is: 0 is fine, 1 is annoying, 2 and up is bad, 9 and up is an emergency | `1.2` |
| **All notifications** | Everything that is wrong, up to 255 letters | `stale_air Office 1600, chore Laundry 0` |
| **All good news** | Everything that is fine | `good_temperature Kitchen 21` |
| **Rooms watched** | Rooms with at least one sensor it can use | `6` |

They are about your home, not about what the pet says at that moment.

```yaml
# In Home Assistant: a lamp turns orange while a room is stuffy
alias: Orange lamp for stale air
triggers:
  - trigger: state
    entity_id: sensor.espet_notification
    to: stale_air
actions:
  - action: light.turn_on
    target:
      entity_id: light.desk                # yours
    data:
      color_name: orange
```

### On the pet itself

To react without Home Assistant, for example with an LED on the same board, use `on_report`. It runs after every
answer, about once a minute, and gives you the worst notification:

```yaml
espet:
  on_report:
    - if:
        condition:
          lambda: return notification != "ok";
        then:
          - logger.log:
              format: "%s in %s (%.1f)"
              args: [notification.c_str(), room.c_str(), value]
```

`on_sleep` and `on_wake` run when it goes to sleep and when it wakes up.
