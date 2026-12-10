# Procédure — ESP32 Pro Controller avec VS Code + ESP-IDF

## Prérequis

- **VS Code** installé
- **Extension ESP-IDF** installée (identifiant : `espressif.esp-idf-vscode-extension`)
- **ESP-IDF 6.x**, avec la cible **esp32**
- **Driver USB** de votre chip UART (CP2102, CH340 ou FTDI selon votre board)

---

## 1. Installer l'extension ESP-IDF dans VS Code

1. Ouvrir VS Code → `Ctrl+Shift+X`
2. Chercher **ESP-IDF** → installer l'extension Espressif
3. Ouvrir la palette de commandes : `Ctrl+Shift+P`
4. Installer une version stable **ESP-IDF 6.x** avec Espressif Installation Manager.
5. Dans VS Code, lancer **ESP-IDF: Select Current ESP-IDF Version** et choisir l'installation 6.x.

---

## 2. Ouvrir le projet

1. Dans VS Code : **Fichier → Ouvrir le dossier**
2. Sélectionner le dossier `Esp32-pro/` (celui qui contient `CMakeLists.txt` et `sdkconfig`)

---

## 3. Configurer la cible

Dans la palette de commandes (`Ctrl+Shift+P`) :

```
ESP-IDF: Set Espressif Device Target
```

→ Sélectionner **esp32**

---

## 4. Vérifier le sdkconfig

Dans la palette de commandes :

```
ESP-IDF: SDK Configuration Editor (Menuconfig)
```

Vérifier que ces options sont activées :

- **Component config → Bluetooth → Bluetooth** ✅ activé
- **Component config → Bluetooth → Bluedroid Enable** ✅ activé
- **Component config → Bluetooth → Classic Bluetooth** ✅ activé
- **Component config → Bluetooth → HID Device** ✅ activé

Si vous devez changer quelque chose, sauvegarder avec `S`.

Pour conserver une configuration locale d’une version précédente, utiliser
la commande de compilation isolée ci-dessous. Elle crée `sdkconfig.idf6`
à partir de `sdkconfig.defaults` à la première compilation.

---

## 5. Compiler

Dans la palette de commandes :

```
ESP-IDF: Build your Project
```

Ou via le terminal intégré (`Ctrl+\``) :

```bash
idf.py -B build-idf6 -D SDKCONFIG=sdkconfig.idf6 -D IDF_TARGET=esp32 build
```

La compilation dure 1-3 minutes la première fois.  
Si elle réussit, vous verrez : `Project build complete.`
Le premier build télécharge le composant `espressif/cjson`.
Les commandes suivantes doivent utiliser le même dossier de build. Si vous
utilisez les commandes de compilation de VS Code avec le dossier `build`,
configurez un `sdkconfig` dédié à IDF 6 et remplacez `build-idf6` par `build`
dans les commandes de flash.

---

## 6. Flasher l'ESP32

1. Brancher l'ESP32 en USB
2. Dans VS Code, cliquer sur le **port COM** en bas à gauche de la barre de statut
3. Sélectionner le port de votre ESP32 (ex: `COM3` sous Windows, `/dev/ttyUSB0` sous Linux)
4. Dans la palette :

```
ESP-IDF: Flash your Project
```

Ou en terminal :

```bash
idf.py -B build-idf6 -p COM3 flash        # Windows
idf.py -B build-idf6 -p /dev/ttyUSB0 flash  # Linux/Mac
```

> Si l'ESP32 ne passe pas en mode flash automatiquement, maintenir le bouton **BOOT**
> pendant que vous lancez la commande, relâcher quand le flash démarre.

---

## 7. Moniteur série (logs)

### Flasher depuis des binaires sous Windows

Après un build réussi, récupérer les fichiers du tableau et `flash_args`
dans le dossier utilisé pour la compilation (`build-idf6/` ci-dessus).
Dans Espressif Flash Download Tool, sélectionner **ESP32**, cocher les trois
lignes et renseigner les adresses du `flash_args` de cette compilation.
Voici les valeurs pour la configuration du projet.

| Fichier dans `build/` | Adresse |
|---|---|
| `bootloader/bootloader.bin` | `0x1000` |
| `partition_table/partition-table.bin` | `0x8000` |
| `procon.bin` | `0x10000` |

Sélectionner le port COM de la carte, puis cliquer sur **Start**.
Utiliser le mode, la fréquence et la taille de flash indiqués dans `flash_args`.
Cette opération peut se faire sur un PC équipé uniquement de Flash Download Tool.

### Lire les logs

```
ESP-IDF: Monitor your Device
```

Ou :

```bash
idf.py -B build-idf6 -p COM3 monitor
```

