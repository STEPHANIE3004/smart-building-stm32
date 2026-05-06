#include "b1_veille.h"

/* ============================================================
 * B1 — Mode Veille Intelligent
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Yahn MAMBOTE
 *
 * BRANCHEMENTS :
 *   HC-SR04 TRIG → PA8 (partage F3)
 *   HC-SR04 ECHO → PA9 (partage F3)
 *   Buzzer       → PB2 (partage F1)
 *   LCD          → partage F1
 *   LEDs         → partagees F1+F2+F5
 * ============================================================ */

#define SEUIL_PRESENCE  150
#define DELAI_VEILLE    120

/* LED D1 partagee F1 — PA15=R, PA1=G, PA10=B */
#define LED1_R_ON()   (GPIOA->BSRR = (1 << 15))
#define LED1_R_OFF()  (GPIOA->BSRR = (1 << 31))
#define LED1_G_ON()   (GPIOA->BSRR = (1 << 1))
#define LED1_G_OFF()  (GPIOA->BSRR = (1 << 17))
#define LED1_B_ON()   (GPIOA->BSRR = (1 << 10))
#define LED1_B_OFF()  (GPIOA->BSRR = (1 << 26))

/* Buzzer partage */
#define BUZZER_ON()   (GPIOB->BSRR = (1 << 2))
#define BUZZER_OFF()  (GPIOB->BSRR = (1 << 18))

static LCD_Obj_Typedef myLcd_B1;
static uint32_t compteur_absence = 0;
static uint8_t  mode_veille      = 0;

static uint32_t B1_Mesurer_Distance(void);
static void     B1_Activer_Veille(void);
static void     B1_Desactiver_Veille(void);
static void     delay_ms_b1(uint32_t ms);
static void     delay_us_b1(uint32_t us);

static void delay_ms_b1(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void delay_us_b1(uint32_t us)
{
    for (uint32_t i = 0; i < us; i++)
        for (volatile uint32_t j = 0; j < 2; j++);
}

static uint32_t B1_Mesurer_Distance(void)
{
    uint32_t compteur = 0;
    uint32_t timeout  = 0;

    GPIOA->BSRR = (1 << 8);
    delay_us_b1(10);
    GPIOA->BSRR = (1 << 24);

    timeout = 0;
    while (!(GPIOA->IDR & (1 << 9)))
    {
        timeout++;
        if (timeout > 100000) return 999;
    }

    while (GPIOA->IDR & (1 << 9))
    {
        compteur++;
        delay_us_b1(1);
    }

    return compteur / 58;
}

static void B1_Activer_Veille(void)
{
    mode_veille = 1;

    /* LED bleue faible */
    LED1_R_OFF();
    LED1_G_OFF();
    LED1_B_ON();

    LCD_SetCursor(&myLcd_B1, 0, 0);
    LCD_Print(&myLcd_B1, "Mode Veille     ");
    LCD_SetCursor(&myLcd_B1, 1, 0);
    LCD_Print(&myLcd_B1, "Eco energie...  ");

    BUZZER_ON(); delay_ms_b1(100); BUZZER_OFF();
    delay_ms_b1(200);
    BUZZER_ON(); delay_ms_b1(100); BUZZER_OFF();
}

static void B1_Desactiver_Veille(void)
{
    mode_veille      = 0;
    compteur_absence = 0;

    LED1_R_OFF();
    LED1_G_OFF();
    LED1_B_OFF();

    LCD_SetCursor(&myLcd_B1, 0, 0);
    LCD_Print(&myLcd_B1, "Presence        ");
    LCD_SetCursor(&myLcd_B1, 1, 0);
    LCD_Print(&myLcd_B1, "detectee !      ");

    BUZZER_ON(); delay_ms_b1(150); BUZZER_OFF();
    delay_ms_b1(100);
    BUZZER_ON(); delay_ms_b1(150); BUZZER_OFF();

    delay_ms_b1(1000);
}

void B1_Init(void)
{
    myLcd_B1.portRS   = GPIOB; myLcd_B1.pinRS    = 0;
    myLcd_B1.portEN   = GPIOB; myLcd_B1.pinEN    = 1;
    myLcd_B1.portData = GPIOB; myLcd_B1.startPin = 4;

    compteur_absence = 0;
    mode_veille      = 0;
}

void B1_Loop(void)
{
    uint32_t distance = B1_Mesurer_Distance();

    if (distance < SEUIL_PRESENCE)
    {
        if (mode_veille)
            B1_Desactiver_Veille();

        compteur_absence = 0;
    }
    else
    {
        compteur_absence++;

        if (compteur_absence >= DELAI_VEILLE && !mode_veille)
            B1_Activer_Veille();
    }

    delay_ms_b1(1000);
}
