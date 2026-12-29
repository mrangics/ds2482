import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import button
from esphome.const import CONF_ID
from . import DS2482Component, ds2482_ns

DEPENDENCIES = ["ds2482"]
CONF_DS2482_ID = "ds2482_id"

DS2482ScanButton = ds2482_ns.class_("DS2482ScanButton", button.Button)

CONFIG_SCHEMA = button.button_schema(DS2482ScanButton).extend(
    {
        cv.GenerateID(CONF_DS2482_ID): cv.use_id(DS2482Component),
    }
)


async def to_code(config):
    hub = await cg.get_variable(config[CONF_DS2482_ID])
    var = await button.new_button(config)
    cg.add(var.set_parent(hub))
