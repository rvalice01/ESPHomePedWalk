import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

ped_walk_1_ns = cg.esphome_ns.namespace("ped_walk_1")
PedWalk1 = ped_walk_1_ns.class_("PedWalk1", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(PedWalk1),
    }
).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config) 