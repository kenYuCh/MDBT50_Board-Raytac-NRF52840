#ifndef MESH_HEALTH_H
#define MESH_HEALTH_H

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/bluetooth/mesh.h>

extern struct bt_mesh_health_srv health_srv_t;
extern struct k_work_delayable attention_blink_work;

void attention_blink(struct k_work *work);

#endif