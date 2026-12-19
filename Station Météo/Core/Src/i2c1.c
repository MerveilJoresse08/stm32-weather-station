/**
 * @file    i2c1.c
 * @brief   Echanges I2C en registres. RM0390 : chapitre I2C
 *          (registres I2C_CR1, I2C_SR1, I2C_SR2, I2C_DR, et la sequence
 *          d'emission en mode maitre).
 */
#include "main.h"
#include "i2c1.h"

#define I2C1_TIMEOUT  100000U   /* nombre de tours de boucle avant d'abandonner */

/* Attend que le bit 'flag' de SR1 passe a 1. 0 = OK, -1 = trop long */
static int I2C1_WaitSR1(uint32_t flag)
{
    uint32_t t = I2C1_TIMEOUT;
    while (!(I2C1->SR1 & flag)) {
        if (--t == 0U) return -1;
    }
    return 0;
}

/* Genere une condition STOP et attend que le materiel l'ait envoyee */
static void I2C1_Stop(void)
{
    uint32_t t = I2C1_TIMEOUT;
    I2C1->CR1 |= I2C_CR1_STOP;
    while ((I2C1->CR1 & I2C_CR1_STOP) && --t);
}

/* START + adresse en ecriture. Retourne I2C1_OK, I2C1_NACK ou une erreur */
static int I2C1_StartAddr(uint8_t addr)
{
    uint32_t t = I2C1_TIMEOUT;

    /* 1. Attendre que le bus soit libre (bit BUSY de SR2) */
    while (I2C1->SR2 & I2C_SR2_BUSY) {
        if (--t == 0U) return I2C1_ERR_BUSY;
    }

    /* 2. Condition START, puis attendre SB (start envoye) */
    I2C1->CR1 |= I2C_CR1_START;
    if (I2C1_WaitSR1(I2C_SR1_SB)) return I2C1_ERR_TIMEOUT;

    /* 3. Adresse sur 7 bits + bit 0 = 0 (ecriture). Lire SR1 puis ecrire DR efface SB */
    I2C1->DR = (uint8_t)(addr << 1);

    /* 4. Attendre la reponse : ADDR (ACK recu) ou AF (pas d'ACK) */
    t = I2C1_TIMEOUT;
    while (!(I2C1->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
        if (--t == 0U) { I2C1_Stop(); return I2C1_ERR_TIMEOUT; }
    }

    if (I2C1->SR1 & I2C_SR1_AF) {          /* personne n'a repondu */
        I2C1->SR1 &= ~I2C_SR1_AF;          /* efface AF (on ecrit 0) */
        I2C1_Stop();
        return I2C1_NACK;
    }

    (void)I2C1->SR2;                       /* lire SR1 puis SR2 efface ADDR */
    return I2C1_OK;
}

int I2C1_Probe(uint8_t addr)
{
    int r = I2C1_StartAddr(addr);
    if (r == I2C1_OK) I2C1_Stop();         /* on a juste teste : on libere le bus */
    return r;
}

int I2C1_Write(uint8_t addr, const uint8_t *data, uint32_t len)
{
    int r = I2C1_StartAddr(addr);
    if (r != I2C1_OK) return r;

    for (uint32_t i = 0; i < len; i++) {
        if (I2C1_WaitSR1(I2C_SR1_TXE)) { I2C1_Stop(); return I2C1_ERR_TIMEOUT; } /* DR libre */
        I2C1->DR = data[i];
    }
    if (I2C1_WaitSR1(I2C_SR1_BTF)) { I2C1_Stop(); return I2C1_ERR_TIMEOUT; }     /* dernier octet parti */

    I2C1_Stop();
    return I2C1_OK;
}
