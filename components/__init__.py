import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

ped_walk_ns = cg.esphome_ns.namespace("ped_walk")
PedWalk = ped_walk_ns.class_("PedWalk", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(PedWalk),
    }
).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config) 