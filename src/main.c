/*
	Writer: Kenn
	Email: yuxainzh@gmail.com
	Description: BLE VENDOR MODEL (CLIENT/SERVER), Custom Data Structure.
*/

#include <stdio.h>
#include <zephyr/kernel.h>
#include "peripheral/led.h"
#include "threads/gn_threads.h"
#include "bluetooth/models/mesh_sensor_model.h"
#include "uart1.h"
#include "i2c1_slave.h"
#include "i2c1_master.h"
#include "configuration.h"
#include "bluetooth/models/mesh_vendor_model_srv.h"
#include "bluetooth/models/mesh_vendor_model_cli.h"
#include "bluetooth/model_server_data.h"
#include "bluetooth/settings_storage.h"
#include "peripheral/spi2.h"

#define DATA_LEN 4
#define SPI_SLAVE_NODE DT_NODELABEL(spi2)

struct spi_config spi_slave_cfg = {
    .frequency = 8000000U,
    .operation = SPI_OP_MODE_SLAVE | SPI_WORD_SET(8) | 
                 SPI_TRANSFER_MSB,
    .slave = 0,
};


int main(void) {
	int ret;
	/* ========= LED Init ========= */
	ret = led_init();

	// /* ========= BLE Init ========= */
	// #if CONFIG_MODE_BLE == BLE_MODE_CLIENT
	// ret = bt_enable(bt_ready_by_vendor_cli);
	// #elif CONFIG_MODE_BLE ==  BLE_MODE_SERVER
	// ret = bt_enable(bt_ready_by_vendor_srv);
	// #endif
	// if (ret) printk("Bluetooth init failed (err %d)\n", ret);


	// /* ========= I2C Init ========= */
	// #if CONFIG_MODE_I2C == I2C_SLAVE
	// twis_init();
	// #elif CONFIG_MODE_I2C ==  I2C_MASTER
	// twim_init();
	// #endif

	// /* ========= UART1 Init ========= */
	// #if CONFIG_UART1_ENABLE == ON
	// uart1_init();
	// #endif

	/* ========= Threads ========= */
	// build_threads();
	/* ========= ADC Init ========= */

	/* ========= PWM Init ========= */

	/* ========= SETTING Init ========= */
	
    // spi2_slave_init();

	const struct device *spi_dev = DEVICE_DT_GET(SPI_SLAVE_NODE);

    if (!device_is_ready(spi_dev)) {
        printk("SPI slave device not ready!\n");
        return -1;
    };

	static uint8_t tx_data[4] __aligned(4) = {0x11, 0x22, 0x33, 0x44};
	static uint8_t rx_data[4] __aligned(4);


    printk("SPI Slave Ready, waiting for Master...\n");

	while (1) {
		memset(rx_data, 0, DATA_LEN);
		struct spi_buf tx_buf = { .buf = tx_data, .len = DATA_LEN };
		struct spi_buf rx_buf = { .buf = rx_data, .len = DATA_LEN };
		struct spi_buf_set tx_bufs = { .buffers = &tx_buf, .count = 1 };
		struct spi_buf_set rx_bufs = { .buffers = &rx_buf, .count = 1 };
		int ret = spi_transceive(spi_dev, &spi_slave_cfg, &tx_bufs, &rx_bufs);	
        if (ret == 0) {

        } else {
            printk("SPI transceive error: %d\n", ret);
			printk("Received from ESP32: %02X %02X %02X %02X\n", 
                   rx_data[0], rx_data[1], rx_data[2], rx_data[3]);
			k_busy_wait(100);
        };
		
		printk("Main loop running...\n");
	};

	return 0;
}






























/*

TTL 是跳點傳輸的「生命值」，每轉送一跳就減 1。
當 TTL 變成 0 時，封包不再被轉送。


Client 要發布一個 Vendor message。
	Network Transmit Count = 2
	Network Transmit Interval = 20 ms
	→ 第一次發送封包
	→ 等 20ms
	→ 第二次再發送
	→ 等 20ms
	→ 第三次再發送




// led_1_toggle();
// led_2_toggle();
// gpio_pin_toggle(gpio0, 29);
// gpio_pin_set(gpio0, GPIO_1, 0);
// k_msleep(SLEEP_TIME_MS);
// gpio_pin_set(gpio0, GPIO_1, 1);
*/