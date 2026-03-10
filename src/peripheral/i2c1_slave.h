#ifndef I2C1_SLAVE_H
#define I2C1_SLAVE_H

#include <zephyr/devicetree.h>
#include <zephyr/device.h>
#include <stdint.h>
#include <queue.h>
#include <nrfx.h>
#include <nrfx_twis.h>
#include <nrfx_gpiote.h>

#define I2C_SLAVE_TAG "I2C_SLAVE"



#define TWIS_SLAVE_ADDR  0x61
#define TWIS_SLAVE_SDA_PIN NRF_GPIO_PIN_MAP(0, 31)
#define TWIS_SLAVE_SCL_PIN NRF_GPIO_PIN_MAP(0, 29)

/* ---------- TWIM Instance ---------- */
#define NRFX_TWIS0_INST_IDX 0

/* ---------- Queue (FIFO) ---------- */
#define TWIS_RX_BUF_SIZE 64
#define TWIS_RX_POOL_SIZE 16

/* ---------- Consumer Thread ---------- */
#define TWIS_CONSUMER_STACK 1024
#define TWIS_CONSUMER_PRIORITY 5


void twis_init(void);


#endif







// #define I2C_SLAVE_NODE DT_NODELABEL(i2c1)