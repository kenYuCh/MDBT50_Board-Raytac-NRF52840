#include "spi2.h"
#include <zephyr/drivers/spi.h>
// #define DATA_LEN 4
// #define SPI_SLAVE_NODE DT_NODELABEL(spi2) // 確保你的 dts 中有這個 label

// static struct device *spi_dev = DEVICE_DT_GET(SPI_SLAVE_NODE);

// struct spi_config spi_slave_cfg = {
//     .frequency = 1000000U,
//     .operation = SPI_OP_MODE_SLAVE | SPI_WORD_SET(8) | 
//                  SPI_TRANSFER_MSB | SPI_MODE_CPOL | SPI_MODE_CPHA,
//     .slave = 0,
// };

int spi2_slave_init(void) {
    // if (!device_is_ready(spi_dev)) {
    //     printk("SPI slave device not ready!\n");
    //     return -1;
    // };
    // printk("SPI slave device ok!\n");
    // printk("SPI Slave Ready, waiting for Master...\n");
    return 0;
};



void spi2_send() {
    // static uint8_t tx_data[DATA_LEN] = {0x11, 0x22, 0x33, 0x44};
    // static uint8_t rx_data[DATA_LEN];
    // struct spi_buf tx_buf = { .buf = tx_data, .len = DATA_LEN };
    // struct spi_buf rx_buf = { .buf = rx_data, .len = DATA_LEN };
    // struct spi_buf_set tx_bufs = { .buffers = &tx_buf, .count = 1 };
    // struct spi_buf_set rx_bufs = { .buffers = &rx_buf, .count = 1 };
    // int ret = spi_transceive(spi_dev, &spi_slave_cfg, &tx_bufs, &rx_bufs);
    // if (ret == 0) {
    //     printk("Received from ESP32: %02X %02X %02X %02X\n", 
    //             rx_data[0], rx_data[1], rx_data[2], rx_data[3]);
    //     tx_data[0]++; 
    // } else {
    //     printk("SPI transceive error: %d\n", ret);
    // };
};

