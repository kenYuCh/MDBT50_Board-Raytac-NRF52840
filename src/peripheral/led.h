#ifndef LED_H
#define LED_H

#include "gpio.h"


int led_init();

int led_1_toggle();
int led_1_set(int state);

int led_2_toggle();
int led_2_set(int state);

void led_1_blinky();
void led_2_blinky();

#endif