"""ESPet: a pet that lives on a small screen and feels how your home is doing."""

from datetime import datetime
from pathlib import Path
import zlib

from esphome import automation
import esphome.codegen as cg
from esphome.components import display, light
import esphome.config_validation as cv
from esphome.core import CORE
from esphome.const import (
    CONF_COLOR,
    CONF_DISPLAY_ID,
    CONF_DURATION,
    CONF_ID,
    CONF_MESSAGE,
    CONF_TEMPERATURE,
    CONF_UPDATE_INTERVAL,
)
import esphome.final_validate as fv

DEPENDENCIES = ["api"]
AUTO_LOAD = ["json"]  # for the answer about the weather forecast

CONF_ESPET_ID = "espet_id"
CONF_CO2 = "co2"
CONF_MIN = "min"
CONF_MAX = "max"
CONF_OPENINGS = "openings"
CONF_AFTER = "after"
CONF_IGNORE_LABEL = "ignore_label"
CONF_ON_REPORT = "on_report"
CONF_ON_SLEEP = "on_sleep"
CONF_ON_WAKE = "on_wake"
CONF_ANIMATION = "animation"
CONF_BACKGROUND = "background"
CONF_BEHAVIOUR = "behaviour"
CONF_EYES = "eyes"
CONF_HAT = "hat"
CONF_ROUND = "round"
CONF_SCALE = "scale"
CONF_BACKLIGHT = "backlight"
CONF_NIGHT_BRIGHTNESS = "night_brightness"
CONF_OFF_WHEN_AWAY = "off_when_away"
CONF_ANIMATION_INTERVAL = "animation_interval"
CONF_PET_SIZE = "pet_size"
CONF_GOOD_NEWS = "good_news"
CONF_BACKGROUND_SIZE = "background_size"
CONF_SLEEP = "sleep"
CONF_FROM = "from"
CONF_TO = "to"
CONF_WEATHER = "weather"
CONF_WELCOME = "welcome"
CONF_HUMIDITY = "humidity"
CONF_BATTERY = "battery"
CONF_PLANTS = "plants"
CONF_APPLIANCES = "appliances"
CONF_CHORE_LABEL = "chore_label"
CONF_SEASONS = "seasons"
CONF_BIRTHDAYS = "birthdays"
CONF_SNOOZE = "snooze"
CONF_REPEAT = "repeat"
CONF_EVENT_TIME = "event_time"
CONF_LOOK_AHEAD = "look_ahead"
CONF_POWER = "power"
CONF_DUST = "dust"
CONF_VOC = "voc"
CONF_DOORBELL = "doorbell"

# Same names and order as in the pet_*.h files
BEHAVIOURS = ["companion", "drama_queen", "zen_plant", "varied"]
COLORS = ["mint", "sky", "lilac", "pink", "coral", "sun", "snow", "night"]
EYES = [
    "round", "sparkly", "happy", "sleepy", "grumpy", "surprised", "hearts", "stars", "dots", "cat",
    "button", "crosses", "wink", "money", "googly", "hypno", "anime", "cyclops", "red_ninja",
    "ghost", "tired", "glasses", "cool", "3d_glasses", "eye_patch", "robot", "visor", "monocle",
]  # fmt: skip
HATS = [
    "none", "leaf", "crown", "beanie", "top_hat", "party", "santa", "plumber", "forest_hero",
    "mystery_block", "mushroom", "invader", "green_gem", "super_hair", "wizard", "witch", "fez",
    "straw_hat", "galaxy_buns", "detective", "adventurer", "dark_helmet", "astronaut", "pirate",
    "cowboy", "viking", "chef", "sombrero", "graduate", "propeller", "bunny_ears", "cat_ears",
    "frog", "rubber_duck", "flower", "unicorn", "pumpkin", "alien_antennae", "halo", "headphones",
    "traffic_cone", "fried_egg", "arrow", "ninja", "toast",
]  # fmt: skip
BACKGROUNDS = [
    "plain", "room", "meadow", "beach", "space", "winter", "cyberpunk", "sakura", "outside",
    "forest", "desert", "underwater", "overworld", "dungeon", "invaders", "maze", "falling_blocks",
    "volcano", "synthwave", "code_rain", "warp_speed", "twin_suns", "haunted_house",
    "wizard_castle", "giant_ape", "candy_land", "aurora", "dinosaurs", "rainy_window", "farm",
    "block_world",
]  # fmt: skip
ANIMATIONS = [
    "idle", "look_around", "wander", "sleep", "yawn", "jump", "petting", "celebrate",
    "startled", "sulk", "shiver", "melt", "stale_air", "door_open", "faint", "dance",
    "sneeze", "roll", "sunbathe", "laundry", "bin_day", "doorbell", "umbrella", "lost",
    "welcome_home", "bubble_gum", "chase_a_fly", "snack", "hiccups", "peekaboo",
    "press_the_glass", "split", "ghost", "balloon", "disco", "birthday", "relieved",
    "cloud_ride", "stargazing", "thunder", "snow_day", "foggy", "windy",
]  # fmt: skip

