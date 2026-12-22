"""ESPet: a pet that lives on a small screen and feels how your home is doing."""

from pathlib import Path

from esphome import automation
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_TEMPERATURE

DEPENDENCIES = ["api"]

CONF_ESPET_ID = "espet_id"
CONF_CO2 = "co2"
CONF_MIN = "min"
CONF_MAX = "max"
CONF_OPENINGS = "openings"
CONF_AFTER = "after"
CONF_IGNORE_LABEL = "ignore_label"
CONF_ON_REPORT = "on_report"

espet_ns = cg.esphome_ns.namespace("espet")
ESPet = espet_ns.class_("ESPet", cg.PollingComponent)


def _min_below_max(config):
    if config[CONF_MIN] >= config[CONF_MAX]:
        raise cv.Invalid("min must be lower than max")
    return config


def _label(value):
    value = cv.string_strict(value)
    if not value or any(c in value for c in "'\\{}%\n"):
        raise cv.Invalid("Use a plain label name, without quotes or braces")
    return value


CONFIG_SCHEMA = cv.Schema(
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
        cv.Optional(CONF_IGNORE_LABEL, default="espet_ignore"): _label,
        cv.Optional(CONF_ON_REPORT): automation.validate_automation(single=True),
    }
).extend(cv.polling_component_schema("60s"))


def build_template(config):
    """Return detect.jinja with its first line (the default limits) replaced."""
    text = (Path(__file__).parent / "detect.jinja").read_text(encoding="utf-8")
    lines = [line for line in text.splitlines() if line]
    temp = config[CONF_TEMPERATURE]
    lines[0] = (
        "{%- set temp_min, temp_max, co2_max, open_after, ignore = "
        f"{temp[CONF_MIN]}, {temp[CONF_MAX]}, {config[CONF_CO2][CONF_MAX]}, "
        f"{config[CONF_OPENINGS][CONF_AFTER].total_seconds}, "
        f"'{config[CONF_IGNORE_LABEL]}' -%}}"
    )
    return "".join(lines)


async def to_code(config):
    # What `custom_services` and `homeassistant_services` under `api:` would enable
    cg.add_define("USE_API_USER_DEFINED_ACTIONS")
    cg.add_define("USE_API_CUSTOM_SERVICES")
    cg.add_define("USE_API_HOMEASSISTANT_SERVICES")

    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_template(build_template(config)))

    if CONF_ON_REPORT in config:
        await automation.build_automation(
            var.get_report_trigger(),
            [(cg.std_string, "problem"), (cg.std_string, "room"), (cg.float_, "value")],
            config[CONF_ON_REPORT],
        )
