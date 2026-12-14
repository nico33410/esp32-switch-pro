# ProCon V2 • trois cartes pour une manette modulaire

## Comprendre l'électronique

Le [guide électrique en PDF](Guide-electrique.pdf) et sa [version HTML avec recherche](Guide-electrique.html) expliquent les chemins d’alimentation, la charge de la 18650, les protections, le flash USB, les entrées de la manette et la communication Bluetooth. Les pages 12 à 17 couvrent l’assemblage, les essais et les références JLCPCB.

Le [tableau d’achat consolidé](References-JLCPCB.csv) compte un cœur, une carte de jacks et six modules. Les deux codes proposés hors BOM restent à confirmer. Les douze embases XH des cartes cœur et jacks sont verticales. Les six embases XH des modules sont coudées. Pour le devis, utiliser les BOM et CPL séparés de chaque carte.

## Schémas et câblage

[Projet d’ensemble](ProCon-V2.kicad_pro) · [Schéma KiCad](ProCon-V2.kicad_sch) · [Plan A2 en PDF](ProCon-V2.pdf) · [Rapport ERC](ProCon-V2-ERC.rpt)

Dans le projet d’ensemble, A1 représente le cœur, A2 la carte de jacks et M1 à M6 les six exemplaires de l’adaptateur. Sur chaque bloc, J1.2 désigne la broche 2 du connecteur J1 de cette carte. Les fils montrent les liaisons externes. Pour chaque joystick, utiliser une seule entrée à la fois, RJ45 ou jack TRRS.

Ce schéma sert au câblage. Si un brochage change, reporter la modification sur cette feuille et relancer le contrôle électrique. Pour modifier un PCB ou produire les fichiers de fabrication, ouvrir le projet de la carte concernée dans le tableau ci-dessous.