espet_ns = cg.esphome_ns.namespace("espet")
ESPet = espet_ns.class_("ESPet", cg.PollingComponent)
PlayAction = espet_ns.class_("PlayAction", automation.Action)
PressAction = espet_ns.class_("PressAction", automation.Action)
CheckAction = espet_ns.class_("CheckAction", automation.Action)
SayAction = espet_ns.class_("SayAction", automation.Action)


def _min_below_max(config):
    if config[CONF_MIN] >= config[CONF_MAX]:
        raise cv.Invalid("min must be lower than max")
    return config


def _repeat(config):
    if config[CONF_MIN] > config[CONF_MAX]:
        raise cv.Invalid("min can't be higher than max")
    return config


def _label(value):
    value = cv.string_strict(value)
    if not value or any(c in value for c in "'\\{}%\n"):
        raise cv.Invalid("Use a plain label name, without quotes or braces")
    return value


def _name(names):
    return cv.one_of(*names, lower=True, space="_")


def _color(value):
    value = cv.string_strict(value)
    if value.startswith("#"):
        if len(value) != 7 or any(c not in "0123456789abcdefABCDEF" for c in value[1:]):
            raise cv.Invalid('Write a colour as "#RRGGBB", in quotes')
        return value
    return _name(COLORS)(value)


def _birthday(value):
    """ "03-14" is the 14th of March. Returns 314."""
    try:
        date = datetime.strptime("2000-" + cv.string_strict(value), "%Y-%m-%d")
    except ValueError as err:
        raise cv.Invalid('Write a birthday as "month-day", in quotes: "03-14"') from err
    return date.month * 100 + date.day


def _percent(low, high):
    def validator(value):
        if isinstance(value, str) and value.endswith("%"):
            value = value[:-1].strip()
        return cv.int_range(min=low, max=high)(value)

    return validator


def _weather(value):
    if value is False or (isinstance(value, str) and value.lower() in ("none", "off")):
        return ""
    if isinstance(value, str) and value.lower() == "auto":
        return "auto"
    value = cv.entity_id(value)
    if not value.startswith("weather."):
        raise cv.Invalid("Use a weather entity such as weather.home, 'auto' or 'none'")
    return value


def _doorbell(value):
    value = cv.entity_id(value)
    if not value.startswith(("event.", "binary_sensor.")):
        raise cv.Invalid("Use the event or the binary_sensor of your doorbell, such as event.front_door")
    return value


SCREEN_OPTIONS = (
    CONF_DOORBELL,
    CONF_BACKLIGHT,
    CONF_NIGHT_BRIGHTNESS,
    CONF_OFF_WHEN_AWAY,
    CONF_ON_SLEEP,
    CONF_ON_WAKE,
    CONF_WELCOME,
    CONF_SNOOZE,
    CONF_REPEAT,
    CONF_EVENT_TIME,
    CONF_LOOK_AHEAD,
    CONF_POWER,
    CONF_GOOD_NEWS,
    CONF_ANIMATION_INTERVAL,
    CONF_PET_SIZE,
    CONF_BACKGROUND_SIZE,
    CONF_SLEEP,
    CONF_BEHAVIOUR,
    CONF_BACKGROUND,
    CONF_COLOR,
    CONF_EYES,
    CONF_HAT,
    CONF_ROUND,
    CONF_SCALE,
    CONF_SEASONS,
    CONF_BIRTHDAYS,
)


