# Station météo STM32

Projet perso sur une Nucleo-F446RE, pour pratiquer le C embarqué en accédant directement aux registres, sans les fonctions HAL pour les GPIO, le timer et l'UART.

Pour l'instant, la carte lit un DHT11 (température et humidité) et envoie les valeurs au PC toutes les 2 secondes :

```
T = 20 C   H = 32 %
```

## Avancement

- V0 : projet CubeMX, LED qui clignote (fait)
- V1 : lecture du DHT11 en registres, envoi au PC par l'UART (fait)
- V2 : photorésistance sur l'ADC (fait)
- V3 : écran OLED en I2C (fait)
- V4 : buzzer et LED RGB pour les alertes

## Câblage

| Module | Patte | Nucleo | STM32 |
| --- | --- | --- | --- |
| DHT11 | DATA | D7 | PA8 |
| OLED | SCL | D15 | PB8 |
| OLED | SDA | D14 | PB9 |

Tout est alimenté en 3,3 V.

## Quelques choix

- PA8 en open-drain, parce que le STM32 et le DHT11 parlent sur le même fil.
- TIM2 réglé à 1 µs par tic (84 MHz / 84) pour mesurer la durée des bits du DHT11.
- USART2 configurée en registres à 115200 bauds (BRR = 365).
- Le code est séparé en modules : `dht11.c/.h` et `uart2.c/.h`.

## Lancer le projet

Ouvrir le projet dans STM32CubeIDE, compiler et flasher. Les mesures s'affichent dans un terminal série sur le port du ST-LINK, à 115200 bauds.

## Docs utilisées

RM0390 (manuel de référence du STM32F446), UM1724 (Nucleo-64) et la datasheet du DHT11.

## Auteur

Merveil Joresse N'GOULOU WAMENA
[LinkedIn](https://www.linkedin.com/in/merveil-joresse-n-goulou-wamena-48160b221)
