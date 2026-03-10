#ifndef MESH_VENDOR_MODEL_CLI_H
#define MESH_VENDOR_MODEL_CLI_H

#include "mesh_vendor_common.h"
#include "../model_client_data.h"
void bt_ready_by_vendor_cli(int err);

// const struct bt_mesh_model *get_models(uint8_t client);
struct bt_mesh_elem *get_mesh_element(uint8_t client);

void send_message_to_server(const struct bt_mesh_model *model, const uint8_t *data, uint16_t len, uint32_t op);

#endif




// Client
/*
// Get Server[idx] Data
ButtonPressed_1 (Client) -> SendMsg_SET (Client) -> 
    Trig_SET(Server)-> ProcessData -> ReSend_ACK(Server) -> Trig_ACK(Client)
// 
ButtonPressed_1 (Client) -> SendMsg_SET (Client) -> 
    Trig_SET(Server)-> ProcessData -> ReSend_ACK(Server) -> Trig_ACK(Client)
*/