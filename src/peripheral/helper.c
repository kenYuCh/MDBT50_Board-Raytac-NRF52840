#include "helper.h"


void dump_buffer(const void *buffer, size_t size) {
    const uint8_t *p = (const uint8_t *)buffer;
    size_t i, j;
    printf("Dump Buffer\n");
    for (i = 0; i < size; i += 16) {
        printf("%08x:", (unsigned int)i);
        for (j = 0; j < 16; j++) {
            if (i + j < size) {
                printf(" %02x", p[i + j]);
            } else {
                printf("   ");
            }
        }
        printf("  ");
        for (j = 0; j < 16; j++) {
            if (i + j < size) {
                printf("%c", isprint(p[i + j]) ? p[i + j] : '.');
            }
        }
        printf("\n");
    }
};


#include <zephyr/random/random.h>

void generate_random_64bytes(uint8_t* buffer, size_t len) {
    int err = sys_csrand_get(buffer, len);
    if (err) {
        printk("sys_csrand_get failed: %d\n", err);
        return;
    };
};



// https://crccalc.com/?crc=0002040E0A0F0A&method=CRC-16/MODBUS&datatype=hex&outtype=hex
// CRC-16/MODBUS-MODBUS
uint16_t calculate_crc16(const uint8_t *buf, size_t len) {
    uint16_t crc = 0xFFFF; // 初始值為 0xFFFF
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)buf[i]; // 將數據位元組與 CRC 異或
        for (int j = 0; j < 8; j++) {
            if (crc & 0x0001) { // 檢查最低位
                crc >>= 1;      // 右移一位
                crc ^= CRC16_POLY; // 與多項式異或
            } else {
                crc >>= 1;      // 僅右移
            };
        };
    };
    return crc;
}