Vous devriez voir au démarrage :
```
====== ESP32 Pro Controller ======
MCP23017 OK (addr=0x20)
Sticks — LX:... LY:... RX:... RY:...
Stick centers — L:...,... R:...,...
Batterie — ...mV niveau:6/8
En attente d'appairage — Switch → Manettes → Changer l'ordre
```

Quitter le monitor : `Ctrl+]`

---

## 8. Appairage avec la Nintendo Switch

1. Sur la Switch : **Paramètres système → Manettes et capteurs → Changer l'ordre des manettes**
2. Appuyer sur **L + R simultanément** (ou presser un bouton de l'écran)
3. La Switch détecte `Pro Controller`
4. Les LEDs de joueur s'allument → connexion établie

La prochaine fois, la reconnexion est automatique.

---

## 8b. Mode configuration (GPIO 16)

Pour reprogrammer les touches sans recompiler :

1. **Éteindre** l'ESP32
2. **Maintenir GPIO 16 à GND** (bouton ou cavalier) pendant la mise sous tension
3. Après le clignotement initial, les LEDs joueur 2 et 4 clignotent ensemble
4. Se connecter au WiFi **`ProCon-Setup`** (mot de passe par défaut : **`ChangeThis-42`**)
5. Ouvrir **`http://192.168.4.1`** dans un navigateur
6. Configurer le mapping, créer des profils de jeu, ou tout remettre par défaut
7. **Redémarrer sans GPIO 16** → la manette utilise le profil actif en Bluetooth

Jusqu'à **4 profils** peuvent être stockés en mémoire flash (NVS).

Dans le tableau des touches, régler **Appui min. (ms)** pour chaque bouton
physique, y compris L3 et R3, puis sauvegarder les touches. Le seuil va de
0 à 1000 ms. À 0 ms, le bouton est traité immédiatement. Un appui interrompu
avant le seuil est ignoré. Le turbo commence après validation de l'appui.

**Éditer l’action** ouvre les réglages du bouton physique dans le profil
sélectionné. Le mode normal utilise l’affectation du tableau. Une combinaison
maintenue envoie ensemble les touches choisies tant que le bouton reste
enfoncé. Le mode bascule les maintient jusqu’au prochain appui. Une séquence
joue jusqu’à huit étapes, de 20 à 10 000 ms chacune. Les boutons **Avancer**
et **Reculer** changent leur ordre. Une étape sans touche
fait une pause. Le bouton **Tester** montre les étapes dans le navigateur.
Le mode **Tout relâcher**, assignable à un autre bouton physique, annule les
bascules et séquences en cours. Une déconnexion Bluetooth les annule aussi.
Le seuil d’appui minimal s’applique à ces
actions. Le turbo fonctionne en mode normal et combinaison maintenue.

**Courbes gauche** et **Courbes droite** ouvrent l’aperçu des joysticks. Pour
chacun des quatre sens, régler la zone morte et les déplacements qui
produisent 25, 50, 75 et 100 % de la sortie avec les curseurs ou en déplaçant
les points violets sur le rayon sélectionné. Les huit rayons du cercle aident
à vérifier les diagonales. Le point bleu montre l’entrée centrée. Le point
orange montre la sortie avec les réglages en cours. Laisser les sticks au
repos au démarrage, y compris en mode configuration.

La **Zone de test en direct** montre les deux sticks côte à côte, les
boutons physiques détectés et les touches produites par le profil actif.
Pour essayer un autre profil, l’activer d’abord. L’aperçu utilise les
réglages sauvegardés et s’actualise par échantillons. Pour visualiser chaque
étape d’une séquence courte, utiliser **Tester** dans l’éditeur d’action.

> Changez ce mot de passe dans `main/config.h` avant une utilisation hors d'un environnement maîtrisé.

---

## 9. Commande tout-en-un (build + flash + monitor)

```bash
idf.py -B build-idf6 -D SDKCONFIG=sdkconfig.idf6 -D IDF_TARGET=esp32 -p COM3 flash monitor
```

---

## Dépannage courant

| Symptôme | Cause probable | Solution |
|---|---|---|
| Erreur liée à `sdkconfig` après migration | Ancienne configuration générée | Utiliser le build isolé `build-idf6` avec `sdkconfig.idf6` |
| `error: 'esp32' component not found` | Ancien CMakeLists | Déjà corrigé dans ce projet |
| `Failed to connect to ESP32` | Mauvais port ou mode boot | Vérifier port, maintenir BOOT |
| `MCP23017 timeout` | Câblage I2C ou adresse | Vérifier SDA/SCL et A0/A1/A2 → GND |
| BT non détecté | sdkconfig incomplet | Relancer menuconfig, activer Classic BT + HID |
| Sticks dérivés | Stick déplacé pendant la mesure au démarrage, ou deadzone trop faible | Redémarrer sans toucher les sticks, puis augmenter `STICK_DEADZONE` si nécessaire |
