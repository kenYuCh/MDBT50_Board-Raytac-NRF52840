#ifndef I2C1_MASTER_H
#define I2C1_MASTER_H

#include <zephyr/devicetree.h>
#include <zephyr/device.h>
#include <stdint.h>
#include <queue.h>
#include <nrfx.h>
#include <nrfx_twim.h>
#include <nrfx_gpiote.h>

#define I2C_MASTER_TAG "I2C_MASTER"



#define TWIM_SDA_PIN NRF_GPIO_PIN_MAP(0, 31)
#define TWIM_SCL_PIN NRF_GPIO_PIN_MAP(0, 29)

/* ---------- TWIM Instance ---------- */
#define NRFX_TWIM1_INST_IDX 1

/* ---------- Queue (FIFO)---------- */
#define TWIM_RX_BUF_SIZE 64
#define TWIM_RX_POOL_SIZE 16

/* ---------- Consumer Thread ---------- */
#define TWIM_CONSUMER_STACK 1024
#define TWIM_CONSUMER_PRIORITY 5


void twim_init(void);









// #define I2C_MASTER_NODE DT_NODELABEL(i2c1)
// #define I2C_MASTER_DEV DEVICE_DT_GET(I2C_MASTER_NODE)


















#endif