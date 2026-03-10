/* 2025 Kenn Writen */

#include "model_server_data.h"

static uint8_t srv_data[MAX_SERVER_BYTES] = {0};

/* ===========================================================
 * Init
 * =========================================================== */
void srv_data_init(void) {
    memset(srv_data, 0, sizeof(srv_data));
    printk("[%s] Init\n", MODEL_SERVER_OP_TAG);
};

/* ===========================================================
 * Write 1 byte
 * =========================================================== */
bool srv_write_byte(uint8_t start_reg, uint8_t value) {
    if (start_reg >= MAX_SERVER_BYTES) {
        printk("[%s] Overflow\n", MODEL_SERVER_OP_TAG);
        return false;   // overflow
    };
    srv_data[start_reg] = value;
    return true;
};

/* ===========================================================
 * Write N bytes
 * =========================================================== */
bool srv_write_bytes(uint8_t start_reg, const uint8_t *src, uint16_t len) {
    if (start_reg + len > MAX_SERVER_BYTES) {
        printk("[%s] Overflow\n", MODEL_SERVER_OP_TAG);
        return false;   // overflow
    };
    memcpy(&srv_data[start_reg], src, len);
    return true;
};

/* ===========================================================
 * Read 1 byte
 * =========================================================== */
bool srv_read_byte(uint8_t start_reg, uint8_t *out) {
    if (start_reg >= MAX_SERVER_BYTES || out == NULL) {
        printk("[%s] Overflow or NULL\n", MODEL_SERVER_OP_TAG);
        return false;
    };
    *out = srv_data[start_reg];
    return true;
};

/* ===========================================================
 * Read N bytes
 * =========================================================== */
bool srv_read_bytes(uint8_t start_reg, uint8_t *dst, uint16_t len) {
    if (start_reg + len > MAX_SERVER_BYTES || dst == NULL) {
        printk("[%s] Overflow or NULL\n", MODEL_SERVER_OP_TAG);
        return false;
    };
    memcpy(dst, &srv_data[start_reg], len);
    return true;
};