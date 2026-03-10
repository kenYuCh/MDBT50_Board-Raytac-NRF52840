#ifndef CONFIGURATION_H
#define CONFIGURATION_H
/* ======================== Typedef Enum ======================== */
typedef enum { MODE_OFF = 0, MODE_ON = 1, MODE_NONE = -1 } MDOE_t;
typedef enum {MON, TUE, WED, THU, FRI, SAT, SUN, DAY_NONE = -1} Day;
/* ========================== Define ========================== */
/* Define: Device Mode */
#define DEVICE_SENSOR 0
#define DEVICE_SWITCH 1
/* Define: I2C Mode */
#define I2C_SLAVE 0
#define I2C_MASTER 1
/* Define: BLE Mode */
#define BLE_MODE_CLIENT 0 // For Client, Recv
#define BLE_MODE_SERVER 1 // For Sensor, Send
/* Define: OFF/ON */
#define OFF 0
#define ON 1


/* ======================== Config Params ======================== */
/* Device Mode: SENSOR, SWITCH  */
#define CONFIG_MODE_DEVICE DEVICE_SENSOR

/* I2C Mode: I2C_SLAVE, I2C_MASTER */
#define CONFIG_MODE_I2C I2C_SLAVE

/* UART_1 Enable: OFF, ON */
#define CONFIG_UART1_ENABLE ON

/* BLE Mode: CLIENT, SERVER  */
#define CONFIG_MODE_BLE BLE_MODE_CLIENT

/* MAIN LOOP SLEEP TIME_MS  */
#define MAIN_TASK_SLEEP_TIME_MS 3000


#define MAX_PORTS 32




#define TEST_SPI_FUNC 1






















#endif