def _screen_options_need_a_screen(config):
    for key in SCREEN_OPTIONS:
        if key in config and CONF_DISPLAY_ID not in config:
            raise cv.Invalid(f"'{key}' needs '{CONF_DISPLAY_ID}'", path=[key])
    for key in (CONF_NIGHT_BRIGHTNESS, CONF_OFF_WHEN_AWAY):
        if key in config and CONF_BACKLIGHT not in config:
            raise cv.Invalid(f"'{key}' needs '{CONF_BACKLIGHT}'", path=[key])
    return config


CONFIG_SCHEMA = cv.All(cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(ESPet),
        cv.Optional(CONF_TEMPERATURE, default={}): cv.All(
            cv.Schema(
                {
                    cv.Optional(CONF_MIN, default=18): cv.float_range(min=-20, max=60),
                    cv.Optional(CONF_MAX, default=25): cv.float_range(min=-20, max=60),
                }
            ),
            _min_below_max,
        ),
        cv.Optional(CONF_CO2, default={}): cv.Schema(
            {cv.Optional(CONF_MAX, default=1000): cv.int_range(min=400, max=10000)}
        ),
        cv.Optional(CONF_OPENINGS, default={}): cv.Schema(
            {
                cv.Optional(
                    CONF_AFTER, default="10min"
                ): cv.positive_time_period_seconds
            }
        ),
        cv.Optional(CONF_HUMIDITY, default={}): cv.All(
            cv.Schema(
                {
                    cv.Optional(CONF_MIN, default=30): cv.int_range(min=0, max=100),
                    cv.Optional(CONF_MAX, default=70): cv.int_range(min=0, max=100),
                }
            ),
            _min_below_max,
        ),
        cv.Optional(CONF_BATTERY, default={}): cv.Schema(
            {cv.Optional(CONF_MIN, default=10): cv.int_range(min=0, max=100)}
        ),
        cv.Optional(CONF_PLANTS, default={}): cv.Schema(
            {cv.Optional(CONF_MIN, default=15): cv.int_range(min=0, max=100)}
        ),
        cv.Optional(CONF_APPLIANCES, default={}): cv.Schema(
            {cv.Optional(CONF_AFTER, default="60min"): cv.positive_time_period_seconds}
        ),
        cv.Optional(CONF_DUST, default={}): cv.Schema(
            {cv.Optional(CONF_MAX, default=35): cv.int_range(min=1, max=1000)}
        ),
        cv.Optional(CONF_VOC, default={}): cv.Schema(
            {cv.Optional(CONF_MAX, default=3000): cv.int_range(min=1, max=100000)}
        ),
        cv.Optional(CONF_DOORBELL): cv.ensure_list(_doorbell),
        cv.Optional(CONF_WEATHER, default="auto"): _weather,
        cv.Optional(CONF_CHORE_LABEL, default="espet_chore"): _label,
        cv.Optional(CONF_IGNORE_LABEL, default="espet_ignore"): _label,
        cv.Optional(CONF_ON_REPORT): automation.validate_automation(single=True),
        cv.Optional(CONF_ON_SLEEP): automation.validate_automation(single=True),
        cv.Optional(CONF_ON_WAKE): automation.validate_automation(single=True),
        cv.Optional(CONF_DISPLAY_ID): cv.use_id(display.Display),
        cv.Optional(CONF_BACKLIGHT): cv.use_id(light.LightState),
        cv.Optional(CONF_NIGHT_BRIGHTNESS): _percent(1, 100),
        cv.Optional(CONF_OFF_WHEN_AWAY): cv.boolean,
        cv.Optional(CONF_BEHAVIOUR): _name(BEHAVIOURS),
        cv.Optional(CONF_BACKGROUND): _name(BACKGROUNDS),
        cv.Optional(CONF_COLOR): _color,
        cv.Optional(CONF_EYES): _name(EYES),
        cv.Optional(CONF_HAT): _name(HATS),
        cv.Optional(CONF_GOOD_NEWS): cv.boolean,
        cv.Optional(CONF_WELCOME): cv.boolean,
        cv.Optional(CONF_PET_SIZE): _percent(50, 150),
        cv.Optional(CONF_BACKGROUND_SIZE): _percent(100, 200),
        cv.Optional(CONF_ANIMATION_INTERVAL): cv.All(
            cv.positive_time_period_seconds,
            cv.Range(min=cv.TimePeriod(seconds=3), max=cv.TimePeriod(hours=1)),
        ),
        cv.Optional(CONF_SLEEP): cv.Schema(
            {
                cv.Required(CONF_FROM): cv.int_range(min=0, max=23),
                cv.Required(CONF_TO): cv.int_range(min=0, max=23),
            }
        ),
        cv.Optional(CONF_SEASONS): cv.boolean,
        cv.Optional(CONF_BIRTHDAYS): cv.Schema({cv.string_strict: _birthday}),
        cv.Optional(CONF_SNOOZE): cv.positive_time_period_seconds,
        cv.Optional(CONF_REPEAT): cv.All(
            cv.Schema(
                {
                    cv.Optional(CONF_MIN, default=5): cv.int_range(min=1, max=100),
                    cv.Optional(CONF_MAX, default=30): cv.int_range(min=1, max=100),
                }
            ),
            _repeat,
        ),
        cv.Optional(CONF_LOOK_AHEAD): cv.boolean,
        cv.Optional(CONF_POWER): cv.Schema(
            {
                cv.Optional(CONF_MAX, default=3000): cv.int_range(min=1, max=100000),
                cv.Optional(CONF_AFTER, default="15min"): cv.positive_time_period_seconds,
            }
        ),
        cv.Optional(CONF_EVENT_TIME): cv.All(
            cv.positive_time_period_seconds,
            cv.Range(max=cv.TimePeriod(seconds=30)),
        ),
        cv.Optional(CONF_ROUND): cv.boolean,
        cv.Optional(CONF_SCALE): cv.int_range(min=1, max=20),
    }
).extend(cv.polling_component_schema("60s")), _screen_options_need_a_screen)


