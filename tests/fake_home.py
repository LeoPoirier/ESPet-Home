"""A pretend Home Assistant, just big enough to render detect.jinja and details.jinja.

Only the template functions those two files use are here. It follows Home Assistant's documented
behaviour, but it is not Home Assistant: check a changed template in Developer Tools > Template too.
"""

from datetime import datetime, timedelta
from pathlib import Path
import re
import statistics

import jinja2
from jinja2.sandbox import ImmutableSandboxedEnvironment

COMPONENT = Path(__file__).parent.parent / "components/espet"
NOW = datetime(2026, 12, 23, 15, 30)


class State:
    def __init__(self, entity_id, state, minutes=0, **attributes):
        self.entity_id = entity_id
        self.domain = entity_id.split(".")[0]
        self.state = str(state)
        self.attributes = attributes
        self.name = attributes.get("friendly_name", entity_id)
        self.last_changed = NOW - timedelta(minutes=minutes)


class States:
    """`states`: a function, a dictionary by entity, and one list per domain"""

    def __init__(self, home):
        self._home = home

    def __call__(self, entity_id, **_):
        found = self._home.entities.get(entity_id)
        return found.state if found else "unknown"

    def __getitem__(self, entity_id):
        return self._home.entities.get(entity_id)

    def __getattr__(self, domain):
        if domain.startswith("_"):
            raise AttributeError(domain)
        return sorted(
            (s for s in self._home.entities.values() if s.domain == domain),
            key=lambda s: s.entity_id,
        )


def is_number(value):
    try:
        return float(value) == float(value) and abs(float(value)) != float("inf")
    except (TypeError, ValueError):
        return False


class Home:
    def __init__(self):
        self.entities, self.devices, self.area_of, self.labels = {}, {}, {}, {}

    def add(self, entity_id, state, area=None, device=None, labels=(), minutes=0, **attributes):
        """A device groups entities, and gives them its name"""
        self.entities[entity_id] = State(entity_id, state, minutes, **attributes)
        if area:
            self.area_of[entity_id] = area
        if device:
            self.devices[entity_id] = device
        for label in labels:
            self.label(label, entity_id)
        return self

    def label(self, label, *things):
        """Things are entities, devices ("device:Name") or areas ("area:Name")"""
        self.labels.setdefault(label, []).extend(things)

    def _labelled(self, label, prefix):
        return [t[len(prefix):] for t in self.labels.get(label, []) if t.startswith(prefix)]

    def _device_attr(self, thing, name):
        device = self.devices.get(thing, thing if thing in self.devices.values() else None)
        return device if name == "name" else None

    def _state_attr(self, entity_id, name):
        found = self.entities.get(entity_id)
        return found.attributes.get(name) if found else None

    def environment(self):
        env = ImmutableSandboxedEnvironment(undefined=jinja2.StrictUndefined)
        env.globals.update(
            states=States(self),
            now=lambda: NOW,
            as_datetime=datetime.fromisoformat,
            is_number=is_number,
            is_state=lambda e, s: e in self.entities and self.entities[e].state == s,
            state_attr=self._state_attr,
            areas=lambda: sorted(set(self.area_of.values())),
            area_id=self.area_of.get,
            area_name=lambda x: self.area_of.get(x, x),
            area_entities=lambda a: [e for e, area in self.area_of.items() if area == a],
            device_id=self.devices.get,
            device_attr=self._device_attr,
            device_entities=lambda d: [e for e, device in self.devices.items() if device == d],
            label_entities=lambda n: [t for t in self.labels.get(n, []) if ":" not in t],
            label_devices=lambda n: self._labelled(n, "device:"),
            label_areas=lambda n: self._labelled(n, "area:"),
        )
        env.filters.update(
            device_id=self.devices.get,
            state_attr=self._state_attr,
            median=statistics.median,
            shuffle=list,  # the order doesn't matter, and tests like it stable
            regex_replace=lambda text, find="", replace="": re.sub(find, replace, text),
        )
        env.tests["match"] = lambda text, pattern: re.match(pattern, text) is not None
        return env

    def _render(self, name, joiner, **variables):
        # The same clean-up as build_template() in __init__.py
        lines = (COMPONENT / name).read_text(encoding="utf-8").splitlines()
        text = joiner.join(line for line in lines if line)
        return self.environment().from_string(text).render(**variables).strip()

    def details(self):
        return self._render("details.jinja", "\n")

    def rain_in(self, forecast):
        """`forecast` is a list of (minutes from now, condition)"""
        hours = [{"datetime": (NOW + timedelta(minutes=m)).isoformat(), "condition": c} for m, c in forecast]
        return int(self._render("forecast.jinja", "", response={"weather.home": {"forecast": hours}}))

    def report(self):
        return Answer(self._render("detect.jinja", ""))


class Answer:
    """What detect.jinja sends, taken apart like parse_report() in report.h"""

    def __init__(self, text):
        self.text = text
        head, *items = re.split(r"\|(?=[a-z_]+;)", text)
        rooms, hour, self.weather, outside = head.split("|")
        self.rooms, self.hour = int(rooms), float(hour)
        self.outside = float(outside) if outside else None
        self.notifications, self.good = {}, {}
        self.order, self.facts, self.silent = [], {}, set()
        for item in items:
            kind, room, value, severity = item.split(";")
            if kind == "silent":
                self.silent.add((value, room))
            elif kind in ("date", "time", "out", "sun", "open", "power", "music", "person"):  # facts, not notifications
                self.facts[kind, room] = float(value)
            elif float(severity) > 0:
                self.order.append(kind)
                self.notifications[kind, room] = (float(value), float(severity))
            else:
                self.good[kind, room] = float(value)
