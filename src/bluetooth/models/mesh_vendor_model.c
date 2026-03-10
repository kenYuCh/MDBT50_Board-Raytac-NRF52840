
// /* 使用方式
//    uint8_t payload[4] = {1,2,3,4};
//    vendor_client_send(server_addr, payload, sizeof(payload));
// */

// #define MEMORY_SIZE 64
// static uint8_t memory_data_srv[MEMORY_SIZE] = {
//     // 模擬內容
//     0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
//     0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
//     0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
//     0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27
// };


// // ------------------------------------------------ Server V2 ------------------------------------------------

// #include "mesh_vendor_common.h"
#include "mesh_health.h"
#include <zephyr/bluetooth/mesh/health_srv.h>

// /* 狀態變數 */
// static uint8_t vendor_state = 0;

// /* 建立靜態 buffer 供發送使用 */
// NET_BUF_SIMPLE_DEFINE_STATIC(vendor_srv_buf, BT_MESH_MODEL_BUF_LEN(VENDOR_OPCODE_STATUS, 32));

// BT_MESH_HEALTH_PUB_DEFINE(health_srv_pub, 0);

// /* 定義發佈結構 */
// static struct bt_mesh_model_pub vendor_srv_pub = {
//     .msg = &vendor_srv_buf,
//     .addr = 0xC000,  // Group Address or Client Unicast Address
//     .ttl = BT_MESH_TTL_DEFAULT,
// };

// // ---------- Recvived Message
// /* STATUS 回覆（Server → Client） - 發送 STATUS 回覆 */
// static int vendor_send_status(const struct bt_mesh_model *model,
//                                struct bt_mesh_msg_ctx *ctx, uint8_t *data, uint8_t len)
// {
//     // 回傳 STATUS 給 Client
//     bt_mesh_model_msg_init(model->pub->msg, VENDOR_OPCODE_STATUS);
//     // 若要回傳整個 buffer，可用：
//     net_buf_simple_add_mem(model->pub->msg, model->pub->msg, model->pub->msg->size);
//     printk("[Server] Send STATUS = %d", vendor_state);
//     return bt_mesh_model_send(model, ctx, model->pub->msg, NULL, NULL);
// };

// /* 收到 SET - Server 收到來自 Client 訊息 */
// static  int handle_set(const  struct bt_mesh_model *model,
//                        struct bt_mesh_msg_ctx *ctx,
//                        struct net_buf_simple *buf) {
//     uint8_t payload[32] = {};
//     uint8_t len = MIN(buf->len, sizeof(payload));

//     uint8_t element_id = net_buf_simple_pull_u8(buf);
//     uint8_t reg_addr   = net_buf_simple_pull_u8(buf);
//     uint8_t data_len   = net_buf_simple_pull_u8(buf);

//     if (data_len > 64 - reg_addr) data_len = 64 - reg_addr;
//     // 假設最後兩個 byte 是 CRC
//     buf->len -= 2;  // 忽略 CRC
//     printk("[Server] SET: elem=%d reg=0x%02X len=%d\n", element_id, reg_addr, data_len);

//     // 從 memory_data[] 撈取資料
//     uint8_t rsp[64];
//     memcpy(rsp, &memory_data_srv[reg_addr], data_len);

//     // net_buf_simple_pull_mem(buf, len);
//     // printk("[Server] Received SET len=%d, first=%d", buf->len, payload[0]);
//     return vendor_send_status(model, ctx, payload, len);
// }

// /* 收到 GET - Server 收到來自 Client 訊息 */
// static int handle_get(const struct bt_mesh_model *model,
//                        struct bt_mesh_msg_ctx *ctx,
//                        struct net_buf_simple *buf) {
//     printk("[Server] Received GET");
//     return vendor_send_status(model, ctx, buf->data, buf->len);
// };


// void vendor_server_publish_status(struct bt_mesh_model *model, uint8_t *data, size_t len)
// {
//     bt_mesh_model_msg_init(model->pub->msg, VENDOR_OPCODE_STATUS);
//     net_buf_simple_add_mem(model->pub->msg, data, len);

//     int err = bt_mesh_model_publish(model);
//     if (err)
//         printk("Failed to publish STATUS (err %d)\n", err);
//     else
//         printk("Published STATUS len=%d\n", len);
// }

// /* Opcode 表 */
// static  const struct bt_mesh_model_op vendor_srv_op2[] = {
//     { VENDOR_OPCODE_GET,    0, handle_get }, // Client 要求 Server 狀態
//     { VENDOR_OPCODE_SET,    1, handle_set }, // Client 要求修改 Server 狀態
//     BT_MESH_MODEL_OP_END,
// };

