# Roadmap

[Back to the README](../README.md)

What may come next, most useful first. Nothing here has a date. Every idea has to respect two rules:

- **Easy to set up.** It works without configuration, or with one label or one line of YAML.
- **Never a pain.** The pet doesn't nag, and what you don't like can be switched off or ignored.

## Next

- [ ] **Touchscreen**: ESPHome's `touchscreen` can already call the same actions. Try it on a real one, then
  react to where you touch.
- [ ] **Other hardware**: try the round GC9A01 on a real screen, then a second microcontroller
- [ ] **See it happen for real**: rain that is coming, a high power use and the screen that goes off have only been
  tested on a computer

## Later

- [ ] **Sensors on the pet**: a second button to feed it, a motion sensor to shake it around, and a light sensor to
  dim the screen, with sunglasses when it is bright and a flashlight when it is dark
- [ ] **Actions in Home Assistant** to make it talk or play an animation, without YAML on the pet
- [ ] **Other languages**

## Done

### December 2026

**Your hardware, in your YAML.** The board, the screen, the pins and the buttons are normal ESPHome components in
your own YAML, which you can read and change in the Device Builder. See [Install](install.md#other-boards-and-screens).

- [x] **Microcontroller**: the usual `esp32:` part, for any ESP32 that can run it
- [x] **Screen**: the usual `spi:` and `display:` parts, with the model and the pins
- [x] **Buttons**: any ESPHome `binary_sensor`, which calls the pet's actions
- [x] **Dimming at night** no longer depends on the board files

**Calmer and more reliable**

- [x] **Repeat itself less**: after telling you something, skip it for 5 turns, then 10, 20 and at most 30.
  Counted in turns, not in minutes. Emergencies keep repeating.
- [x] **Event time**: an option to make the sentence and its animation last longer
- [x] **No cheering for a dead sensor**: a sensor that stops answering is not a problem solved
- [x] **Missing sensors stay quiet**: they are only shown in "List all sensors"
- [x] **Remember "got it"** after a restart
- [x] **A log of everything it does**, and why, with how its turns were used
- [x] **Better balanced turns**: about 30% is something cute, the rest is about your home and the weather

**Clearer documentation**

- [x] **[Actions and sensors](automations.md)**: what they are, what they are for and where to write them, with
  complete examples

**More to see and to say**

- [x] **A living background**, which follows the real weather and the time of day
- [x] **Cosmetic overload**: 22 more backgrounds, 38 hats and 22 pairs of eyes. [See them all](looks.md)
- [x] **Clearer and more varied sentences**: it always says which room, and the zen plant has more to say
- [x] **A varied character**, which mixes the sentences of the three others
- [x] **Fine dust and fumes** (VOC), batteries that are just "low", and dancing to music, without any setup
- [x] **Garage doors and gates** left open, without mixing them up with blinds
- [x] **The doorbell**, announced at once, with one line of YAML
- [x] **An animation for each weather**: a cloud ride, stargazing, thunder, a snow day, fog, wind...
- [x] **Look ahead**: "Rain is coming and a window is open." With a switch to turn it off.
- [x] **Energy**: says so when your home uses a lot of power. Only consumption, with one label and one limit.
- [x] **Screen off when everybody is out**. Without a phone linked to a person, the screen stays on.