def _final_validate(config):
    full = fv.full_config.get()
    web = full.get("web_server")
    if web is not None and web.get("version") == 3 and "js_include" not in web:
        web["js_include"] = str(Path(__file__).parent / "drawers.js")
    if CONF_DISPLAY_ID not in config:
        return
    path = full.get_path_for_id(config[CONF_DISPLAY_ID])[:-1]
    screen = full.get_config_for_path(path)
    interval = screen.get(CONF_UPDATE_INTERVAL)
    if interval is not None and interval.total_milliseconds != cv.update_interval("never").total_milliseconds:
        raise cv.Invalid(
            "The pet draws on this display by itself: add 'update_interval: never' to the display",
            path=[CONF_DISPLAY_ID],
        )


FINAL_VALIDATE_SCHEMA = _final_validate


def _own_names():
    """Line 2 of the templates: this device, so the pet doesn't talk about its own backlight."""
    names = {CORE.name, CORE.friendly_name or CORE.name}
    quoted = ", ".join("'" + n.replace("\\", "").replace("'", "\\'") + "'" for n in sorted(names))
    return f"{{%- set own = [{quoted}] -%}}"


def build_template(config):
    """Return detect.jinja with its first line (the default options) replaced."""
    text = (Path(__file__).parent / "detect.jinja").read_text(encoding="utf-8")
    lines = [line for line in text.splitlines() if line]
    temp = config[CONF_TEMPERATURE]
    lines[0] = (
        "{%- set temp_min, temp_max, co2_max, hum_min, hum_max, battery_min, open_after, "
        "ignore, chore, weather = "
        f"{temp[CONF_MIN]}, {temp[CONF_MAX]}, {config[CONF_CO2][CONF_MAX]}, "
        f"{config[CONF_HUMIDITY][CONF_MIN]}, {config[CONF_HUMIDITY][CONF_MAX]}, "
        f"{config[CONF_BATTERY][CONF_MIN]}, "
        f"{config[CONF_OPENINGS][CONF_AFTER].total_seconds}, "
        f"'{config[CONF_IGNORE_LABEL]}', '{config[CONF_CHORE_LABEL]}', "
        f"'{config[CONF_WEATHER]}' -%}}"
    )
    lines[1] = _own_names()
    lines[2] = (
        "{%- set plant_min, appliance_after, dust_max, voc_max = "
        f"{config[CONF_PLANTS][CONF_MIN]}, {config[CONF_APPLIANCES][CONF_AFTER].total_seconds // 60}, "
        f"{config[CONF_DUST][CONF_MAX]}, {config[CONF_VOC][CONF_MAX]} -%}}"
    )
    return "".join(lines)


