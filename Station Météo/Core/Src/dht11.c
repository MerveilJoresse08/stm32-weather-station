/**
 * @file    dht11.c
 * @brief   Lecture du DHT11 sur PA8 avec les registres GPIOA et TIM2.
 *          Chronogramme : datasheet DHT11, sections 5.2 et 5.3.
 *          Registres : RM0390, chapitres GPIO et timers generaux (TIM2 a TIM5).
 */
#include "main.h"    /* definitions CMSIS : GPIOA, TIM2, HAL_Delay */
#include "dht11.h"

/* ---------- Broche du DHT11 : PA8 (D7) ---------- */
#define DHT11_PIN   8U
#define DHT11_MASK  (1U << DHT11_PIN)

/* BSRR : bits 0-15 = mise a 1, bits 16-31 = mise a 0 (ecriture atomique) */
static void DHT11_Low(void)      { GPIOA->BSRR = DHT11_MASK << 16; }  /* tire la ligne a 0           */
static void DHT11_Release(void)  { GPIOA->BSRR = DHT11_MASK; }        /* relache : la pull-up remonte */
static uint32_t DHT11_Lire(void) { return (GPIOA->IDR & DHT11_MASK) ? 1U : 0U; } /* lit la ligne     */

/* Attend que la ligne passe au niveau 'level', au plus 'timeout' us.
   Au retour, TIM2->CNT contient la duree d'attente (1 tic = 1 us). 0 = OK, -1 = trop long */
static int DHT11_WaitLevel(uint32_t level, uint32_t timeout)
{
    TIM2->CNT = 0;
    while (DHT11_Lire() != level) {
        if (TIM2->CNT > timeout) return -1;
    }
    return 0;
}

void DHT11_Init(void)
{
    TIM2->CR1 |= TIM_CR1_CEN;   /* demarre TIM2 (bit CEN du registre CR1) */
    HAL_Delay(1000);            /* datasheet : 1 s apres la mise sous tension */
}

int DHT11_Read(uint8_t *hum, uint8_t *temp)
{
    uint8_t data[5] = {0, 0, 0, 0, 0};

    /* 1. Depart : ligne basse au moins 18 ms (datasheet 5.2) */
    DHT11_Low();
    HAL_Delay(20);
    DHT11_Release();

    /* 2. Reponse du capteur : bas 80 us, puis haut 80 us (5.3) */
    if (DHT11_WaitLevel(0, 100)) return DHT11_ERR_NO_RESPONSE;
    if (DHT11_WaitLevel(1, 100)) return DHT11_ERR_RESP_LOW;
    if (DHT11_WaitLevel(0, 100)) return DHT11_ERR_RESP_HIGH;

    /* 3. 40 bits : bas 50 us, puis haut 26-28 us = "0", 70 us = "1" */
    for (int i = 0; i < 40; i++) {
        if (DHT11_WaitLevel(1, 80))  return DHT11_ERR_BIT_LOW;   /* fin du bas de 50 us */
        if (DHT11_WaitLevel(0, 100)) return DHT11_ERR_BIT_HIGH;  /* fin du haut         */
        uint32_t t_haut = TIM2->CNT;                            /* duree du haut en us */
        data[i / 8] <<= 1;                                      /* bit de poids fort en premier */
        if (t_haut > 40U) data[i / 8] |= 1U;                    /* plus de 40 us : "1" */
    }

    /* 4. Checksum = 8 bits de poids faible de la somme des 4 octets */
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4]) return DHT11_ERR_CHECKSUM;

    *hum  = data[0];   /* humidite, partie entiere    */
    *temp = data[2];   /* temperature, partie entiere */
    return DHT11_OK;
}
