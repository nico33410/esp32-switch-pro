# ProCon V2 · Boîtier à ouverture supérieure

[Modèle SolidCraft](ProCon-V2.sc) · [Assemblage STEP](ProCon-V2.step) · [Vue éclatée](Vue-eclatee.png)

**239 × 172,6 × 61,2 mm hors têtes de vis.** Le socle intègre la façade et les dix supports. Seul le couvercle est démontable. Les quatre angles du boîtier ont un rayon de 6 mm, le bord supérieur un rayon de 2 mm et le dessous un rayon de 1,5 mm.

Les quatre colonnes de la carte jacks traversent les [découpes oblongues du cœur](../schematic/coeur/implantation.pdf), deux le long de chaque bord latéral.

![Boîtier ouvert](Vue-eclatee.png)

## Accès USB-C et câblage interne

La fenêtre arrière de 16 × 10 mm, avec des rayons de 2 mm, est centrée à X = 110 mm et Z = 13,2 mm. Elle laisse passer un gabarit de 14 × 8 mm centré. La face de J11 se trouve environ 11,8 mm en retrait de la face externe. Vérifier que le corps moulé de la fiche peut entrer dans cette ouverture sur la profondeur nécessaire.

Les borniers à entrée horizontale disposent d’environ 9,5 mm pour le passage des fils derrière la carte. Vérifier la courbure des fils avant le serrage.

## Dégagement de l'antenne Bluetooth

Le bord du PCB est à X = 210 mm, le bout de l'antenne à X = 216,15 mm et la face intérieure de la paroi à X = 224 mm. Le jeu mécanique nominal atteint donc **7,85 mm**. La paroi reste fermée et mesure 3 mm d'épaisseur. Garder cet espace libre de fils et de pièces métalliques. Vérifier la portée radio sur le prototype fermé.

Le paramètre SolidCraft `BordAntenne` règle la distance entre le bord du PCB et la paroi intérieure (14 mm). La façade et le couvercle suivent la largeur du socle. Les vis de fermeture côté antenne sont à X = 222 mm.

## Impression et montage

Imprimer une fois le [socle](Socle.stl) et une fois le [couvercle](Couvercle.stl) à 100 %, unités en mm. Prévoir au minimum 239 × 172,6 mm utiles, plus la marge nécessaire à l'adhérence. Poser le fond du socle sur le plateau. Imprimer le couvercle face extérieure sur le plateau, raidisseurs vers le haut. Contrôler dans le trancheur les premières couches des arrondis et les ponts au-dessus des prises. Si nécessaire, limiter les supports aux fenêtres pour pouvoir les enlever par l'avant. Les STL conservent leurs coordonnées d'assemblage.

![Appuis du cœur et colonnes des jacks](Interieur.png)

Prévoir dix vis M3 × 8 pour les deux cartes et quatre M3 × 10 pour le couvercle, à tête cylindrique ou bombée. Vérifier les avant-trous imprimés de 2,55 mm et tarauder à M3 × 0,5 sans forcer au fond des trous borgnes. Les appuis du cœur sont à 10 mm du fond extérieur et ceux des jacks à 33,6 mm. Les vis de chaque carte sont indépendantes.

1. Monter à blanc, sans accu ni câble externe. Orienter les RJ45 vers la façade. Décaler le cœur de 2 mm vers l'arrière par rapport aux axes des vis. Engager les colonnes hautes dans les quatre découpes, descendre à plat, puis avancer de 2 mm. Vérifier que les RJ45 entrent librement. Visser le cœur sur ses six appuis avant de poser la carte supérieure.
2. Câbler J7, SW1 et éventuellement J9 depuis l'intérieur. Garder l'accès à J11 libre. Préparer les nappes JST XH du cœur.
3. Descendre la carte jacks à plat, décalée de 2 mm vers l'arrière. La faire glisser vers l'avant sur les quatre colonnes jusqu'à aligner les prises et les trous. Fixer avec les quatre autres vis M3 × 8. Brancher les six nappes. Les TRRS sont du côté J6.
4. Essayer les prises et vérifier le passage des fils, puis poser le couvercle par le dessus. Pour retirer une carte, la dévisser et la reculer de 2 mm avant de la soulever. Retirer la carte jacks en premier.

## Contrôles sur le prototype

Les cotes ci-dessous partent du coin supérieur gauche des PCB vus dans KiCad. Dans le STEP, les distances vers l’arrière correspondent à des Y négatifs.

| Élément | Position ou dimensions en mm |
|---|---|
| Cœur, six points M3 | X = 5 et 205, à 12, 66 et 152 du bord avant |
| Jacks, quatre points M3 | X = 5 et 205, à 25 et 54 du bord avant |
| Passages dans le cœur | 7,6 × 9,6, centres à 24 et 53 du bord avant, mêmes X |
| Colonnes hautes | Ø 6,4, renfort conique au pied, jeu radial nominal 0,6 |
| RJ45 | Six fenêtres 18 × 16, R1, X = 20 + 34 × i, Z = 18, i de 0 à 5 |
| Jacks | Vingt trous Ø 9, X = 9,05 + 10,1 × i, Z = 38,2, i de 0 à 19 |

La vérification numérique porte sur les dimensions nominales et les sections des pièces. Les PCB équipés ne sont pas inclus dans le STEP. Vérifier sur pièces le centrage des jacks (axe supposé 3 mm au-dessus du PCB), le passage de deux fiches voisines, le déverrouillage des RJ45 et le branchement USB-C. Contrôler le jeu des colonnes et des soudures, le passage des faisceaux et l’échauffement boîtier fermé. Les découpes pour LED et boutons restent à définir.

Le fichier SolidCraft permet de modifier notamment `Ecart` (espace entre les PCB), `Carte` (épaisseur de chaque PCB), `AxeJack`, `PassageJack` et `AvantTrou`. Recontrôler les longueurs de vis et les jeux après modification. Le [script de construction SolidCraft](modele.json) permet aussi de recréer le modèle.
