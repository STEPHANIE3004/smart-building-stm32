# 🏠 Smart Building — Système domotique STM32L053

Projet de domotique embarquée développé en équipe à l'**ESIEA** sur carte **STM32L053R8 (Nucleo-L053R8)**.  
Toute la couche bas-niveau est écrite **sans HAL** (accès direct aux registres), en C bare-metal.

---

## 🎯 Fonctionnalités

| Module | Fichier | Description |
|--------|---------|-------------|
| **F1 — Accès PIN** | `f1_acces_pin.c` | Clavier matriciel 4×4, affichage LCD, verrouillage 30 s après 3 erreurs, alarme buzzer |
| **F2 — Thermostat** | `f2_thermostat.c` | Lecture température via ADC, retour visuel LED RGB (< 18 °C → bleu / 18–28 °C → vert / > 28 °C → rouge) |
| **F3 — Portail garage** | `f3_portail.c` | Capteur HC-SR04 ultrason, anti-collision, contrôle servomoteur PWM |
| **F4 — Volets** | `f4_volets.c` | Capteur LDR, ouverture/fermeture automatique des volets (servomoteur), 3 niveaux de luminosité |
| **F5 — Éclairage** | `f5_eclairage.c` | Éclairage LED RGB adaptatif en fonction de la luminosité ambiante |
| **F6 — Centrale alarme** | `f6_centrale.c` | Tableau de bord LCD, gestion centralisée des alarmes, variables partagées entre modules |
| **B1 — Veille** | `b1_veille.c` | Mode sleep/standby pour économie d'énergie |
| **B2 — Mélodies** | `b2_melodies.c` | Mélodies buzzer pour alertes et confirmations |

---

## 🔧 Matériel

- **Microcontrôleur** : STM32L053R8 (ARM Cortex-M0+, 32 MHz)
- **Carte** : Nucleo-L053R8
- **Capteurs** : HC-SR04 (ultrason), LDR (luminosité), capteur température (ADC interne)
- **Actionneurs** : LED RGB, servomoteurs (PWM), buzzer, écran LCD I2C, clavier matriciel 4×4

---

## 🏗️ Architecture logicielle

```
Core/
├── Inc/          # Headers de chaque module
│   ├── f1_acces_pin.h / f2_thermostat.h / ...
│   ├── keypad.h / lcd.h / led_rgb.h / buzzer.h
│   └── main.h
├── Src/          # Implémentations
│   ├── main.c              ← boucle principale, appelle F1_Loop()…F6_Loop()
│   ├── f1_acces_pin.c      ← accès sécurisé par code PIN
│   ├── f2_thermostat.c     ← régulation thermique
│   ├── f3_portail.c        ← portail garage anti-collision
│   ├── f4_volets.c         ← volets automatiques
│   ├── f5_eclairage.c      ← éclairage adaptatif
│   ├── f6_centrale.c       ← centrale d'alarme + dashboard LCD
│   ├── b1_veille.c         ← gestion de l'énergie
│   └── b2_melodies.c       ← alertes sonores
└── Startup/
    └── startup_stm32l053r8tx.s
Drivers/
└── STM32L0xx_HAL_Driver/   # Bibliothèques ST (structure CubeIDE)
STM32L053R8TX_FLASH.ld      ← script linker
```

---

## ⚙️ Compilation

Projet STM32CubeIDE — importer le dossier directement dans l'IDE :

1. **File → Import → Existing Projects into Workspace**
2. Sélectionner ce dossier
3. **Build** (Ctrl+B) → cible `Debug`
4. **Run** via ST-Link sur la Nucleo

> Compilateur : `arm-none-eabi-gcc`  
> Optimisation : `-Og` (debug) / `-O2` (release)

---

## 👥 Équipe

| Développeur | Modules |
|-------------|---------|
| **Vanelle Stéphanie MANGOUA** | F1 Accès PIN, F2 Thermostat, B1 Veille, B2 Mélodies |
| **Yahn MAMBOTE** | F3 Portail garage, F6 Centrale alarme |
| **Frank-Morel SOUMELONG** | F4 Volets automatiques, F5 Éclairage adaptatif |

---

## 📚 Contexte

Projet académique ESIEA — cours d'informatique embarquée.  
Objectif : concevoir un système domotique complet sur microcontrôleur à ressources limitées, sans système d'exploitation, en exploitant directement les registres du STM32L053.
