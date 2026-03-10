#ifndef MODEL_CLIENT_DATA_H
#define MODEL_CLIENT_DATA_H

#include <zephyr/kernel.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../configuration.h"



void cli_write_byte(uint8_t port, uint8_t reg, uint8_t data);
uint8_t cli_read_byte(uint8_t port, uint8_t reg);
void cli_write_bytes(uint8_t port, uint8_t reg, uint8_t *data, uint8_t len);
uint8_t cli_read_bytes(uint8_t port, uint8_t reg, uint8_t *data, uint8_t len);




#endif