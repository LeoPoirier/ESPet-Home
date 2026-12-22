#!/usr/bin/env python3
"""Tests the questions the pet asks Home Assistant, on pretend homes. Needs jinja2.

python3 tests/test_detect.py
"""

import unittest

from fake_home import Home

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


class Plants(unittest.TestCase):
    def test_soil_moisture_and_air_humidity_apart(self):
        home = Home()
        sensor(home, "Living", "moisture", 12, name="monstera_soil_moisture", device="Monstera soil")
        sensor(home, "Living", "humidity", 50, name="monstera_soil_humidity", device="Monstera soil")
        answer = home.report()
        self.assertEqual(set(answer.notifications), {("thirsty_plant", "Monstera")})
        self.assertEqual(answer.good["good_humidity", "Living"], 50)

    def test_soil_humidity_alone(self):
        home = sensor(Home(), "Living", "humidity", 60, name="basil_soil_humidity", device="Basil soil")
        self.assertEqual(set(home.report().good), {("good_plant", "Basil")})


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
