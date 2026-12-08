# Tests — SmartQuiz

Projet : SmartQuiz (mandat 01, Projet Ariane) — Équipe : Manoel Jordan Tchoukouaha — Date : 2026-12-07

## 1. Tests fonctionnels (tests minimaux du mandat)

| # | Test | Résultat attendu | Résultat obtenu | État |
|---|---|---|---|---|
| F1 | Les boutons sont détectés correctement | Chaque appui sur J1 (GPIO 35) ou J2 (GPIO 36) produit un événement | `[Joueur 1] bouton = 1.00` et `[Joueur 2] bouton = 1.00` dans le moniteur série | Réussi |
| F2 | Le premier joueur est toujours déclaré gagnant | Le premier appui en MANCHE fait passer en GAGNANT avec ce joueur | Manche 1 : `GAGNANT \| manche 1 \| gagnant: J1`, OLED « GAGNANT J1 » | Réussi |
| F3 | Les autres boutons sont ignorés | Après le premier appui, les autres appuis ne changent pas le gagnant | En GAGNANT, un appui sur l'autre bouton ne change ni l'état ni le gagnant | Réussi |
| F4 | Le buzzer fonctionne | Bip court au démarrage d'une manche, bip long à la victoire | Bips entendus aux deux moments | Réussi |
| F5 | Les DEL indiquent correctement le résultat | La DEL du gagnant s'allume | DEL verte (J1) allumée en GAGNANT J1 | Réussi |
| F6 | Les publications MQTT sont visibles | Messages sur `ariane/smartquiz/state`, `data` et `ack` | Visibles avec `mosquitto_sub -t 'ariane/smartquiz/#'` et dans le Debug de Node-RED | Réussi |
| F7 | Les données sont enregistrées dans InfluxDB | Chaque manche dans le bucket `SmartQuiz`, mesure `manches` | Manche 4 : `manche=4`, `joueur=1`, visible dans le Data Explorer | Réussi |
| F8 | Le tableau Grafana se met à jour | Les panneaux reflètent l'état et l'historique | État courant, dernier gagnant, nombre de manches et chronologie mis à jour en moins de 5 s | Réussi |
| F9 | La commande de remise à zéro fonctionne | `reset` : MANCHE ou GAGNANT → REINITIALISATION → ATTENTE | Ack `reset / ok / Manche reinitialisee`, retour en ATTENTE | Réussi |
| F10 | Une nouvelle manche peut être démarrée à partir de Grafana | Bouton Envoyer (start) → MANCHE | OLED « A VOS BUZZERS! », ack `start / ok / Manche demarree` | Réussi |
| F11 | Node-RED transmet correctement la commande vers MQTT | HTTP POST `/smartquiz/cmd` → topic `ariane/smartquiz/cmd` | Message `{"cmd":"start"}` reçu par `mosquitto_sub` et par l'ESP32 | Réussi |
| F12 | L'ESP32 reçoit la commande et change d'état | ATTENTE → MANCHE sur `start` | `[SmartQuiz] Etat: MANCHE` dans le moniteur série | Réussi |
| F13 | L'ESP32 publie une confirmation de réception | Un ack sur `ariane/smartquiz/ack` pour chaque commande | Acks `ok`, `refuse` et `invalide` affichés dans « Dernière confirmation » | Réussi |
| F14 | La durée maximale peut être modifiée à partir de Grafana | `dureeMaxS` appliquée (5 à 120 s) | Ack `config / ok / Duree maximale : 20 s` | Réussi |

## 2. Tests de robustesse (fiche de l'annexe E)

