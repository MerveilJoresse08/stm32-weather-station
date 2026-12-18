/**
 * @file    dht11.h
 * @brief   Lecture du capteur DHT11 (temperature + humidite) sur PA8,
 *          ecrite directement avec les registres (sans HAL pour la broche et le timer).
 *
 * Prerequis (configures dans CubeMX) :
 *  - PA8 en sortie open-drain, niveau High, sans pull (le module a sa pull-up)
 *  - TIM2 a 1 MHz : 84 MHz / (83 + 1), periode maximale
 */
#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>

/* Codes de retour de DHT11_Read */
#define DHT11_OK              0
#define DHT11_ERR_NO_RESPONSE (-1)  /* le capteur ne tire pas la ligne a 0       */
#define DHT11_ERR_RESP_LOW    (-2)  /* bas de 80 us trop long                     */
#define DHT11_ERR_RESP_HIGH   (-3)  /* haut de 80 us trop long                    */
#define DHT11_ERR_BIT_LOW     (-4)  /* bas de 50 us d'un bit trop long            */
#define DHT11_ERR_BIT_HIGH    (-5)  /* haut d'un bit trop long                    */
#define DHT11_ERR_CHECKSUM    (-6)  /* donnees recues mais checksum faux          */

/**
 * @brief  Demarre TIM2 et attend 1 s (datasheet : delai apres mise sous tension).
 *         A appeler une fois, apres les fonctions MX_..._Init de CubeMX.
 */
void DHT11_Init(void);

/**
 * @brief  Lit le capteur. Au moins 1 s entre deux appels (datasheet).
 * @param  hum  : recoit l'humidite relative en %
 * @param  temp : recoit la temperature en degres C
 * @retval DHT11_OK (0) si la lecture est bonne, un code negatif sinon
 */
int DHT11_Read(uint8_t *hum, uint8_t *temp);

#endif /* DHT11_H */
