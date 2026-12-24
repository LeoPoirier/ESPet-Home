#!/usr/bin/env python3
"""Tests the questions the pet asks Home Assistant, on pretend homes. Needs jinja2.

python3 tests/test_detect.py
"""

import re
import unittest

from fake_home import COMPONENT, Home

IGNORE = "espet_ignore"


def sensor(home, room, kind, value, name=None, unit=None, **more):
    entity = f"sensor.{name or room.lower() + '_' + kind}"
    return home.add(entity, value, room, device_class=kind, unit_of_measurement=unit, **more)


def opening(home, room, state="on", minutes=0, kind="door", **more):
    return home.add(f"binary_sensor.{room.lower()}", state, room, minutes=minutes, device_class=kind, **more)


class Rooms(unittest.TestCase):
    def setUp(self):
        self.home = Home()

    def kinds(self):
        return set(self.home.report().notifications)

    def test_options_are_set_once(self):
        # __init__.py replaces the first three lines, so a later line would undo the options
        lines = [l for l in (COMPONENT / "detect.jinja").read_text().splitlines() if l]
        for names in re.findall(r"set ([a-z_0-9, ]+) =", "\n".join(lines[:3])):
            for name in names.split(", "):
                self.assertFalse(re.search(rf"set ([a-z_0-9]+, )*{name}[ ,]", "\n".join(lines[3:])), name)

    def test_empty_home(self):
        answer = self.home.report()
        self.assertTrue(answer.text.startswith("0|15.5||"))
        self.assertFalse(answer.notifications or answer.good)

    def test_temperature_limits(self):
        for value, expected in ((17.9, "too_cold"), (18, None), (25, None), (25.1, "too_hot")):
            with self.subTest(value):
                self.home = sensor(Home(), "Kitchen", "temperature", value)
                self.assertEqual(self.kinds(), {(expected, "Kitchen")} if expected else set())
                good = ("good_temperature", "Kitchen") in self.home.report().good
                self.assertEqual(good, expected is None)

    def test_fahrenheit(self):
        sensor(self.home, "Kitchen", "temperature", 50, unit="°F")
        self.assertEqual(self.home.report().notifications["too_cold", "Kitchen"][0], 10)

    def test_fridge_is_not_a_room(self):
        sensor(self.home, "Kitchen", "temperature", 4)
        self.assertEqual(self.home.report().rooms, 0)

    def test_median_of_several(self):
        for i, value in enumerate((10, 21, 22)):
            sensor(self.home, "Kitchen", "temperature", value, name=f"t{i}")
        self.assertEqual(self.home.report().good["good_temperature", "Kitchen"], 21)

    def test_thermostat_only_without_a_sensor(self):
        self.home.add("climate.kitchen", "heat", "Kitchen", current_temperature=12)
        self.assertEqual(self.kinds(), {("too_cold", "Kitchen")})
        sensor(self.home, "Kitchen", "temperature", 21)
        self.assertEqual(self.kinds(), set())

    def test_air(self):
        sensor(self.home, "Office", "carbon_dioxide", 1600)
        sensor(self.home, "Bath", "humidity", 85)
        sensor(self.home, "Attic", "humidity", 20)
        self.assertEqual(self.kinds(), {("stale_air", "Office"), ("too_humid", "Bath"), ("too_dry", "Attic")})

    def test_unusable_states(self):
        for state in ("unknown", "unavailable", "nan", ""):
            sensor(self.home, "Kitchen", "temperature", state, name=f"t_{state}")
        self.assertEqual(self.home.report().rooms, 0)

    def test_no_area_is_not_seen(self):
        self.home.add("sensor.lost", 3, device_class="humidity")
        self.assertEqual(self.home.report().rooms, 0)


class Ignored(unittest.TestCase):
    def test_by_entity_device_and_area(self):
        for thing in ("sensor.kitchen_temperature", "device:Thermo", "area:Kitchen"):
            with self.subTest(thing):
                home = sensor(Home(), "Kitchen", "temperature", 10, device="Thermo")
                self.assertTrue(home.report().notifications)
                home.label(IGNORE, thing)
                self.assertFalse(home.report().notifications)

    def test_weather_service_sensors(self):
        home = Home().add("weather.town", "sunny", device="Met", temperature=3)
        sensor(home, "Kitchen", "temperature", 7, device="Met")
        answer = home.report()
        self.assertFalse(answer.notifications)
        self.assertEqual((answer.weather, answer.outside), ("sunny", 3))

    def test_ignored_weather(self):
        home = Home().add("weather.a", "rainy", labels=[IGNORE], temperature=3).add("weather.b", "sunny", temperature=9)
        answer = home.report()
        self.assertEqual((answer.weather, answer.outside), ("sunny", 9))


