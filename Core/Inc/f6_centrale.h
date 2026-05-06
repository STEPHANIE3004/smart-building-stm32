#ifndef F6_CENTRALE_H
#define F6_CENTRALE_H

#include "main.h"
#include "lcd.h"
#include "buzzer.h"
#include <stdio.h>
#include <stdint.h>

/* Variables partagées — mises à jour par F2, F3, F1 */
extern uint8_t f6_temp_int;
extern uint8_t f6_temp_dec;
extern uint8_t f6_temp_alerte;
extern uint8_t f6_portail;
extern uint8_t f6_acces;
extern uint8_t f6_lux_pct;

void F6_Init(void);
void F6_Loop(void);

#endif
