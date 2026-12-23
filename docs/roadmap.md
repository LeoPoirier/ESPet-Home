# Roadmap

[Back to the README](../README.md)

What may come next, most useful first. Nothing here has a date. Every idea has to respect two rules:

- **Easy to set up.** It works without configuration, or with one label or one line of YAML.
- **Never a pain.** The pet doesn't nag, and what you don't like can be switched off or ignored.

## 1. Your hardware, in your YAML

The board, the screen, the pins and the buttons are normal ESPHome components in your own YAML, which you can
read and change in the Device Builder. See [Install](install.md#other-boards-and-screens).

- [x] **Microcontroller**: the usual `esp32:` part, for any ESP32 that can run it
- [x] **Screen**: the usual `spi:` and `display:` parts, with the model and the pins
- [x] **Buttons**: any ESPHome `binary_sensor`, which calls the pet's actions
- [x] Dimming at night no longer depends on the board files
- [ ] **Touchscreen**: ESPHome's `touchscreen` can already call the same actions. Try it on a real one, then
  react to where you touch.
- [ ] Try the round GC9A01 on a real screen, then a second microcontroller

## 2. Calmer and more reliable

- [x] **Repeat itself less**: after telling you something, skip it for a number of turns, and for more turns each
  time. Counted in turns, not in minutes. Emergencies keep repeating.
- [x] **Event time**: an option to make the sentence and its animation last longer
- [x] **No cheering for a dead sensor**: a sensor that stops answering is not a problem solved
- [x] **Missing sensors stay quiet**: they are only shown in "List all sensors"
- [x] **Remember "got it"** after a restart

## 3. Clearer documentation

- [x] **[Actions and sensors](automations.md)**: explain what they are, what they are for and where to write them, with complete
  examples

## 4. More to see and to say

- [x] **A living background**, which follows the real weather and the time of day
- [x] **More backgrounds**, and many more hats and eyes: [see them all](looks.md)
- [ ] **Look ahead**: "Rain is coming and a window is open." Said once, with a switch to turn it off.
- [ ] **Energy**: says so when your home uses a lot of power. Only consumption, with one label and one limit.
- [x] **Screen off when everybody is out**. Without a phone linked to a person, the screen stays on.

## Later

- [ ] **Sensors on the pet**, to feel the room it is in
- [ ] **Actions in Home Assistant** to make it talk or play an animation, without YAML on the pet
- [ ] **Other languages**
