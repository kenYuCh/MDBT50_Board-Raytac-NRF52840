#ifndef MODEL_SERVER_DATA_H
#define MODEL_SERVER_DATA_H

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <zephyr/kernel.h>
#include "model_server_data.h"
#define MODEL_SERVER_OP_TAG "SRV_OP"

#define MAX_SERVER_BYTES 128



void srv_data_init(void);
bool srv_write_byte(uint8_t start_reg, uint8_t value);
bool srv_write_bytes(uint8_t start_reg, const uint8_t *src, uint16_t len);
bool srv_read_byte(uint8_t start_reg, uint8_t *out);
bool srv_read_bytes(uint8_t start_reg, uint8_t *dst, uint16_t len);














#endif