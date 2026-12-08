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

## Mise en service

### 1. Démarrage et configuration du Wi-Fi

1. Brancher l'ESP32 en USB et ouvrir le moniteur série (115200 bauds).
2. Au démarrage, le moniteur affiche l'initialisation des entrées (Joueur 1, Joueur 2) et des sorties (SerialOutput, OLED, MQTT), puis `[OLED] Pret`.
3. **Premier démarrage ou réseau introuvable** : l'ESP32 ouvre le portail `SmartQuiz-Setup` (`[WIFI] Portail de configuration ouvert : SmartQuiz-Setup`). Le quiz fonctionne quand même en local.
   - Avec un téléphone ou un ordinateur, se connecter au réseau Wi-Fi `SmartQuiz-Setup` (mot de passe : `WIFI_AP_PASSWORD`).
   - Ouvrir `192.168.4.1`, choisir **Configure WiFi**, sélectionner un réseau 2,4 GHz, entrer son mot de passe, puis cliquer **Save**.
   - Le portail se ferme seul après 3 minutes s'il n'est pas utilisé.
4. **Démarrages suivants** : l'ESP32 se reconnecte automatiquement au réseau mémorisé, sans portail.

### 2. Tests préopérationnels

À faire à chaque mise en service, dans l'ordre. Chaque étape suppose que la précédente est réussie.

| # | Élément | Action | Résultat attendu |
|---|---|---|---|
| 1 | Wi-Fi | Observer le moniteur série au démarrage | `[WIFI] Connecte : <adresse IP>` |
| 2 | MQTT | Observer le moniteur série | `[MQTT] Connecte au broker` (abonnement à `cmd` et `config`) |
| 3 | Sortie OLED | Observer l'écran | En-tête « SmartQuiz / Manche 0 », icône sablier, « EN ATTENTE », « PRET » |
| 4 | État initial | Observer le moniteur série | `[SmartQuiz] Etat: ATTENTE \| manche 0` |
| 5 | Commande série et buzzer | Taper `s` dans le moniteur série | État MANCHE, bip court, OLED « A VOS BUZZERS! » avec le compte à rebours |
| 6 | Entrée joueur 1, DEL et buzzer | Appuyer sur le bouton du joueur 1 (GPIO 35) | `[Joueur 1] bouton = 1.00`, état GAGNANT, OLED « GAGNANT J1 », DEL verte allumée, bip long |
| 7 | Verrouillage | Appuyer sur le bouton du joueur 2 (GPIO 36) | Le gagnant ne change pas |
| 8 | Remise à zéro | Taper `r` | REINITIALISATION, puis ATTENTE après 1 s. DEL éteinte |
| 9 | Entrée joueur 2 | Refaire 5 et 6 avec le bouton du joueur 2 | OLED « GAGNANT J2 », DEL rouge allumée |
| 10 | Publication MQTT | `mosquitto_sub -h <broker> -p 3001 -u <utilisateur> -P <mot de passe> -t 'ariane/smartquiz/#' -v`, puis jouer une manche | Messages sur `state` (`{"source":"SmartQuiz","type":"etat","state":"MANCHE",...}`) et sur `data` (`{"manche":1,"joueur":1,"uptime_ms":...}`) |
| 11 | Node-RED | Ouvrir l'éditeur Node-RED (port 3002) | Les 3 nœuds `mqtt in` affichent « Connecté ». Les messages apparaissent dans le panneau Debug |
| 12 | InfluxDB | Data Explorer (port 3003), bucket `SmartQuiz`, mesure `manches` | Une ligne par manche jouée (`manche`, `joueur`) |
| 13 | Grafana (affichage) | Ouvrir le tableau SmartQuiz (port 3000) | État courant, dernier gagnant, nombre de manches et chronologie à jour (rafraîchissement automatique) |
| 14 | Grafana (commande) | Formulaire « Démarrer une manche » : **Demarrer**, puis **Envoyer** | OLED en MANCHE. « Dernière confirmation » : `start / ok / Manche demarree` |
| 15 | Grafana (configuration) | Formulaire « Durée maximale » : 20, puis **Modifier** | « Dernière confirmation » : `config / ok / Duree maximale : 20 s` |

Si les 15 vérifications sont réussies, le prototype est prêt. Résultats détaillés des tests : `doc/tests/tests.md`.

## Dépannage

| Symptôme | Cause probable | Solution |
|---|---|---|
| `cannot open map file ... firmware.map` à la compilation | Chemin du projet avec un accent | Vérifier `build_dir` dans `platformio.ini` ou déplacer le projet dans un dossier sans accent |
| Le portail `SmartQuiz-Setup` s'ouvre à chaque démarrage | Réseau mémorisé absent ou en 5 GHz | Activer le réseau (2,4 GHz) ou le reconfigurer dans le portail |
| `[WIFI] Tentative de reconnexion...` en boucle | Réseau coupé | Rétablir le réseau. La reconnexion est automatique, toutes les 5 s |
| `[MQTT] Echec, state = 5` | Identifiants du broker refusés | Vérifier `MQTT_USERNAME` et `MQTT_PASSWORD` dans `Secret.h` |
| `[MQTT] Echec, state = -2` | Broker injoignable (arrêté, mauvaise adresse ou mauvais port) | Vérifier `MQTT_HOST` et `MQTT_PORT`, et que Mosquitto fonctionne sur le serveur |
| `[OLED] Ecran introuvable` | OLED mal branché ou adresse différente | Vérifier SDA (21), SCL (22) et l'adresse `OLED_ADDRESS` (0x3C) |
| Pas de son | Interrupteur du buzzer sur Tx2 | Mettre l'interrupteur « Buzzer / Tx2 » sur **Buzzer** |
| Commande Grafana sans effet ni confirmation | ESP32 déconnecté au moment de l'envoi (QoS 0) | Attendre `[MQTT] Connecte au broker`, puis renvoyer la commande |
| Bouton Envoyer ou Modifier grisé dans Grafana | Formulaire Business Forms non activé | Ajouter `context.panel.enableSubmit();` dans le code « Initial request » et « Update request » du panneau |
| Nœuds Node-RED « déconnecté » | Identifiants du broker non saisis après l'import | Les saisir dans le nœud de configuration « Broker MQTT », puis **Déployer** |
| Erreur `ECONNREFUSED` dans Node-RED | Mauvaise URL d'InfluxDB | Corriger l'URL (port 3003) dans le nœud de configuration InfluxDB |
| Grafana : « could not find bucket SmartQuiz » | Jeton sans accès au bucket | Créer un jeton en lecture pour le bucket `SmartQuiz` et l'utiliser dans la source de données |
| La durée maximale revient à 15 s | Paramètre non sauvegardé après un redémarrage | Renvoyer la durée depuis Grafana |