Prototype KiCad 10. Ouvrir le [schéma de câblage interactif](wiring_diagram.html) dans un navigateur ou télécharger le [plan imprimable en cinq pages A4](wiring_diagram.pdf). La [fiche de remplacement A4](Guide-modules.pdf) regroupe les quatre dispositions, le brochage des joysticks et la correspondance des fils. La planche 5 du [schéma interactif](wiring_diagram.html#adaptateur) montre où trouver la broche 1. Le fichier [essais-modules.csv](essais-modules.csv) distingue le contrôle des connexions des essais physiques restant à faire.

| Carte | Dimensions | Couches | Quantité | Fichiers |
|---|---|---:|---:|---|
| Principale | 210 × 158 mm | 4 | 1 | [Projet](coeur/coeur.kicad_pro) · [Schéma](coeur/schema.pdf) · [PCB](coeur/coeur.kicad_pcb) · [Couches](coeur/couches.pdf) |
| Jacks | 210 × 60 mm | 2 | 1 | [Projet](jacks/jacks.kicad_pro) · [Schéma](jacks/schema.pdf) · [PCB](jacks/jacks.kicad_pcb) · [Couches](jacks/couches.pdf) |
| Adaptateur de boîtier | 40 × 36 mm | 2 | 6 + éventuellement 1 de secours | [Projet](module/module.kicad_pro) · [Schéma](module/schema.pdf) · [PCB](module/module.kicad_pcb) · [Couches](module/couches.pdf) |

Le cœur seul accepte les commandes RJ45. Les protections ESD des jacks se trouvent sur la carte supérieure. La résistance aux décharges électrostatiques sur les RJ45, notamment sans la carte supérieure, reste à qualifier. Les composants et rapports V2 priment sur les anciens visuels de principe.

## Adaptateur RJ45 et boîtiers de 45 mm

Le [socle commun de 85 × 85 mm](../boitier/modules/README.md) utilise le PCB 40 × 36 mm avec J2 **S5B-XH-A** coudé à 90° ([C20089284](https://jlcpcb.com/partdetail/JST-S5B_XHA/C20089284)). Sa fiche se branche par le bord opposé au RJ45. L’empreinte et le routage ont changé. Ne pas monter cette embase sur un ancien adaptateur prévu pour le B5B vertical. Les cinq fonctions et les faisceaux sont conservés.

Pour contrôler l’assemblage, placer le RJ45 vers le bas comme sur le [plan d’implantation](module/implantation.png). J2 se lit de gauche à droite 5, 4, 3, 2, 1. La pastille carrée à droite est la masse. Sur la manette en position d’utilisation, câble vers le haut, J2 se lit de gauche à droite 1 à 5. Contrôler le repère 1 de la fiche et la continuité avant branchement. Le CPL utilise les origines KiCad des composants. Vérifier la rotation et le centrage dans l’aperçu du fabricant.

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

- [Boîtier monobloc](../boitier/README.md) avec ouverture par le dessus. Les six perçages Ø 3,2 mm du cœur sont à X = 5 et 205 mm, Y = 12, 66 et 152 mm. Les quatre colonnes de la carte jacks traversent le cœur par des découpes de 7,6 × 9,6 mm sur Edge.Cuts, à X = 5 et 205 mm, Y = 24 et 53 mm. Vérifier les quatre fraisages fermés dans le Gerber de contour. Il reste 1,2 mm de PCB entre les découpes et le bord latéral. Les jacks se vissent à Y = 25 et 54 mm. Superposer les cartes composants vers le haut, bords avant alignés. Le pas des jacks est de 10,1 mm. Essayer deux fiches voisines du modèle retenu.
- Relier J32 à J37 de chaque carte au même numéro sur l’autre par six câbles JST XH 5 broches 2,50 mm, contacts 1 à 1. Les cordons passent derrière la carte supérieure. Contrôler le sens des fils au multimètre. Les groupes sont dans l’ordre J1 à J6.
- SW1 et J7 utilisent deux borniers à vis. SW1 reçoit un interrupteur maintenu. Sur J7, contact ouvert au démarrage pour jouer, fermé pour régler. Les poussoirs RESET et BOOT restent internes. J8 conserve les six sorties LED. Monter tout le circuit de vibration, bornier J9 compris, et laisser le moteur externe absent.
- BT1 reçoit le [support MPD BH-18650-PC](https://www.memoryprotectiondevices.com/datasheets/BH-18650-PC/BH-18650-PC-datasheet.pdf) traversant. **Accu Li-ion 18650 protégé uniquement**, 1S, charge à 4,2 V. Le support ne remplace pas la protection intégrée à la cellule. La V2 ne qualifie pas les accus nus. J10 est désormais réservé à la thermistance 103AT-2 de 10 kΩ, entre 1 et 2, en contact thermique avec la cellule et électriquement isolée. Ne jamais connecter un accu sur J10.
- Préserver l’espace autour de l’antenne à droite. Vérifier la place du support, l’accès à l’accu et la retenue de la sonde en boîtier. La profondeur supplémentaire par rapport à la proposition initiale dégage le support et les nappes.

## Routage de puissance du cœur

Le [PDF des couches](coeur/couches.pdf) montre les quatre couches de cuivre aux pages 2 à 5. Les pistes sont sur les faces externes. In1.Cu sert de plan de masse et In2.Cu distribue le 3,3 V.

Les grandes sections de CELL+ et SYS atteignent 1 mm quand le dégagement le permet. Les raccordements aux composants restent plus fins localement. Le raccordement 3,3 V du module ESP32 mesure 0,70 mm. Sept vias supplémentaires de perçage 0,30 mm doublent deux raccordements du module (3,3 V et masse), trois transitions SYS et deux transitions de la sortie du convertisseur moteur. Les pistes de données USB conservent leur géométrie.

À 20 °C, avec 35 µm de cuivre externe supposés, la somme des résistances des pistes positives de BT1 à U8 via Q4 et U5 passe d’environ 95 à 70 mΩ. Estimation par tronçon avec 0,493 mΩ par carré, hors composants, contacts, vias et retour de masse. À 1 A constant sur ce trajet, cela représente environ 70 mV de chute. Vérifier au banc la tension aux bornes du module ESP32 et l’échauffement en charge, au démarrage et pendant les transmissions radio. Si un moteur est monté, répéter les mesures avec sa charge réelle.

## Contrôles et limites

Chaque répertoire comporte un rapport ERC, un rapport DRC avec comparaison au schéma, un PDF de couches et une nomenclature. Les symboles de contrôle à broches passives limitent l’ERC. Toutes les connexions de chaque carte sont tracées par des fils, y compris les alimentations et les masses. Un point marque une jonction. Deux fils qui se croisent sans point restent indépendants. Chaque nom de signal figure une seule fois sur son réseau. Sur des copies sans étiquettes, KiCad retrouve les mêmes groupes de broches sur les trois cartes (561 broches pour le cœur, 158 pour les jacks et 13 pour le module, contacts inutilisés compris). Les GPIO, les indices de boutons et les adresses des deux MCP23017 sont conservés. Utiliser exclusivement le profil logiciel RJ45. Les tests de permutation portent sur les contacts et les fichiers de fabrication, sans carte physique.

Les archives Gerber et les placements sont destinés à la revue du prototype. Les codes JLCPCB hérités sont à reconfirmer. Les lignes sans code concernent les nouvelles pièces. Contrôler les origines de placement, les rotations, la soudure des traversants, les tolérances, le traitement des vias thermiques et des perçages de U3.39, l’empilage et les 90 Ω USB auprès du fabricant. Les plans internes du cœur sont GND et 3,3 V. Aucun devis ni envoi externe.

Avant mise sous tension, contrôler la polarité et l’isolement. Sur alimentation limitée et simulateur de batterie, qualifier le circuit de charge du BQ24074, le comportement en USB lent, l’inhibition thermique, l’anti-inversion avec et sans USB, la jauge et le convertisseur moteur à vide. Ne jamais inverser volontairement un accu réel. Tester le flash dans les deux orientations du câble, les commandes, la stabilité des axes, les LED, le Bluetooth et la portée radio. Aucun essai au banc réalisé à ce stade.
