# Spécification de la carte Pro Controller RJ45 — révision du 12 décembre 2026

**Avant routage** — consulter la [revue électrique et mécanique](revue-jlcpcb.md), la [nomenclature JLCPCB provisoire](BOM-JLCPCB-provisoire.csv) et les [51 fiches d’achat](achats-provisoires.csv). La disponibilité pour assemblage, le passage en charge complète et les marges thermiques restent à confirmer.

La feuille RJ45 réunit les commandes, l’ESP32-WROOM-32E, les deux MCP23017, la jauge MAX17048 et les circuits de charge et d’alimentation. La carte JST se trouve dans le dossier parent. La feuille A1 inclut le pont USB–UART, le circuit moteur et les empreintes des 119 composants et 12 points de test.

Le port USB-C reçoit du 5 V et utilise D+/D− pour identifier la source puis pour programmer la carte depuis un ordinateur. J7 sélectionne le mode réglage au démarrage. SW1 coupe le 3,3 V de la manette et désactive le convertisseur moteur. La charge et la jauge restent alimentées. U11 fournit le 3,3 V du contrôleur USB-C et des portes logiques U7 et U13 ainsi que du comparateur U14 depuis VBUS, même en position arrêt.

## Brochage des commandes

J1 à J6 utilisent la prise coudée 8P8C **Ckmtw R-RJ45R08P-A001** (C50691379). Le [comparatif des plans et les précautions de remplacement](rj45.md) couvrent les variantes. Garder les huit liaisons directes, sans transformateur intégré. Ces prises alimentent les commandes. Ne jamais les relier à un réseau Ethernet ou PoE.

Toutes les connexions électriques se suivent par des fils, y compris les alimentations et les masses. Les points indiquent les jonctions. Les inscriptions le long des fils sont de simples annotations. Dans KiCad, utiliser la surbrillance du réseau pour suivre un fil à travers les croisements.

| Broche | J1 Direction | J2 Système | J3 ABXY | J4 Gâchettes | J5 Stick D | J6 Stick G |
|---|---|---|---|---|---|---|
| 1 | 3,3 V | 3,3 V | 3,3 V | 3,3 V | 3,3 V | 3,3 V |
| 2 | GND | GND | GND | GND | GND | GND |
| 3 | Droite | HOME | A | ZR | RY | LX |
| 4 | Haut | + | X | R | RX | LY |
| 5 | Gauche | − | Y | L | R3 | L3 |
| 6 | Bas | Capture | B | ZL | NC | NC |
| 7–8 | NC | NC | NC | NC | NC | NC |

Utiliser des embases 8P8C passives, sans magnétiques Ethernet, et reporter
la numérotation sur les cordons côté commandes. Marquer chaque embase
« COMMANDES — PAS LAN ».

- **J7 SETUP** · Bornier à vis deux fils. Relier un poussoir normalement ouvert entre 1 (GPIO16) et 2 (GND). Pour le réglage, maintenir le poussoir fermé avant de mettre SW1 sur ON, puis le relâcher après le démarrage.
- **SW1 POWER** · Bornier à vis deux fils. Relier un interrupteur à contact maintenu entre 1 (SYS) et 2 (EN de U8). Fermé = marche. Ouvert ou débranché = arrêt par R13 (10 kΩ). La charge reste possible sur OFF. Un poussoir momentané n’assure pas le maintien.
- **J8, LEDs, 8 broches** — 1 joueur 1 (GPIO27), 2 joueur 2 (GPIO14),
  3 joueur 3 (GPIO23), 4 joueur 4 (GPIO13), 5 HOME (GPIO17),
  6 batterie faible (GPIO19), 7 GND commun, 8 NC. Une résistance par LED.
- **J9, moteur, 2 broches** — 1 retour commuté, 2 positif moteur,
  comme sur le connecteur moteur de la carte JST.
  GPIO4 pilote l'étage de puissance avec diode de roue libre.

