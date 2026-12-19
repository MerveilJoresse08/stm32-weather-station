/**
 * @file    adc1.h
 * @brief   Lecture de la photoresistance sur PA0 (A0), canal 0 de l'ADC1, en registres.
 *          La configuration de base (horloge, 12 bits, canal 0) est faite par CubeMX
 *          dans MX_ADC1_Init : ici, on allume l'ADC et on lance les conversions.
 */
#ifndef ADC1_H
#define ADC1_H

#include <stdint.h>

#define ADC1_ERR  0xFFFFU   /* valeur renvoyee si la conversion ne se termine pas */

/** @brief Regle le temps d'echantillonnage du canal 0 et allume l'ADC1. */
void ADC1_Init(void);

/**
 * @brief  Lance une conversion et attend le resultat.
 * @retval Valeur de 0 (0 V) a 4095 (3,3 V), ou ADC1_ERR si trop long
 */
uint16_t ADC1_Read(void);

#endif /* ADC1_H */
