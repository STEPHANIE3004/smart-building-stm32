#include "main.h"
#include "f1_acces_pin.h"
#include "f2_thermostat.h"
#include "f3_portail.h"
#include "f4_volets.h"
#include "f5_eclairage.h"
#include "f6_centrale.h"
#include "b1_veille.h"
#include "b2_melodies.h"
#include "led_rgb.h"
#include "buzzer.h"

void SystemClock_Config(void);

int main(void)
{
    SystemClock_Config();

    /* Activer horloges GPIO */
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN |
                   RCC_IOPENR_GPIOBEN |
                   RCC_IOPENR_GPIOCEN;

    /* Initialisation modules communs */
    LED_RGB_Init();
    Buzzer_Init();

    /* Initialisation fonctionnalites */
    F1_Init();
    F2_Init();
    F3_Init();
    F4_Init();
    F5_Init();
    F6_Init();
    B1_Init();
    B2_Init();

    while (1)
    {
        F1_Loop();
        F2_Loop();
        F3_Loop();
        F4_Loop();
        F5_Loop();
        F6_Loop();
        B1_Loop();
    }
}

void SystemClock_Config(void)
{
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY));
    RCC->CFGR |= RCC_CFGR_SW_HSI;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);
}
