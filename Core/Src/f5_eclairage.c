#include "f5_eclairage.h"

/* ============================================================
 * F5 — Eclairage Adaptatif selon Luminosite
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Frank-Morel SOUMELONG
 *
 * BRANCHEMENTS :
 *   LDR partagee F4 → PA0 (ADC canal 0)
 *   LED RGB D3      → PA5=R, PA6=G, PA7=B
 * ============================================================ */

#define LUX_NUIT        1365
#define LUX_CREPUSCULE  2730

/* LED RGB D3 — PA5=R, PA6=G, PA7=B */
#define LED3_R_ON()   (GPIOA->BSRR = (1 << 5))
#define LED3_R_OFF()  (GPIOA->BSRR = (1 << 21))
#define LED3_G_ON()   (GPIOA->BSRR = (1 << 6))
#define LED3_G_OFF()  (GPIOA->BSRR = (1 << 22))
#define LED3_B_ON()   (GPIOA->BSRR = (1 << 7))
#define LED3_B_OFF()  (GPIOA->BSRR = (1 << 23))

static void F5_GPIO_Init(void);
static uint16_t F5_ADC_Lire(void);
static void F5_LED_Blanc_Chaud(void);
static void F5_LED_Bleu_Nuit(void);
static void F5_LED_Eteindre(void);
static void delay_ms_f5(uint32_t ms);

static void delay_ms_f5(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void F5_GPIO_Init(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

    /* PA5 = LED Rouge */
    GPIOA->MODER &= ~(3 << 10);
    GPIOA->MODER |=  (1 << 10);
    GPIOA->OTYPER &= ~(1 << 5);

    /* PA6 = LED Verte */
    GPIOA->MODER &= ~(3 << 12);
    GPIOA->MODER |=  (1 << 12);
    GPIOA->OTYPER &= ~(1 << 6);

    /* PA7 = LED Bleue */
    GPIOA->MODER &= ~(3 << 14);
    GPIOA->MODER |=  (1 << 14);
    GPIOA->OTYPER &= ~(1 << 7);

    F5_LED_Eteindre();
}

static uint16_t F5_ADC_Lire(void)
{
    /* ADC deja initialise par F4 */
    ADC1->CHSELR = ADC_CHSELR_CHSEL0;
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC));
    return (uint16_t)(ADC1->DR);
}

static void F5_LED_Blanc_Chaud(void)
{
    LED3_R_ON(); LED3_G_ON(); LED3_B_OFF();
}

static void F5_LED_Bleu_Nuit(void)
{
    LED3_R_OFF(); LED3_G_OFF(); LED3_B_ON();
}

static void F5_LED_Eteindre(void)
{
    LED3_R_OFF(); LED3_G_OFF(); LED3_B_OFF();
}

void F5_Init(void)
{
    F5_GPIO_Init();
}

void F5_Loop(void)
{
    uint16_t lux = F5_ADC_Lire();

    if (lux < LUX_NUIT)
        F5_LED_Blanc_Chaud();
    else if (lux < LUX_CREPUSCULE)
        F5_LED_Bleu_Nuit();
    else
        F5_LED_Eteindre();

    delay_ms_f5(300);
}