def build_details_template(config):
    """The same for details.jinja. This one keeps its line breaks."""
    text = (Path(__file__).parent / "details.jinja").read_text(encoding="utf-8")
    first = (
        "{%- set ignore, chore, battery_min = "
        f"'{config[CONF_IGNORE_LABEL]}', '{config[CONF_CHORE_LABEL]}', "
        f"{config[CONF_BATTERY][CONF_MIN]} -%}}"
    )
    rest = text.split("\n", 2)[2]
    return f"{first}\n{_own_names()}\n{rest}"


def _forecast_entity(config):
    """A template with the weather entity, the same one as in detect.jinja"""
    if config[CONF_WEATHER] != "auto":
        return config[CONF_WEATHER]
    return (
        "{{ (states.weather | map(attribute='entity_id') "
        f"| reject('in', label_entities('{config[CONF_IGNORE_LABEL]}')) | list + [''])[0] }}}}"
    )


async def to_code(config):
    # What `on_success` and `capture_response` of `homeassistant.action` would enable
    cg.add_define("USE_API_HOMEASSISTANT_ACTION_RESPONSES")
    cg.add_define("USE_API_HOMEASSISTANT_ACTION_RESPONSES_JSON")
    # What `custom_services` and `homeassistant_services` under `api:` would enable
    cg.add_define("USE_API_USER_DEFINED_ACTIONS")
    cg.add_define("USE_API_CUSTOM_SERVICES")
    cg.add_define("USE_API_HOMEASSISTANT_SERVICES")

    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_template(build_template(config)))
    cg.add(var.set_details_template(build_details_template(config)))

    if CONF_ON_REPORT in config:
        await automation.build_automation(
            var.get_report_trigger(),
            [(cg.std_string, "notification"), (cg.std_string, "room"), (cg.float_, "value")],
            config[CONF_ON_REPORT],
        )

    if CONF_ON_SLEEP in config:
        await automation.build_automation(var.get_sleep_trigger(), [], config[CONF_ON_SLEEP])
    if CONF_ON_WAKE in config:
        await automation.build_automation(var.get_wake_trigger(), [], config[CONF_ON_WAKE])

    if CONF_DISPLAY_ID in config:
        screen = await cg.get_variable(config[CONF_DISPLAY_ID])
        cg.add(
            var.set_display(
                screen, config.get(CONF_SCALE, 0), config.get(CONF_ROUND, False)
            )
        )
        if CONF_BACKLIGHT in config:
            cg.add(var.set_backlight(await cg.get_variable(config[CONF_BACKLIGHT])))
        if CONF_NIGHT_BRIGHTNESS in config:
            cg.add(var.set_night_brightness(config[CONF_NIGHT_BRIGHTNESS] / 100))
        if CONF_OFF_WHEN_AWAY in config:
            cg.add(var.set_off_when_away(config[CONF_OFF_WHEN_AWAY]))
        # The behaviour goes first: it brings a look, which the others then change
        for key in (CONF_BEHAVIOUR, CONF_COLOR, CONF_EYES, CONF_HAT, CONF_BACKGROUND):
            if key in config:
                cg.add(getattr(var, f"set_{key}")(config[key]))
        for key in (CONF_PET_SIZE, CONF_BACKGROUND_SIZE, CONF_GOOD_NEWS):
            if key in config:
                cg.add(getattr(var, f"set_{key}")(config[key]))
        if CONF_ANIMATION_INTERVAL in config:
            cg.add(var.set_animation_interval(config[CONF_ANIMATION_INTERVAL].total_seconds))
        if CONF_WELCOME in config:
            cg.add(var.set_welcome(config[CONF_WELCOME]))
        if CONF_SLEEP in config:
            cg.add(var.set_sleep(config[CONF_SLEEP][CONF_FROM], config[CONF_SLEEP][CONF_TO]))
        if CONF_SEASONS in config:
            cg.add(var.set_seasons(config[CONF_SEASONS]))
        for name, date in config.get(CONF_BIRTHDAYS, {}).items():
            cg.add(var.add_birthday(name, date))
        if CONF_SNOOZE in config:
            cg.add(var.set_snooze(config[CONF_SNOOZE].total_seconds))
        if CONF_REPEAT in config:
            cg.add(var.set_repeat(config[CONF_REPEAT][CONF_MIN], config[CONF_REPEAT][CONF_MAX]))
        forecast = (Path(__file__).parent / "forecast.jinja").read_text(encoding="utf-8")
        cg.add(var.set_forecast(_forecast_entity(config), "".join(forecast.splitlines())))
        if CONF_LOOK_AHEAD in config:
            cg.add(var.set_look_ahead_default(config[CONF_LOOK_AHEAD]))
        if CONF_POWER in config:
            power = config[CONF_POWER]
            cg.add(var.set_power(power[CONF_MAX], power[CONF_AFTER].total_seconds))
        for doorbell in config.get(CONF_DOORBELL, []):
            cg.add_define("USE_API_HOMEASSISTANT_STATES")
            cg.add(var.add_doorbell(doorbell))
        if CONF_EVENT_TIME in config:
            cg.add(var.set_event_time(config[CONF_EVENT_TIME].total_seconds))
        look = [
            str(config.get(key))
            for key in (
                CONF_BEHAVIOUR, CONF_COLOR, CONF_EYES, CONF_HAT, CONF_BACKGROUND,
                CONF_PET_SIZE, CONF_BACKGROUND_SIZE, CONF_ANIMATION_INTERVAL,
                CONF_GOOD_NEWS,
            )
        ]  # fmt: skip
        cg.add(var.set_settings_version(zlib.crc32("|".join(look).encode())))


