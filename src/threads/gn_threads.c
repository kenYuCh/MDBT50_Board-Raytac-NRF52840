#include "gn_threads.h"

// Thread Task
K_THREAD_STACK_DEFINE(led0_stack, 512);
struct k_thread led0_thread_data;

K_THREAD_STACK_DEFINE(led1_stack, 512);
struct k_thread led1_thread_data;

K_THREAD_STACK_DEFINE(task1_stack, 1024);
struct k_thread task1_thread;

void led0_thread_test() {
    // gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE);
    while (1) {
        // gpio_pin_toggle_dt(&led0);
        k_msleep(500); // 500ms
    }
};

void print_task() {

    while (1) {
        for(uint8_t client=0; client<2; client++) {
            printk("======== Client ID :%u========\n", client);
            uint8_t data[64];
            cli_read_bytes(client, 0x00, data, 64);
            dump_buffer(data, 64);
        };
        k_msleep(2000); // 500ms
    };
};

void build_threads() {
    k_thread_create(&led0_thread_data, led0_stack,
                    K_THREAD_STACK_SIZEOF(led0_stack),
                    led0_thread_test, NULL, NULL, NULL,
                    5, 0, K_NO_WAIT);
    #if CONFIG_MODE_BLE == BLE_MODE_CLIENT
    k_thread_create(&task1_thread, task1_stack,
                    K_THREAD_STACK_SIZEOF(task1_stack),
                    print_task, NULL, NULL, NULL,
                    5, 0, K_NO_WAIT);
    #elif CONFIG_MODE_BLE ==  BLE_MODE_SERVER
    #endif
};











































































































































