# ProCon V2 • trois cartes pour une manette modulaire

## Comprendre l'électronique

Le [guide électrique en PDF](Guide-electrique.pdf) et sa [version HTML avec recherche](Guide-electrique.html) expliquent les chemins d’alimentation, la charge de la 18650, les protections, le flash USB, les entrées de la manette et la communication Bluetooth. Les pages 12 à 17 couvrent l’assemblage, les essais et les références JLCPCB.

Le [tableau d’achat consolidé](References-JLCPCB.csv) compte un cœur, une carte de jacks et six modules. Les codes proposés pour les deux JST restent à confirmer. Pour le devis, utiliser les BOM et CPL séparés de chaque carte.

## Schémas et câblage

Prototype KiCad 10. Ouvrir le [schéma de câblage interactif](wiring_diagram.html) dans un navigateur ou télécharger le [plan imprimable en quatre pages A4](wiring_diagram.pdf). Les [instructions de remplacement](Guide-modules.pdf) reproduisent les positions de la vue de face. Le fichier [essais-modules.csv](essais-modules.csv) distingue le contrôle des connexions des essais physiques restant à faire.

| Carte | Dimensions | Couches | Quantité | Fichiers |
|---|---|---:|---:|---|
| Principale | 210 × 158 mm | 4 | 1 | [Projet](coeur/coeur.kicad_pro) · [Schéma](coeur/schema.pdf) · [PCB](coeur/coeur.kicad_pcb) · [Couches](coeur/couches.pdf) |
| Jacks | 210 × 60 mm | 2 | 1 | [Projet](jacks/jacks.kicad_pro) · [Schéma](jacks/schema.pdf) · [PCB](jacks/jacks.kicad_pcb) · [Couches](jacks/couches.pdf) |
| Adaptateur de boîtier | 40 × 36 mm | 2 | 6 + éventuellement 1 de secours | [Projet](module/module.kicad_pro) · [Schéma](module/schema.pdf) · [PCB](module/module.kicad_pcb) · [Couches](module/couches.pdf) |

Le cœur seul accepte les commandes RJ45. Les protections ESD des jacks se trouvent sur la carte supérieure. La résistance aux décharges électrostatiques sur les RJ45, notamment sans la carte supérieure, reste à qualifier. Les composants et rapports V2 priment sur les anciens visuels de principe.

## Un seul câblage pour les quatre modules de boutons

Vue de face, sortie du cordon vers le haut. Relier une borne de chaque poussoir normalement ouvert au commun XH 1. Les quatre autres bornes vont aux fils du tableau. Pour changer le rôle d’un boîtier, éteindre la manette et changer de prise. Garder la même orientation et changer la légende. Un profil de remappage personnalisé continue de s’appliquer.

| Position | JST XH 5 | RJ45 | J1 Direction | J2 Système | J3 ABXY | J4 Gâchettes |
|---|---:|---:|---|---|---|---|
| Commun | 1 | 2 | GND | GND | GND | GND |
| Haut gauche | 4 | 5 | Haut | − | Y | L |
| Haut droite | 3 | 4 | Droite | + | X | R |
| Bas gauche | 5 | 6 | Gauche | Capture | B | ZL |
| Bas droite | 2 | 3 | Bas | HOME | A | ZR |

Les quatre prises de boutons ne distribuent aucune alimentation. RJ45 1, 7 et 8 sont isolés sur tous les ports. Les prises transportent des commandes propriétaires sur cordon droit 8P8C. **Jamais d’Ethernet ni de PoE.** Un câble croisé ou un adaptateur V1 peut donner des fonctions incorrectes. La V2 change J1, l’alimentation et l’ordre des axes de J5. Ne pas mélanger les générations.

Les boutons des jacks TS sont en parallèle. Si une touche reste active après changement de boîtier, débrancher le jack correspondant et essayer un autre câble. La permutation remplace un périphérique défaillant. Un port défaillant sur la carte principale demeure une panne de la carte principale.

## Joysticks

Même adaptateur passif, faisceau différent. J5 reçoit le stick droit, J6 le gauche. XH 1 = masse, 2 = X, 3 = Y, 4 = clic vers la masse, 5 = alimentation 3,3 V via 100 Ω. R42 et R43 sont sur le cœur et limitent le courant de chaque stick. Les jacks TRRS J30 et J31 utilisent pointe alimentation, anneau 1 X, anneau 2 Y et corps masse. R3 et L3 sont sur J28 et J29. Une seule source analogique par côté. La chute de tension et la course sont à contrôler avec le joystick choisi.

