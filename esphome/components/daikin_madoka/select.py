import esphome.codegen as cg
from esphome.components import select
import esphome.config_validation as cv
from esphome.const import CONF_ID

from .climate import daikin_madoka_ns, DaikinMadoka

DEPENDENCIES = ["daikin_madoka"]
CODEOWNERS = ["@itestoni"]

VentilationModeSelect = daikin_madoka_ns.class_(
    "VentilationModeSelect", select.Select, cg.Component
)

CONF_DAIKIN_MADOKA_ID = "daikin_madoka_id"

CONFIG_SCHEMA = select.select_schema(VentilationModeSelect).extend(
    {
        cv.Required(CONF_DAIKIN_MADOKA_ID): cv.use_id(DaikinMadoka),
    }
)


async def to_code(config):
    var = await select.new_select(config, options=["auto", "recupero", "bypass"])
    await cg.register_component(var, config)
    parent = await cg.get_variable(config[CONF_DAIKIN_MADOKA_ID])
    cg.add(var.set_parent(parent))