# Fiche de revue de code — SmartQuiz

Projet individuel : revue réalisée par autoévaluation.
Équipier 1 : Manoel Jordan Tchoukouaha — Date : 2026-12-08

| Élément vérifié | Conforme | Correction ou observation |
|---|---|---|
| Le projet compile sans erreur | Oui | Compilation PlatformIO sans erreur ni avertissement bloquant. |
| Aucun `delay()` bloquant n'est utilisé dans le fonctionnement normal | Oui | Un seul `delay(1000)`, dans `setup()`, pour laisser le moniteur série s'ouvrir. Toute la boucle utilise `millis()`. |
| Les messages JSON sont validés | Oui | `JsonService::parseCommand()` vérifie le résultat de `deserializeJson`, la présence et le type des champs (`cmd`, `dureeMaxS`) et les limites (5 à 120 s). Le format des messages publiés a été corrigé (voir correctif C4). |
| Les commandes inconnues sont rejetées | Oui | Commande MQTT inconnue : ack `invalide` (« commande inconnue »), état inchangé. Caractère série inconnu : message « Commande inconnue ». |
| La connexion MQTT est vérifiée avant une publication | Oui | `MqttService::publish()` et `MqttOutput::send()` vérifient `isConnected()` avant de publier. |
| Les responsabilités des classes sont respectées | Après correction | `MqttOutput` pouvait modifier la machine à états alors qu'il ne fait que la lire (correctif C2). `JsonService::toJson` n'était pas statique, contrairement aux autres méthodes, et `MqttOutput` créait un objet à chaque message (correctif C3). |
| Les identifiants et mots de passe ne sont pas publiés dans Git | Partiel | `Secret.h` est dans `.gitignore`. Seul `Secret.example.h` (valeurs fictives) est suivi. Le Wi-Fi est configuré par le portail WiFiManager. Les anciens identifiants restent dans l'historique (commit `07a8c86`) : le mot de passe du broker a été changé (voir problèmes non corrigés). |
| Les limites des tableaux et indices sont vérifiées | Oui | `addInput()` et `addOutput()` vérifient `MAX_INPUTS` et `MAX_OUTPUTS`. `onButtonPressed()` ignore un joueur hors de 1 à 2. `playerFromSource()` retourne 0 pour une source inconnue. |
| Les erreurs de capteur sont gérées | Oui | `DataValidator` rejette une donnée de bouton invalide (passage en ERREUR, reprise par `reset`). Si l'OLED est absent, le système continue sans affichage. Au démarrage, une erreur `LEDC is not initialized` du buzzer a été relevée (correctif C1). |

## Correctifs apportés

| # | Problème relevé | Correctif | Commit |
|---|---|---|---|
| C1 | Erreur `E ledc: LEDC is not initialized` au démarrage : `BuzzerTask::begin()` appelait `noTone()` avant tout `tone()`. | `noTone(pin)` remplacé par `digitalWrite(pin, LOW)` dans `begin()`. | [`199d359`](https://github.com/2338826/ProjetSession_SmartQuiz/commit/199d359) fix: suppression de l'erreur LEDC au demarrage du buzzer |
| C2 | `MqttOutput` gardait une référence modifiable vers `QuizStateService` alors qu'il ne fait que lire l'état. | Référence `const QuizStateService&`, comme `OledOutput`, `BuzzerTask` et `WinnerLedTask`. | [`1899c0b`](https://github.com/2338826/ProjetSession_SmartQuiz/commit/1899c0b) fix: MqttOutput lit l'etat en lecture seule (const) |
| C3 | `JsonService::toJson` non statique : un objet `JsonService` était créé à chaque message. | Méthode `static`, appelée par `JsonService::toJson(...)`. | [`2eef542`](https://github.com/2338826/ProjetSession_SmartQuiz/commit/2eef542) refactor: JsonService::toJson statique comme les autres methodes |
| C4 | Remarque de l'enseignant : message d'état redondant (`value`, `unit` et `state` décrivaient le même état) et `timestamp` peu explicite. | Messages `state`, `data` et `ack` avec champs explicites (`state` ou `pressed`, `uptime_ms`). | [`43364a3`](https://github.com/2338826/ProjetSession_SmartQuiz/commit/43364a3) petits ajustements (commit regroupé avec la mise à jour des diagrammes) |

## Tests de régression

Après chaque correctif : compilation, téléversement, puis une manche jouée depuis Grafana.
- C1 : plus aucune ligne `ledc` au démarrage. Bips de début de manche et de victoire toujours présents.
- C2 et C3 : `start` → ack `ok`, résultat publié sur `ariane/smartquiz/data` et nouvelle ligne dans la Chronologie Grafana (2026-12-08 09:19:53, joueur 2).
- C4 : messages vérifiés avec `mosquitto_sub -t 'ariane/smartquiz/#'`. Panneau « État courant » de Grafana toujours fonctionnel.

## Problèmes non corrigés et justification

- Anciens identifiants dans l'historique Git (commit `07a8c86`) : réécrire l'historique d'un dépôt partagé est risqué. Le mot de passe du broker a été changé, donc les anciens identifiants ne donnent plus accès.
- `delay(1000)` dans `setup()` : exécuté une seule fois au démarrage, il n'affecte pas le fonctionnement normal.
- Numéro de manche et durée maximale non sauvegardés : ils reviennent à 0 et à 15 s après un redémarrage. Ce comportement est documenté dans la fiche de tests (anomalies A3 et A4).
