#include "gpio.h"

int gpio_init(const struct gpio_dt_spec led, gpio_flags_t gpio_flag) {
	int ret;
	if (!gpio_is_ready_dt(&led)) {
		printk("[GPIO] Fail Ready: %d", ret);
		return 1;
	};
	ret = gpio_pin_configure_dt(&led, gpio_flag);
	if (ret < 0) {
		printk("[GPIO] Fail Init: %d", ret);
		return 1;
	}
	return 0;
};

int gpio_toggle(const struct gpio_dt_spec led) {
	int ret;
	ret = gpio_pin_toggle_dt(&led);
	if (ret < 0) {
		printk("[GPIO] Fail Toggle: %d", ret);
		return 1;
	};
	return 0;
};

/* 0:OFF, 1:ON */
int gpio_set(const struct gpio_dt_spec led, int state) {
	if (!led.port) {
		printk("[GPIO] Fail SetState: %d", state);
		return 1;
	};
	return gpio_pin_set_dt(&led, state);
};