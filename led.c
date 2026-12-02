
#include <stdint.h>
#include "led.h"

#define RCC_APB2ENR  ((volatile uint32_t *)0x40021018)
#define GPIOC_CRH    ((volatile uint32_t *)0x40011004)
#define GPIOC_ODR    ((volatile uint32_t *)0x4001100C)

void delay(uint32_t count)
{
    for (volatile uint32_t i = 0; i < count; i++)
    {
        __asm volatile ("nop");
    }
}

void led_init_all(void)
{
    // Enable GPIOC clock
    *RCC_APB2ENR |= (1U << 4);

    // Configure PC13 as output push-pull, 2 MHz
    *GPIOC_CRH &= ~(0xFU << 20);
    *GPIOC_CRH |=  (0x2U << 20);

    // Initially turn OFF LED (active LOW)
    led_off(LED_PIN);
}

void led_on(uint8_t led_no)
{
    // Active LOW: reset PC13 to turn LED ON
    *GPIOC_ODR &= ~(1U << led_no);
}

void led_off(uint8_t led_no)
{
    // Set PC13 HIGH to turn LED OFF
    *GPIOC_ODR |= (1U << led_no);
}
