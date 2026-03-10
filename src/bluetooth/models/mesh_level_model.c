#include "mesh_level_model.h"
#include "mesh_model_manage.h"
#include <bluetooth/mesh/gen_lvl_srv.h>

static struct bt_mesh_lvl_srv lvl_srv = BT_MESH_LVL_SRV_INIT(NULL);
static struct bt_mesh_model level_models[] = {
    BT_MESH_MODEL_LVL_SRV(&lvl_srv),
};















