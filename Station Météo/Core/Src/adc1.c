/**
 * @file    adc1.c
 * @brief   ADC1 en registres. RM0390 : chapitre ADC
 *          (registres ADC_CR2, ADC_SR, ADC_DR, ADC_SMPR2).
 */
#include "main.h"
#include "adc1.h"

#define ADC1_TIMEOUT  100000U

void ADC1_Init(void)
{
    /* Temps d'echantillonnage du canal 0 : bits SMP0 (bits 2 a 0) de SMPR2.
       111 = 480 cycles : le condensateur interne de l'ADC a le temps de se charger
       a travers le pont diviseur (10 kOhm), donc la mesure est plus juste. */
    ADC1->SMPR2 |= (7U << 0);

    /* Allume l'ADC (bit ADON de CR2), puis petite attente pour qu'il se stabilise */
    ADC1->CR2 |= ADC_CR2_ADON;
    for (volatile uint32_t i = 0; i < 1000U; i++);
}

uint16_t ADC1_Read(void)
{
    uint32_t t = ADC1_TIMEOUT;

    ADC1->CR2 |= ADC_CR2_SWSTART;            /* lance une conversion (bit SWSTART)     */
    while (!(ADC1->SR & ADC_SR_EOC)) {       /* attend la fin de conversion (bit EOC)  */
        if (--t == 0U) return ADC1_ERR;
    }
    return (uint16_t)ADC1->DR;               /* lire DR donne le resultat et efface EOC */
}
