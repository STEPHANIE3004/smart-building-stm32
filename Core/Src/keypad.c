#include "keypad.h"

void Keypad_Init(Keypad_TypeDef *kp)
{
    uint8_t nb_port = ((uint32_t)kp->port - IOPPERIPH_BASE) / 0x400;
    RCC->IOPENR |= (1 << nb_port);

    /* ROW : entrees pull-up */
    for (int i = 0; i < 4; i++)
    {
        uint8_t pin = kp->startRowPin + i;
        kp->port->MODER &= ~(0b11 << (2 * pin));
        kp->port->PUPDR &= ~(0b11 << (2 * pin));
        kp->port->PUPDR |=  (0b01 << (2 * pin));
    }

    /* COL : sorties open-drain HIGH au repos */
    for (int i = 0; i < 4; i++)
    {
        uint8_t pin = kp->startColPin + i;
        kp->port->MODER &= ~(0b11 << (2 * pin));
        kp->port->MODER |=  (0b01 << (2 * pin));
        kp->port->OTYPER &= ~(1 << pin);
        kp->port->BSRR = (1 << pin);
    }
}

char Keypad_GetKey(Keypad_TypeDef *kp)
{
    char keys[4][4] = {
        {'1','2','3','F'},
        {'4','5','6','E'},
        {'7','8','9','D'},
        {'A','0','B','C'}
    };

    for (int i = 0; i < 4; i++)
    {
        /* Toutes COL a HIGH */
        kp->port->BSRR = (0xF << kp->startColPin);
        for (volatile int d = 0; d < 500; d++);

        /* COL i a LOW */
        kp->port->BSRR = (1 << (kp->startColPin + i + 16));
        for (volatile int d = 0; d < 5000; d++);

        /* Scanner les ROW */
        for (int j = 0; j < 4; j++)
        {
            uint8_t rowPin = kp->startRowPin + j;

            if (!(kp->port->IDR & (1 << rowPin)))
            {
                for (volatile int d = 0; d < 20000; d++);

                uint32_t timeout = 0;
                while (!(kp->port->IDR & (1 << rowPin))
                       && timeout < 100000)
                    timeout++;

                kp->port->BSRR = (0xF << kp->startColPin);
                return keys[j][i];
            }
        }
    }

    kp->port->BSRR = (0xF << kp->startColPin);
    return 0;
}