// static struct bt_mesh_model vendor_model_srv2[] = {
//     BT_MESH_MODEL_CFG_SRV,
//     BT_MESH_MODEL_HEALTH_SRV(&health_srv_t, &health_srv_pub),
//     BT_MESH_MODEL_VND(VENDOR_COMPANY_ID, VENDOR_MODEL_ID_SRV,
//                       vendor_srv_op2,  // // opcode handler
//                       &vendor_srv_pub, // publication
//                       NULL), // user_data
// };

// /* --- Element CLI List --- */
// static struct bt_mesh_elem elements_srv2[] = {
//     BT_MESH_ELEM(0, vendor_model_srv2, BT_MESH_MODEL_NONE),
// };


// const struct bt_mesh_comp comp_srv2 = {
//     .cid = VENDOR_COMPANY_ID,
//     .elem = elements_srv2,
//     .elem_count = ARRAY_SIZE(elements_srv2),
// };


// // ------------------------------------------------ Client V2 ------------------------------------------------
// /* Create static buffer for publish use */
// NET_BUF_SIMPLE_DEFINE_STATIC(vendor_cli_buf, BT_MESH_MODEL_BUF_LEN(VENDOR_OPCODE_SET, 32));

// /* Define publish structure */
// static struct bt_mesh_model_pub vendor_cli_pub = {
//     .msg = &vendor_cli_buf,
// };


// /* Client 收到 Server 回覆 */
// static int handle_recv_status(const struct bt_mesh_model *model,
//                                  struct bt_mesh_msg_ctx *ctx,
//                                  struct net_buf_simple *buf)
// {
//     uint8_t payload[32];
//     uint8_t len = MIN(buf->len, sizeof(payload));
//     net_buf_simple_pull_mem(buf, len);
//     printk("[Client] Received STATUS from 0x%04x len=%d first=%d",
//            ctx->addr, len, buf->data[0]);
//     return 0;
// };


// /* Client Opcode table */
// static const struct bt_mesh_model_op vendor_cli_op2[] = {
//     { VENDOR_OPCODE_STATUS, 1, handle_recv_status },
//     BT_MESH_MODEL_OP_END,
// };

// /* Send SET */
// /*
// uint8_t payload[32] = {0, 1, 2, 3, ..., 31};
// vendor_client_send_data(&vendor_model_cli2[1], payload, sizeof(payload));
// */
// void vendor_client_send_set(struct bt_mesh_model *model, uint16_t dst, uint8_t element_id,
//                            uint8_t reg_addr, uint8_t data_len, const uint8_t *payload) {
//     if (data_len > 32) data_len = 32;
    
//     uint8_t crc_hi = 0xAE;
//     uint8_t crc_lo = 0xDA;

//     BT_MESH_MODEL_BUF_DEFINE(msg, VENDOR_OPCODE_SET, 32);
//     bt_mesh_model_msg_init(&msg, VENDOR_OPCODE_SET);

//     // 組封包
//     net_buf_simple_add_u8(&msg, element_id);     // 0 - port
//     net_buf_simple_add_u8(&msg, reg_addr);       // 1
//     net_buf_simple_add_u8(&msg, data_len);       // 2
//     if (payload && data_len > 0)
//         net_buf_simple_add_mem(&msg, payload, data_len);  // 3~N
//     net_buf_simple_add_u8(&msg, crc_hi);         // CRC High
//     net_buf_simple_add_u8(&msg, crc_lo);         // CRC Low

//     struct bt_mesh_msg_ctx ctx = {
//         .app_idx = model->keys[0],
//         .addr = dst,
//         .send_ttl = BT_MESH_TTL_DEFAULT,
//         // .send_rel = true
//     };

//     int err = bt_mesh_model_send(model, &ctx, &msg, NULL, NULL);
//     if (err) {
//         printk("[Client] Failed to send (err %d)\n", err);
//     } else {
//         printk("[Client] Sent element=%d reg=0x%02X len=%d\n", element_id, reg_addr, data_len);
//     };

//     // net_buf_simple_add_mem(&msg, data, data_len);
//     // printk("Send SET len=%d", len);
//     // int err = bt_mesh_model_send(model, NULL, &msg, NULL, NULL);
//     // if (err) {
//     //     printk("Failed to send SET (err %d)", err);
//     // }
// };


