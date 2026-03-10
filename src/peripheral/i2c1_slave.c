#include "i2c1_slave.h"

/* ---------- TWIM Instance ---------- */
static const nrfx_twis_t twis = NRFX_TWIS_INSTANCE(NRFX_TWIS0_INST_IDX);

/* ---------- Queue ---------- */
static queue_item_t rx_pool[TWIS_RX_POOL_SIZE];
static queue_t twis_queue;

/* Thread Task Create */
K_THREAD_STACK_DEFINE(consumer_stack, TWIS_CONSUMER_STACK);
struct k_thread consumer_thread_data;

/* TWIS RX buffer：使用queue item的data */
static void twis_evt_handler(nrfx_twis_evt_t const *p_event) {
    switch (p_event->type) {
        case NRFX_TWIS_EVT_READ_REQ:
            /* Master wants to read —這裡給tx buffer */
            static uint8_t tx_buf[] = "Hello from TWIS1";
            nrfx_twis_tx_prepare(&twis, tx_buf, sizeof(tx_buf) - 1);
            break;

        case NRFX_TWIS_EVT_WRITE_REQ:
            /* Master wants to write —分配queue item當RX buffer */
            {
                queue_item_t *item = queue_alloc(&twis_queue);
                if (item) {
                    nrfx_twis_rx_prepare(&twis, item->data, TWIS_RX_BUF_SIZE);
                    item->len = 0; /* 初始化 */
                } else {
                    static uint8_t dummy[8];
                    nrfx_twis_rx_prepare(&twis, dummy, sizeof(dummy));
                }
            }
            break;

        case NRFX_TWIS_EVT_WRITE_DONE:
            /* Master 完成寫入 */
            {
                /* TWIS硬體將資料寫到先前分配的 buffer（head item） */
                queue_item_t *item = queue_alloc(&twis_queue);
                if (item) {
                    item->len = p_event->data.rx_amount; /* 實際收到長度 */
                    queue_put(&twis_queue, item);       /* 放入data queue給消費者 */
                } else {
                    printk("[%s] TWIS1: RX queue full\n",I2C_SLAVE_TAG);
                }
            }
            break;

        default:
            break;
    };
};


void twis_consumer_thread(void *arg1, void *arg2, void *arg3) {
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);
    while (1) {
        queue_item_t *item = queue_get(&twis_queue, K_FOREVER);
        if (item) {
            printk("[%s] TWIS1 RX len=%d: ", I2C_SLAVE_TAG, item->len);
            for (int i = 0; i < item->len; i++) {
                printk("%02x ", item->data[i]);
            }
            printk("\n");
            /* Release buffer */
            queue_free(&twis_queue, item);
        }
    }
}

/* ---------- TWIS Init ---------- */
void twis_init(void) {
    nrfx_twis_config_t twis_config = NRFX_TWIS_DEFAULT_CONFIG(
        TWIS_SLAVE_SDA_PIN, /* SDA */
        TWIS_SLAVE_SCL_PIN, /* SCL */
        TWIS_SLAVE_ADDR     /* Address */
    );      
                                               
    nrfx_err_t err = nrfx_twis_init(&twis, &twis_config, twis_evt_handler);
    if (err != NRFX_SUCCESS) {
        printk("[%s] TWIS init failed: %d\n", I2C_SLAVE_TAG, err);
        return;
    };

    nrfx_twis_enable(&twis);
    printk("[%s] TWIS1 enabled.\n", I2C_SLAVE_TAG);
        
    /* Init queue */
    queue_init(&twis_queue, rx_pool, TWIS_RX_POOL_SIZE);

    /* Create consumer thread */
    k_thread_create(&consumer_thread_data, consumer_stack,
                    K_THREAD_STACK_SIZEOF(consumer_stack),
                    twis_consumer_thread,
                    NULL, NULL, NULL,
                    TWIS_CONSUMER_PRIORITY, 0, K_NO_WAIT);
    printk("[%s] TWIS Thread Running.\n", I2C_SLAVE_TAG);
}




