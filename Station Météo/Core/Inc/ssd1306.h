/**
 * @file    ssd1306.h
 * @brief   Ecran OLED 0,96" 128 x 64 (controleur SSD1306) sur I2C1, adresse 0x3C.
 *          On dessine dans une memoire image (buffer) sur le STM32,
 *          puis SSD1306_Update() envoie tout le buffer a l'ecran.
 */
#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

#define SSD1306_ADDR    0x3C   /* adresse trouvee par le scan I2C */
#define SSD1306_WIDTH   128
#define SSD1306_HEIGHT  64

/** @brief Envoie la sequence de demarrage et efface l'ecran. @retval 0 si OK */
int  SSD1306_Init(void);

/** @brief Efface le buffer (rien n'est envoye a l'ecran). */
void SSD1306_Clear(void);

/** @brief Allume (1) ou eteint (0) un pixel dans le buffer. */
void SSD1306_DrawPixel(uint8_t x, uint8_t y, uint8_t on);

/**
 * @brief  Ecrit un texte dans le buffer.
 * @param  x, y  : coin haut gauche en pixels
 * @param  s     : texte (caracteres ASCII de ' ' a '~')
 * @param  scale : 1 = petit (6 x 8 pixels par caractere), 2 = double taille
 */
void SSD1306_DrawString(uint8_t x, uint8_t y, const char *s, uint8_t scale);

/** @brief Envoie tout le buffer a l'ecran. @retval 0 si OK */
int  SSD1306_Update(void);

#endif /* SSD1306_H */
