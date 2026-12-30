# Station météo STM32

Projet personnel pour pratiquer le C embarqué sur une Nucleo-F446RE. CubeMX s'occupe de l'initialisation de la carte, et j'ai écrit le reste directement avec les registres : lecture des capteurs, écran, liaison série et alertes.

La carte mesure la température, l'humidité et la lumière, les affiche sur un petit écran OLED et les envoie au PC. Si la température sort d'une plage, une LED change de couleur et un buzzer sonne.

## Prototype sur Breadbord
![Schéma](docs/montage.jpg)

## Schéma KiCad
![Montage](docs/station-meteo.svg)

## PCB KiCad
![PCB routage](docs/pcb1.png)
![PCB en 3D](docs/pcb2.png)

## Ce qui marche

- V0 : projet de base, LED qui clignote
- V1 : lecture du DHT11 (température, humidité) et envoi au PC
- V2 : lumière avec une photorésistance (ADC)
- V3 : affichage sur l'écran OLED (I2C)
- V4 : alertes avec 3 LED et un buzzer

Bleu en dessous de 18 °C, vert entre 18 et 26 °C, rouge avec un bip au-dessus.

## Câblage

| Élément | Nucleo | STM32 |
| --- | --- | --- |
| DHT11 (data) | D7 | PA8 |
| Écran OLED (SCL / SDA) | D15 / D14 | PB8 / PB9 |
| Photorésistance (pont avec 10 kΩ) | A0 | PA0 |
| Buzzer (via un transistor 2N2222A) | D8 | PA9 |
| LED rouge / verte / bleue (220 Ω) | D9 / D10 / D11 | PC7 / PB6 / PA7 |

Tout est alimenté en 3,3 V.

## Organisation du code

Un fichier par périphérique : `dht11`, `uart2`, `i2c1`, `ssd1306` (l'écran), `adc1` et `alert`. Le `main.c` se contente d'appeler leurs fonctions.

## Lancer le projet

Ouvrir le projet dans STM32CubeIDE, compiler et flasher. Les mesures s'affichent aussi dans un terminal série, sur le port du ST-LINK, à 115200 bauds.

## Ce que j'ai utilisé

Le manuel de référence RM0390, le manuel de la Nucleo (UM1724) et les datasheets du DHT11 et du SSD1306.

## Ce que ce projet m'a appris

- Utiliser CubeMX pour l'initialisation de la carte (horloge, broches, timer, I2C, ADC), puis piloter les périphériques directement par les registres
- Configurer moi-même en registres l'UART2 et les broches des alertes (MODER, BSRR), en m'aidant du manuel de référence RM0390
- Comprendre et coder un protocole à partir d'un chronogramme (DHT11)
- Organiser le code en modules, un fichier .c et .h par périphérique
- Câbler sur breadboard et chercher les pannes au multimètre 
- Utiliser Git et GitHub au quotidien : commits par version, push, pull, et réparer un conflit simple
- Documenter un projet au fur et à mesure

## Auteur

Merveil Joresse N'Goulou Wamena, étudiant en Master ESET à l'Université Savoie Mont Blanc.
[LinkedIn](https://www.linkedin.com/in/merveil-joresse-n-goulou-wamena-48160b221)
