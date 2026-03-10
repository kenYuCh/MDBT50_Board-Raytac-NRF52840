#include "i2c1_master.h"

/* ---------- TWIM Instance ---------- */
static const nrfx_twim_t twim = NRFX_TWIM_INSTANCE(NRFX_TWIM1_INST_IDX);

/* ---------- Queue ---------- */
static queue_item_t rx_pool[TWIM_RX_POOL_SIZE];
static queue_t i2c_queue;

/* ---------- Consumer Thread ---------- */
K_THREAD_STACK_DEFINE(twim_consumer_stack, TWIM_CONSUMER_STACK);
struct k_thread twim_consumer_thread_data;

/* ---------- TWIM Event Handler ---------- */
static void twim_evt_handler(nrfx_twim_evt_t const *p_event, void *p_context) {
    ARG_UNUSED(p_context);
    switch (p_event->type) {
        case NRFX_TWIM_EVT_DONE:
            if (p_event->xfer_desc.type == NRFX_TWIM_XFER_RX) {
                /* RX DMA完成 */
                queue_item_t *item = queue_alloc(&i2c_queue);
                if (item) {
                    item->len = p_event->xfer_desc.primary_length;  // 實際接收長度
                    memcpy(item->data, p_event->xfer_desc.p_primary_buf, item->len);
                    queue_put(&i2c_queue, item);
                } else {
                    printk("[%s] Queue full!\n", I2C_MASTER_TAG);
                };
            };
            break;
        case NRFX_TWIM_EVT_ADDRESS_NACK:
        case NRFX_TWIM_EVT_DATA_NACK:
        case NRFX_TWIM_EVT_BUS_ERROR:
            printk("[%s] Error: %d\n", I2C_MASTER_TAG, p_event->type);
            break;

        default:
            break;
    }
}


void twim_consumer_thread(void *arg1, void *arg2, void *arg3) {
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
    while (1) {
        queue_item_t *item = queue_get(&i2c_queue, K_FOREVER);
        if (item) {
            printk("[%s] TWIM1 RX len=%d: ", I2C_MASTER_TAG, item->len);
            for (int i = 0; i < item->len; i++) {
                printk("%02x ", item->data[i]);
            };
            printk("\n");
            /* Release buffer */
            queue_free(&i2c_queue, item);
        };
    };
};


/* ---------- TWIM Init ---------- */
void twim_init(void) {
    nrfx_twim_config_t twim_config = NRFX_TWIM_DEFAULT_CONFIG(
        TWIM_SDA_PIN,  /* SDA */
        TWIM_SCL_PIN   /* SCL */
    );

    nrfx_err_t err = nrfx_twim_init(&twim, &twim_config, twim_evt_handler, NULL);
    if (err != NRFX_SUCCESS) {
        printk("[%s] TWIM init failed: %d\n", I2C_MASTER_TAG, err);
        return;
    };
    
    nrfx_twim_enable(&twim);
    printk("[%s] TWIM1 enabled.\n", I2C_MASTER_TAG);

    /* Init queue */
    queue_init(&i2c_queue, rx_pool, TWIM_RX_POOL_SIZE);

    /* Create consumer thread */
    k_thread_create(&twim_consumer_thread_data, twim_consumer_stack,
                    K_THREAD_STACK_SIZEOF(twim_consumer_stack),
                    twim_consumer_thread,
                    NULL, NULL, NULL,
                    TWIM_CONSUMER_PRIORITY, 0, K_NO_WAIT);
    printk("[%s] TWIM Thread Running.\n", I2C_MASTER_TAG);
}