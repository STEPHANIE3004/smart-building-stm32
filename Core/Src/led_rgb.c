#include "led_rgb.h"

void LED_RGB_Init(void)
{
    GPIOA->MODER &= ~((3 << 0) | (3 << 2) | (3 << 30));
    GPIOA->MODER |=  ((1 << 0) | (1 << 2) | (1 << 30));
    LED_RGB_SetColor(0, 0, 0);
}

void LED_RGB_SetColor(uint8_t r, uint8_t g, uint8_t b)
{
    /* Eteindre toutes les LEDs */
    GPIOA->BSRR = (1 << 16) | (1 << 17) | (1 << 31);
    /* Allumer selon parametres */
    if (r) GPIOA->BSRR = (1 << 0);
    if (g) GPIOA->BSRR = (1 << 1);
    if (b) GPIOA->BSRR = (1 << 15);
}
