#include "f4_volets.h"

/* ============================================================
 * F4 — Volets Automatiques + Ambiance Sonore
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Frank-Morel SOUMELONG
 *
 * BRANCHEMENTS :
 *   LDR      → PA0 (ADC canal 0)
 *   Servo 2  → PB3 (volets)
 *   Buzzer   → partage F1 PB2
 *   LCD      → partage F1
 * ============================================================ */

#define LUX_NUIT        1365
#define LUX_CREPUSCULE  2730

#define SERVO2_FERME    1000
#define SERVO2_MI       1500
#define SERVO2_OUVERT   2000

#define BUZZER_ON()   (GPIOB->BSRR = (1 << 2))
#define BUZZER_OFF()  (GPIOB->BSRR = (1 << 18))

static LCD_Obj_Typedef myLcd_F4;
static uint8_t etat_volets = 0;

static void F4_GPIO_Init(void);
static void F4_ADC_Init(void);
static uint16_t F4_ADC_Lire(void);
static void F4_Servo2_Position(uint16_t impulsion_us);
static void F4_Melodie_Nuit(void);
static void F4_Melodie_Crepuscule(void);
static void F4_Melodie_Jour(void);
static void delay_ms_f4(uint32_t ms);
static void delay_us_f4(uint32_t us);

static void delay_ms_f4(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void delay_us_f4(uint32_t us)
{
    for (uint32_t i = 0; i < us; i++)
        for (volatile uint32_t j = 0; j < 2; j++);
}

static void F4_GPIO_Init(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOBEN;

    /* PB3 = Servo 2 sortie */
    GPIOB->MODER &= ~(3 << 6);
    GPIOB->MODER |=  (1 << 6);
    GPIOB->OTYPER &= ~(1 << 3);
}

static void F4_ADC_Init(void)
{
    RCC->IOPENR  |= RCC_IOPENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN;

    /* PA0 en mode analogique */
    GPIOA->MODER |= (3 << 0);

    ADC1->CR &= ~ADC_CR_ADEN;
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);
    ADC1->CFGR1 &= ~ADC_CFGR1_RES;
    ADC1->CHSELR = ADC_CHSELR_CHSEL0;
    ADC1->SMPR |= ADC_SMPR_SMP;
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
}

static uint16_t F4_ADC_Lire(void)
{
    ADC1->CHSELR = ADC_CHSELR_CHSEL0;
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC));
    return (uint16_t)(ADC1->DR);
}

static void F4_Servo2_Position(uint16_t impulsion_us)
{
    for (uint8_t i = 0; i < 20; i++)
    {
        GPIOB->BSRR = (1 << 3);
        delay_us_f4(impulsion_us);
        GPIOB->BSRR = (1 << 19);
        delay_ms_f4(20);
    }
}

static void F4_Melodie_Nuit(void)
{
    BUZZER_ON(); delay_ms_f4(400); BUZZER_OFF();
    delay_ms_f4(600);
    BUZZER_ON(); delay_ms_f4(400); BUZZER_OFF();
    delay_ms_f4(800);
}

static void F4_Melodie_Crepuscule(void)
{
    BUZZER_ON(); delay_ms_f4(200); BUZZER_OFF();
    delay_ms_f4(300);
    BUZZER_ON(); delay_ms_f4(200); BUZZER_OFF();
    delay_ms_f4(300);
    BUZZER_ON(); delay_ms_f4(200); BUZZER_OFF();
    delay_ms_f4(400);
}

static void F4_Melodie_Jour(void)
{
    BUZZER_ON(); delay_ms_f4(80); BUZZER_OFF(); delay_ms_f4(100);
    BUZZER_ON(); delay_ms_f4(80); BUZZER_OFF(); delay_ms_f4(100);
    BUZZER_ON(); delay_ms_f4(80); BUZZER_OFF(); delay_ms_f4(100);
    BUZZER_ON(); delay_ms_f4(80); BUZZER_OFF(); delay_ms_f4(150);
}

void F4_Init(void)
{
    F4_GPIO_Init();
    F4_ADC_Init();

    myLcd_F4.portRS   = GPIOB; myLcd_F4.pinRS    = 0;
    myLcd_F4.portEN   = GPIOB; myLcd_F4.pinEN    = 1;
    myLcd_F4.portData = GPIOB; myLcd_F4.startPin = 4;

    F4_Servo2_Position(SERVO2_FERME);
    etat_volets = 0;
}

void F4_Loop(void)
{
    uint16_t lux = F4_ADC_Lire();

    if (lux < LUX_NUIT)
    {
        if (etat_volets != 0)
        {
            F4_Servo2_Position(SERVO2_FERME);
            etat_volets = 0;
        }
        LCD_SetCursor(&myLcd_F4, 0, 0);
        LCD_Print(&myLcd_F4, "Volets: FERMES  ");
        LCD_SetCursor(&myLcd_F4, 1, 0);
        LCD_Print(&myLcd_F4, "Ambiance: Nuit  ");
        F4_Melodie_Nuit();
    }
    else if (lux < LUX_CREPUSCULE)
    {
        if (etat_volets != 1)
        {
            F4_Servo2_Position(SERVO2_MI);
            etat_volets = 1;
        }
        LCD_SetCursor(&myLcd_F4, 0, 0);
        LCD_Print(&myLcd_F4, "Volets: MI-OUV  ");
        LCD_SetCursor(&myLcd_F4, 1, 0);
        LCD_Print(&myLcd_F4, "Ambiance: Crep. ");
        F4_Melodie_Crepuscule();
    }
    else
    {
        if (etat_volets != 2)
        {
            F4_Servo2_Position(SERVO2_OUVERT);
            etat_volets = 2;
        }
        LCD_SetCursor(&myLcd_F4, 0, 0);
        LCD_Print(&myLcd_F4, "Volets: OUVERTS ");
        LCD_SetCursor(&myLcd_F4, 1, 0);
        LCD_Print(&myLcd_F4, "Ambiance: Jour  ");
        F4_Melodie_Jour();
    }
}
