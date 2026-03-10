#include "uart1.h"
#include "led.h"


K_THREAD_STACK_DEFINE(uart1_stack, UART1_STACK_SIZE);
static struct k_thread uart1_thread;



static void uart_async_callback(const struct device *dev,
                                struct uart_event *evt,
                                void *user_data);

static const struct device *uart_dev;

/* RX DMA buffers (double buffering) */
static uint8_t rx_buf1[RX_BUFFER_LEN];
static uint8_t rx_buf2[RX_BUFFER_LEN];

static uint8_t *next_rx_buf = rx_buf2;

/* TX buffer */
static uint8_t tx_buf[TX_BUFFER_LEN];
static volatile bool tx_busy = false;

/* RX FIFO for user code */
K_FIFO_DEFINE(uart_rx_fifo);

struct uart_rx_packet {
    void *fifo_reserved;
    uint8_t data[RX_BUFFER_LEN];
    uint16_t len;
};

K_MEM_SLAB_DEFINE(uart_rx_slab,
                  sizeof(struct uart_rx_packet),
                  5,
                  4);




/* ===========================
 * UART TX (non-blocking)
 * =========================== */

bool uart1_send(uint8_t *payload, uint16_t payload_len) {
    if (tx_busy)  return false;  // TX busy
    if (payload_len > sizeof(tx_buf)) return false;
    memcpy(tx_buf, payload, payload_len);
    tx_busy = true;
    int err = uart_tx(uart_dev, tx_buf, payload_len, SYS_FOREVER_MS);
    // int err = uart_tx(uart_dev, tx_buf, payload_len, 0);
    if (err) {
        printk("[%s] TX Error: %d\n", UART1_TAG, err);
        tx_busy = false;
        return false;
    };
    return true;
};


bool uart1_send_v2(UART_MSG_t *payload) {
    if (tx_busy)  return false;  // TX busy
    if (payload->data_len > sizeof(tx_buf)) return false;
    memcpy(tx_buf, payload->data, payload->data_len);
    tx_busy = true;
    int err = uart_tx(uart_dev, tx_buf, payload->data_len, SYS_FOREVER_MS);
    if (err) {
        printk("[%s] TX Error: %d\n", UART1_TAG, err);
        tx_busy = false;
        return false;
    };
    return true;
};


/* ===========================
 * UART RX DMA Callback
 * =========================== */
static void uart_async_callback(const struct device *dev,
                                struct uart_event *evt,
                                void *user_data) {
    switch (evt->type) {
    /* -------- TX Events -------- */
        case UART_TX_DONE:
            tx_busy = false;
        break;
        case UART_TX_ABORTED:
            tx_busy = false;
        break;  
    /* -------- RX Events -------- */
        case UART_RX_RDY: {
            led_1_set(1);
            struct uart_rx_packet *pkt;
            if (k_mem_slab_alloc(&uart_rx_slab, (void **)&pkt, K_NO_WAIT) == 0) {
                pkt->len = evt->data.rx.len;
                memcpy(pkt->data,
                    &evt->data.rx.buf[evt->data.rx.offset],
                    pkt->len);

                k_fifo_put(&uart_rx_fifo, pkt);
            };
            printk("[%s] %s\n", UART1_TAG, "RDY");
        };
        break;
        case UART_RX_BUF_REQUEST:
            uart_rx_buf_rsp(dev, next_rx_buf, sizeof(rx_buf2));
        break;
        case UART_RX_BUF_RELEASED:
            /* swap double buffer pointers */
            if (evt->data.rx_buf.buf == rx_buf1) {
                next_rx_buf = rx_buf1;
            } else {
                next_rx_buf = rx_buf2;
            }
        break;
        case UART_RX_DISABLED:
            uart_rx_enable(dev, rx_buf1, sizeof(rx_buf1), 200);
        break;
        default:
        break;
    }
}




/*

[clientId, opcode(0get,1set), start_byte, data_len, [data_array...], crc16]
GET : 01 00 01 01 00 90 49
GET : 01 00 01 0A 00 A0 41

GET : 01 00 01 06 4A 80
SET : 01 01 01 06 0A 0B 0C 0D 0E 0F 02 F8

SET : 01 01 01 01 0A 6B C8

*/

// len = max len
int uart_parse_packet(const uint8_t *buf, uint16_t len, UART_MSG_t *out) {
    if (len < OFFSET_MIN_DATA_LEN) return -1; // min length
    uint16_t min_len = OFFSET_MIN_DATA_LEN;
    if (len < min_len) return -2;

    out->client    = buf[OFFSET_CLIENT_ID];
    out->op        = buf[OFFSET_OPCODE];
    out->start_reg = buf[OFFSET_START_BYTE];
    out->data_len  = buf[OFFSET_DATA_LEN];

    if (out->data_len > (len - min_len)) return -3; // data_len over actual len.
    memcpy(out->data, &buf[4], out->data_len);

    // ---- CRC16 verify ----
    uint16_t calc_crc = calculate_crc16(buf, len - 2);
    uint16_t recv_crc =  ((uint16_t)buf[len - 2] << 8) | ((uint16_t)buf[len - 1]);
    if (calc_crc != recv_crc) return -4; // CRC wrong
    return 0; // OK
};



