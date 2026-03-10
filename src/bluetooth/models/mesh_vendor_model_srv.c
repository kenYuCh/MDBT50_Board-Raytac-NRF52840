#include "mesh_vendor_model_srv.h"
#include "uart1.h"

BT_MESH_HEALTH_PUB_DEFINE(health_pub, 0);

#define SERVER_PUB_LEN 64
NET_BUF_SIMPLE_DEFINE_STATIC(pub_msg, SERVER_PUB_LEN);

static struct bt_mesh_model_pub vendor_server_pub = {
    .msg = &pub_msg,
    .update = NULL, 
    .addr = BT_MESH_ADDR_UNASSIGNED,
    .ttl = BT_MESH_TTL_DEFAULT
};

// Received data from Client
static int handle_srv_message_set2(const struct bt_mesh_model *model,
                               struct bt_mesh_msg_ctx *ctx,
                               struct net_buf_simple *buf) {
    uint16_t len = buf->len;
    const uint8_t *data = net_buf_simple_pull_mem(buf, len);
    printk("[%s] SET - Received %u bytes: ", SRV_TAG, len);
    dump_buffer(data, len);

    UART_MSG_t rx;
    rx.client = data[OFFSET_CLIENT_ID];
    rx.op = data[OFFSET_OPCODE];
    rx.start_reg = data[OFFSET_START_BYTE];
    rx.data_len = data[OFFSET_DATA_LEN];

    if(data[1] != OPCODE_SET) {
        printf("[%s] OP is not 1", SRV_TAG);
        return 1; // is not get
    };

    memcpy(rx.data, &data[OFFSET_DATA_ARRAY], rx.data_len);
    srv_write_bytes(rx.start_reg, rx.data, rx.data_len);

    // srv_read_bytes(rx.start_reg, rx.data, rx.data_len);

    // Message handler code
    BT_MESH_MODEL_BUF_DEFINE(reply, VENDOR_OPCODE_STATUS, SERVER_PUB_LEN);
    bt_mesh_model_msg_init(&reply, VENDOR_OPCODE_STATUS);
    net_buf_simple_add_mem(&reply, data, len); // reponse：收到數字 + 1
    // Fill the reply buffer here
    int err = bt_mesh_model_send(model, ctx, &reply, NULL, NULL);
    if (err) {
        printk("[%s] Send ACK failed (err %d)\n", SRV_TAG, err);
    } else { // 0
        led_1_blinky();
        printk("[%s] ACK sent (%u bytes)\n", SRV_TAG, len);
    };
    return err;

    // int res = uart_build_packet(tx_data, &tx_len, &rx);
    // if(res == 0) {
    //     // Message handler code
    //     BT_MESH_MODEL_BUF_DEFINE(reply, VENDOR_OPCODE_STATUS, SERVER_PUB_LEN);
    //     bt_mesh_model_msg_init(&reply, VENDOR_OPCODE_STATUS);
    //     net_buf_simple_add_mem(&reply, tx_data, tx_len); // reponse：收到數字 + 1
    //     // Fill the reply buffer here
    //     int err = bt_mesh_model_send(model, ctx, &reply, NULL, NULL);
    //     if (err) {
    //         printk("[%s] Send ACK failed (err %d)\n", SRV_TAG, err);
    //     } else { // 0
    //         led_1_blinky();
    //         printk("[%s] ACK sent (%u bytes)\n", SRV_TAG, len);
    //     };
    //     return err;
    // };
    // return 0;
};

