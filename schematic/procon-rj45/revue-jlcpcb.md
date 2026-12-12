# Revue avant routage · Pro Controller RJ45 · 12 décembre 2026

**Prototype à qualifier avant fabrication en série.** La carte reste à router. La charge en USB100 est bloquée par le matériel. Vérifier la fenêtre thermique, la reconnexion sous USB, les profils de courant et le comportement en boîtier sur banc.

## Achat et assemblage

La [BOM pour le devis](BOM-JLCPCB-provisoire.csv) regroupe 119 emplacements en 51 références. Le [tableau de contrôle](achats-provisoires.csv) donne les fabricants, quantités, valeurs du schéma et liens individuels vers JLCPCB. Chaque repère apparaît une fois. Le choix porte sur le catalogue chinois JLCPCB et comprend des fabricants internationaux. Les éléments du faisceau, la cellule protégée, la sonde, les LED, le moteur et les commandes externes sont hors BOM carte.

Choisir **Standard PCBA** pour le devis. Les fiches [ESP32 C701341](https://jlcpcb.com/partdetail/EspressifSystems-ESP32_WROOM_32EN4/C701341) et [TUSB320LAI C132554](https://jlcpcb.com/partdetail/TexasInstruments-TUSB320LAIRWBR/C132554) demandent ce service. Les six [RJ45 C50691379](https://jlcpcb.com/partdetail/53325975-R_RJ45R08PA001/C50691379) impliquent aussi une opération de soudure traversante à confirmer au devis. Contrôler les traversants J7 à J10 et SW1 à SW3 et les ancrages de J11 dans le devis. Le stock affectable dépend du lot et des pertes d’assemblage. Aucun stock réservé, aucun fichier envoyé. [Format BOM](https://jlcpcb.com/help/article/bill-of-materials-for-pcb-assembly) · [Approvisionnement JLCPCB](https://jlcpcb.com/help/article/how-to-build-your-own-parts-library-in-jlcpcb)

### Choix des références

Le [relevé public JLCPCB](stock-jlcpcb.csv) du 12 décembre 2026 distingue les références retenues, les alternatives et les anciens choix. Le relevé indique un stock positif pour 49 des 51 codes retenus. Les quantités du [bornier C474881](https://jlcpcb.com/partdetail/Cixi_KefaElec-KF301_5_02P/C474881) et de [U14 C69031](https://jlcpcb.com/partdetail/MicrochipTech-MCP6542_ISN/C69031) restent à confirmer. Une case vide indique une quantité inconnue. Pour les six RJ45 par carte, les 93 unités C50691379 permettent au plus 15 cartes avant pertes. Voir les [variantes et limites de substitution](rj45.md). R8 (77 pièces) et U8 (192) sont à surveiller. Les classes base et expand désignent les catalogues Basic et Extended. Refaire le contrôle pour la quantité réelle avant commande.

Les résistances 0603 à 1 % peuvent être achetées chez plusieurs fabricants à puissance, tension, coefficient thermique et encombrement compatibles. R17 conserve 22,1 kΩ. R10 passe de 68,1 à 68 kΩ et le couple R20/R21 de 732/100 à 220/30 kΩ. La nouvelle paire consomme environ 20 µA au lieu de 6 µA à 5 V. Garder les valeurs précises qui fixent les autres seuils. La [variante sans vibration](BOM-JLCPCB-sans-vibration.csv) retire 12 pièces et conserve 44 codes, dont le même RJ45.

## Empreintes

Dimensions en mm. Les écarts aux exemples fabricants demandent une décision de fabrication. Leur présence ne démontre pas à elle seule une incompatibilité.

| Repères | Référence et comparaison | Suite |
|---|---|---|
| J1–J6 | [Ckmtw R-RJ45R08P-A001](rj45.md) · 8 trous métallisés Ø0,80, pas de 1,27, rangées espacées de 2,54, plots Ø3,20 à 11,43. | Confirmer les diamètres finis, la continuité 1 à 8, le débord et le passage des languettes. |
| J7 et SW1 | [Kefa KF301-5.0-2P](https://www.estartrade-ic.com/wp-content/uploads/2023/08/KF301-5.0-2P-datasheet.pdf) · 2 trous Ø1,20 au pas de 5,00. Corps nominal 10 × 7,7 × 10. | Vérifier le sens d’entrée des fils, l’accès aux vis et le dégagement avec J1 et le boîtier. |
| J8, J10 et J9 | [JST PH](https://www.jst-mfg.com/product/pdf/eng/ePH.pdf) · pas 2, trous 0,75 dans la plage 0,70–0,80. [JST XH](https://www.jst-mfg.com/product/pdf/eng/eXH.pdf) · deux voies, pas 2,50, trous 1,00. | Spécifier les diamètres finis après métallisation. Contrôler le sens du câble J10. |
| J11 | [GCT USB4105](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/5492/USB4105.pdf) · plots Ø0,65 à 5,78. Les deux plages communes A1/B12 et A12/B1 retrouvent une enveloppe de 0,60 × 1,15 centrée à ±3,20 et −3,68. Le coin côté pion est découpé localement pour conserver l’isolation de 0,25. | Confirmer la forme locale et les ancrages avec l’assembleur. |
| SW2, SW3 | [Omron B3F-1000](https://components.omron.com/amusement/products/pdf/b3f.pdf) · entraxes 6,5 × 4,5. Les huit trous sont à Ø1,00. | Spécifier Ø1,00 ±0,05 fini après métallisation au devis. |
| L1, L2 | [Sunlord MWSA0402S](https://www.sunlordinc.com/uploads/files/20230303/MWSA-S%C2%A0series%C2%A0of%C2%A0SMD%C2%A0Power%C2%A0Inductor.pdf) · cuivre 1,50 × 2,50, intervalle 2,20. Empreintes mises à jour dans le schéma et le PCB. | Les anciennes empreintes Coilcraft ne conviennent pas à ces références. |
| U1, U2, U4 | [MCP23017](https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP23017-Data-Sheet-DS20001952.pdf) SOIC large 28 au pas de 1,27. [MAX17048](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX17048-MAX17049.pdf) TDFN 2 × 2, pas 0,50, semelle à la masse. | Boîtiers cohérents. Vérifier la fenêtre de pâte de la semelle U4. |
| U3 | [ESP32-WROOM-32E, fig. 13](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf) · 38 contacts 1,50 × 0,90 au pas de 1,27. Douze trous passés de 0,20 à 0,30 sous le module. | Qualifier le traitement des vias contre la perte de pâte. Conserver l’antenne dégagée. |
| U5 | [BQ24074, RGT0016C](https://www.ti.com/lit/ds/symlink/bq24074.pdf) · pas 0,50. Plages 0,24 × 0,60 sur rangées espacées de 2,80. Semelle 17 à la masse, carré de 1,68. Ouverture de pâte de 1,55 au carré, soit environ 85 %. | Prévoir les vias thermiques au routage selon le procédé de remplissage retenu. |
| U6 | [TUSB320LAI, RWB0012A](https://www.ti.com/lit/ds/symlink/tusb320lai.pdf) · pas 0,40, largeur 0,20. Longueurs 0,65 et 0,85 contre 0,50 et 0,70 chez TI. | Vérifier le masque, la pâte et la capacité d’assemblage au pas de 0,40. |
| U12 | [BQ24392RSER, p. 20](https://www.ti.com/lit/ds/symlink/bq24392.pdf#page=20) · empreinte locale RSE0010A de 1,5 × 2,0. Huit plages latérales de longueur 0,55 au pas de 0,50 et deux plages de 0,30 × 0,60. | Valider le masque et le pochoir. Le plan TI ne comporte pas de plage centrale malgré le libellé EP du catalogue. |
| U8 | [TPS63021DSJT, plans DSJ p. 31–33](https://www.ti.com/lit/ds/symlink/tps63021.pdf#page=31) · boîtier 3 × 4. Le dessin 4210895-2/E remplace l’ancienne empreinte au pas de 0,65. Les 14 plages ovales de 0,24 × 0,60 sont au pas de 0,50 sur deux rangées espacées de 2,80. La masse 15 comprend un centre 1,58 × 2,85 et six prolongements de largeur 0,20, sur 4,40 au total. | Pâte fractionnée. Définir les vias thermiques avec l’usine avant routage. L’exemple TI comporte 15 trous de 0,20, sous le minimum de 0,30 du projet. |
| U9 | [CP2102N, tableau 7.2](https://www.silabs.com/documents/public/data-sheets/cp2102n-datasheet.pdf#page=39) · plages 0,30 × 0,85, rayon de coin 0,075, pas 0,50 et entraxe des rangées 3,90. Semelle 25 à la masse de 2,55 au carré. Quatre fenêtres de pâte de 0,90 au pas de 1,20. | L’expansion du masque de 0,06 prescrite par Silicon Labs laisse 0,08 entre ouvertures. Faire valider un masque groupé par rangée ou un procédé adapté avant fabrication. |
| U10 | [TPS61023 DRL](https://www.ti.com/lit/ds/symlink/tps61023.pdf) · six contacts de 0,67 × 0,30 au pas de 0,50. | Garder le DRL, vérifier la boucle de commutation au routage. |
| U7, U11, U14, Q1–Q10, D1–D6, R et C | Comparaison au boîtier du catalogue, y compris les 0603 et 1206 impériaux. | Comparaison dimensionnelle partielle. Revoir surtout le brochage des transistors du fabricant choisi, la cathode de D6 et la hauteur des condensateurs. |

## Accu et protection contre l’inversion

La [KeepPower P1826J](https://keeppower.com.cn/products_detail.php?id=366) protégée est la référence de conception. 2 600 mAh typiques, 2 500 mAh minimum, 3,7 V nominaux, charge à 4,2 V de 0 à 45 °C. Le [catalogue KeepPower, p. 3](https://www.keeppower.com.cn/UploadFiles/20160227155232.pdf#page=3) indique 1 A en charge standard, 8 A de décharge maximale et une fin de décharge à 2,75 V. La charge calculée jusqu’à 492 mA et le scénario à 1,46 A en décharge sont en dessous de ces valeurs. Conserver la protection intégrée à la cellule. Le connecteur et le faisceau imposent leur propre limite.

Le [support MPD BH-18650-W](https://www.batteryholders.com/uploads/parts/BH-18650-W/datasheets/BH-18650-W-datasheet.pdf) est prévu pour les cellules protégées. Confirmer l’insertion jusqu’à Ø18,8 × 69,0 mm, la course des contacts et l’appui de la sonde sur une pièce réelle. La référence est retenue sur dossier. La validation définitive en boîtier reste conditionnée à ces essais. SW1 coupe la logique et le moteur, sans isoler la batterie du chargeur.

Montage inspiré de la [figure 7 de l’AN-171](https://www.analog.com/en/resources/app-notes/an-171.html). Pour les deux [AO3401A](https://www.aosmd.com/sites/default/files/res/datasheets/AO3401A.pdf), 1 = grille, 2 = source et 3 = drain. Q4 a son drain sur J10.1 et sa source sur BAT. R30 (10 kΩ) tire sa grille à la masse pour permettre charge et décharge. En inversion, Q5 doit ramener cette grille au potentiel de BAT et bloquer Q4. R31 (100 kΩ) relie J10.1 à la masse et consomme 42 µA à 4,2 V même sur OFF. La cellule doit avoir sa propre protection contre les surintensités et la décharge excessive.

À 25 °C et VGS = −2,5 V, avec 85 mΩ pour Q4, compter 85 mV et 85 mW à 1 A, 170 mV et 340 mW à 2 A. À 445 mA la chute atteint 38 mV. Comparer TP3 et TP11 car la jauge mesure côté chargeur. Vérifier l’effet sur le pourcentage et la fin de charge. Avec deux tensions opposées de 4,2 V, la valeur absolue de VGS de Q5 atteint 8,4 V pour une limite de 12 V hors transitoires.

### Insertion avec USB déjà branché

Le [risque de blocage décrit par Analog Devices, AN-171](https://www.analog.com/en/resources/app-notes/an-171.html) existe si BAT reste supérieur à la tension de la cellule. Q8, Q9 et Q10 agissent sur CE indépendamment de l’ESP32. Le tableau décrit le comportement statique attendu, à vérifier lors des transitions.

| Situation | Réaction attendue |
|---|---|
| USB présent avant insertion, support vide au repos | R31 rappelle le côté brut à la masse, Q8 reste ouvert, R40 désactive la charge. |
| Cellule correcte et Q4 conducteur | Q8 conduit. Q10 reste bloqué. Si EN1 est haut, R39 commande Q9 et U12 peut autoriser la charge. |
| Cellule faible et BAT encore élevé | Si Q5 tire la grille de Q4 vers BAT, Q10 bloque Q9. R41 décharge BAT pour permettre la reconnexion. Vérifier les tensions de seuil et l’absence d’oscillations. |
| Polarité inversée | Q8 bloque la commande de charge. Si BAT est positif, Q5 doit bloquer Q4 et Q10 doit bloquer Q9. Vérifier le courant transitoire et la tension inverse. |
| Retrait en charge | Q4 peut maintenir TP11 haut après retrait. Q8 ne constitue pas un détecteur fiable de présence. Vérifier le comportement du cycle de détection de U5. |

R41 de 100 kΩ ajoute 42 µA à 4,2 V, soit environ 84 µA pour R31 et R41 réunies, hors jauge et courants de fuite. Avec C9 de 10 µF seule, R41 donne une constante de temps nominale de 1 s. Le temps réel dépend aussi de la jauge, des autres capacités et des courants de U5.

Qualifier sur simulateur de batterie capable d’absorber le courant de charge, avec limitation de courant, avant essai sur cellule. Vérifier à vide, en polarité normale et inversée, avec et sans USB, et la reconnexion d’une cellule basse après arrivée du 5 V. Un BAT déjà haut peut maintenir Q5 conducteur et empêcher la reconnexion. Relever tensions de grille, courant inverse, transitoires et températures. Ne jamais inverser volontairement une vraie cellule. Pour le remplacement normal, débrancher l’USB et placer SW1 sur OFF.

## Charge et température

Le [BQ24074 U5](https://www.ti.com/lit/ds/symlink/bq24074.pdf) conserve EN2 à zéro. R8 ne sélectionne donc pas le mode ILIM. Deux détecteurs donnent accès à USB500.

* Le [TUSB320LAI U6, tableau 3](https://www.ti.com/lit/ds/symlink/tusb320lai.pdf) met OUT1 à zéro en présence d’une annonce Type-C de 1,5 A ou 3 A.
* Le [BQ24392 U12, tableaux 1 et 2](https://www.ti.com/lit/ds/symlink/bq24392.pdf) met CHG_DET à un sur une source de charge reconnue. R29 relie cette sortie à [l’inverseur U7](https://www.ti.com/lit/ds/symlink/sn74lvc1g04.pdf), dont l’entrée accepte 5,5 V. La [porte NAND U13](https://www.ti.com/lit/ds/symlink/sn74lvc1g00.pdf) produit EN1 = NON(OUT1) OU CHG_DET. EN1 vaut zéro sur un port ordinaire sans annonce renforcée.
* R27 rappelle CHG_AL_N de U12 au niveau haut. R40 rappelle CE de U5 au niveau haut. Q8 et Q9 doivent être passants pour que U12 puisse tirer CE à zéro. En USB100, EN1 bas bloque Q9. La charge reste interdite et SYS disponible. Vérifier les transitoires au branchement, y compris pendant la montée de U11.
* U12 est alimenté par VBUS via R26 avec C29 et C30. GOOD_BAT est fixé au 3,3 V issu de VBUS. Cela permet la commutation des données indépendamment du niveau de la cellule. U12 ne mesure donc pas son état et sa temporisation de batterie déchargée ne sert pas de protection. La minuterie de U5, la sonde et la protection du pack restent indispensables. SW_OPEN est accessible sur R28. C31 découple U13.
* R24 et R25 de 2,2 Ω sont en série sur D+ et D−. Préserver la paire différentielle et garder les dérivations courtes. L’insertion très lente ou un câble sans lignes de données peut empêcher la reconnaissance BC1.2. Tester la programmation sur PC, y compris si SW1 passe sur ON après branchement.

### Budget de charge

* **R9** de 2 kΩ à 1 % donne 890 / 2000 = 445 mA. Avec les dispersions de KISET et R9, compter 395 à 492 mA avant limitation. Le pack doit tolérer la limite haute.
* **R10** de 68 kΩ à 1 % donne 10 × 48 × 68 secondes, soit 9,07 h de charge rapide nominales, plage 6,73 à 11,45 h avec 36 à 60 s/kΩ. La précharge dure au maximum un dixième de ces durées au rythme normal de la minuterie. La régulation thermique, le DPPM et le VIN-DPM peuvent ralentir le compteur.
* **USB par défaut** · À 90–100 mA, 2 600 mAh demanderaient au moins 26 à 28,9 h à courant constant. Le circuit interdit donc la charge en USB100. La minuterie de sécurité reste active en USB500. Sur une source reconnue et manette éteinte, compter 5,84 h à 445 mA ou 6,58 h à 395 mA avant prise en compte de la phase à tension constante. La marge au temps minimal de 6,73 h est faible. Vérifier la fin de charge réelle sans neutraliser la minuterie. Un port de données SDP peut servir au flash avec un accu préchargé.
* **Chargeur BC1.2 reconnu ou USB-C annonçant 1,5 ou 3 A** · U5 reste limité à 450–500 mA partagés. À 4,4 V sur SYS, 0,5 A sur 3,3 V et 90 % de rendement supposé, la logique demande 417 mA. Il reste environ 33 à 83 mA avant autres pertes. Le moteur peut alors faire débiter la cellule. U11, U12 et le pont R17/R18 sont en amont de U5. Inclure leur courant dans le bilan USB et vérifier la suspension du PC.
* **Dissipation U5** · à 5,25 V, cellule à 3,1 V en charge rapide et 445 mA sans charge système, P ≈ (5,25 − 3,10) × 0,445 = 0,96 W. À 492 mA, environ 1,06 W. Avec 44,5 °C/W sur carte de référence et 40 °C ambiants, jonction estimée à 83–87 °C. Pour rester sous 125 °C à 1,06 W, il faut moins de 80 °C/W effectifs. Les deux couches, le cuivre, le boîtier et les autres sources thermiques changent cette valeur. Mesurer aussi la cellule, séparément.
### Fenêtre thermique autonome

La [103AT-2](https://atcsemitec.co.uk/wp-content/uploads/2018/02/Semitec-AT-2-Series-NTC-Thermistors.pdf) de 10 kΩ à 25 °C est reliée entre J10.2 et la masse. R32 de 10 kΩ la polarise depuis USB_3V3. U14, [MCP6542 à sorties complémentaires de type push-pull](https://datasheet.lcsc.com/lcsc/2304140030_Microchip-Tech-MCP6542T-I-SN_C133614.pdf), compare TP10 aux deux seuils de R33/R34/R35 (10 / 8,2 / 11 kΩ). C32 découple son alimentation. Ce circuit reste opérationnel lorsque SW1 est ouvert avec USB présent.

Les deux sorties doivent être hautes pour que Q6 et Q7 relient TS à la masse via R36 de 10 kΩ. R37 et R38 rappellent les grilles à zéro. La source interne de 72 à 78 µA donne environ 0,71 à 0,79 V sur TS quand la température est valide. Hors plage, sonde ouverte ou court-circuitée, une branche s’ouvre. TS monte au-dessus du seuil froid du [BQ24074, §9.3.6](https://www.ti.com/lit/ds/symlink/bq24074.pdf#page=29) et suspend la charge et la minuterie. CHG peut rester bas. Une sonde décollée mais électriquement intacte ne peut pas être détectée ainsi.

| Seuil | Résistance nominale de la NTC | Estimation nominale | Plage calculée sous hypothèses |
|---|---:|---:|---:|
| Froid | 10 × (8,2 + 11) / 10 = 19,2 kΩ | 9,0 °C | 7,1 à 10,9 °C |
| Chaud | 10 × 11 / (10 + 8,2) = 6,04 kΩ | 38,6 °C | 36,5 à 40,9 °C |

Estimation par loi bêta, T = 1 / (1 / 298,15 + ln(R / R25) / B) − 273,15. Calcul aux extrêmes de ±1 % sur R32 à R35, R25 et B (3 435 K), avec un budget de ±25 mV sur chaque seuil pour 3,2 V d’alimentation. Ce budget de conception inclut décalage et hystérésis supposés. La loi bêta et ce budget ne garantissent pas la température de la cellule. Tenir compte du retour de masse commun, de la courbe réelle et du retard thermique de la sonde.

Avant essai sur accu, substituer une boîte à décades à la sonde et vérifier la suspension à 4,7 kΩ, 27 kΩ, circuit ouvert et court-circuit, puis l’autorisation à 10 kΩ. Balayer les deux seuils dans les deux sens et mesurer TP10, TS et le courant de charge. Sur banc thermique instrumenté, vérifier que le courant est coupé avant les limites de 0 et 45 °C sur la cellule, y compris au pire échauffement en boîtier. Ne pas qualifier la charge sur la seule indication de CHG.

## Rails et vibration

Exemple de petit moteur à balais avec masse excentrée, le [Precision Microdrives 312-201](https://precisionmicrodrives.com/products/a9c29a5f-272b-4266-8c40-1e30ede28a42/312-201-12mm-vibration-motor-20mm-type) mesure Ø12 × 20 mm. La fiche donne 5 V nominaux, 6 V maximum, 85 mA maximum en marche et 180 mA maximum au démarrage. Le courant de blocage continu reste inconnu. La résistance affichée est incohérente avec ces courants. Pour étudier un blocage, prendre deux fois le courant de démarrage, puis arrondir à 400 mA pour un essai sur charge électronique. Cette hypothèse ne garantit aucune limite sur un moteur réel.

Hypothèses de calcul sous batterie faible, à remplacer par les mesures. SYS vaut 3,0 V après les pertes du pack et du chargeur. Le rail logique débite 0,50 A. Le rendement supposé des deux convertisseurs est de 85 %. La formule utilisée est I_SYS = (3,3 × I_logique + 5 × I_moteur) / (3 × 0,85).

| Courant moteur à 5 V | Courant SYS estimé | Pertes U10 estimées |
|---:|---:|---:|
| 0 A | 0,65 A | veille négligée |
| 0,085 A en marche | 0,81 A | 0,075 W |
| 0,180 A au démarrage | 1,00 A | 0,159 W |
| 0,360 A hypothétiques | 1,35 A | 0,318 W |
| 0,400 A de test | 1,43 A | 0,353 W |
| 0,50 A | 1,63 A | 0,44 W |
| 1,00 A | 2,61 A | 0,88 W |

À 5,18 V et 400 mA, prévoir 1,46 A sur SYS, hors transitoires et autres charges. Vérifier le 3,3 V pendant une pointe radio et les pertes dans le faisceau. La coupure logicielle à 800 ms ne limite pas le courant instantané. Le moteur peut rester absent.

Le [JST PH J10](https://www.jst-mfg.com/product/pdf/eng/ePH.pdf) est donné pour 2 A avec du fil AWG 24. Dans ce scénario, la limite théorique arrive vers 0,69 A moteur, sans marge. À 1 A moteur, le courant calculé dépasse la valeur continue de J10. Mesurer le démarrage et le blocage, puis confronter le profil aux limites du pack, des contacts, de D6 et du convertisseur. Ne pas considérer 0,69 A comme une consigne de fonctionnement.

* [U8](https://www.ti.com/lit/ds/symlink/tps63021.pdf) · FB relié à VOUT, L1 de 1,5 µH et 3 × 22 µF nominaux selon le tableau 1. À 0,50 A et 85 %, environ 0,29 W de pertes soit +12 °C avec 41,8 °C/W de référence. [Espressif](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html) demande une alimentation pouvant fournir au moins 500 mA pour l’ESP32. Ajouter la charge réelle des accessoires pour le dimensionnement final.
* [U10](https://www.ti.com/lit/ds/symlink/tps61023.pdf) · PWM nominal 0,595 × (1 + 220 / 30) = 4,96 V, environ 4,75–5,18 V avec tolérances de référence et résistances. Vérifier la capacité effective sous tension de C26 et C27/C28, au moins 1 µF en entrée et 4 µF en sortie. À 0,50 A moteur continu, la perte estimée représente +63 °C à 142,7 °C/W de référence. Les impulsions de vibration nécessitent un essai répété. Le courant de commutation de 3,7 A typique ne définit pas le courant moteur disponible.
* [Q3](https://www.aosmd.com/sites/default/files/res/datasheets/AO3400A.pdf) · à 0,50 A et 48 mΩ, environ 12 mW en conduction à 25 °C. [D6](https://jlcpcb.com/partdetail/Yangzhou_Yangjie_ElecTech-B5819W/C393519) est une Schottky 1 A. Vérifier les pointes de roue libre.
* [D1 et D2](https://www.onsemi.com/download/data-sheet/pdf/esd9l-d.pdf) · ESD9L5.0ST5G à faible capacité sur D+/D−. Cathode 1 côté signal et anode 2 à la masse. D3 et D4 restent des protections bidirectionnelles sur CC. Sur le CP2102N, le diviseur 22,1/47,5 kΩ donne 3,41 V à 5 V. Silicon Labs explique le cas VIO coupé dans les figures d’alimentation. Vérifier les fuites manette éteinte.

## Contrôle effectué

La comparaison des 166 groupes de broches exportés avec le câblage prévu inclut les deux borniers et les dix réseaux ajoutés pour la surveillance de la charge. Les fichiers d’achat et de devis complet excluent les 12 points de test et couvrent les 119 emplacements et les 51 codes JLCPCB. KiCad 10.0.8 ne signale aucune violation ERC, aucune violation de placement ni aucun écart schéma–PCB. Les 339 liaisons à router restent ouvertes.

Essais sur prototype avant validation de la charge, avec une cellule protégée et sa sonde. Relever VBUS, courant total USB, courant batterie, température et durée de charge pour chaque source du tableau de la spécification. Vérifier la détection à froid puis la reconnexion, SW1 sur OFF et ON, la suspension du PC, la déconnexion de la sonde et le démarrage du moteur. Contrôler sur R27 la demande de U12 et sur R40.2 la commande CE effective, sur R7 le mode USB100/USB500 et sur R28 l’état du chemin de données. Le voyant et le pourcentage ne suffisent pas à prouver la fin de charge.

Le [procédé JLCPCB](https://jlcpcb.com/capabilities/pcb-capabilities) annonce un pont de vernis minimal de 0,10 mm en vert 1 oz. Les 0,08 mm calculés pour U9 demandent un accord au devis. Les règles KiCad actuelles ne valident pas ce procédé. La tolérance générale des trous métallisés de −0,08/+0,13 mm ne garantit ni les 0,70–0,80 mm des JST PH ni les 1,00 ±0,05 mm de SW2 et SW3. Obtenir un accord sur les diamètres finis. Vérifier également l’épaisseur du pochoir, les vias sous composants, les tolérances des trous métallisés et les rotations du fichier de placement. La charge complète et la température en boîtier nécessitent un prototype.
