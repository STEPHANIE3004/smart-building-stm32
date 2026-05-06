#ifndef LED_RGB_H
#define LED_RGB_H

#include "stm32l053xx.h"
#include <stdint.h>

void LED_RGB_Init(void);
void LED_RGB_SetColor(uint8_t r, uint8_t g, uint8_t b);

#endif