// /* 發送 GET - Client 主動要求 Server 回傳資料（狀態）- Server會透過 handle get處理 */
// void vendor_client_send_get(struct bt_mesh_model *model) {
//     BT_MESH_MODEL_BUF_DEFINE(msg, VENDOR_OPCODE_GET, 0);
//     bt_mesh_model_msg_init(&msg, VENDOR_OPCODE_GET);
//     printk("Send GET");
//     if (bt_mesh_model_send(model, NULL, &msg, NULL, NULL)) {
//         printk("Failed to send GET");
//     };
// };

// static struct bt_mesh_model vendor_model_cli2[] = {
//     BT_MESH_MODEL_CFG_SRV,
//     BT_MESH_MODEL_HEALTH_SRV(&health_srv_t, &health_srv_pub),
//     BT_MESH_MODEL_VND(VENDOR_COMPANY_ID, VENDOR_MODEL_ID_CLI,
//                       vendor_cli_op2,  // // opcode handler
//                       &vendor_cli_pub, // publication
//                       NULL), // user_data
// };
// // ghos

// /* --- Element CLI List --- */
// static struct bt_mesh_elem elements_cli2[] = {
//     BT_MESH_ELEM(0, vendor_model_cli2, BT_MESH_MODEL_NONE),
// };

// const struct bt_mesh_comp comp_cli2 = {
//     .cid = VENDOR_COMPANY_ID,
//     .elem = elements_cli2,
//     .elem_count = ARRAY_SIZE(elements_cli2),
// };
// //  ------------------------------------------------------ Example ------------------------------------------------------

// /* --- Mesh Model Handle --- */
// const struct bt_mesh_comp *model_handler_cli_init2(void) {
// 	k_work_init_delayable(&attention_blink_work, attention_blink);
// 	return &comp_cli2;
// };


// #if IS_ENABLED(CONFIG_BT_MESH_NLC_PERF_CONF)
// static const uint8_t cmp2_elem_offset[1] = { 0 };

// static const struct bt_mesh_comp2_record comp_rec[2] = {
// 	{/* Basic Scene Selector NLC Profile 1.0.1*/
// 	.id = 0x0001,
// 	.version.x = 1,
// 	.version.y = 0,
// 	.version.z = 1,
// 	.elem_offset_cnt = 1,
// 	.elem_offset = cmp2_elem_offset,
// 	.data_len = 0
// 	},
// 	{/* Dimming Control NLC Profile 1.0.1 */
// 	.id = 0x0002,
// 	.version.x = 1,
// 	.version.y = 0,
// 	.version.z = 1,
// 	.elem_offset_cnt = 1,
// 	.elem_offset = cmp2_elem_offset,
// 	.data_len = 0
// 	}
// };

// static const struct bt_mesh_comp2 comp_p2 = {
// 	.record_cnt = 2,
// 	.record = comp_rec
// };
// #endif
// /* --- Mesh Model Handle --- */
// const struct bt_mesh_comp *model_handler_srv_init2(void) {
//     #if IS_ENABLED(CONFIG_BT_MESH_NLC_PERF_CONF)
//         if (bt_mesh_comp2_register(&comp_p2)) {
//             printf("Failed to register comp2\n");
//         }
//     #endif
// 	k_work_init_delayable(&attention_blink_work, attention_blink);
//     // k_work_init_delayable(&attention_blink_work, attention_blink);
// 	return &comp_srv2;
// };




// void bt_ready_by_vendor_srv(int err) {
// 	if (err) {
// 		printk("Bluetooth init failed (err %d)\n", err);
// 		return;
// 	};
// 	printk("Bluetooth initialized\n");
    
// 	err = dk_leds_init();
// 	if (err) {
// 		printk("Initializing LEDs failed (err %d)\n", err);
// 		return;
// 	};

// 	err = bt_mesh_init(bt_mesh_dk_prov_init(), model_handler_srv_init2());
// 	if (err) {
// 		printk("Initializing mesh failed (err %d)\n", err);
// 		return;
// 	};
	
// 	if (IS_ENABLED(CONFIG_SETTINGS)) settings_load();

// 	/* This will be a no-op if settings_load() loaded provisioning info */
// 	bt_mesh_prov_enable(BT_MESH_PROV_ADV | BT_MESH_PROV_GATT);
// 	printk("Mesh initialized\n");
// };


// void bt_ready_vendor(int err) {
//     #if CURRNET_DIR == 0
//     bt_ready_by_vendor_srv(err);
//     #else
//     bt_ready_by_vendor_srv(err);
//     #endif
// };

















