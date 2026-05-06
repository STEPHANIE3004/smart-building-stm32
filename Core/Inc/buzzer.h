#ifndef BUZZER_H
#define BUZZER_H

#include "stm32l053xx.h"
#include <stdint.h>

void Buzzer_Init(void);
void Buzzer_Bip(uint16_t duration_ms);

#endif