| # | Test de robustesse | Résultat attendu | Résultat obtenu | Réussi |
|---|---|---|---|---|
| 1 | Démarrage du système | Initialisation des entrées et sorties, connexion Wi-Fi puis MQTT, état ATTENTE | `[OLED] Pret`, `*wm:AutoConnect: SUCCESS`, `[WIFI] Connecte`, `[MQTT] Connecte au broker`, OLED « EN ATTENTE » | ✓ |
| 2 | Redémarrage de l'ESP32 | Reconnexion automatique au Wi-Fi mémorisé, sans portail, puis au broker | Reconnexion automatique à `Manoel` puis au broker. La durée maximale revient à 15 s (anomalie A3) | ✓ |
| 3 | Déconnexion du réseau Wi-Fi | Perte détectée, quiz fonctionnel en local, tentative de reconnexion toutes les 5 s | `[WIFI] Connexion perdue`, `[MQTT] Connexion perdue`, manches 1 et 2 jouées en local, `[WIFI] Tentative de reconnexion...` toutes les 5 s | ✓ |
| 4 | Reconnexion du réseau Wi-Fi | Reconnexion Wi-Fi puis MQTT sans redémarrage, commandes de nouveau acceptées | `[WIFI] Connecte : 172.20.10.11`, `[MQTT] Connecte au broker`, puis `[ACK] ok : Manche demarree` | ✓ |
| 5 | Arrêt du broker MQTT | Perte détectée, tentatives toutes les 5 s sans blocage, quiz fonctionnel en local | `[MQTT] Connexion perdue`, `[MQTT] Echec, state = -2` toutes les 5 s, manche 4 jouée en local (gagnant J1) | ✓ |
| 6 | Redémarrage du broker MQTT | Reconnexion automatique et réabonnement à `cmd` et `config` | `[MQTT] Connecte au broker`, commandes Grafana de nouveau acceptées (manche 5 démarrée) | ✓ |
| 7 | Déconnexion d'un capteur | — | Non applicable : les boutons sont soudés sur la carte de développement | N/A |
| 8 | Reconnexion du capteur | — | Non applicable (voir test 7) | N/A |
| 9 | Réception d'un message JSON invalide | Message rejeté, ack `invalide`, état inchangé | `{"cmd":` → `[ACK] invalide : JSON invalide`, état inchangé | ✓ |
| 10 | Réception d'une commande inconnue | Commande rejetée, ack `invalide`, état inchangé | `{"cmd":"boum"}` → `invalide : commande inconnue`, visible dans « Erreurs détectées » | ✓ |
| 11 | Valeur hors plage | `dureeMaxS` hors 5 à 120 rejetée, ack `invalide`, durée inchangée | `{"dureeMaxS":500}` → `[ACK] invalide : dureeMaxS hors limites`, état inchangé. Grafana limite aussi le champ à 120 | ✓ |
| 12 | Fonctionnement continu pendant 30 minutes | Aucun redémarrage ni déconnexion, toutes les manches enregistrées | De 17:07:59 à 17:37:22 : manches 5 à 11 jouées et enregistrées, numérotation continue (aucun redémarrage) | ✓ |

### Observations

Pendant les coupures (Wi-Fi ou broker), le quiz reste entièrement utilisable en local (boutons, OLED, DEL, buzzer). Les reconnexions sont non bloquantes (`millis()`, intervalle de 5 s).

### Anomalies restantes

- A1 : les manches jouées pendant une coupure (manches 1 et 2 du test 3, manche 4 du test 5) ne sont pas renvoyées après la reconnexion. Elles sont absentes d'InfluxDB et de Grafana.
- A2 : une commande envoyée pendant une déconnexion de l'ESP32 est perdue (QoS 0). L'absence d'ack permet de le détecter.
- A3 : la durée maximale (`dureeMaxS`) n'est pas sauvegardée et revient à 15 s après un redémarrage.
- A4 : le numéro de manche n'est pas sauvegardé et repart à 1 après un redémarrage ou un téléversement. Des numéros identiques apparaissent donc dans la Chronologie Grafana. L'horodatage (`_time`) permet de distinguer les manches.

### Correctifs apportés

- Ajout de WiFiManager et d'une reconnexion Wi-Fi non bloquante (commit `c4637e5` WifiManager).
- Modèles JSON explicites sans champs redondants, `timestamp` renommé `uptime_ms` (commit `43364a3`). Correctifs de la revue de code : commits `199d359`, `1899c0b` et `2eef542` (voir `doc/revue/revue-de-code.md`). Test de régression : messages `state`, `data` et `ack` vérifiés avec `mosquitto_sub` et panneau « État courant » de Grafana fonctionnel.

### Validation finale

- [x] Tous les tests applicables sont réussis
- [ ] Certains tests doivent être corrigés

Commentaires : les tests 7 et 8 ne s'appliquent pas au prototype. Les anomalies A1 à A4 sont documentées et n'empêchent pas le fonctionnement du quiz.