int uart_build_packet(uint8_t *out, uint16_t *out_len, const UART_MSG_t *msg) {
    
    uint16_t index = 0;
    out[index++] = msg->client;
    out[index++] = msg->op;
    out[index++] = msg->start_reg;
    out[index++] = msg->data_len;

    // switch(msg->op) {
    //     case 0: {

    //     };
    //     break;
    //     case 1: {

    //     };
    //     break;
    //     default: {

    //     };
    //     break;
    // };

    memcpy(&out[index], msg->data, msg->data_len);
    index += msg->data_len;

    // ---- calu CRC ----
    uint16_t crc = calculate_crc16(out, index);
    out[index++] = (uint8_t)(crc >> 8); // MSB
    out[index++] = (uint8_t)(crc & 0xFF); // LSB
    *out_len = index;
    return 0;
};




/* Externel UART 

data[0] = client
data[1] = op (GET-0 / SET-1)
data[2] = start_reg
data[3] = data_len 
data[4]..[n] = data_array
data[-2] = data_crc16_H
data[-1] = data_crc16_L
*/



void data_process(struct uart_rx_packet *pkt) {
        UART_MSG_t rx;
        int ret = uart_parse_packet(pkt->data, pkt->len, &rx);
        if (ret == 0) {
            printk("Parse OK\n");
            // Client Send data to Server.
            #if CONFIG_MODE_BLE == BLE_MODE_CLIENT
            struct bt_mesh_elem *ele = get_mesh_element(rx.client);
            if (ele != NULL) {
                switch(rx.op) {
                    case 0: {
                        send_message_to_server(ele->vnd_models, pkt->data, pkt->len, VENDOR_OPCODE_GET);
                    };
                    break;
                    case 1: {
                        send_message_to_server(ele->vnd_models, pkt->data, pkt->len, VENDOR_OPCODE_SET);
                    };
                    break;
                    default: {
                        return;
                    };
                };
                led_1_set(0);
                return;
            };
            // Client Send data to Server.
            #elif CONFIG_MODE_BLE == BLE_MODE_SERVER
            srv_write_bytes(rx.start_reg, rx.data, rx.data_len);
            #endif

        } else {
            printk("Parse Err = %d\n", ret);
        };
    };


/*
K_THREAD_DEFINE(uart_task_id, 2048, uart_process_task, NULL, NULL, NULL,
                5, 0, 0);
*/
void uart1_task(void *p1, void *p2, void *p3) {
    while (1) {
        struct uart_rx_packet *pkt = k_fifo_get(&uart_rx_fifo, K_FOREVER);
        printk("[%s] RX (%d bytes): ", UART1_TAG, pkt->len);
        if(pkt->len >= 4 && pkt->len <= RX_BUFFER_LEN) {
            if (pkt->data[0] < MAX_PORTS) {
                data_process(pkt);
            } else {
                printk("[%s] Client over: %u\n", UART1_TAG, pkt->data[0]);
            };
        } else {
            printk("[%s] Length over (%d bytes)\n", UART1_TAG, pkt->len);
        };

        k_mem_slab_free(&uart_rx_slab, pkt);
    };
};

void uart1_create_thread(void) {
    printk("[%s] UART DMA (Async) Create Thread.\n", UART1_TAG);
    k_thread_create(&uart1_thread,
                    uart1_stack,
                    K_THREAD_STACK_SIZEOF(uart1_stack),
                    uart1_task,
                    NULL, NULL, NULL,
                    UART1_PRIORITY,
                    0,
                    K_NO_WAIT);
};




/* ===========================
 * UART Initialization
 * =========================== */
void uart1_init(void) {
    uart_dev = DEVICE_DT_GET(UART_NODE);
    if (!device_is_ready(uart_dev)) {
        printk("[%s] Not Ready!\n", UART1_TAG);
        return;
    };
    uart_callback_set(uart_dev, uart_async_callback, NULL);

    /* Start DMA RX */
    uart_rx_enable(uart_dev, rx_buf1, sizeof(rx_buf1), 200);
    
    printk("[%s] UART DMA (Async) initialized.\n", UART1_TAG);

    uart1_create_thread();

};


/* 

EXAMPLE - Send Bytes

uint8_t data[64] = {0x01, 0x03, 0x09};
if(uart1_send(data, 3)) {
	printk("[UART1] Send Data\n");
} else {
	printk("[UART1] Not Send Data\n");
};



EXAMPLE - Send Text

const char *my_string = "Hello Zephyr UART~~~!\n";
uint16_t len = strlen(my_string);
if(uart1_send((uint8_t *)my_string, len)) {
        printk("[UART1] Send String Success\n");
} else {
    printk("[UART1] Send String Failed\n");
};


*/