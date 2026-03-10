#ifndef QUEUE_H
#define QUEUE_H


#include <stdint.h>
#include <zephyr/kernel.h>

#define I2C_QUEUE_SIZE 8
#define I2C_BUF_SIZE   64

typedef struct {
    uint8_t data[I2C_BUF_SIZE];
    size_t  len;
} i2c_packet_t;

typedef struct {
    void *fifo_reserved; // 必須要有，k_fifo 自動使用
    uint8_t len;
    uint8_t data[64];    // 依需要修改
} queue_item_t;

typedef struct {
    struct k_fifo data_fifo;     // 資料 FIFO
    struct k_fifo free_fifo;     // 空間 pool
    queue_item_t *pool;          // 指向靜態 pool
    uint16_t pool_size;          // pool 大小
} queue_t;

/* 建立 queue（需提前提供 pool array） */
void queue_init(queue_t *q, queue_item_t *pool_array, uint16_t pool_size);

/* 從 pool 取得空 item */
queue_item_t *queue_alloc(queue_t *q);

/* 把填好的 item 放進 FIFO */
void queue_put(queue_t *q, queue_item_t *item);

/* 從 FIFO 拿出 item */
queue_item_t *queue_get(queue_t *q, k_timeout_t timeout);

/* 用完 item 之後放回 free pool */
void queue_free(queue_t *q, queue_item_t *item);

extern struct k_fifo i2c_fifo;

















#endif