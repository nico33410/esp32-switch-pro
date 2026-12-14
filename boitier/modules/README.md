# ProCon · 85 × 85 × 45 mm

![Illustration avec commandes](Apercu.png)

Dimensions hors commandes et vis. Les accessoires illustrés sont indicatifs. Seuls le socle et les couvercles sont à imprimer pour les boîtiers. Le socle est commun aux deux couvercles. Pour deux modules, imprimer deux [socles](Socle.stl) et un couvercle de chaque type. Prévoir une carte RJ45 vers JST XH 5 broches de 40 × 36 mm par module.

| Commandes | STL | SolidCraft | STEP |
|---|---|---|---|
| Quatre boutons | [Couvercle 4B](Couvercle-4B.stl) | [Projet](Quatre-boutons.sc) | [Assemblage](Quatre-boutons.step) |
| Joystick et bouton | [Couvercle JB](Couvercle-JB.stl) | [Projet](Joystick-bouton.sc) | [Assemblage](Joystick-bouton.step) |

![Socle commun et ouverture RJ45 vue de l’arrière](Arriere.png)

## Encombrement de la prise J2

**Utiliser le PCB module avec J2 coudé S5B-XH-A**, au pas de 2,50 mm ([fiche JLCPCB C20089284](https://jlcpcb.com/partdetail/JST-S5B_XHA/C20089284)). Le JST et le RJ45 se branchent par les bords opposés. Les connecteurs J32 à J37 du cœur et de la carte jacks restent verticaux. Le PCB module avec J2 vertical est incompatible avec le joystick dans ce socle.

Cordon RJ45 en haut, composants visibles, lire le JST de gauche à droite de 1 à 5. La broche 1 est la pastille carrée reliée à la masse. Sur le dessin KiCad, le RJ45 est en bas et la broche 1 est donc à droite. Vérifier la continuité hors tension avec un câble droit. Le [schéma de câblage, page 5](../../schematic/wiring_diagram.pdf) indique les correspondances des deux côtés.

Le [modèle de contrôle](Encombrement.step) représente des volumes simplifiés, à exclure de l'impression. Le PCB se termine à 8,6 mm au-dessus du fond extérieur. La prise avec sa fiche est représentée par un volume de 16 × 17,3 × 6,1 mm, hors fils. Sa face supérieure arrive à 14,7 mm. Le corps du joystick descend à 16,3 mm pour une profondeur sous panneau de 25,5 mm. Le jeu théorique est donc de **1,6 mm**. Guider les fils vers l'avant à plat, sans les replier sur la fiche. Vérifier la hauteur réelle du connecteur, les soudures et le libre retour du levier. La [documentation JST](https://www.jst-mfg.com/product/pdf/eng/eXH.pdf) décrit les deux orientations de la série XH.

## Montage

1. Imprimer le [gabarit](Gabarit.stl) en premier. Les trous depuis l'encoche mesurent 24, 24,2 et 24,4 mm. Les couvercles sont réglés à 24,2 mm avec une épaisseur de clipsage de 2 mm. Vérifier la retenue réelle du bouton. Imprimer les pièces en millimètres, à 100 %, socle sur son fond et couvercle sur sa face extérieure. Contrôler le pont de 18 mm au-dessus du RJ45.
2. Prévoir deux vis **M3 × 6** pour le PCB et quatre M3 × 10 pour le couvercle. Tarauder les avant-trous Ø 2,55 mm sans déboucher. Vérifier que les pattes et les soudures passent dans les 4 mm sous le PCB. La carte repose à 7 mm du dessous du boîtier. Son dessus est à 8,6 mm. Positionner le RJ45 dans la fenêtre arrière de 18 × 16 mm et aligner H1 et H2 (entraxe de 30 mm).
3. Orienter le couvercle avec le câble RJ45 à l’arrière. La vue de dessus utilise le centre du couvercle pour origine, X vers la droite et Y vers le câble. Les boutons 4B sont à X ±22 et Y ±18 mm. Orienter les cosses à l'écart de la prise RJ45 et des vis. Vérifier les cosses isolées, surtout près des deux vis du PCB.
4. Le centre du joystick est à (−11, −6) mm, son bouton à (24, 20) mm. Placer les potentiomètres à droite et vers soi. Monter la bague au-dessus du couvercle, le corps dessous. L'ouverture mesure 41 mm et les quatre trous Ø 2,5 mm sont disposés sur un carré de 32,5 mm. Vérifier le sens des axes et l'engagement des vis fournies.
5. Essayer à blanc avant vissage. Contrôler le débattement complet et le retour au centre, le verrouillage du RJ45, la fermeture sans pincement et la tenue du faisceau. Aucun essai physique n’a été réalisé.

## Câblage de J2

Vue de dessus, sortie RJ45 au fond. La numérotation suit celle de la carte, indépendamment de la couleur des fils.

| JST XH au pas de 2,50 mm | Contact RJ45 | Quatre boutons | Joystick et bouton |
|---|---|---|---|
| 1 | 2 | Commun des quatre contacts | Masse des deux potentiomètres et du bouton |
| 2 | 3 | Bas droite | Curseur X |
| 3 | 4 | Haut droite | Curseur Y |
| 4 | 5 | Haut gauche | Bouton de clic L3 ou R3 |
| 5 | 6 | Bas gauche | Alimentation des potentiomètres depuis le cœur |

Les poussoirs sont des contacts normalement ouverts. Utiliser les ports J1 à J4 du cœur pour les boutons, J5 pour le joystick droit et J6 pour le gauche. La résistance de 100 Ω est déjà sur le cœur. Confirmer la valeur des potentiomètres et le repérage des bornes au multimètre. Les photos ne précisent pas ces caractéristiques. Les prises RJ45 sont réservées à la manette. Ne jamais les raccorder à un réseau Ethernet ou PoE.

Les contrôles numériques portent sur les pièces imprimables et les cotes nominales. Le clipsage, le passage des cosses et du câble, la bague du joystick et les efforts en utilisation restent à valider physiquement.
