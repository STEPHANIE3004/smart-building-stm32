#include "b2_melodies.h"

/* ============================================================
 * B2 — Melodies Differenciees
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Toute l equipe
 *
 * BRANCHEMENTS :
 *   Buzzer → PB2 (partage F1)
 *
 * 5 SIGNATURES SONORES :
 *   PIN OK      → 1 bip court et vif
 *   Erreur PIN  → 2 notes descendantes
 *   Intrusion   → crescendo accelere
 *   Portail     → 3 notes montantes
 *   Chaleur     → bip lent regulier
 * ============================================================ */

#define BUZZER_ON()   (GPIOB->BSRR = (1 << 2))
#define BUZZER_OFF()  (GPIOB->BSRR = (1 << 18))

static void delay_ms_b2(uint32_t ms);

static void delay_ms_b2(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

void B2_Init(void)
{
    /* Buzzer deja initialise par F1 — rien a faire */
}

/* ============================================================
 * MELODIE 1 — PIN CORRECT
 * 1 bip court et vif
 * ============================================================ */
void B2_Melodie_PIN_OK(void)
{
    BUZZER_ON(); delay_ms_b2(150); BUZZER_OFF();
}

/* ============================================================
 * MELODIE 2 — ERREUR PIN
 * 2 notes descendantes
 * ============================================================ */
void B2_Melodie_Erreur(void)
{
    BUZZER_ON(); delay_ms_b2(200); BUZZER_OFF();
    delay_ms_b2(80);
    BUZZER_ON(); delay_ms_b2(300); BUZZER_OFF();
}

/* ============================================================
 * MELODIE 3 — INTRUSION
 * Crescendo accelere — urgence croissante
 * ============================================================ */
void B2_Melodie_Intrusion(void)
{
    uint32_t duree = 300;
    for (uint8_t i = 0; i < 6; i++)
    {
        BUZZER_ON();
        delay_ms_b2(duree);
        BUZZER_OFF();
        delay_ms_b2(duree / 3);
        if (duree > 80) duree -= 40;
    }
}

/* ============================================================
 * MELODIE 4 — PORTAIL S OUVRE
 * 3 notes montantes Do Mi Sol
 * ============================================================ */
void B2_Melodie_Portail(void)
{
    BUZZER_ON(); delay_ms_b2(100); BUZZER_OFF();
    delay_ms_b2(100);
    BUZZER_ON(); delay_ms_b2(100); BUZZER_OFF();
    delay_ms_b2(100);
    BUZZER_ON(); delay_ms_b2(200); BUZZER_OFF();
}

/* ============================================================
 * MELODIE 5 — ALERTE CHALEUR
 * Bip lent et regulier
 * ============================================================ */
void B2_Melodie_Chaleur(void)
{
    BUZZER_ON();  delay_ms_b2(500);
    BUZZER_OFF(); delay_ms_b2(1500);
}
