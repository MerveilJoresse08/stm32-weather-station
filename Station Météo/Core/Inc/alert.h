/**
 * @file    alert.h
 * @brief   Alertes de la station : buzzer actif (via transistor) et trois LED,
 *          pilotes directement avec les registres GPIO.
 *
 * Cablage :
 *  - Buzzer : PA9 (D8) -> 1 kOhm -> base du 2N2222A
 *  - LED rouge : PC7 (D9), LED verte : PB6 (D10), LED bleue : PA7 (D11), chacune avec 220 Ohm
 */
#ifndef ALERT_H
#define ALERT_H

#include <stdint.h>

/* Seuils de temperature en degres C (a modifier pour tester) */
#define ALERT_TEMP_FROID  18   /* en dessous : LED bleue                 */
#define ALERT_TEMP_CHAUD  26   /* au dessus  : LED rouge + bip du buzzer */

/**
 * @brief Configure les 4 broches en sortie, eteint tout,
 *        puis fait un test : chaque LED 300 ms et un bip court.
 */
void Alert_Init(void);

/** @brief Allume (1) ou eteint (0) chaque LED. */
void Alert_Leds(uint8_t rouge, uint8_t vert, uint8_t bleu);

/** @brief Allume (1) ou eteint (0) le buzzer. */
void Alert_Buzzer(uint8_t on);

/**
 * @brief  Choisit l'alerte selon la temperature.
 * @param  valide : 1 si la mesure du DHT11 est bonne, 0 sinon
 * @param  temp   : temperature en degres C
 *  - mesure fausse          : tout eteint
 *  - temp < FROID           : bleu
 *  - FROID <= temp <= CHAUD : vert
 *  - temp > CHAUD           : rouge + bip de 150 ms
 */
void Alert_Update(uint8_t valide, uint8_t temp);

#endif /* ALERT_H */
