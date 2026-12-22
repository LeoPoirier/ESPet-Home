# ESPet-Home

A small pet for your home, made with [ESPHome](https://esphome.io) and
[Home Assistant](https://www.home-assistant.io). It lives on a little screen and
feels how your home is doing: a cold kitchen, stale air in the office, a door left open.

Everything stays on your local network. No cloud and no AI.

> **Status: early.** The pet can already sense your home, but it has no face yet.
> Tested on a PC against Home Assistant 2026.12.3 with simulated sensors. The
> ESP32-C3 firmware compiles with ESPHome 2026.12.2 but has not been run on a board yet.

## How it works

You don't list your sensors. Once a minute the pet asks Home Assistant which room has
the biggest problem. Home Assistant looks through its areas and sends back one short
answer, for example `too_cold`, `Kitchen`, `14.5`.

| Problem | Sensors used | Default limit |
|---|---|---|
| `too_cold`, `too_hot` | `temperature` | below 18 °C, above 25 °C |
| `stale_air` | `carbon_dioxide` | above 1000 ppm |
| `left_open` | `door`, `window`, `garage_door`, `opening` | open for 10 minutes |
| `ok` | | |

If you add a sensor to a room, the pet notices it without any change to its configuration.

## Setup

1. In Home Assistant, assign your sensors (or their devices) to **areas**.
2. Add this to an ESPHome device that already has `api:`, then install it:

   ```yaml
   external_components:
     - source: github://LeoPoirier/ESPet-Home@main
       components: [espet]

   espet:

   text_sensor:
     - platform: espet
       problem:
         name: Problem
       room:
         name: Room
   ```

3. In Home Assistant, open **Settings > Devices & services > ESPHome**, then this
   device's options, and **allow it to perform Home Assistant actions**. Without this
   the pet gets no answers, and says so in its log.

## Which sensors will it use?

Paste [`tools/preview.jinja`](tools/preview.jinja) into **Developer Tools > Template**.
It changes nothing and lists the sensors found in each room.

Temperatures outside 5 to 45 °C are ignored, so a fridge or freezer won't worry the pet.
When a room has several sensors of one kind, it uses the median.

To hide something, such as a garden, a wine cooler or an inside door, give the entity,
device or area the label `espet_ignore`.

## Options

```yaml
espet:
  update_interval: 60s
  temperature:
    min: 18            # always in °C
    max: 25
  co2:
    max: 1000
  openings:
    after: 10min
  ignore_label: espet_ignore
  on_report:           # runs after every answer
    - logger.log:
        format: "%s in %s (%.1f)"
        args: [problem.c_str(), room.c_str(), value]

sensor:
  - platform: espet
    value:             # °C, ppm or minutes, depending on the problem
      name: Value
    severity:          # 0 is fine, 1 is annoying, 2 and up is bad
      name: Severity
    rooms:             # rooms with at least one usable sensor
      name: Rooms watched
```

## Development

[`examples/host.yaml`](examples/host.yaml) runs the pet on a Linux or macOS computer:

```sh
esphome run examples/host.yaml
```

For [`examples/esp32-c3.yaml`](examples/esp32-c3.yaml), first create `examples/secrets.yaml`
with `wifi_ssid` and `wifi_password`.

## Roadmap

- [x] Find the room that needs attention
- [ ] Moods and a face, for ST7789 and round GC9A01 screens
- [ ] Three behaviours: Companion, Drama queen and Zen plant
- [ ] Petting, and accepting a request with a button
- [ ] Chores, such as finished laundry
