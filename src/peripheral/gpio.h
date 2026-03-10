#ifndef GPIO_H
#define GPIO_H

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

int gpio_init(const struct gpio_dt_spec led, gpio_flags_t gpio_flag);
int gpio_toggle(const struct gpio_dt_spec led);
int gpio_set(const struct gpio_dt_spec led, int state);


#endif