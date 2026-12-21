/**
 * @file    alert.c
 * @brief   Buzzer et LED en registres. RM0390 : chapitre GPIO (GPIOx_MODER, GPIOx_BSRR)
 *          et chapitre RCC (RCC_AHB1ENR, horloge des ports).
 */
#include "main.h"
#include "alert.h"

/* Numero de broche de chaque element */
#define BUZ_PIN    9U   /* PA9 */
#define ROUGE_PIN  7U   /* PC7 */
#define VERT_PIN   6U   /* PB6 */
#define BLEU_PIN   7U   /* PA7 */

/* Met une broche en "sortie generale" : MODER a 2 bits par broche, 01 = sortie */
static void Pin_Output(GPIO_TypeDef *port, uint32_t pin)
{
    port->MODER &= ~(3U << (pin * 2U));   /* efface les 2 bits de la broche */
    port->MODER |=  (1U << (pin * 2U));   /* 01 : sortie                     */
}

/* Met une broche a 1 ou a 0 avec BSRR (bits 0-15 = 1, bits 16-31 = 0) */
static void Pin_Write(GPIO_TypeDef *port, uint32_t pin, uint8_t on)
{
    if (on) port->BSRR = (1U << pin);
    else    port->BSRR = (1U << (pin + 16U));
}

void Alert_Leds(uint8_t rouge, uint8_t vert, uint8_t bleu)
{
    Pin_Write(GPIOC, ROUGE_PIN, rouge);
    Pin_Write(GPIOB, VERT_PIN,  vert);
    Pin_Write(GPIOA, BLEU_PIN,  bleu);
}

void Alert_Buzzer(uint8_t on)
{
    Pin_Write(GPIOA, BUZ_PIN, on);   /* 1 : le transistor conduit, le buzzer sonne */
}

void Alert_Init(void)
{
    /* Horloge des ports A, B et C (deja allumee par CubeMX, on s'en assure) */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;

    Pin_Output(GPIOA, BUZ_PIN);
    Pin_Output(GPIOC, ROUGE_PIN);
    Pin_Output(GPIOB, VERT_PIN);
    Pin_Output(GPIOA, BLEU_PIN);

    Alert_Buzzer(0);
    Alert_Leds(0, 0, 0);

    /* Test au demarrage : on verifie le cablage a l'oeil et a l'oreille */
    Alert_Leds(1, 0, 0); HAL_Delay(300);
    Alert_Leds(0, 1, 0); HAL_Delay(300);
    Alert_Leds(0, 0, 1); HAL_Delay(300);
    Alert_Leds(0, 0, 0);
    Alert_Buzzer(1); HAL_Delay(100); Alert_Buzzer(0);
}

void Alert_Update(uint8_t valide, uint8_t temp)
{
    if (!valide) {                         /* mesure fausse : on n'affiche rien */
        Alert_Leds(0, 0, 0);
        Alert_Buzzer(0);
        return;
    }
    if (temp < ALERT_TEMP_FROID) {
        Alert_Leds(0, 0, 1);               /* froid : bleu */
        Alert_Buzzer(0);
    } else if (temp <= ALERT_TEMP_CHAUD) {
        Alert_Leds(0, 1, 0);               /* normal : vert */
        Alert_Buzzer(0);
    } else {
        Alert_Leds(1, 0, 0);               /* chaud : rouge + bip */
        Alert_Buzzer(1);
        HAL_Delay(150);
        Alert_Buzzer(0);
    }
}
