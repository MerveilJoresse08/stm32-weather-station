/**
 * @file    i2c1.h
 * @brief   Bus I2C1 (PB8 = SCL / D15, PB9 = SDA / D14) en registres.
 *          L'initialisation (horloge, broches, vitesse 100 kHz) est faite par
 *          CubeMX dans MX_I2C1_Init : ici, on pilote seulement les echanges.
 */
#ifndef I2C1_H
#define I2C1_H

#include <stdint.h>

/* Codes de retour */
#define I2C1_OK            0     /* le peripherique a repondu (ACK)            */
#define I2C1_NACK          1     /* personne a cette adresse (NACK)            */
#define I2C1_ERR_BUSY     (-1)   /* le bus est reste occupe                    */
#define I2C1_ERR_TIMEOUT  (-2)   /* un drapeau attendu n'est jamais arrive     */

/**
 * @brief  Teste si un peripherique repond a une adresse.
 * @param  addr : adresse 7 bits (0x01 a 0x7F)
 * @retval I2C1_OK si ACK, I2C1_NACK si personne, code negatif si erreur
 */
int I2C1_Probe(uint8_t addr);

/**
 * @brief  Envoie 'len' octets a un peripherique (servira pour l'ecran OLED).
 * @param  addr : adresse 7 bits
 * @param  data : octets a envoyer
 * @param  len  : nombre d'octets
 * @retval I2C1_OK, I2C1_NACK ou code negatif
 */
int I2C1_Write(uint8_t addr, const uint8_t *data, uint32_t len);

#endif /* I2C1_H */
