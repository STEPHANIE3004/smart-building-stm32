#include "f2_thermostat.h"

#define TEMP_FROID   18
#define TEMP_CHAUD   28

/* LED RGB D2 — PC10=R, PC11=G, PC12=B */
#define LED2_R_ON()   (GPIOC->BSRR = (1 << 10))
#define LED2_R_OFF()  (GPIOC->BSRR = (1 << 26))
#define LED2_G_ON()   (GPIOC->BSRR = (1 << 11))
#define LED2_G_OFF()  (GPIOC->BSRR = (1 << 27))
#define LED2_B_ON()   (GPIOC->BSRR = (1 << 12))
#define LED2_B_OFF()  (GPIOC->BSRR = (1 << 28))

static LCD_Obj_Typedef myLcd_F2;

static void F2_GPIO_Init(void);
static void F2_ADC_Init(void);
static uint16_t F2_ADC_Lire(void);
static void F2_LED_Verte(void);
static void F2_LED_Rouge(void);
static void F2_LED_Bleue(void);
static void F2_LED_Eteindre(void);
static void delay_ms_f2(uint32_t ms);

static void delay_ms_f2(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void F2_GPIO_Init(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOCEN;

    /* PC10 = LED Rouge */
    GPIOC->MODER &= ~(3 << 20);
    GPIOC->MODER |=  (1 << 20);
    GPIOC->OTYPER &= ~(1 << 10);

    /* PC11 = LED Verte */
    GPIOC->MODER &= ~(3 << 22);
    GPIOC->MODER |=  (1 << 22);
    GPIOC->OTYPER &= ~(1 << 11);

    /* PC12 = LED Bleue */
    GPIOC->MODER &= ~(3 << 24);
    GPIOC->MODER |=  (1 << 24);
    GPIOC->OTYPER &= ~(1 << 12);

    F2_LED_Eteindre();
}

static void F2_ADC_Init(void)
{
    RCC->IOPENR  |= RCC_IOPENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN;

    /* PA4 en mode analogique */
    GPIOA->MODER |= (3 << 8);

    ADC1->CR &= ~ADC_CR_ADEN;
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);
    ADC1->CFGR1 &= ~ADC_CFGR1_RES;
    ADC1->CHSELR = ADC_CHSELR_CHSEL4;
    ADC1->SMPR |= ADC_SMPR_SMP;
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
}

static uint16_t F2_ADC_Lire(void)
{
    ADC1->CHSELR = ADC_CHSELR_CHSEL4;
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC));
    return (uint16_t)(ADC1->DR);
}

static void F2_LED_Verte(void)    { LED2_R_OFF(); LED2_G_ON();  LED2_B_OFF(); }
static void F2_LED_Rouge(void)    { LED2_R_ON();  LED2_G_OFF(); LED2_B_OFF(); }
static void F2_LED_Bleue(void)    { LED2_R_OFF(); LED2_G_OFF(); LED2_B_ON();  }
static void F2_LED_Eteindre(void) { LED2_R_OFF(); LED2_G_OFF(); LED2_B_OFF(); }

void F2_Init(void)
{
    F2_GPIO_Init();
    F2_ADC_Init();

    myLcd_F2.portRS   = GPIOB; myLcd_F2.pinRS    = 0;
    myLcd_F2.portEN   = GPIOB; myLcd_F2.pinEN    = 1;
    myLcd_F2.portData = GPIOB; myLcd_F2.startPin = 4;
}

void F2_Loop(void)
{
    uint16_t adc_val = F2_ADC_Lire();

    uint32_t temp_x10 = ((uint32_t)adc_val * 3300) / 4096;
    uint32_t temp_int = temp_x10 / 10;
    uint32_t temp_dec = temp_x10 % 10;

    char ligne1[20];
    char ligne2[20];

    if (temp_int < TEMP_FROID)
    {
        F2_LED_Bleue();
        sprintf(ligne1, "Temp:%2u.%u C    ",
            (unsigned)temp_int, (unsigned)temp_dec);
        sprintf(ligne2, "TROP FROID !    ");
    }
    else if (temp_int > TEMP_CHAUD)
    {
        F2_LED_Rouge();
        sprintf(ligne1, "Temp:%2u.%u C    ",
            (unsigned)temp_int, (unsigned)temp_dec);
        sprintf(ligne2, "TROP CHAUD !    ");
    }
    else
    {
        F2_LED_Verte();
        sprintf(ligne1, "Temp:%2u.%u C    ",
            (unsigned)temp_int, (unsigned)temp_dec);
        sprintf(ligne2, "Temperature OK  ");
    }

    LCD_SetCursor(&myLcd_F2, 0, 0);
    LCD_Print(&myLcd_F2, ligne1);
    LCD_SetCursor(&myLcd_F2, 1, 0);
    LCD_Print(&myLcd_F2, ligne2);

    delay_ms_f2(500);
}