Les deux borniers sont identiques, [Kefa KF301-5.0-2P](https://jlcpcb.com/partdetail/Cixi_KefaElec-KF301_5_02P/C474881), pas de 5,00 mm. Enlever l’USB et l’accu avant câblage. Pour chaque commande, utiliser uniquement les deux fils d’un contact sec, sans tension extérieure, dans un sens ou dans l’autre. Ne jamais relier les deux borniers entre eux. **SW1 ne comporte aucune masse**. Utiliser par exemple du fil AWG 22, dénudé sur 4,5 à 5 mm. La pastille carrée repère la borne 1. Les commandes de façade sont à acheter séparément. RESET et BOOT restent sur la carte.

## Batterie, charge et alimentation

La cellule est amovible. Le support à fils se fixe dans le boîtier et se raccorde à J10. La référence proposée est le [MPD BH-18650-W](https://products.memoryprotectiondevices.com/?page_id=753), prévu pour une 18650 avec protection intégrée. Le [plan MPD](https://s3.amazonaws.com/snapeda/datasheet/BH-18650-W_MPD.pdf) indique deux fils AWG 24. Le support et la sonde sont hors nomenclature du PCB. Référence retenue pour le prototype, [KeepPower P1826J](https://keeppower.com.cn/products_detail.php?id=366) protégée, 2 600 mAh, 3,7 V, charge à 4,2 V entre 0 et 45 °C. Vérifier la tenue mécanique et le contact de la sonde en boîtier avant de qualifier le couple accu/support.

| J10, embase détrompée JST PH à trois contacts | Raccordement côté batterie |
|---|---|
| 1 — BAT+ | Fil positif du support |
| 2 — NTC | Une borne de la thermistance 10 kΩ 103AT-2 fixée au support en contact thermique avec la cellule |
| 3 — BAT− | Retour commun du fil négatif du support et de la deuxième borne de la thermistance |

Prévoir une fiche JST PHR-3 avec une jonction isolée pour le retour commun. La sonde doit rester électriquement isolée et reprendre contact après chaque remplacement. Vérifier la polarité du faisceau avant branchement. Le détrompage de J10 ne protège pas contre une cellule insérée à l’envers. Q4 et Q5 assurent la fonction anti-inversion prévue, à qualifier au banc. Remplacer la cellule avec SW1 sur OFF et le câble USB retiré. Contrôler le maintien de la cellule et de la sonde. Vérifier aussi les seuils thermiques du chargeur avec la cellule choisie.

### Sélection automatique du courant USB

J11 reçoit du 5 V. Ses contacts VBUS alimentent directement le chargeur U5. U6 détecte le courant annoncé sur CC1/CC2. Le [BQ24392 U12](https://www.ti.com/lit/ds/symlink/bq24392.pdf) examine D+ et D− avant de relier les ports de données au CP2102N. Sur un câble USB-A vers USB-C, les deux fils de données sont nécessaires pour reconnaître un chargeur BC1.2. La sélection fonctionne même lorsque SW1 est sur OFF.

| Source détectée | Limite d’entrée de U5 | Programmation depuis un PC |
|---|---|---|
| Port de données classique (SDP), sans annonce Type-C renforcée | USB100, 90 à 100 mA, charge bloquée | Oui |
| Port de données avec charge (CDP) | USB500, 450 à 500 mA | Oui |
| Chargeur dédié reconnu (DCP) | USB500, 450 à 500 mA | Non |
| USB-C annonçant 1,5 A ou 3 A sur CC | USB500, 450 à 500 mA | Si U12 reconnaît un port de données |
| Source non reconnue, sans annonce renforcée | USB100, charge bloquée | Non garanti |

La limite est partagée entre le jeu et la charge. Le courant de la cellule peut être inférieur à cette limite, voire négatif en jeu. La sélection ne négocie aucune tension USB Power Delivery. En USB100 la sortie système reste disponible, la batterie peut fournir le complément, mais la carte ne la recharge pas. En USB500 la charge nécessite aussi l’autorisation de U12, une polarité correcte et une température valide. Une annonce USB ne mesure pas le courant réellement disponible. La suspension du bus PC reste à qualifier, car SUSPEND du pont UART reste libre. Voir la [revue du circuit de charge](revue-jlcpcb.md#charge-et-température).

BAT de U5 rejoint la jauge et, via Q4, J10.1. R9 (2,00 kΩ) fixe un courant de charge nominal d’environ 445 mA, sous réserve de puissance disponible et de température. R10 (68 kΩ) programme la minuterie de sécurité. La sortie SYS alimente U8 (TPS63021 fixe 3,3 V). L1 est une Sunlord MWSA0402S-1R5MT de 1,5 µH. L2 est une MWSA0402S-1R0MT de 1 µH. Les condensateurs d’entrée, de sortie et de VINA sont dessinés. R12 et C17 forment le réseau de démarrage EN du module ESP32. [Chargeur BQ24074](https://www.ti.com/lit/ds/symlink/bq24074.pdf) · [Régulateur TPS63021](https://www.ti.com/lit/ds/symlink/tps63021.pdf)

## Programmation et vibration

**Avant le flash, charger la batterie** sur un chargeur USB reconnu, de préférence avec SW1 sur OFF. Retirer le chargeur, laisser J7 ouvert, mettre SW1 sur ON et relier J11 au PC avec un câble USB de données. Sur un port limité à 100 mA, l’accu fournit l’appoint. Éviter le flash avec un accu vide ou absent. L’indication de présence USB confirme que l’alimentation est valide, sans garantir une recharge.

Le CP2102N QFN24 (U9) est alimenté en 3,3 V par la manette. R17 et R18 adaptent VBUS à son entrée de détection. D1 à D5 protègent respectivement D+, D−, CC1, CC2 et VBUS. Q1 et Q2 pilotent EN et GPIO0 à partir de DTR et RTS. Pour entrer manuellement en mode téléchargement, maintenir SW3 (BOOT), appuyer puis relâcher SW2 (RESET), puis relâcher SW3. J7 reste dédié au réglage Wi-Fi. [CP2102N, figures 2.3 et 2.6](https://www.silabs.com/documents/public/data-sheets/cp2102n-datasheet.pdf) · [Démarrage ESP32](https://docs.espressif.com/projects/esptool/en/latest/esp32/advanced-topics/boot-mode-selection.html)

La conception reprend la tension de 5 V de la carte JST comme hypothèse pour un moteur à balais. U10 (TPS61023) élève SYS vers environ 5 V avec L2 de 1 µH, R20 de 220 kΩ et R21 de 30 kΩ. Q3 (AO3400A) commute le retour sur J9.1 et D6 assure la roue libre vers J9.2. Confirmer la tension nominale et les courants de démarrage et de blocage du moteur avant de figer ces composants. [Convertisseur moteur TPS61023](https://www.ti.com/lit/ds/symlink/tps61023.pdf)

La [variante sans vibration](BOM-JLCPCB-sans-vibration.csv) comporte 107 composants pour 44 références. Laisser J9, U10, L2, Q3, D6, R20 à R23 et C26 à C28 non montés. GPIO4 aboutit alors à une pastille libre et TP6 est sans alimentation. Le même firmware convient. Si seul le moteur externe est absent, J9 peut simplement rester vide.

## Interfaces


- **I²C** — GPIO21 SDA, GPIO22 SCL, bus configuré à 400 kHz et rappels de 4,7 kΩ au 3,3 V. MCP23017 à 0x20 avec A2/A1/A0 à zéro et
  MCP23017 à 0x21 avec A2/A1 à zéro et A0 à 3,3 V. Les deux RESET partagent un rappel de 10 kΩ. Chaque circuit a son condensateur de 100 nF. Le premier conserve les anciennes
  affectations sauf ZR et Bas, qui vont respectivement à GPA0 et GPA1
  du second. Les boutons ferment le contact vers GND.
- **Batterie** — MAX17048 à 0x36 sur le même bus. VDD et CELL vont au
  positif protégé, avec un découplage de 100 nF près de VDD. L'ESP32
  indique le pourcentage estimé
  dans le mode réglage. LED faible active à 15 % ou moins, désactivée
  à partir de 18 %.

- **Présence USB et cycle de charge** — PGOOD (U5.7) rejoint GPIO18 avec R4. CHG (U5.9) rejoint GPIO36 avec R11. Les deux sorties sont actives à zéro. L’écran de réglage indique l’alimentation USB valide, le signal de cycle de charge et le pourcentage de la jauge. CHG concerne le premier cycle, peut rester actif pendant une suspension thermique et peut clignoter sur expiration de minuterie. Il peut rester inactif pendant une recharge d’entretien. L’interface lit le niveau instantané. Le diagnostic de défaut et la mesure du courant demandent d’autres contrôles. [BQ24074, tableau 9-2](https://www.ti.com/lit/ds/symlink/bq24074.pdf)
- **LED externes** — J8 relie directement les six sorties GPIO. Le faisceau doit intégrer une résistance en série sur chaque LED si les résistances ne sont pas ajoutées au PCB.

## Implantation provisoire du PCB

Ouvrir [le projet KiCad](procon-rj45-connectique.kicad_pro) pour charger les bibliothèques locales. Le [PCB](procon-rj45-connectique.kicad_pcb) reprend le format 100 × 100 mm de la carte JST sur deux couches. Les 119 composants et 12 points de test sont placés en face avant. Aucune piste n’est tracée.

![Vue de dessus de la carte RJ45 avant routage](implantation.png)

Les six embases RJ45 apparaissent sous forme de contours et de perçages dans cet aperçu. Certains circuits n’ont pas non plus de modèle 3D. J1 à J3 s’ouvrent à gauche et J4 à J6 à droite. Les borniers sont représentés par leurs contours. Les fils entrent par le haut pour J7 et par le bas pour SW1, les vis sont accessibles en face avant. J11 est accessible par le bas. L’antenne de l’ESP32 dépasse du bord supérieur. Vérifier l’espace disponible dans le boîtier, l’accès aux prises et les points de fixation avant de figer ces dimensions. Aucun trou de fixation du PCB n’est prévu à ce stade.

Les références des composants figurent sur F.Fab. La sérigraphie indique les fonctions des prises et boutons. Sur J10, le repère T correspond à la sonde de température.

Conserver `fp-lib-table` et les empreintes de `ProCon.pretty` avec le projet. Les cotes et les vérifications de fabrication sont détaillées dans la [revue JLCPCB](revue-jlcpcb.md). Le TPS63021 est représenté par ses pastilles dans la vue 3D.

| Composants | Adaptation locale à vérifier avant routage |
|---|---|
| U3 | Les 12 perçages de la pastille thermique passent de 0,20 à 0,30 mm. Vérifier le traitement des trous sous le module avec le fabricant. |
| J11 | Les contacts de masse A1/B12 et A12/B1 retrouvent une longueur de 1,15 mm. Un dégagement local laisse passer les plots de centrage. |
| SW2 et SW3 | Perçages Ø1,00 mm pour les Omron B3F-1000. |
| U5 | Empreinte RGT0016C avec semelle de 1,68 × 1,68 mm. |
| U8 | Empreinte DSJ de 3 × 4 mm au pas de 0,50 mm avec semelle PGND à six prolongements. |
| U9 | Empreinte QFN24 au pas de 0,50 mm avec semelle de 2,55 × 2,55 mm. |
| U12 | Empreinte RSE0010A à dix plages selon le dessin TI du BQ24392. |
| J1 à J6 | Embases 8P8C, perçages de 0,80 mm. Voir le [comparatif RJ45](rj45.md). |
| J7 et SW1 | Deux borniers KF301-5.0-2P, perçages Ø1,20 mm au pas de 5,00 mm. Vérifier l’accès aux vis et le passage des fils. |

## Points de test en face avant

Les 12 pastilles de 1,5 mm sont identifiées en sérigraphie et exclues de la nomenclature. Mesurer en haute impédance. Les tensions indiquées sont attendues après routage. Ne pas injecter d’alimentation sur ces pastilles.

| Repère | Signal | Vérification |
|---|---|---|
| TP1, TP12 | GND | Référence côté batterie ou côté moteur |
| TP2 | VBUS | Environ 5 V avec USB, même sur OFF |
| TP3 | BAT | Côté chargeur et jauge après Q4. Comparer à TP11 sous charge et en décharge |
| TP4 | SYS | Sortie de U5 avant les convertisseurs |
| TP5 | 3V3 | 3,3 V sur ON |
| TP6 | MOT+ | Environ 5 V sur ON si U10 est monté. Q3 commute le retour |
| TP7 | PGOOD_N | Sur ON, niveau bas si entrée valide |
| TP8 | CHG_N | Sur ON, niveau bas lors du cycle de charge. Voir les exceptions ci-dessus |
| TP9 | EN1 | Avec USB, bas pour USB100, haut pour USB500. Mesurer aussi CE sur R40.2 |
| TP10 | NTC | Point milieu R32 et sonde, environ 1,65 V à 25 °C avec USB. Mesurer TS séparément sur R36.1 |
| TP11 | CELL+ | J10.1 avant Q4, directement relié au positif du support |

Voir la [revue de qualification](revue-jlcpcb.md) et le [relevé de disponibilité](stock-jlcpcb.csv). U14 autorise la charge entre environ 9 et 39 °C à la sonde. Hors plage ou sonde débranchée ou en court-circuit, Q6 ou Q7 ouvre la branche TS du BQ24074. Vérifier les coupures au banc avant utilisation.

## Validation avant fabrication

| Fonction | Contrôle effectué ou essai restant |
|---|---|
| Connectique | Les 166 groupes exportés par KiCad correspondent au câblage attendu avec la protection batterie et les points de test. Ils comprennent 92 réseaux connectés et 74 broches volontairement libres. |
| Alimentation | Connexions VBUS, BAT, SYS, 3,3 V, TS, PGOOD et CHG vérifiées dans la netlist. Sur prototype, tester à cellule déchargée, sur batterie seule, puis sur sources USB100 et USB500. Mesurer le courant total du port, la température et le 3,3 V pendant les pointes radio. Vérifier le temps de charge pour la capacité réelle. |
| Flash USB-C | Liaisons vérifiées de J11 à R24/R25, de ces résistances à U12 et de U12 à U9, ainsi que TXD/RXD et DTR/RTS. Tester la commutation de U12 sur SDP et CDP, les deux orientations du câble et le redémarrage après flash. |
| Vibration | Vérifier le courant moteur réel et la stabilité des alimentations lors du démarrage. Contrôler l’arrêt après perte Bluetooth et réception de trames neutres. |
| Batterie et USB | Vérifier sur prototype la présence USB lors du branchement et du retrait, la charge de la cellule avec surveillance de température, le pourcentage affiché, et les transitions de la LED autour de 15 et 18 %. |
| Commandes et Bluetooth | Vérifier sur la console l'appairage, la reconnexion, chaque touche, chaque axe et le retour des LED. Sauvegarder un profil, couper l'alimentation, puis vérifier sa restitution. |
| PCB RJ45 | KiCad 10.0.8 ne signale aucun écart schéma–PCB ni violation de placement. Le contrôle DRC recense 339 liaisons non routées. Comparer les cotes, polarités et dégagements aux pièces achetées puis refaire le DRC après routage. Les Gerber du dossier parent correspondent à la carte JST. |

## Firmware

Les deux profils JST et RJ45 compilent sous ESP-IDF 6.1.1 pour la cible `esp32`. Les essais sur PC avec horloge et entrées simulées couvrent les 18 entrées logiques, le délai individuel de 0 et 100 ms, une combinaison maintenue, une séquence à deux étapes, une bascule et son relâchement, ainsi que la progression d'une courbe sur les 4 096 valeurs d'un axe. Le JavaScript de l'écran de réglage passe le contrôle syntaxique et les routes API qu'il appelle existent dans le serveur.

Les profils JST et RJ45 traitent les vibrations des rapports 0x01 et 0x10. Un temporisateur indépendant des lectures des boutons arrête le moteur après 80 ms sans renouvellement. Une commande continue est limitée à 800 ms. Une trame neutre ou une déconnexion coupe la sortie. Les tests sur PC avec horloge et GPIO simulés couvrent aussi les paquets incomplets, la relance et un échec du temporisateur.

Le contrôle électrique du schéma (ERC) sous KiCad 10.0.8 signale zéro erreur et zéro avertissement. La bibliothèque locale ProCon utilise des broches passives. Le contrôle électrique détecte donc moins de conflits de sens et de sources d’alimentation. La comparaison des netlists vérifie la continuité, tandis que les essais sur carte restent à effectuer.

Depuis `Esp32-pro` dans un terminal ESP-IDF 6 :

```powershell
idf.py -B build-rj45 -D SDKCONFIG=sdkconfig.rj45 '-D SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.rj45.defaults' -D IDF_TARGET=esp32 build
```

Cette configuration sélectionne le matériel RJ45 et le module 4 Mo.
Le profil de compilation habituel continue de cibler la carte JST.
