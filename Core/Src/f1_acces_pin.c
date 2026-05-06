#include "f1_acces_pin.h"

#define SECRET_PIN   "123F"
#define MAX_ERREURS  3
#define DELAI_VERROU 30

static char    input_buffer[5] = {0};
static uint8_t input_index     = 0;
static uint8_t error_counter   = 0;
static uint8_t is_locked       = 0;

static Keypad_TypeDef  myKeypad;
static LCD_Obj_Typedef myLcd;

static void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void handle_intrusion(void)
{
    is_locked = 1;
    char msg[17];

    for (int32_t i = DELAI_VERROU; i >= 0; i--)
    {
        LCD_Clear(&myLcd);
        LCD_SetCursor(&myLcd, 0, 0);
        LCD_Print(&myLcd, "!! ALARME !!");
        LCD_SetCursor(&myLcd, 1, 0);
        sprintf(msg, "Bloque: %lds    ", i);
        LCD_Print(&myLcd, msg);

        LED_RGB_SetColor(1, 0, 0);
        Buzzer_Bip(100);
        delay_ms(400);
        LED_RGB_SetColor(0, 0, 0);
        delay_ms(500);
    }

    error_counter = 0;
    is_locked = 0;
}

void F1_Init(void)
{
    myKeypad.port        = GPIOC;
    myKeypad.startColPin = 0;
    myKeypad.startRowPin = 4;
    Keypad_Init(&myKeypad);

    myLcd.portRS   = GPIOB; myLcd.pinRS    = 0;
    myLcd.portEN   = GPIOB; myLcd.pinEN    = 1;
    myLcd.portData = GPIOB; myLcd.startPin = 4;

    GPIOB->MODER &= ~((3<<0)|(3<<2)|(0xFF<<8)|(3<<4));
    GPIOB->MODER |=  ((1<<0)|(1<<2)|(0x55<<8)|(1<<4));

    LCD_Init(&myLcd);
    LCD_Clear(&myLcd);
    LCD_SetCursor(&myLcd, 0, 0);
    LCD_Print(&myLcd, "Entrez PIN:");
}

void F1_Loop(void)
{
    if (is_locked) return;

    char key = Keypad_GetKey(&myKeypad);

    if (key != 0)
    {
        Buzzer_Bip(30);
        LED_RGB_SetColor(0, 0, 1); /* Bleu pendant saisie */

        /* Touche A = effacer tout */
        if (key == 'A')
        {
            input_index     = 0;
            input_buffer[0] = '\0';
            LCD_SetCursor(&myLcd, 0, 11);
            LCD_Print(&myLcd, "    ");
            LED_RGB_SetColor(0, 0, 0);
            return;
        }

        /* Touche B = valider */
        if (key == 'B')
        {
            LCD_Clear(&myLcd);
            LCD_SetCursor(&myLcd, 0, 0);

            if (strcmp(input_buffer, SECRET_PIN) == 0)
            {
                error_counter = 0;
                LED_RGB_SetColor(0, 1, 0); /* Vert */
                LCD_Print(&myLcd, "ACCES ACCORDE");
                LCD_SetCursor(&myLcd, 1, 0);
                LCD_Print(&myLcd, "Bienvenue !");
                Buzzer_Bip(500);
                delay_ms(2000);
            }
            else
            {
                error_counter++;
                LED_RGB_SetColor(1, 0, 0); /* Rouge */
                LCD_Print(&myLcd, "CODE FAUX !");
                LCD_SetCursor(&myLcd, 1, 0);
                char msg[17];
                sprintf(msg, "Erreur %d/%d",
                    error_counter, MAX_ERREURS);
                LCD_Print(&myLcd, msg);
                Buzzer_Bip(200);
                delay_ms(100);
                Buzzer_Bip(200);
                delay_ms(2000);

                if (error_counter >= MAX_ERREURS)
                    handle_intrusion();
            }

            input_index     = 0;
            input_buffer[0] = '\0';
            LCD_Clear(&myLcd);
            LCD_SetCursor(&myLcd, 0, 0);
            LCD_Print(&myLcd, "Entrez PIN:");
            LED_RGB_SetColor(0, 0, 0);
            return;
        }

        /* Saisie chiffres ET lettres */
        if (input_index < 4)
        {
            input_buffer[input_index++] = key;
            input_buffer[input_index]   = '\0';
            LCD_SetCursor(&myLcd, 0, 11 + input_index);
            LCD_Print(&myLcd, "*");
        }

        delay_ms(100);
        LED_RGB_SetColor(0, 0, 0);
    }
}