class Outside(unittest.TestCase):
    def home(self, value=2.5, **more):
        home = Home().add("weather.town", "cloudy", temperature=9)
        return sensor(home, "Balcony", "temperature", value, device="Outdoor", **more)

    def test_from_the_weather_without_a_label(self):
        answer = self.home().report()
        self.assertEqual(answer.outside, 9)
        self.assertIn("Outside: from the weather", self.home().details())

    def test_own_thermometer(self):
        for thing in ("sensor.balcony_temperature", "device:Outdoor"):
            with self.subTest(thing):
                home = self.home(6)
                home.label("espet_outside", thing)
                answer = home.report()
                self.assertEqual((answer.outside, answer.weather, answer.rooms), (6, "cloudy", 0))
                self.assertFalse(answer.notifications)
                self.assertIn("label espet_outside", home.details())

    def test_other_sensors_of_the_device_are_outside_too(self):
        home = sensor(self.home(), "Balcony", "humidity", 95, device="Outdoor")
        home.label("espet_outside", "device:Outdoor")
        self.assertEqual(home.report().outside, 2.5)
        self.assertFalse(home.report().notifications)

    def test_unavailable_falls_back_to_the_weather(self):
        home = self.home("unavailable")
        home.label("espet_outside", "device:Outdoor")
        self.assertEqual(home.report().outside, 9)

    def test_fahrenheit_and_frost(self):
        home = self.home(14, unit="°F")
        home.label("espet_outside", "device:Outdoor")
        self.assertEqual(home.report().outside, -10)


class SunAndPeople(unittest.TestCase):
    def test_sun(self):
        self.assertNotIn(("sun", ""), Home().report().facts)
        home = Home().add("sun.sun", "below_horizon", elevation=-12.53)
        self.assertEqual(home.report().facts["sun", ""], -12.5)

    def test_everybody_is_out(self):
        for states, out in (
            ([], 0),  # nobody is set up
            (["home"], 0),
            (["not_home"], 1),
            (["Work", "not_home"], 1),
            (["home", "not_home"], 0),
            (["unknown"], 0),
            (["not_home", "unknown"], 0),  # someone without a phone may be home
            (["not_home", "unavailable"], 0),
        ):
            with self.subTest(states):
                home = Home()
                for i, state in enumerate(states):
                    home.add(f"person.p{i}", state)
                self.assertEqual(home.report().facts["out", ""], out)


class LookAhead(unittest.TestCase):
    def test_forecast(self):
        home = Home()
        self.assertEqual(home.rain_in([]), -1)
        self.assertEqual(home.rain_in([(-30, "sunny"), (30, "cloudy"), (90, "rainy"), (150, "pouring")]), 90)
        self.assertEqual(home.rain_in([(-30, "rainy"), (30, "rainy")]), 0)
        self.assertEqual(home.rain_in([(-90, "rainy"), (30, "sunny"), (150, "rainy")]), -1)

    def test_what_is_open(self):
        home = opening(Home(), "Hall", minutes=1)
        self.assertFalse(any(kind == "open" for kind, _ in home.report().facts))  # just passing
        opening(home, "Bedroom", minutes=5)
        opening(home, "Office", minutes=3)
        self.assertEqual(home.report().facts["open", "Bedroom"], 5)
        home.add("weather.home", "rainy")  # then it rains in, which is a notification
        self.assertFalse(any(kind == "open" for kind, _ in home.report().facts))

    def test_power(self):
        home = Home()
        sensor(home, "Hall", "power", 5000, unit="W")
        self.assertNotIn(("power", ""), home.report().facts)  # no label
        home.label("espet_power", "sensor.hall_power")
        self.assertEqual(home.report().facts["power", ""], 5000)
        home.add("sensor.heater", 1.25, device_class="power", unit_of_measurement="kW", labels=["espet_power"])
        home.add("sensor.meter", 99999, device_class="energy", unit_of_measurement="kWh", labels=["espet_power"])
        self.assertEqual(home.report().facts["power", ""], 6250)
        self.assertIn("Power: sensor.hall_power", home.details())


