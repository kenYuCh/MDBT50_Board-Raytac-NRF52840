#ifndef MESH_VENDOR_COMMON_H
#define MESH_VENDOR_COMMON_H

#include <zephyr/sys/printk.h>
#include <zephyr/bluetooth/mesh.h>
#include <zephyr/bluetooth/mesh/access.h>
#include <zephyr/bluetooth/mesh/msg.h>
#include <zephyr/bluetooth/mesh/health_srv.h>
#include <zephyr/bluetooth/mesh/health_cli.h>
#include <zephyr/bluetooth/mesh/cfg_cli.h>
#include <zephyr/bluetooth/mesh/cfg_srv.h>

#include <zephyr/bluetooth/bluetooth.h>

#include <bluetooth/mesh/models.h>
#include <bluetooth/mesh/dk_prov.h>

#include <zephyr/logging/log.h>
#include <dk_buttons_and_leds.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/random/random.h>
#include <zephyr/kernel.h>
#include <string.h>
#include "mesh_model_manage.h"
#include "mesh_health.h"
#include "led.h"
#include "helper.h"
#include "../configuration.h"

#define VENDOR_COMPANY_ID     0x1234   // 你公司自己的 company ID CONFIG_BT_COMPANY_ID_NORDIC
#define VENDOR_MODEL_ID   0x5678

/* Define Vendor Opcode */
#define VENDOR_OPCODE_SET     BT_MESH_MODEL_OP_3(0x01, VENDOR_COMPANY_ID)
#define VENDOR_OPCODE_GET     BT_MESH_MODEL_OP_3(0x02, VENDOR_COMPANY_ID) // ACK
#define VENDOR_OPCODE_STATUS  BT_MESH_MODEL_OP_3(0x03, VENDOR_COMPANY_ID)

#define VENDOR_OPCODE_SET_LEN 1
#define VENDOR_OPCODE_GET_LEN 1
#define VENDOR_OPCODE_STATUS_LEN 1



#define VENDOR_MODEL_ID_SRV   0x1234
#define VENDOR_MODEL_ID_CLI   0x4321

#define BUTTON_PRESSED(p, c, b) ((p & b) && (c & b))
#define BUTTON_RELEASED(p, c, b) (!(p & b) && (c & b))


#define VENDOR_DATA_SIZE 32



#define BLE_TAG "BLE"
#define BUTTON_TAG "BUTTON"
#define CLI_TAG "CLI"
#define SRV_TAG "SRV"
#define CLI_STAT_TAG "CLI_STAT"
#define SRV_STAT_TAG "SRV_STAT"






#endif

// https://docs.nordicsemi.com/bundle/ncs-latest/page/nrf/protocols/bt/bt_mesh/vendor_model/dev_overview.html