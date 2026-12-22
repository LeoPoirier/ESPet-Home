import esphome.codegen as cg
from esphome.components import sensor
import esphome.config_validation as cv
from esphome.const import CONF_VALUE, ENTITY_CATEGORY_DIAGNOSTIC

from . import CONF_ESPET_ID, ESPet

DEPENDENCIES = ["espet"]

CONF_ROOMS = "rooms"
CONF_SEVERITY = "severity"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ESPET_ID): cv.use_id(ESPet),
        cv.Optional(CONF_VALUE): sensor.sensor_schema(accuracy_decimals=1),
        cv.Optional(CONF_SEVERITY): sensor.sensor_schema(accuracy_decimals=2),
        cv.Optional(CONF_ROOMS): sensor.sensor_schema(
            accuracy_decimals=0, entity_category=ENTITY_CATEGORY_DIAGNOSTIC
        ),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_ESPET_ID])
    for key in (CONF_VALUE, CONF_SEVERITY, CONF_ROOMS):
        if key in config:
            sens = await sensor.new_sensor(config[key])
            cg.add(getattr(parent, f"set_{key}_sensor")(sens))
