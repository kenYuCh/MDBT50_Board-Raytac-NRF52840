#ifndef HELPER_H
#define HELPER_H

#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include "uart1.h"

#define CRC16_POLY 0xA001
#define CRC16_MCRF4XX_POLY 0x1021
#define CRC16_XOROUT_VALUE 0xFFFF

void dump_buffer(const void *buffer, size_t size);
void generate_random_64bytes(uint8_t* buffer, size_t len);
uint16_t calculate_crc16(const uint8_t *buf, size_t len) ;


#endif