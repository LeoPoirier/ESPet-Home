# Install

[Back to the README](../README.md)

1. [Connect the screen](#1-connect-the-screen)
2. [Flash it](#2-flash-it)
3. [Add it to Home Assistant](#3-add-it-to-home-assistant)
4. [Make it yours](#4-make-it-yours)

Also here: [the button](#the-button), [updating](#updating), [problems](#problems) and
[other boards and screens](#other-boards-and-screens).

## 1. Connect the screen

You need an ESP32-C3 and one of these 240x240 screens.

**Square, ST7789, without a CS pin**

| Screen | SCL | SDA | RES | DC | BLK | VCC | GND |
|---|---|---|---|---|---|---|---|
| **ESP32-C3** | GPIO3 | GPIO2 | GPIO1 | GPIO0 | GPIO21 | 3V3 | GND |

**Round, 1.28" GC9A01** (Waveshare and similar). Not tried on a real screen yet.

| Screen | CLK | DIN | CS | DC | RST | BL | VCC | GND |
|---|---|---|---|---|---|---|---|---|
| **ESP32-C3** | GPIO4 | GPIO6 | GPIO7 | GPIO5 | GPIO10 | GPIO3 | 3V3 | GND |

Other pins, another ESP32 or another screen? See [other boards and screens](#other-boards-and-screens).

## 2. Flash it

1. In the **ESPHome Device Builder**, create a device.
2. Replace its YAML with [`examples/install.yaml`](../examples/install.yaml), or
   [`examples/install-round.yaml`](../examples/install-round.yaml) for the round screen. Keep the `api:`
   encryption key and the `ota:` password the builder made for you if you want them.
3. If you wired it differently, change the pins there.
4. Check that `wifi_ssid` and `wifi_password` are in the builder's **Secrets**.
5. Press **Install**. The first time, the board has to be connected with USB. After that it goes over
   Wi-Fi.

There is nothing else to download: the rest comes from GitHub.

**Without the Device Builder:** download the same file, put a `secrets.yaml` with your `wifi_ssid` and
`wifi_password` next to it, and run `esphome run install.yaml`.

## 3. Add it to Home Assistant

1. Open **Settings > Devices & services** and add the ESPHome device it found.
2. In the options of that device, **allow it to perform Home Assistant actions**. Without this the pet
   gets no answers and looks lost.
3. Assign your sensors, or their devices, to **areas**. The pet only sees those.

That's enough for most sensors. Plants, chores, appliances, freezers and an outdoor thermometer need a
label or a name: see [Notifications](notifications.md#setting-up-specific-things).

## 4. Make it yours

Open **http://espet.local**.

- The **Settings** drawer has the behaviour, background, colour, eyes, hat, sizes and rhythm. The pet
  remembers them.
- The **Debug** drawer, closed at first, plays any animation, notification, weather or hour of the day.

The same controls exist in Home Assistant, but are **disabled by default** to keep it tidy. Enable the ones
you want on the device's page.

The page has no password by default. You can [add one](https://esphome.io/components/web_server.html).

Everything else is in the YAML: see [Options](options.md). To choose a look first, use the
[simulator](https://leopoirier.github.io/ESPet-Home/) and copy its YAML.

## The button

The install files use the BOOT button of the board:

| | |
|---|---|
| **Press** while it tells you something | "Got it": it won't mention that again for 4 hours, unless you ask. Emergencies can't be put off. |
| **Press** at other times | Pets it |
| **Press twice** | "How is the house?" |
| **Hold** | Next animation |

It is a normal ESPHome `binary_sensor`, at the end of the file. To use a button of your own, between a pin and
GND, change the pin. You can also add more of them, each with one job:

```yaml
binary_sensor:
  - platform: gpio
    name: Ask button
    pin: {number: GPIO20, mode: INPUT_PULLUP, inverted: true}
    on_press:
      - espet.check: pet      # or espet.press: pet
```

Anything else that ESPHome can react to works too, such as a touch pad, a motion sensor or a
[touchscreen](https://esphome.io/components/touchscreen/):

```yaml
touchscreen:
  - platform: cst816          # the chip of your touchscreen. It also needs an i2c: part
    on_touch:
      - espet.press: pet
```

"Got it" and "Ask Home Assistant now" are also on its web page, and in Home Assistant once you enable them.

## Updating

Press **Install** again in the Device Builder. ESPHome looks for a new version on GitHub once a day at
most. To get one at once, add `refresh: 0s` in both places, install, and take it out again:

```yaml
packages:
  espet:
    url: https://github.com/LeoPoirier/ESPet-Home
    refresh: 0s
    # the rest stays the same

external_components:
  - source: github://LeoPoirier/ESPet-Home@main
    refresh: 0s
    # the rest stays the same
```

## Problems

| | |
|---|---|
| **It looks lost** | It gets no answers. Allow it to perform Home Assistant actions, see [step 3](#3-add-it-to-home-assistant). |
| **It can't join the Wi-Fi** | It opens its own network, called ESPet. Join it to enter your Wi-Fi. |
| **"Auth Expired" in the log** | Small C3 boards often fail at full power. The install files already set `output_power: 8.5dB`; do the same in your own file. |
| **A sensor is missing** | Press **List all sensors** in the Debug drawer. The log tells why each one isn't used. |
| **http://espet.local doesn't open** | Use the IP address from the Device Builder's log or from your router. |
| **Old controls are still there, or new ones aren't enabled** | Home Assistant remembers what was enabled. Delete the device there and add it again. |

## Other boards and screens

The hardware in the install files is plain ESPHome, so you can change it like in any other device. Only the
parts below matter to the pet.

| Part | What to change | What the pet needs |
|---|---|---|
| [`esp32:`](https://esphome.io/components/esp32.html) | The `variant` or `board` | Any ESP32. Take out `output_power` if it isn't a small C3 board. |
| [`spi:`](https://esphome.io/components/spi.html) | The clock and data pins | |
| [`display:`](https://esphome.io/components/display/mipi_spi.html) | The `model` and the pins | `id: screen` and `update_interval: never`, without `lambda` or `pages`: the pet draws by itself |
| `output:` and `light:` | The backlight pin | Nothing. Without them, also take out `backlight` and `night_brightness` under `espet:`. |
| `espet:` | `round: true` for a round screen | |

**Which screens?** Colour screens that the `mipi_spi` platform knows, such as ILI9341, ST7789, ST7796 and
GC9A01, and many boards with a screen built in. Square, tall and wide ones all work: choose a size in the
[simulator](https://leopoirier.github.io/ESPet-Home/) to see how the pet looks on it. If the colours look like
a negative, change `invert_colors`.

- Some touch and AMOLED screens only accept blocks of a certain size. They may show stripes.
- Black and white screens, e-paper, and platforms that keep the picture in a buffer, such as `ssd1351_spi`,
  don't work.

Only the square ST7789 has been tried on a real screen. If you try another one, please
[tell how it went](https://github.com/LeoPoirier/ESPet-Home/issues).

### Installed with a board file?

Older installs have `boards/esp32c3-st7789.yaml` or `boards/esp32c3-gc9a01.yaml` in their YAML. They keep
working. To see and change the hardware yourself, start again from
[`examples/install.yaml`](../examples/install.yaml) and keep your `espet:` options.
