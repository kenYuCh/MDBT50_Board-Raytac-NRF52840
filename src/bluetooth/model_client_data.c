#include "model_client_data.h"

#define MAX_CLIENT_DATA_LEN 128
static uint8_t client_data[MAX_PORTS][MAX_CLIENT_DATA_LEN];

void cli_write_byte(uint8_t port, uint8_t reg, uint8_t data) {
    if (port >= MAX_PORTS || reg >= MAX_CLIENT_DATA_LEN) return;
    client_data[port][reg] = data;
};

uint8_t cli_read_byte(uint8_t port, uint8_t reg) {
    if (port >= MAX_PORTS || reg >= MAX_CLIENT_DATA_LEN) return 0;
    return client_data[port][reg];
};

void cli_write_bytes(uint8_t port, uint8_t reg, uint8_t *data, uint8_t len) {
    if (port >= MAX_PORTS) {
        printk("Error: Invalid port index.\n");
        return;
    };
    if (reg + len > MAX_CLIENT_DATA_LEN || len == 0) {
        printk("Error: Write length exceeds buffer boundary or length is zero.\n");
        return;
    };
    memcpy(&client_data[port][reg], data, len);
};

uint8_t cli_read_bytes(uint8_t port, uint8_t reg, uint8_t *data, uint8_t len) {
    if (port >= MAX_PORTS) {
        printk("Error: Invalid port index.\n");
        return 0;
    };
    if (reg + len > MAX_CLIENT_DATA_LEN || len == 0) {
        printk("Error: Read length exceeds buffer boundary or length is zero.\n");
        return 0;
    };
    memcpy(data, &client_data[port][reg], len);
    return len; // 
};