#include "mesh_vendor_model_cli.h"
#include "uart1.h"

BT_MESH_HEALTH_PUB_DEFINE(health_pub, 0);

#define CLIENT_PUB_LEN 64 // MAX_PUB_LEN
NET_BUF_SIMPLE_DEFINE_STATIC(pub_msg, CLIENT_PUB_LEN);

static int vendor_pub_update(const struct bt_mesh_model *mod);


// Client Send data to server.
void send_message_to_server(const struct bt_mesh_model *model, const uint8_t *data, uint16_t len, uint32_t op) {
    
    if (!model->pub || !model->pub->msg) {
        printk("[%s] Model publish context not initialized\n", CLI_TAG);
        return;
    };

    if (len > CLIENT_PUB_LEN) { // 預留 opcode header 空間
        printk("[%s] Payload too large (len %u)\n", CLI_TAG, len);
        return;
    };

    net_buf_simple_reset(model->pub->msg);
    bt_mesh_model_msg_init(model->pub->msg, op);
    net_buf_simple_add_mem(model->pub->msg, data, len);

    //
    
    int err = bt_mesh_model_publish(model);
    if (err) {
        printk("[%s] Publish failed (err %d)\n", CLI_TAG, err);
    } else {
        led_1_blinky();
        printk("[%s] Published %u bytes\n", CLI_TAG, len);
    };

}

// Received data from Server.
static int vendor_client_status2(const struct bt_mesh_model *model,
                                 struct bt_mesh_msg_ctx *ctx,
                                 struct net_buf_simple *buf) {
    uint16_t len = buf->len; // important first
    uint8_t *data = net_buf_simple_pull_mem(buf, len);
    printk("[%s] Received %u bytes: ", CLI_STAT_TAG, len);
    dump_buffer(data, len);

    UART_MSG_t rx;
    rx.client = data[OFFSET_CLIENT_ID];
    rx.op = data[OFFSET_OPCODE];
    rx.start_reg = data[OFFSET_START_BYTE];
    rx.data_len = data[OFFSET_DATA_LEN];

    switch(rx.op) {
        case OPCODE_GET: {
            if(len < 6 || rx.data_len > len) return 1;
            memcpy(rx.data, &data[OFFSET_DATA_ARRAY], rx.data_len);
            cli_write_bytes(rx.client, rx.start_reg, rx.data, rx.data_len); 
        };
        break;
        case OPCODE_SET: {
            printk("[%s] SET - Status: OK\n", CLI_STAT_TAG);
        };
        break;
        default: return 1;
    };
    led_2_blinky();
    return 0;
};

static struct bt_mesh_model_pub vendor_client_pub[MAX_PORTS] = {
    {
        .msg = &pub_msg,
        .update = vendor_pub_update, 
        .addr = BT_MESH_ADDR_UNASSIGNED,
        .ttl = BT_MESH_TTL_DEFAULT,

    },
    {
        .msg = &pub_msg,
        .update = vendor_pub_update, 
        .addr = BT_MESH_ADDR_UNASSIGNED,
        .ttl = BT_MESH_TTL_DEFAULT,

    }
};

// static struct bt_mesh_model_pub vendor_client_pub = {
//     .msg = &pub_msg,
//     .update = vendor_pub_update, 
//     .addr = BT_MESH_ADDR_UNASSIGNED,
//     .ttl = BT_MESH_TTL_DEFAULT
// };

static const struct bt_mesh_model_op _opcode_client_list[] = {
    { VENDOR_OPCODE_STATUS, VENDOR_OPCODE_STATUS_LEN,  vendor_client_status2 },
    BT_MESH_MODEL_OP_END,
};

// static struct bt_mesh_model vendor_client_models[MAX_PORTS];
// 01 00 02 01 0A 97 39
// 02 00 02 01 0A 97 7d
/*
ele , send_idx
0 -1
1 0
2 1
3 2


*/
static struct bt_mesh_elem elements[] = {
    BT_MESH_ELEM(0,
        BT_MESH_MODEL_LIST(BT_MESH_MODEL_CFG_SRV,
                        BT_MESH_MODEL_HEALTH_SRV(&health_srv_t,
                                                    &health_pub)),
                        BT_MESH_MODEL_NONE
    ),
    BT_MESH_ELEM(1,
        BT_MESH_MODEL_NONE,
        BT_MESH_MODEL_LIST(BT_MESH_MODEL_VND_CB(
                        VENDOR_COMPANY_ID,
                        VENDOR_MODEL_ID,
                        _opcode_client_list,
                        &vendor_client_pub[0],
                        NULL,
                        NULL))
    ),
    BT_MESH_ELEM(2,
        BT_MESH_MODEL_NONE,
        BT_MESH_MODEL_LIST(BT_MESH_MODEL_VND_CB(
                        VENDOR_COMPANY_ID,
                        VENDOR_MODEL_ID,
                        _opcode_client_list,
                        &vendor_client_pub[1],
                        NULL,
                        NULL))
    )
};

