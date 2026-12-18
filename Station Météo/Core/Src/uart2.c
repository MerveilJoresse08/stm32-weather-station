/**
 * @file    uart2.c
 * @brief   USART2 en registres. RM0390 : chapitres RCC (APB1ENR) et USART (SR, DR, BRR, CR1).
 */
#include "main.h"
#include "uart2.h"

void UART2_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;        /* allume l'horloge de l'USART2 (bus APB1)             */
    USART2->BRR = 365;                           /* 42 MHz / 365 = 115 068 bauds (~115200, ecart 0,11 %) */
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE;   /* active l'USART et l'emetteur, 8 bits, sans parite    */
}

void UART2_SendString(const char *s)
{
    while (*s) {
        while (!(USART2->SR & USART_SR_TXE));    /* attend que le registre d'envoi soit libre */
        USART2->DR = *s++;
    }
}
