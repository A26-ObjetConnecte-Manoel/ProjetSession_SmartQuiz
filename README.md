# SmartQuiz — Buzzer de quiz connecté (Projet Ariane, mandat 01)

Prototype IoT qui détecte le premier joueur ayant appuyé sur son bouton, empêche les autres de gagner la même manche, signale le gagnant (OLED, DEL, buzzer) et transmet le résultat par MQTT vers Node-RED, InfluxDB et Grafana. Grafana permet de démarrer ou de réinitialiser une manche et de modifier sa durée maximale.

## Installation

### 1. Matériel

| Élément | Rôle |
|---|---|
| ESP32 DOIT DevKit V1 sur la carte de développement ESP32s-C089 v1.4 (Techniques de l'informatique) | Contrôleur principal |
| 2 boutons-poussoirs de la carte (BUTTON1 et BUTTON3) | Joueur 1 et joueur 2 |
| 2 DEL de la carte (verte et rouge) | Indiquent le joueur gagnant |
| Buzzer passif de la carte | Bip de début de manche et bip de victoire |
| Écran OLED SSD1306 128x64 I2C | Affichage de l'état, de la manche, du gagnant et du temps restant |
| Câble USB (données) | Alimentation, téléversement et moniteur série |
| Réseau Wi-Fi 2,4 GHz avec accès Internet | L'ESP32 ne détecte pas les réseaux 5 GHz |
| Serveur avec Mosquitto, Node-RED, InfluxDB 2 et Grafana | Infrastructure IoT (voir section 5) |

### 2. Branchements

| Élément | Broche ESP32 | Remarque |
|---|---|---|
| Bouton joueur 1 | GPIO 35 | BUTTON1 de la carte, mode pull-down |
| Bouton joueur 2 | GPIO 36 | BUTTON3 de la carte, mode pull-down |
| DEL joueur 1 | GPIO 25 | DEL verte de la carte |
| DEL joueur 2 | GPIO 26 | DEL rouge de la carte |
| Buzzer | GPIO 17 | Mettre l'interrupteur « Buzzer / Tx2 » sur **Buzzer** |
| OLED SDA | GPIO 21 | Connecteur I2C de la carte (GND, VCC, SCL, SDA) |
| OLED SCL | GPIO 22 | Adresse I2C 0x3C |
| OLED VCC / GND | 3,3 V / GND | |

Les broches sont définies dans `include/config/Config.h`.

### 3. Logiciels et bibliothèques

- Visual Studio Code avec l'extension **PlatformIO IDE**.
- Plateforme `espressif32`, carte `esp32doit-devkit-v1`, framework Arduino. PlatformIO l'installe automatiquement.
- Bibliothèques, installées automatiquement depuis `platformio.ini` :

| Bibliothèque | Version | Utilisation |
|---|---|---|
| adafruit/Adafruit GFX Library | ^1.12.6 | Dessin sur l'OLED |
| adafruit/Adafruit SSD1306 | ^2.5.17 | Pilote de l'OLED |
| knolleary/PubSubClient | ^2.8 | Client MQTT |
| bblanchon/ArduinoJson | ^7.2.2 | Création et validation des messages JSON |
| tzapu/WiFiManager | ^2.0.17 | Portail de configuration Wi-Fi |

### 4. Paramètres

**Identifiants (non publiés dans Git)**

1. Copier `include/config/Secret.example.h` vers `include/config/Secret.h`. Ce fichier est exclu par `.gitignore`.
2. Remplir les valeurs :

```cpp
#define WIFI_AP_NAME "SmartQuiz-Setup"     // nom du portail de configuration Wi-Fi
#define WIFI_AP_PASSWORD "motDePasse"      // 8 caractères minimum
#define MQTT_HOST "159.203.53.201"         // adresse du broker
#define MQTT_PORT 3001
#define MQTT_USERNAME "utilisateur"
#define MQTT_PASSWORD "mot_de_passe"
```

Le nom et le mot de passe du réseau Wi-Fi ne sont pas dans le code : ils sont saisis au premier démarrage dans le portail WiFiManager (voir la mise en service).

**Paramètres du prototype (`include/config/Config.h`)**

| Paramètre | Valeur | Description |
|---|---|---|
| `TIME_MAX_GAME_MS` | 15000 | Durée maximale d'une manche par défaut (modifiable depuis Grafana, de 5 à 120 s) |
| `DEBOUNCE_DELAY` | 50 | Anti-rebond des boutons (ms) |
| `REINIT_DURATION_MS` | 1000 | Durée de l'état REINITIALISATION (ms) |
| `WIFI_RECONNECT_INTERVAL_MS` / `MQTT_RETRY_INTERVAL_MS` | 5000 | Intervalle entre deux tentatives de reconnexion (ms) |
| `MQTT_CLIENT_ID` | smartQuizStation01 | Identifiant du client MQTT |
| Topics | `ariane/smartquiz/state`, `data`, `cmd`, `config`, `ack` | Voir `doc/ModelJson/modele-json.md` |

### 5. Préparation du serveur

| Service | Port | Configuration |
|---|---|---|
| Mosquitto | 3001 | Authentification activée (`password_file`). Créer l'utilisateur de l'ESP32 et de Node-RED avec `mosquitto_passwd`. |
| InfluxDB 2 | 3003 | Créer le bucket `SmartQuiz`, un jeton en écriture (Node-RED) et un jeton en lecture (Grafana). |
| Node-RED | 3002 | Installer la palette `node-red-contrib-influxdb`. Importer `doc/node-red/flux_smartquiz.json` (Menu > Importer), puis saisir les identifiants du broker et le jeton InfluxDB dans les nœuds de configuration, et cliquer **Déployer**. |
| Grafana | 3000 | Installer le plugin **Business Forms** (Volkov Labs). Ajouter une source de données InfluxDB en langage **Flux** (URL du port 3003, bucket `SmartQuiz`, jeton en lecture). Importer le tableau de bord depuis `doc/grafana/`. |

### 6. Étapes de préparation

1. Cloner le dépôt :
   ```
   git clone https://github.com/2338826/ProjetSession_SmartQuiz.git
   ```
2. Ouvrir le dossier dans VS Code (PlatformIO détecte `platformio.ini`).
3. Créer `include/config/Secret.h` à partir de `Secret.example.h` (section 4).
4. **Chemin avec accents** : si le chemin du projet contient un accent (ex. `ObjetConnecté`), l'éditeur de liens échoue (`cannot open map file`). `platformio.ini` place donc la compilation dans `C:/pio_build/smartquiz` (`build_dir`). Sur un autre poste, adapter ce chemin ou placer le projet dans un dossier sans accent.
5. Brancher l'ESP32 en USB, puis lancer **PlatformIO : Upload**. Les bibliothèques sont téléchargées à la première compilation.
6. Ouvrir le moniteur série (115200 bauds) et passer à la mise en service.