// client 02 = 

// Auto Pub, ou need to go to your phone's settings: Set Publication -> Periodic publishing interval
static int vendor_pub_update(const struct bt_mesh_model *mod) {
    // Get
    printk("[%s] Automatically publish once in a loop\n", CLI_TAG);
    // uint8_t random_data[16] = {0};
    // generate_random_64bytes(random_data, sizeof(random_data));
    // send_message_to_server(mod, random_data, sizeof(random_data), VENDOR_OPCODE_GET);
    return 0; // 
};


static const struct bt_mesh_comp comp = {
    .cid = VENDOR_COMPANY_ID,
    .elem = elements,
    .elem_count = ARRAY_SIZE(elements), // 3
};


struct bt_mesh_elem *get_mesh_element(uint8_t client) {
    uint8_t max_comp_client = comp.elem_count-1;
    if (client >= 0 && client < max_comp_client) {
        return &elements[client+1]; // 
    } else {
        printk("Error: Client ID (%u) out of bounds. Max is %u.\n", 
               client, max_comp_client);
        return NULL;
    };
};



/* ------------------ Button Publish ------------------ */
static void button_cb(uint32_t pressed, uint32_t changed) {
    if (!bt_mesh_is_provisioned()) return;

    if (BUTTON_PRESSED(pressed, changed, BIT(0))) {
        printk("[%s] Touuch Button 1\r\n", BUTTON_TAG);
        // Request server data.
        uint8_t random_data[16] = {0};
        generate_random_64bytes(random_data, sizeof(random_data));
        send_message_to_server(elements[1].vnd_models, random_data, sizeof(random_data), VENDOR_OPCODE_GET);
    };

    if (BUTTON_PRESSED(pressed, changed, BIT(1))) {
        printk("[%s] Touuch Button 2\r\n", BUTTON_TAG);
        uint8_t random_data[16] = {0};
        generate_random_64bytes(random_data, sizeof(random_data));
        send_message_to_server(elements[1].vnd_models, random_data, sizeof(random_data), VENDOR_OPCODE_SET);
    };
    // .... .... 
}
static struct button_handler button_cli_handler = {
    .cb = button_cb,
};

#define TIMER_INTERVAL_MS 10000  // 60 secs
struct k_timer my_timer;
void timer_expiry_function(struct k_timer *timer_id) {
    uint8_t payload[] = {0xAA, 0xBB, 0xCC, 0xDD, 0x03, 0x09, 0xAA, 0x92, 0x43, 0x34};
    uint16_t payload_len = sizeof(payload);
    send_message_to_server(elements[1].vnd_models, payload, payload_len, VENDOR_OPCODE_GET);
};

/* ------------------ Initialize Mesh Server ------------------ */
const struct bt_mesh_comp *vendor_model_client_init(void) {
    k_work_init_delayable(&attention_blink_work, attention_blink);
    // k_timer_init(&my_timer, timer_expiry_function, NULL);
    // k_timer_start(&my_timer, K_MSEC(TIMER_INTERVAL_MS), K_MSEC(TIMER_INTERVAL_MS));
    dk_button_handler_add(&button_cli_handler);
    return &comp;
}




/* ---------------- BT Ready ---------------- */
void bt_ready_by_vendor_cli(int err) {
    if (err) {
        printk("[%s] Bluetooth init failed (err %d)\n", BLE_TAG, err);
        return;
    };
    printk("[%s] Bluetooth initialized\n", BLE_TAG);

    if (dk_leds_init() || dk_buttons_init(NULL)) {
        printk("[%s] Failed to init LEDs or buttons\n", BLE_TAG);
    }

    err = bt_mesh_init(bt_mesh_dk_prov_init(), vendor_model_client_init());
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









/*
請問 nrf connect sdk 3.0.0 我要如何建立 vendor client 與 server 之間訊息傳輸。透過nrf connect mobile app使用bind key, publish , subscribe address 來處理資料。
client 與 server 必須要有主動傳輸功能。
client 可透過 publish address 來發送資料到指定的server。









// int ret = uart_parse_packet(data, len, &msg);
    // if(ret == 0) {
    //     printk("[%s] Received %u bytes: ", CLI_STAT_TAG, len);
    //     dump_buffer(data, len);
    //     printk("\n");
    //     if(msg.op == 0) { // GET
    //         cli_write_bytes(msg.client, msg.start_reg, msg.data, msg.data_len);  
    //     } else if(msg.op == 1) { // SET
    //         printk("[%s] SET - Status: OK\n", CLI_STAT_TAG);
    //         // cli_write_bytes(msg.client, msg.start_reg, msg.data, msg.data_len); 
    //     } else {
    //         return 1;
    //     };
    //     led_2_blinky();
    // } else {
    //     printk("[%s] Status: CRC16 Wrong\n", CLI_STAT_TAG);
    // };
*/