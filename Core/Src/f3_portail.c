#include "f3_portail.h"

/* ============================================================
 * F3 — Portail Garage Anti-Collision
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Yahn MAMBOTE
 *
 * BRANCHEMENTS :
 *   HC-SR04 TRIG → PA8
 *   HC-SR04 ECHO → PA9
 *   Servo 1 PWM  → PB10
 *   Buzzer       → partage F1 PB2
 *   LCD          → partage F1
 * ============================================================ */

#define DISTANCE_VOITURE   80
#define DISTANCE_COLLISION 20
#define SERVO_FERME        1000
#define SERVO_OUVERT       2000

#define BUZZER_ON()   (GPIOB->BSRR = (1 << 2))
#define BUZZER_OFF()  (GPIOB->BSRR = (1 << 18))

static LCD_Obj_Typedef myLcd_F3;
static uint8_t garage_ouvert = 0;

static void F3_GPIO_Init(void);
static uint32_t F3_Mesurer_Distance(void);
static void F3_Servo_Position(uint16_t impulsion_us);
static void delay_ms_f3(uint32_t ms);
static void delay_us_f3(uint32_t us);

static void delay_ms_f3(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void delay_us_f3(uint32_t us)
{
    for (uint32_t i = 0; i < us; i++)
        for (volatile uint32_t j = 0; j < 2; j++);
}

static void F3_GPIO_Init(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN | RCC_IOPENR_GPIOBEN;

    /* PA8 = TRIG sortie */
    GPIOA->MODER &= ~(3 << 16);
    GPIOA->MODER |=  (1 << 16);
    GPIOA->OTYPER &= ~(1 << 8);
    GPIOA->BSRR = (1 << 24);

    /* PA9 = ECHO entree */
    GPIOA->MODER &= ~(3 << 18);
    GPIOA->PUPDR &= ~(3 << 18);

    /* PB10 = Servo 1 sortie */
    GPIOB->MODER &= ~(3 << 20);
    GPIOB->MODER |=  (1 << 20);
    GPIOB->OTYPER &= ~(1 << 10);
}

static uint32_t F3_Mesurer_Distance(void)
{
    uint32_t compteur = 0;
    uint32_t timeout  = 0;

    GPIOA->BSRR = (1 << 8);
    delay_us_f3(10);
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
        delay_us_f3(1);
    }

    return compteur / 58;
}

static void F3_Servo_Position(uint16_t impulsion_us)
{
    for (uint8_t i = 0; i < 20; i++)
    {
        GPIOB->BSRR = (1 << 10);
        delay_us_f3(impulsion_us);
        GPIOB->BSRR = (1 << 26);
        delay_ms_f3(20);
    }
}

void F3_Init(void)
{
    F3_GPIO_Init();

    myLcd_F3.portRS   = GPIOB; myLcd_F3.pinRS    = 0;
    myLcd_F3.portEN   = GPIOB; myLcd_F3.pinEN    = 1;
    myLcd_F3.portData = GPIOB; myLcd_F3.startPin = 4;

    F3_Servo_Position(SERVO_FERME);
    garage_ouvert = 0;
}

void F3_Loop(void)
{
    uint32_t distance = F3_Mesurer_Distance();
    char msg[30];

    if (distance < DISTANCE_COLLISION)
    {
        BUZZER_ON(); delay_ms_f3(200); BUZZER_OFF();

        LCD_SetCursor(&myLcd_F3, 0, 0);
        LCD_Print(&myLcd_F3, "DANGER !        ");
        LCD_SetCursor(&myLcd_F3, 1, 0);
        sprintf(msg, "Dist: %u cm     ",
            (unsigned)distance);
        LCD_Print(&myLcd_F3, msg);

        if (garage_ouvert)
        {
            F3_Servo_Position(SERVO_FERME);
            garage_ouvert = 0;
        }
    }
    else if (distance < DISTANCE_VOITURE)
    {
        LCD_SetCursor(&myLcd_F3, 0, 0);
        LCD_Print(&myLcd_F3, "Voiture detectee");
        LCD_SetCursor(&myLcd_F3, 1, 0);
        sprintf(msg, "Dist: %u cm     ",
            (unsigned)distance);
        LCD_Print(&myLcd_F3, msg);

        if (!garage_ouvert)
        {
            BUZZER_ON(); delay_ms_f3(100); BUZZER_OFF();
            delay_ms_f3(100);
            BUZZER_ON(); delay_ms_f3(100); BUZZER_OFF();
            delay_ms_f3(100);
            BUZZER_ON(); delay_ms_f3(200); BUZZER_OFF();

            F3_Servo_Position(SERVO_OUVERT);
            garage_ouvert = 1;
        }
    }
    else
    {
        LCD_SetCursor(&myLcd_F3, 0, 0);
        LCD_Print(&myLcd_F3, "Garage: OK      ");
        LCD_SetCursor(&myLcd_F3, 1, 0);
        LCD_Print(&myLcd_F3, "Voie libre      ");

        if (garage_ouvert)
        {
            delay_ms_f3(3000);
            F3_Servo_Position(SERVO_FERME);
            garage_ouvert = 0;
        }
    }

    delay_ms_f3(300);
}
