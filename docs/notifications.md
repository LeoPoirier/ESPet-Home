# Notifications

[Back to the README](../README.md)

A notification is something the pet tells you about your home, with an animation and a speech bubble.
They are shown on the pet only: nothing is sent to your phone. There are three kinds:

- **Something needs attention**: "The kitchen is a bit cold." New ones are announced at once, then they
  take turns.
- **Good news** 😌: "The kitchen is 21°C, the perfect temperature." Now and then, when things are fine.
- **Emergencies**: smoke, gas, carbon monoxide, water. First, repeated, and even at night.

## What it tracks

Everything comes from Home Assistant, about once a minute. A sensor counts when it is in an
**area** and has the right **type** (its device class, "Show as" in the entity's settings).

| It tells you | Sensor type | When | Good news |
|---|---|---|---|
| `too_cold`, `too_hot` | `temperature`, or a thermostat if the room has none | below 18 °C, above 25 °C | `good_temperature` |
| `stale_air` | `carbon_dioxide` | above 1000 ppm | `good_air`, below 800 ppm |
| `dusty_air` | `pm25`, or `pm10` if the room has no `pm25` | above 35 µg/m³ (52 for `pm10`) | |
| `fumes`: paint, glue, perfume | `volatile_organic_compounds`, `volatile_organic_compounds_parts` | above 3000 µg/m³, or about 670 ppb | |
| `too_humid`, `too_dry` | `humidity` | above 70%, below 30% | `good_humidity` |
| `left_open` | `door`, `window`, `garage_door`, `opening`, and covers of the type `garage`, `gate` or `door` | open for 10 minutes | `all_closed` |
| `rain_in` | the same ones, except gates | open while it rains | |
| `light_on` | any light | on while every person is away | |
| `low_battery` | `battery`, in % or just "low" | below 10%, or low | `good_batteries`, all above 20% |
| `thirsty_plant` | soil sensors: `moisture` in %, or `humidity` if there is only that and the entity name has "soil" | below 15% | `good_plant` |
| `left_on` | anything labelled `espet_appliance` | on for an hour, or at once when everybody is out | |
| `too_warm_inside` | a `temperature` labelled `espet_freezer` or `espet_fridge` | above -12 °C, above 9 °C | |
| `rain_soon` | the same door and window sensors, and a weather entity with an **hourly** forecast | open for 2 minutes, and rain within an hour and a half | |
| `high_power` | `power` sensors labelled `espet_power`, added up | above 3000 W for 15 minutes | |
| `chore` | anything labelled `espet_chore` | see below | |
| `water_leak` | `moisture`, wet or dry | at once | |
| `smoke`, `gas`, `carbon_monoxide` | the type of that name | at once | |

It also uses the **weather** entity, the **time**, and whether **people** are home. When **music** is playing on a
media player it dances now and then, but not for films or television.

It does not look at locks, blinds, shutters and other covers, switches, motion or cameras. For anything
that is not in the table, use a chore.

**Is a sensor missing?** On http://espet.local, open the Debug drawer and press **List all sensors**. The
log on the right shows every sensor that could be used, and why the others are not: no room, no
type, ignored, unavailable... "All notifications" and "All good news" show what the pet has to say.
Few notifications is a good sign: only things that are wrong count.

You can also paste [`tools/preview.jinja`](../tools/preview.jinja) into **Developer Tools > Template**.
It changes nothing.

## Setting up specific things

| You want | Do this |
|---|---|
| **A room's temperature** | Assign the sensor, or its device, to the room's area. |
| **The outside temperature** | It comes from your weather entity, and so does the weather itself. The first one is used; to choose, add `weather: weather.my_town` under `espet:`. A thermometer of your own is better, see the next line. |
| **An outdoor thermometer** | Give the device the label `espet_outside`. The pet then uses it when it talks about the weather, and no longer thinks it is a cold room. It uses the median if there are several. |
| **The entrance door** | Assign its sensor to an area called "Entrance", and check that its type is `door`. The pet says the name of the area: "Something is open in the Entrance." |
| **An inside door that may stay open** | Give it the label `espet_ignore`. |
| **More or less time before an open door counts** | `openings: {after: 5min}` under `espet:`. It applies to all doors and windows. |
| **Other limits** | `temperature: {min: 16, max: 24}` and so on, see [Options](options.md). They apply to all rooms. |
| **A plant to water** | Assign its soil sensor to an area. The pet uses the device's name without "soil": rename the device "Monstera soil" and it says "Your Monstera is thirsty!" Change the limit with `plants: {min: 30}`. |
| **Laundry, dishwasher, bin day** | Give the entity the label `espet_chore`. The pet reminds you, by the entity's name, while its state is `on`, `done`, `finished`, `complete`, `end` or `full`. A calendar is `on` during an event, so it works for bin day. |
| **A forgotten oven or iron** | Give its switch, or the `power` sensor of its smart plug, the label `espet_appliance`. It counts after an hour, change that with `appliances: {after: 30min}`. When everybody is out it counts at once. A power sensor (above 10 W) only counts when everybody is out. |
| **Power use** | Give the sensor with the total power of your home the label `espet_power`. It must be a `power` sensor, in W or kW, not `energy` in kWh. With several, it adds them up. Change the limit with `power: {max: 4000}`. |
| **A garage door or a gate** | Assign it to an area. If it is a cover, check that "Show as" is garage, gate or door: that is how the pet tells it from a blind. |
| **The doorbell** | Add `doorbell: event.front_door` under `espet:`, with the event or the `binary_sensor` of your doorbell. The pet tells you at once, also at night. For two, write `doorbell: [event.front_door, event.back_door]`. |
| **A fridge or freezer** | Give its thermometer the label `espet_fridge` or `espet_freezer`. |
| **Lights left on** | Assign the lights to areas, and link a phone to your person in **Settings > People**. While its state is `unknown`, the pet assumes someone is home. |
| **Anything it should not mention** | The label `espet_ignore`, on an entity, a device or a whole area. |

Create a label in **Settings > Areas, labels & zones > Labels**, then add it in the settings of the entity or
device. Labels and areas work within a minute. Options in the YAML need a new install, which goes
over Wi-Fi.

## Details

- When a room has several sensors of one kind, it uses the median.
- Temperatures outside 5 to 45 °C are ignored, so a fridge or freezer won't worry the pet.
- Sensors that belong to a weather service are skipped, even if it is assigned to a room. So is the
  pet's own backlight, and the temperature of a soil sensor, unless it measures the soil and the air separately.
- When a sensor stops answering, the pet says nothing about it, and doesn't cheer as if the problem was
  solved. **List all sensors** shows it, with `state is unavailable`.
- The order depends on severity: 1 per 3 °C or 500 ppm over the limit (5 at most), 1 per 10% humidity,
  1 to 3 for an open door, 4 for rain coming in, 1 for a chore, 0.5 and up for a plant, 0.8 for a light, 0.5 for a battery,
  2 to 5 for a fridge, 2 for an appliance, or 4 when everybody is out, 1.5 for rain that is coming, 1 for power use,
  1 per 100% over the limit for dust and fumes (3 at most),
  9 for a leak, 10 for smoke, gas and carbon monoxide.
- Home Assistant sends up to 20 notifications, worst first, and up to 30 pieces of good news.
