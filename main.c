
#include "led.h"

int main(void)
{
    led_init_all();

    while (1)
    {
        led_on(LED_PIN);
        delay(1000000);

        led_off(LED_PIN);
        delay(1000000);
    }
}

