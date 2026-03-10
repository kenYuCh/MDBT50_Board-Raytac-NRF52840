#ifndef SPI2_H
#define SPI2_H

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/spi.h>
#include <string.h>
#include <stdint.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/printk.h>

#define SPI2_SLAVE_RX_SIZE 16
#define SPI2_SLAVE_TX_SIZE 16

typedef struct {
    const struct device *dev;
    struct spi_config cfg;
    uint8_t tx_buf[SPI2_SLAVE_TX_SIZE];
    uint8_t rx_buf[SPI2_SLAVE_RX_SIZE];
} spi2_slave_t;


// int spi2_slave_init(spi2_slave_t *spi_slave, const char *dev_name, uint8_t slave_id);
// int spi2_slave_transceive(spi2_slave_t *spi_slave,
//                           const uint8_t *tx_data, size_t tx_len,
//                           uint8_t *rx_data, size_t rx_len);
int spi2_slave_init(void);
void spi2_send();

#endif