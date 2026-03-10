#include "led.h"

#define LED0_NODE DT_ALIAS(led0)
#define LED0_NODE_2 DT_ALIAS(led1)

static const struct gpio_dt_spec led_1 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led_2 = GPIO_DT_SPEC_GET(LED0_NODE_2, gpios);
static const struct gpio_dt_spec leds[] = { led_1, led_2 };

#define LED_COUNT ARRAY_SIZE(leds)


int led_init(void) {
    int ret;
    for (size_t i = 0; i < LED_COUNT; i++) {
        const struct gpio_dt_spec led = leds[i];
		ret = gpio_init(led, GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			printk("Error %d: failed to configure LED%zu\n", ret, i);
			return ret;
		}
    };
	printk("[LED] Init OK\n");
    return 0;
};


static int led_toggle(const struct gpio_dt_spec led) {
	return gpio_toggle(led);
};
int led_1_toggle() {
	return led_toggle(led_1);
};
int led_2_toggle() {
	return led_toggle(led_2);
};





static int led_set_state(const struct gpio_dt_spec led, int state) {
	return gpio_set(led, state);
};
int led_1_set(int state) {
	return led_set_state(led_1, state);
};
int led_2_set(int state) {
	return led_set_state(led_2, state);
};


void led_1_blinky() {
	led_1_set(1);
	k_msleep(100);
	led_1_set(0);
};

void led_2_blinky() {
	led_2_set(1);
	k_msleep(100);
	led_2_set(0);
};
