#ifndef KEYPAD_H
#define KEYPAD_H

#include "stm32l053xx.h"
#include <stdint.h>

typedef struct {
    GPIO_TypeDef *port;
    uint8_t startRowPin;
    uint8_t startColPin;
} Keypad_TypeDef;

void Keypad_Init(Keypad_TypeDef *kp);
char Keypad_GetKey(Keypad_TypeDef *kp);

#endif
