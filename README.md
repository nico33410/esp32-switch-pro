# ESP32 Pro Controller

Manette Nintendo Switch personnalisée basée sur un ESP32 WROOM. Le firmware cible **ESP-IDF 6.x** et émule une Pro Controller via Bluetooth Classic HID.

## Câblage de la manette V2

Le [projet d’ensemble KiCad 10](schematic/ProCon-V2.kicad_pro) réunit sur [une feuille A2](schematic/ProCon-V2.pdf) le cœur, la carte de jacks, les six modules et leurs câbles. Les [trois projets de fabrication](schematic/README.md#schémas-et-câblage) restent indépendants.

Le [guide électrique de la V2](schematic/Guide-electrique.pdf) détaille les circuits et leurs choix de conception. Sa [version consultable hors ligne](schematic/Guide-electrique.html) permet de rechercher un composant par repère, référence fabricant ou code JLCPCB.

Ouvrir le [schéma interactif](schematic/wiring_diagram.html) dans un navigateur ou [imprimer les quatre planches A4](schematic/wiring_diagram.pdf). Choisir une commande pour retrouver le port RJ45, le numéro du contact, le fil JST XH, le jack et l’entrée électronique.

La [carte modulaire](schematic/README.md) utilise le profil RJ45. J10 reçoit la sonde de température. L’accu protégé va dans BT1. Le pourcentage vient du MAX17048 et GPIO36 indique l’état de charge.

## Choisir le firmware selon la carte

| Carte | Option `CONFIG_PROCON_BOARD_RJ45` | ZR | Direction bas |
|---|---|---|---|
| JST d’origine | Désactivée par défaut | J4 broche 6 → GPA7 à `0x20` | J1 broche 3 → GPB7 à `0x20` |
| RJ45 V1 avec jacks | Activée | J4 broche 3 ou J24 → GPA0 à `0x21` | J1 broche 6 ou J15 → GPA1 à `0x21` |
| [RJ45 V2 modulaire](schematic/README.md) | Activée | J4 broche 3 ou J24 → GPA0 à `0x21` | J1 broche 3 ou J15 → GPA1 à `0x21` |

Pour la V2, consulter les [schémas et plans des trois cartes](schematic/README.md) et le [guide des modules interchangeables](schematic/Guide-modules.pdf). Les fichiers Gerber et les perçages sont regroupés dans l’archive ZIP de chaque carte. Les faisceaux V1 et V2 ont des brochages différents.

La procédure ci-dessous concerne la **carte JST**. Pour la V2, vérifier que le [profil RJ45](Esp32-pro/sdkconfig.rj45.defaults) est activé dans la configuration de compilation. Il attend un second MCP23017, une jauge I²C et un câblage différent des LED.

Sur la JST, ZR et Bas utilisent deux entrées distinctes. [Microchip réserve GPA7 et GPB7 aux sorties](https://support.microchip.com/s/article/GPA7---GPB7-Cannot-Be-Used-as-Inputs-In-MCP23017) en raison d’un risque de perturbation du bus I²C si un contact change pendant la lecture. Cette limite du montage d’origine subsiste avec le firmware actuel. En mode réglage, tester les deux boutons séparément puis ensemble et surveiller les autres entrées. Sur la RJ45, les broches GPA7 et GPB7 des deux circuits sont laissées libres.

## Fonctions disponibles

- 16 boutons sur MCP23017 par I²C et deux clics de joystick sur GPIO.
- Deux sticks analogiques sur ADC1, avec mesure automatique de leur position centrale au démarrage.
- Jusqu'à quatre profils de touches, permutation/inversion des axes et turbo, configurables depuis une interface Wi-Fi locale.
- Rapports HID Switch, LEDs joueur, LED HOME et moteur vibrant.
- Niveau batterie LiPo mesuré sur GPIO36 avec un pont diviseur 10 kΩ / 10 kΩ.
- Couleurs de la manette fournies à la Switch via l'émulation SPI.

Le gyroscope et le NFC/IR ne sont pas implémentés ; aucun échantillon IMU n’est envoyé.

## Prérequis et compilation

Le projet ESP-IDF se trouve dans [`Esp32-pro/`](/G:/code/esp32-switch-pro/Esp32-pro). Suivre la procédure détaillée : [`PROCEDURE.md`](/G:/code/esp32-switch-pro/Esp32-pro/PROCEDURE.md).

```bash
cd Esp32-pro
idf.py -B build-idf6 -D SDKCONFIG=sdkconfig.idf6 -D IDF_TARGET=esp32 build
idf.py -B build-idf6 -p COM3 flash monitor
```

Les paramètres matériels sont centralisés dans [`config.h`](/G:/code/esp32-switch-pro/Esp32-pro/main/config.h).

## Câblage de l’ancienne carte JST

| Fonction | Broche ESP32 |
| --- | --- |
| MCP23017 SDA / SCL | GPIO21 / GPIO22 |
| Stick gauche X / Y | GPIO34 / GPIO35 |
| Stick droit X / Y | GPIO32 / GPIO33 |
| Batterie | GPIO36 |
| Clics L3 / R3 | GPIO25 / GPIO26 |
| Mode configuration, actif bas au démarrage | GPIO16 |
| LEDs joueur | GPIO27 / GPIO14 / GPIO12 / GPIO13 |
| LED HOME | GPIO15 |
| Transistor du moteur | GPIO4 |

Le MCP23017 utilise l'adresse `0x20` lorsque A0, A1 et A2 sont à la masse. Tous ses boutons sont actifs bas avec les pull-ups internes activés.

GPIO12 et GPIO15 sont des broches de strapping de l’ESP32. Le câblage des LED sur ces broches doit rester passif au reset. Sur la V2, les LED correspondantes utilisent GPIO23 et GPIO17.

## Batterie de l’ancienne carte JST

Le diviseur est : `VBAT → 10 kΩ → GPIO36 → 10 kΩ → GND`. Le firmware calibre la conversion ADC puis multiplie la tension mesurée par deux. Les seuils correspondent à la tension réelle de la LiPo et sont définis dans `config.h` : 4,10 V, 3,85 V, 3,65 V et 3,45 V.

L’ADC de l’ESP32 varie d’une carte à l’autre. Vérifier la valeur au multimètre sur un prototype et ajuster ces seuils si nécessaire.

## Configuration des touches

Maintenir GPIO16 à GND pendant l’allumage. La manette crée alors le point d’accès `ProCon-Setup`, puis l’interface est accessible sur `http://192.168.4.1`.

Le mot de passe Wi-Fi est défini dans `config.h` et doit être modifié avant une utilisation hors d’un environnement maîtrisé. Le mode configuration n’exécute pas le Bluetooth.

## Appairage Switch

1. Démarrer normalement, sans maintenir GPIO16 à la masse.
2. Dans la Switch, ouvrir **Manettes → Changer le style/l’ordre**.
3. Choisir la Pro Controller détectée.

L’adresse de la Switch et l’état des profils sont enregistrés dans NVS.