class Silent(unittest.TestCase):
    """Sensors that stop answering"""

    def silent(self, home):
        answer = home.report()
        self.assertFalse(answer.notifications)
        return answer.silent

    def test_rooms(self):
        for kind, expected in (
            ("temperature", {"too_cold", "too_hot"}),
            ("carbon_dioxide", {"stale_air"}),
            ("humidity", {"too_humid", "too_dry"}),
        ):
            for state in ("unavailable", "unknown"):
                with self.subTest(kind=kind, state=state):
                    home = sensor(Home(), "Kitchen", kind, state)
                    self.assertEqual(self.silent(home), {(e, "Kitchen") for e in expected})
                    sensor(home, "Kitchen", kind, {"temperature": 21, "carbon_dioxide": 500, "humidity": 50}[kind], name="other")
                    self.assertEqual(self.silent(home), set())  # another one still answers
        home = opening(Home(), "Hall", "unavailable")
        self.assertEqual(self.silent(home), {("left_open", "Hall"), ("rain_in", "Hall")})

    def test_devices(self):
        home = sensor(Home(), "Hall", "battery", "unavailable", device="Door sensor")
        self.assertEqual(self.silent(home), {("low_battery", "Door sensor")})
        home = sensor(Home(), "Office", "moisture", "unavailable", device="Monstera soil")
        self.assertEqual(self.silent(home), {("thirsty_plant", "Monstera")})
        home = Home().add("sensor.f", "unavailable", device="Freezer", device_class="temperature")
        home.label("espet_freezer", "sensor.f")
        self.assertEqual(self.silent(home), {("too_warm_inside", "Freezer")})
        home = Home().add("switch.oven", "unavailable", friendly_name="Oven", labels=["espet_appliance", "espet_chore"])
        self.assertEqual(self.silent(home), {("left_on", "Oven"), ("chore", "Oven")})

    def test_ignored_missing_and_many(self):
        home = sensor(Home(), "Kitchen", "temperature", "unavailable", labels=[IGNORE])
        self.assertEqual(self.silent(home), set())
        home = Home()
        home.area_of["sensor.disabled"] = "Kitchen"  # in the registry, but without a state
        home.label("espet_chore", "sensor.gone")
        self.assertEqual(self.silent(home), set())
        for i in range(20):  # Home Assistant is starting
            sensor(home, f"Room {i}", "temperature", "unavailable")
        self.assertEqual(self.silent(home), {("*", "*")})


class Openings(unittest.TestCase):
    def test_only_after_ten_minutes(self):
        self.assertFalse(opening(Home(), "Hall", minutes=9).report().notifications)
        self.assertEqual(opening(Home(), "Hall", minutes=12).report().notifications["left_open", "Hall"][0], 12)

    def test_rain_comes_in_at_once(self):
        home = opening(Home(), "Hall", minutes=1).add("weather.town", "pouring", temperature=9)
        self.assertEqual(home.report().order, ["rain_in"])

    def test_all_closed(self):
        home = opening(opening(Home(), "Hall", "off"), "Bath", "off", kind="window")
        self.assertEqual(home.report().good["all_closed", ""], 2)
        opening(home, "Attic", minutes=1)
        self.assertNotIn(("all_closed", ""), home.report().good)


class Covers(unittest.TestCase):
    def cover(self, kind, state="open", minutes=20, home=None):
        more = {"device_class": kind} if kind else {}
        return (home or Home()).add(f"cover.{kind}", state, "Garage", minutes=minutes, **more)

    def test_doors_but_no_blinds(self):
        for kind in ("garage", "gate", "door"):
            with self.subTest(kind):
                self.assertEqual(self.cover(kind).report().notifications["left_open", "Garage"][0], 20)
                self.assertFalse(self.cover(kind, minutes=5).report().notifications)
                self.assertEqual(self.cover(kind, "closed").report().good["all_closed", ""], 1)
                self.assertIn(f"Garage | {kind} | open", self.cover(kind).details())
        for kind in ("blind", "shutter", "shade", "curtain", "awning", "window", "damper", None):
            with self.subTest(kind):
                answer = self.cover(kind).report()
                self.assertEqual((answer.rooms, answer.notifications, answer.good), (0, {}, {}))
                self.assertFalse(self.cover(kind, "unavailable").report().silent)

    def test_rain(self):
        rain = lambda: Home().add("weather.town", "rainy", temperature=9)
        self.assertEqual(self.cover("garage", minutes=1, home=rain()).report().order, ["rain_in"])
        self.assertFalse(self.cover("gate", minutes=1, home=rain()).report().notifications)  # it is outside
        self.assertEqual(self.cover("gate", home=rain()).report().order, ["left_open"])
        self.assertNotIn(("open", "Garage"), self.cover("gate").report().facts)

    def test_silent(self):
        for kind in ("garage", "gate"):
            self.assertIn(("left_open", "Garage"), self.cover(kind, "unavailable").report().silent)