@automation.register_action(
    "espet.play",
    PlayAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(ESPet),
            cv.Required(CONF_ANIMATION): cv.templatable(_name(ANIMATIONS)),
        },
        key=CONF_ANIMATION,
    ),
    synchronous=True,
)
async def play_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    cg.add(
        var.set_animation(
            await cg.templatable(config[CONF_ANIMATION], args, cg.std_string)
        )
    )
    return var


@automation.register_action(
    "espet.say",
    SayAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(ESPet),
            cv.Required(CONF_MESSAGE): cv.templatable(cv.string),
            cv.Optional(CONF_DURATION): cv.positive_time_period_seconds,
        },
        key=CONF_MESSAGE,
    ),
    synchronous=True,
)
async def say_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    cg.add(
        var.set_message(await cg.templatable(config[CONF_MESSAGE], args, cg.std_string))
    )
    if CONF_DURATION in config:
        seconds = float(config[CONF_DURATION].total_seconds)
        cg.add(var.set_duration(await cg.templatable(seconds, args, cg.float_)))
    return var


@automation.register_action(
    "espet.press",
    PressAction,
    automation.maybe_simple_id({cv.GenerateID(): cv.use_id(ESPet)}),
    synchronous=True,
)
@automation.register_action(
    "espet.check",
    CheckAction,
    automation.maybe_simple_id({cv.GenerateID(): cv.use_id(ESPet)}),
    synchronous=True,
)
async def check_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var