// Get Sensor Data send to client.
static int handle_srv_message_get2(const struct bt_mesh_model *model,
                               struct bt_mesh_msg_ctx *ctx,
                               struct net_buf_simple *buf) {
    uint16_t len = buf->len;
    const uint8_t *data = net_buf_simple_pull_mem(buf, len);
    printk("[%s] GET - Received %u bytes: ", SRV_TAG, len);
    dump_buffer(data, len);
    
    UART_MSG_t rx;
    rx.client = data[OFFSET_CLIENT_ID];
    rx.op = data[OFFSET_OPCODE];
    rx.start_reg = data[OFFSET_START_BYTE];
    rx.data_len = data[OFFSET_DATA_LEN];

    if(rx.op != 0) {
        printf("[%s] OP is not 0", SRV_TAG);
        return 1; // is not get
    };
    
    memcpy(rx.data, &data[OFFSET_DATA_ARRAY], rx.data_len);
    srv_read_bytes(rx.start_reg, rx.data, rx.data_len);

    // Message handler code
    BT_MESH_MODEL_BUF_DEFINE(reply, VENDOR_OPCODE_STATUS, SERVER_PUB_LEN);
    bt_mesh_model_msg_init(&reply, VENDOR_OPCODE_STATUS);
    net_buf_simple_add_mem(&reply, data, len); // reponse：收到數字 + 1
    // Fill the reply buffer here
    int err = bt_mesh_model_send(model, ctx, &reply, NULL, NULL);
    if (err) {
        printk("[%s] Send ACK failed (err %d)\n", SRV_TAG, err);
    } else { // 0
        led_1_blinky();
        printk("[%s] ACK sent (%u bytes)\n", SRV_TAG, len);
    };
    return err;

    // uint8_t tx_data[SERVER_PUB_LEN];
    // uint16_t tx_len;
    // int res = uart_build_packet(tx_data, &tx_len, &rx);
    // if(res == 0) {
    //     // Message handler code
    //     BT_MESH_MODEL_BUF_DEFINE(reply, VENDOR_OPCODE_STATUS, SERVER_PUB_LEN);
    //     bt_mesh_model_msg_init(&reply, VENDOR_OPCODE_STATUS);
    //     net_buf_simple_add_mem(&reply, tx_data, tx_len); // reponse：收到數字 + 1
    //     // Fill the reply buffer here
    //     int err = bt_mesh_model_send(model, ctx, &reply, NULL, NULL);
    //     if (err) {
    //         printk("[%s] Send ACK failed (err %d)\n", SRV_TAG, err);
    //     } else { // 0
    //         led_1_blinky();
    //         printk("[%s] ACK sent (%u bytes)\n", SRV_TAG, len);
    //     };
    //     return err;
    // };
    // return 0;
};

const struct bt_mesh_model_op _opcode_server_list[] = {
    // 當接收到 OP 控制訊號時，就觸發。
    { VENDOR_OPCODE_SET,    VENDOR_OPCODE_SET_LEN,    handle_srv_message_set2 },
    { VENDOR_OPCODE_GET,    VENDOR_OPCODE_GET_LEN,    handle_srv_message_get2 },
    BT_MESH_MODEL_OP_END,
};

static struct bt_mesh_model_pub vendor_server_pub;
static struct bt_mesh_elem elements[] = {
    BT_MESH_ELEM(
        1,
        BT_MESH_MODEL_LIST(BT_MESH_MODEL_CFG_SRV,
                           BT_MESH_MODEL_HEALTH_SRV(&health_srv_t,
                                                    &health_pub)),
        BT_MESH_MODEL_LIST(BT_MESH_MODEL_VND_CB(VENDOR_COMPANY_ID,
                                                VENDOR_MODEL_ID,
                                                _opcode_server_list,
                                                &vendor_server_pub,
                                                NULL,
                                                NULL))
    )
};

static const struct bt_mesh_comp comp = {
    .cid = VENDOR_COMPANY_ID, // 自訂 CID
    .elem = elements,
    .elem_count = ARRAY_SIZE(elements),
};

/* ------------------ Button Publish ------------------ */
static void button_cb(uint32_t pressed, uint32_t changed)
{
    if (!bt_mesh_is_provisioned()) return;
    if (pressed & BIT(0)) {

    };
}
static struct button_handler button_srv_handler = {
    .cb = button_cb,
};

/* ------------------ Initialize Mesh Server ------------------ */
const struct bt_mesh_comp *vendor_model_server_init(void)
{
    k_work_init_delayable(&attention_blink_work, attention_blink);
    dk_button_handler_add(&button_srv_handler);
    return &comp;
}


/* ---------------- BT Ready ---------------- */
void bt_ready_by_vendor_srv(int err) {
    if (err) {
        printk("[%s] Bluetooth init failed (err %d)\n", BLE_TAG, err);
        return;
    };

    printk("[%s] Bluetooth initialized\n", BLE_TAG);

    if (dk_leds_init() || dk_buttons_init(NULL)) {
        printk("[%s] Failed to init LEDs or buttons\n", BLE_TAG);
    }

    err = bt_mesh_init(bt_mesh_dk_prov_init(), vendor_model_server_init());
    if (err) {
        printk("[%s] Initializing mesh failed (err %d)\n", BLE_TAG, err);
        return;
    }

    if (IS_ENABLED(CONFIG_SETTINGS)) {
        settings_load();
    }

    bt_mesh_prov_enable(BT_MESH_PROV_ADV | BT_MESH_PROV_GATT);
    printk("[%s] Mesh initialized\n", BLE_TAG);
}


