class Lights(unittest.TestCase):
    def home(self, *people):
        home = Home().add("light.office", "on", "Office")
        for i, state in enumerate(people):
            home.add(f"person.p{i}", state)
        return home

    def test_only_when_everyone_is_away(self):
        self.assertIn(("light_on", "Office"), self.home("not_home", "Work").report().notifications)
        for people in ((), ("unknown",), ("home", "not_home")):
            self.assertFalse(self.home(*people).report().notifications, people)


class Appliances(unittest.TestCase):
    def oven(self, state="on", minutes=5, person="home", **more):
        home = Home().add("person.alex", person)
        return home.add("switch.oven", state, minutes=minutes, labels=["espet_appliance"], friendly_name="Oven", **more)

    def test_after_an_hour(self):
        self.assertFalse(self.oven(minutes=59).report().notifications)
        self.assertEqual(self.oven(minutes=75).report().notifications["left_on", "Oven"], (75, 2))
        self.assertFalse(self.oven("off", minutes=75).report().notifications)
        self.assertFalse(self.oven("unavailable", minutes=75).report().notifications)

    def test_at_once_when_nobody_is_home(self):
        self.assertEqual(self.oven(person="not_home").report().notifications["left_on", "Oven"], (5, 4))

    def test_power(self):
        def iron(watts, person, unit="W"):
            home = Home().add("person.alex", person)
            home.add("sensor.iron", watts, minutes=90, labels=["espet_appliance"], friendly_name="Iron",
                     device_class="power", unit_of_measurement=unit)
            return bool(home.report().notifications)

        self.assertTrue(iron(900, "not_home"))
        self.assertTrue(iron(0.9, "not_home", "kW"))
        self.assertFalse(iron(2, "not_home"))
        self.assertFalse(iron(900, "home"))
        self.assertFalse(iron("unavailable", "not_home"))


class Cold(unittest.TestCase):
    def test_limits(self):
        for label, value, unit, warm in (("espet_freezer", -18, None, False), ("espet_freezer", -8, None, True),
                                         ("espet_freezer", 0, "°F", False), ("espet_fridge", 5, None, False),
                                         ("espet_fridge", 12, None, True), ("espet_fridge", "unknown", None, False)):
            with self.subTest(f"{label} {value}"):
                home = sensor(Home(), "Kitchen", "temperature", value, device="Big one", unit=unit)
                home.label(label, "device:Big one")
                answer = home.report()
                self.assertEqual(set(answer.notifications), {("too_warm_inside", "Big one")} if warm else set())
                self.assertEqual(answer.rooms, 0)          # not the temperature of the kitchen
                self.assertIn("fridge or freezer", home.details())


class Plants(unittest.TestCase):
    def test_soil_moisture_and_air_humidity_apart(self):
        home = Home()
        sensor(home, "Living", "moisture", 12, name="monstera_soil_moisture", device="Monstera soil")
        sensor(home, "Living", "humidity", 50, name="monstera_soil_humidity", device="Monstera soil")
        answer = home.report()
        self.assertEqual(set(answer.notifications), {("thirsty_plant", "Monstera")})
        self.assertEqual(answer.good["good_humidity", "Living"], 50)

    def test_thirsty_below_15(self):
        for value, thirsty in ((14, True), (15, False), (22, False)):
            home = sensor(Home(), "Living", "moisture", value, name="fern_soil_moisture", device="Fern soil")
            self.assertEqual(("thirsty_plant", "Fern") in home.report().notifications, thirsty, value)

    def test_soil_humidity_alone(self):
        home = sensor(Home(), "Living", "humidity", 60, name="basil_soil_humidity", device="Basil soil")
        self.assertEqual(set(home.report().good), {("good_plant", "Basil")})


