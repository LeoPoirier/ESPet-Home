# Roadmap

[Back to the README](../README.md)

What may come next, most useful first. Nothing here has a date. Every idea has to respect two rules:

- **Easy to set up.** It works without configuration, or with one label or one line of YAML.
- **Never a pain.** The pet doesn't nag, and what you don't like can be switched off or ignored.

## 1. Your hardware, in your YAML

Today the board, screen, pins and button are hidden in a board file. They should be in your own YAML, as
normal ESPHome components that you can read and change in the Device Builder. That should be the
default way to install, not a special case for "other boards".

- [ ] **Microcontroller**: the usual `esp32:` part, for any ESP32 that can run it
- [ ] **Screen**: the usual `spi:` and `display:` parts, with the model and the pins
- [ ] **Buttons**: any ESPHome `binary_sensor`, which calls the pet's actions
- [ ] **Touchscreen**, later: ESPHome's `touchscreen`, used in the same way
- [ ] The board files become examples to copy, and dimming at night no longer depends on them
- [ ] Try the round GC9A01 on a real screen, then a second microcontroller

The part about the hardware could look like this:

```yaml
esp32:
  variant: esp32c3

spi:
  clk_pin: GPIO4
  mosi_pin: GPIO6

display:
  - platform: mipi_spi
    id: screen
    model: GC9A01A
    cs_pin: GPIO7
    dc_pin: GPIO5
    reset_pin: GPIO10
    update_interval: never      # the pet draws by itself

binary_sensor:
  - platform: gpio
    name: Button
    pin: {number: GPIO9, mode: INPUT_PULLUP, inverted: true, ignore_strapping_warning: true}
    on_press:
      - espet.press: pet
```

Colour screens come first. Black and white screens and e-paper would need another way of drawing.

## 2. Calmer and more reliable

- [ ] **Repeat itself less**: after telling you something, skip it for a number of turns, and for more turns each
  time. Counted in turns, not in minutes. Emergencies keep repeating.
- [ ] **Event time**: an option to make the sentence and its animation last longer
- [ ] **No cheering for a dead sensor**: a sensor that stops answering is not a problem solved
- [ ] **Missing sensors stay quiet**: they are only shown in "List all sensors". Perhaps one single mention for
  smoke, gas and water sensors.
- [ ] **Remember "got it"** after a restart

## 3. Clearer documentation

- [x] **[Actions and sensors](automations.md)**: explain what they are, what they are for and where to write them, with complete
  examples

## 4. More to see and to say

- [ ] **A living background**, which follows the real weather and the time of day
- [ ] **More backgrounds**, and more to choose from for its look
- [ ] **Look ahead**: "Rain is coming and a window is open." Said once, with a switch to turn it off.
- [ ] **Energy**: says so when your home uses a lot of power. Only consumption, with one label and one limit.
- [ ] **Screen off when everybody is out**. Without a phone linked to a person, the screen stays on.

## Later

- [ ] **Sensors on the pet**, to feel the room it is in
- [ ] **Actions in Home Assistant** to make it talk or play an animation, without YAML on the pet
- [ ] **Other languages**
