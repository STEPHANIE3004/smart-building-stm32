#include "buzzer.h"

static void delay_ms_buz(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

void Buzzer_Init(void)
{
    GPIOB->MODER &= ~(3 << 4);
    GPIOB->MODER |=  (1 << 4);
    GPIOB->BSRR = (1 << 18);
}

void Buzzer_Bip(uint16_t duration_ms)
{
    GPIOB->BSRR = (1 << 2);
    delay_ms_buz(duration_ms);
    GPIOB->BSRR = (1 << 18);
}
