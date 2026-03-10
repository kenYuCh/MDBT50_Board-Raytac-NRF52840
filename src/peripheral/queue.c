#include "queue.h"

K_FIFO_DEFINE(i2c_fifo);


void queue_init(queue_t *q, queue_item_t *pool_array, uint16_t pool_size) {
    q->pool = pool_array;
    q->pool_size = pool_size;
    k_fifo_init(&q->data_fifo);
    k_fifo_init(&q->free_fifo);
    /* 將所有 item 放到 free pool */
    for (int i = 0; i < pool_size; i++) {
        k_fifo_put(&q->free_fifo, &pool_array[i]);
    };
}

queue_item_t *queue_alloc(queue_t *q) {
    return k_fifo_get(&q->free_fifo, K_NO_WAIT);
}


void queue_put(queue_t *q, queue_item_t *item) {
    k_fifo_put(&q->data_fifo, item);
}

queue_item_t *queue_get(queue_t *q, k_timeout_t timeout) {
    return k_fifo_get(&q->data_fifo, timeout);
}

void queue_free(queue_t *q, queue_item_t *item) {
    /* 重新放回 pool */
    k_fifo_put(&q->free_fifo, item);
}