**Réserver J5 et J6 aux joysticks.** Aucun détrompage mécanique entre les RJ45. Identifier les deux prises et leurs câbles par une couleur et un repère tactile. Couper la manette avant tout échange.

## Assemblage du cœur

- Superposer les deux cartes côté composants vers le haut, bords avant alignés. Fixations communes Ø3,2 mm aux coordonnées (5,25), (205,25), (5,54) et (205,54) en mm depuis le coin supérieur gauche. Deux points supplémentaires sur la base à (5,152) et (205,152). Valider l’épaisseur des entretoises avec les RJ45, les soudures et le passage des fiches. Le pas des jacks est de 10,1 mm. Essayer deux fiches voisines du modèle retenu.
- Relier J32 à J37 de chaque carte au même numéro sur l’autre par six câbles JST XH 5 broches 2,50 mm, contacts 1 à 1. Les cordons passent derrière la carte supérieure. Contrôler le sens des fils au multimètre. Les groupes sont dans l’ordre J1 à J6.
- SW1 et J7 utilisent deux borniers à vis. SW1 reçoit un interrupteur maintenu. Sur J7, contact ouvert au démarrage pour jouer, fermé pour régler. Les poussoirs RESET et BOOT restent internes. J8 conserve les six sorties LED. Monter tout le circuit de vibration, bornier J9 compris, et laisser le moteur externe absent.
- BT1 reçoit le [support MPD BH-18650-PC](https://www.memoryprotectiondevices.com/datasheets/BH-18650-PC/BH-18650-PC-datasheet.pdf) traversant. **Accu Li-ion 18650 protégé uniquement**, 1S, charge à 4,2 V. Le support ne remplace pas la protection intégrée à la cellule. La V2 ne qualifie pas les accus nus. J10 est désormais réservé à la thermistance 103AT-2 de 10 kΩ, entre 1 et 2, en contact thermique avec la cellule et électriquement isolée. Ne jamais connecter un accu sur J10.
- Préserver l’espace autour de l’antenne à droite. Vérifier la place du support, l’accès à l’accu et la retenue de la sonde en boîtier. La profondeur supplémentaire par rapport à la proposition initiale dégage le support et les nappes.

## Contrôles et limites

Chaque répertoire comporte un rapport ERC, un rapport DRC avec comparaison au schéma, un PDF de couches et une nomenclature. Les symboles de contrôle à broches passives limitent l’ERC. Toutes les connexions de chaque carte sont tracées par des fils, y compris les alimentations et les masses. Un point marque une jonction. Deux fils qui se croisent sans point restent indépendants. Chaque nom de signal figure une seule fois sur son réseau. Sur des copies sans étiquettes, KiCad retrouve les mêmes groupes de broches sur les trois cartes (561 broches pour le cœur, 158 pour les jacks et 13 pour le module, contacts inutilisés compris). Les GPIO, les indices de boutons et les adresses des deux MCP23017 sont conservés. Utiliser exclusivement le profil logiciel RJ45. Les tests de permutation portent sur les contacts et les fichiers de fabrication, sans carte physique.

Les archives Gerber et les placements sont destinés à la revue du prototype. Les codes JLCPCB hérités sont à reconfirmer. Les lignes sans code concernent les nouvelles pièces. Contrôler les origines de placement, les rotations, la soudure des traversants, les tolérances, le traitement des vias thermiques et des perçages de U3.39, l’empilage et les 90 Ω USB auprès du fabricant. Les plans internes du cœur sont GND et 3,3 V. Aucun devis ni envoi externe.

Avant mise sous tension, contrôler la polarité et l’isolement. Sur alimentation limitée et simulateur de batterie, qualifier le circuit de charge du BQ24074, le comportement en USB lent, l’inhibition thermique, l’anti-inversion avec et sans USB, la jauge et le convertisseur moteur à vide. Ne jamais inverser volontairement un accu réel. Tester le flash dans les deux orientations du câble, les commandes, la stabilité des axes, les LED, le Bluetooth et la portée radio. Aucun essai au banc réalisé à ce stade.
