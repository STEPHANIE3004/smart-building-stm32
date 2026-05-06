#include "f6_centrale.h"

/* ============================================================
 * F6 — Centrale d'Alarme & Tableau de Bord LCD
 * SmartBuilding STM32L053 — ESIEA Paris
 * Responsable : Yahn MAMBOTE
 *
 * BRANCHEMENTS :
 *   LCD    → partage F1 (PB0=RS, PB1=EN, PB4-PB7=DATA)
 *   Buzzer → partage F1 (PB2)
 *   Zero composant supplementaire
 * ============================================================ */

/* Variables partagees — mises a jour par F1 F2 F3 F4 */
uint8_t f6_temp_int    = 0;
uint8_t f6_temp_dec    = 0;
uint8_t f6_temp_alerte = 0;
uint8_t f6_portail     = 0;
uint8_t f6_acces       = 0;
uint8_t f6_lux_pct     = 0;

#define BUZZER_ON()   (GPIOB->BSRR = (1 << 2))
#define BUZZER_OFF()  (GPIOB->BSRR = (1 << 18))

static LCD_Obj_Typedef myLcd_F6;
static uint8_t page_courante = 0;

static void delay_ms_f6(uint32_t ms);
static void F6_Afficher_Temperature(void);
static void F6_Afficher_Luminosite(void);
static void F6_Afficher_Portail(void);
static void F6_Afficher_Acces(void);
static void F6_Alarme_Globale(void);

static void delay_ms_f6(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 1600; j++);
}

static void F6_Afficher_Temperature(void)
{
    char ligne1[20];
    char ligne2[20];

    sprintf(ligne1, "Temp:%2u.%u C    ",
        (unsigned)f6_temp_int,
        (unsigned)f6_temp_dec);

    if (f6_temp_alerte == 1)
        sprintf(ligne2, "TROP FROID !    ");
    else if (f6_temp_alerte == 2)
        sprintf(ligne2, "TROP CHAUD !    ");
    else
        sprintf(ligne2, "Temperature OK  ");

    LCD_SetCursor(&myLcd_F6, 0, 0);
    LCD_Print(&myLcd_F6, ligne1);
    LCD_SetCursor(&myLcd_F6, 1, 0);
    LCD_Print(&myLcd_F6, ligne2);
}

static void F6_Afficher_Luminosite(void)
{
    char ligne1[20];
    char ligne2[20];

    sprintf(ligne1, "Lumiere: %u%%     ",
        (unsigned)f6_lux_pct);

    if (f6_lux_pct < 33)
        sprintf(ligne2, "Ambiance: Nuit  ");
    else if (f6_lux_pct < 66)
        sprintf(ligne2, "Ambiance: Crep. ");
    else
        sprintf(ligne2, "Ambiance: Jour  ");

    LCD_SetCursor(&myLcd_F6, 0, 0);
    LCD_Print(&myLcd_F6, ligne1);
    LCD_SetCursor(&myLcd_F6, 1, 0);
    LCD_Print(&myLcd_F6, ligne2);
}

static void F6_Afficher_Portail(void)
{
    LCD_SetCursor(&myLcd_F6, 0, 0);
    LCD_Print(&myLcd_F6, "Portail:        ");
    LCD_SetCursor(&myLcd_F6, 1, 0);

    if (f6_portail == 1)
        LCD_Print(&myLcd_F6, "OBSTACLE !      ");
    else
        LCD_Print(&myLcd_F6, "Voie libre      ");
}

static void F6_Afficher_Acces(void)
{
    LCD_SetCursor(&myLcd_F6, 0, 0);
    LCD_Print(&myLcd_F6, "Acces:          ");
    LCD_SetCursor(&myLcd_F6, 1, 0);

    if (f6_acces == 1)
        LCD_Print(&myLcd_F6, "INTRUSION !     ");
    else
        LCD_Print(&myLcd_F6, "Securise        ");
}

static void F6_Alarme_Globale(void)
{
    uint8_t nb_alertes = 0;

    if (f6_temp_alerte > 0) nb_alertes++;
    if (f6_portail == 1)    nb_alertes++;
    if (f6_acces == 1)      nb_alertes++;

    if (nb_alertes >= 2)
    {
        LCD_SetCursor(&myLcd_F6, 0, 0);
        LCD_Print(&myLcd_F6, "!!! ALARME !!!  ");
        LCD_SetCursor(&myLcd_F6, 1, 0);
        LCD_Print(&myLcd_F6, "Multi-alertes ! ");

        for (uint8_t i = 0; i < 4; i++)
        {
            BUZZER_ON();  delay_ms_f6(200);
            BUZZER_OFF(); delay_ms_f6(100);
        }

        delay_ms_f6(1000);
    }
}

void F6_Init(void)
{
    myLcd_F6.portRS   = GPIOB; myLcd_F6.pinRS    = 0;
    myLcd_F6.portEN   = GPIOB; myLcd_F6.pinEN    = 1;
    myLcd_F6.portData = GPIOB; myLcd_F6.startPin = 4;
}

void F6_Loop(void)
{
    F6_Alarme_Globale();

    switch (page_courante)
    {
        case 0: F6_Afficher_Temperature(); break;
        case 1: F6_Afficher_Luminosite();  break;
        case 2: F6_Afficher_Portail();     break;
        case 3: F6_Afficher_Acces();       break;
        default: page_courante = 0;        break;
    }

    page_courante++;
    if (page_courante > 3) page_courante = 0;

    delay_ms_f6(2000);
}
