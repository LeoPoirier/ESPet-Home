import esphome.codegen as cg
from esphome.components import text_sensor
import esphome.config_validation as cv

from . import CONF_ESPET_ID, ESPet

DEPENDENCIES = ["espet"]

CONF_NOTIFICATION = "notification"
CONF_ROOM = "room"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ESPET_ID): cv.use_id(ESPet),
        cv.Optional(CONF_NOTIFICATION): text_sensor.text_sensor_schema(),
        cv.Optional(CONF_ROOM): text_sensor.text_sensor_schema(),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_ESPET_ID])
    for key in (CONF_NOTIFICATION, CONF_ROOM):
        if key in config:
            sens = await text_sensor.new_text_sensor(config[key])
            cg.add(getattr(parent, f"set_{key}_text_sensor")(sens))