class BadAir(unittest.TestCase):
    def test_dust(self):
        for kind, value, expected in (("pm25", 35, None), ("pm25", 70, 1), ("pm10", 52, None), ("pm10", 105, 1)):
            with self.subTest(f"{kind} {value}"):
                found = sensor(Home(), "Kitchen", kind, value).report().notifications
                self.assertEqual(found, {("dusty_air", "Kitchen"): (value, expected)} if expected else {})
        home = sensor(sensor(Home(), "Kitchen", "pm25", 5), "Kitchen", "pm10", 500)
        self.assertFalse(home.report().notifications)  # the finest dust counts

    def test_fumes_in_every_unit(self):
        voc, parts = "volatile_organic_compounds", "volatile_organic_compounds_parts"
        for kind, value, unit, bad in ((voc, 2900, "µg/m³", False), (voc, 6000, "µg/m³", True), (voc, 0.5, "mg/m³", False),
                                       (voc, 6, "mg/m³", True), (parts, 300, "ppb", False), (parts, 1500, "ppb", True),
                                       (parts, 0.3, "ppm", False), (parts, 1.5, "ppm", True)):
            with self.subTest(f"{value} {unit}"):
                found = sensor(Home(), "Office", kind, value, unit=unit).report().notifications
                self.assertEqual(set(found), {("fumes", "Office")} if bad else set())

    def test_no_praise_for_dusty_air(self):
        home = sensor(Home(), "Office", "carbon_dioxide", 500)
        self.assertIn(("good_air", "Office"), home.report().good)
        self.assertNotIn(("good_air", "Office"), sensor(home, "Office", "pm25", 90).report().good)

    def test_silent(self):
        for kind, expected in (("pm25", "dusty_air"), ("volatile_organic_compounds_parts", "fumes")):
            answer = sensor(Home(), "Office", kind, "unavailable").report()
            self.assertEqual(answer.silent, {(expected, "Office")})


class Music(unittest.TestCase):
    def playing(self, state="playing", content="music", **more):
        return ("music", "") in Home().add("media_player.box", state, media_content_type=content, **more).report().facts

    def test_only_music(self):
        self.assertTrue(self.playing())
        self.assertFalse(self.playing("paused"))
        self.assertFalse(self.playing(content="tvshow"))
        self.assertFalse(self.playing(labels=[IGNORE]))
        self.assertFalse(("music", "") in Home().add("media_player.tv", "playing").report().facts)
        home = Home().add("media_player.box", "playing", media_content_type="music")
        self.assertIn("Music: media_player.box", home.details())


class Rest(unittest.TestCase):
    def test_emergencies_first(self):
        home = opening(Home(), "Cellar", kind="moisture")
        opening(home, "Attic", kind="smoke")
        sensor(home, "Kitchen", "temperature", 6)
        self.assertEqual(home.report().order, ["smoke", "water_leak", "too_cold"])

    def test_batteries(self):
        home = sensor(Home(), "Hall", "battery", 6, device="Door sensor")
        self.assertIn(("low_battery", "Door sensor"), home.report().notifications)
        home = sensor(Home(), "Hall", "battery", 64)
        self.assertEqual(home.report().good, {("good_batteries", ""): 64})

    def test_battery_that_is_only_low(self):
        def home(state):
            return Home().add("binary_sensor.remote", state, "Hall", device="Remote", device_class="battery")

        found = home("on").report().notifications
        self.assertEqual(set(found), {("low_battery", "Remote")})
        self.assertNotEqual(*[found["low_battery", "Remote"][0]] * 2)  # not a number
        self.assertFalse(home("off").report().notifications)
        both = sensor(home("on"), "Hall", "battery", 50, device="Remote")
        self.assertFalse(both.report().notifications)  # the percentage knows better
        other = sensor(home("on"), "Hall", "battery", 90, device="Lamp")
        self.assertNotIn(("good_batteries", ""), other.report().good)

    def test_chores(self):
        home = Home().add("sensor.washer", "Finished", labels=["espet_chore"], friendly_name="Laundry")
        home.add("sensor.dishes", "running", labels=["espet_chore"], friendly_name="Dishes")
        self.assertEqual(set(home.report().notifications), {("chore", "Laundry")})

    def test_names_cannot_break_the_answer(self):
        home = Home().add("input_boolean.x", "on", labels=["espet_chore"], friendly_name="A|b;c" + "d" * 60)
        (kind, name), = home.report().notifications
        self.assertEqual((kind, name[:5], len(name)), ("chore", "A/b,c", 40))

    def test_no_more_than_twenty(self):
        home = Home()
        for i in range(30):
            sensor(home, f"Room {i:02}", "temperature", 10)
        self.assertEqual(len(home.report().notifications), 20)

    def test_details_say_why(self):
        home = sensor(Home(), "Kitchen", "temperature", 21)
        home.add("sensor.nowhere", 20, device_class="temperature")
        sensor(home, "Hall", "humidity", "unavailable")
        sensor(home, "Attic", "temperature", 80)
        used, unused = home.details().split("NOT USED: ")
        self.assertIn("USED: 1\nKitchen | temperature | 21", used)
        for why in ("no room", "state is unavailable", "not a room temperature"):
            self.assertIn(why, unused)


if __name__ == "__main__":
    unittest.main()
