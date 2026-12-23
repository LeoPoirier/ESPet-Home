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

## 2. Flash it

1. In the **ESPHome Device Builder**, create a device.
2. Replace its YAML with [`examples/install.yaml`](../examples/install.yaml). Keep the `api:` encryption key
   and the `ota:` password the builder made for you if you want them.
3. For the round screen, change the board file in it to `boards/esp32c3-gc9a01.yaml`.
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

The BOOT button of the board:

| | |
|---|---|
| **Press** while it tells you something | "Got it": it won't mention that again for 4 hours, unless you ask. Emergencies can't be put off. |
| **Press** at other times | Pets it |
| **Press twice** | "How is the house?" |
| **Hold** | Next animation |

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
| **"Auth Expired" in the log** | Small C3 boards often fail at full power. The board files already set `output_power: 8.5dB`; do the same in your own file. |
| **A sensor is missing** | Press **List all sensors** in the Debug drawer. The log tells why each one isn't used. |
| **http://espet.local doesn't open** | Use the IP address from the Device Builder's log or from your router. |
| **Old controls are still there, or new ones aren't enabled** | Home Assistant remembers what was enabled. Delete the device there and add it again. |

## Other boards and screens

The pet draws on any colour display that ESPHome supports, square, tall, wide or round, but only the two above
have a ready-made file. For another one, write the `esp32:`, `spi:` and `display:` parts yourself and add:

```yaml
packages:
  espet:
    url: https://github.com/LeoPoirier/ESPet-Home
    ref: main
    files:
      - packages/pet.yaml     # the pet and its settings
      - packages/web.yaml     # its web page

external_components:
  - source: github://LeoPoirier/ESPet-Home@main
    components: [espet]
```

- Give the display `id: screen` and `update_interval: never`, and no `lambda` or `pages`: the pet draws by
  itself.
- For a round screen, add `round: true` under `espet:`.
- [`packages/boot-button.yaml`](../packages/boot-button.yaml) is for a button on GPIO9.
- The [board files](../boards) are good examples. They also dim the screen at night.
