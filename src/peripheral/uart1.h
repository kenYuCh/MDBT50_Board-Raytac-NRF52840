#ifndef UART1_H
#define UART1_H

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include "../configuration.h"
#include "mesh_vendor_common.h"
#include "mesh_vendor_model_cli.h"
#include "mesh_vendor_model_srv.h"


#define UART1_TAG "UART_1"

#define UART_NODE DT_NODELABEL(uart1)

#define UART1_STACK_SIZE 2048
#define UART1_PRIORITY   5

#define RX_BUFFER_LEN 128
#define TX_BUFFER_LEN 128

#define MAX_BUFFER_LEN 256


typedef struct __attribute__((packed)) uart_msg {
    uint8_t client;     // 1 byte
    uint8_t op;         // 1 byte (GET-0, SET-1)
    uint8_t start_reg;  // 1 byte
    uint16_t data_len;  // 2 bytes (注意：需要處理大小端序)
    uint8_t data[64]; // 26 bytes
    uint16_t crc16;     // 2 bytes (注意：需要處理大小端序)
} UART_MSG_t;

typedef enum {
    OPCODE_SET = 1, // 設置數據
    OPCODE_GET = 2, // 獲取數據
} OpCode_t;

#define PROTOCOL_MAX_LEN sizeof(UART_MSG_t) 
#define PROTOCOL_FRAME_LEN      32  // 完整封包的長度

#define OFFSET_CLIENT_ID    0
#define OFFSET_OPCODE       1
#define OFFSET_START_BYTE   2
#define OFFSET_DATA_LEN     3
#define OFFSET_DATA_ARRAY   4

#define OFFSET_MIN_DATA_LEN 6 // cmd+payload+crc16
// CRC 的起始位置 (data_array 結束後)
#define OFFSET_CRC_H(data_len) (OFFSET_DATA_ARRAY + (data_len)) 
#define OFFSET_CRC_L(data_len) (OFFSET_CRC_H(data_len) + 1)




void uart1_init(void);
bool uart1_send(uint8_t *payload, uint16_t payload_len);
bool uart1_send_v2(UART_MSG_t *payload);


int uart_parse_packet(const uint8_t *buf, uint16_t len, UART_MSG_t *out);
int uart_build_packet(uint8_t *out, uint16_t *out_len, const UART_MSG_t *msg);






#endif