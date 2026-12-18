/**
 * @file    uart2.h
 * @brief   Envoi de texte vers le PC par USART2 (port COM virtuel du ST-LINK),
 *          ecrit avec les registres. PA2/PA3 sont deja en AF7 grace a CubeMX.
 */
#ifndef UART2_H
#define UART2_H

/** @brief Allume l'USART2 : 115200 bauds, 8 bits, sans parite, emission seule. */
void UART2_Init(void);

/** @brief Envoie une chaine de caracteres terminee par 0. */
void UART2_SendString(const char *s);

#endif /* UART2_H */
