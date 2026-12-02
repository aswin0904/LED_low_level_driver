
#ifndef LED_H
#define LED_H

#include <stdint.h>

#define LED_PIN 13

void delay(uint32_t count);
void led_init_all(void);
void led_on(uint8_t led_no);
void led_off(uint8_t led_no);

#endif
