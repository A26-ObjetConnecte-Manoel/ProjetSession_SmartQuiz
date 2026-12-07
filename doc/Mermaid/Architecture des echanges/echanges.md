# Architecture des échanges — SmartQuiz

```mermaid
flowchart LR
    subgraph TERRAIN["Prototype"]
        BTN[Boutons J1 / J2] --> ESP[ESP32<br/>SmartQuiz]
        ESP --> LOC[OLED, DEL, buzzer]
        PORTAIL[Portail WiFiManager<br/>SmartQuiz-Setup] -.configuration Wi-Fi.-> ESP
    end

    subgraph SERVEUR["Serveur 159.203.53.201"]
        BR[(Mosquitto<br/>:3001)]
        NR[Node-RED<br/>:3002]
        IDB[(InfluxDB<br/>:3003<br/>bucket SmartQuiz)]
        GF[Grafana<br/>:3000]
    end

    USER([Utilisateur])

    ESP -- "MQTT publish<br/>state, data, ack" --> BR
    BR -- "MQTT subscribe<br/>cmd, config" --> ESP
    BR -- "MQTT<br/>state, data, ack" --> NR
    NR -- "MQTT<br/>cmd, config" --> BR
    NR -- "écriture<br/>mesures Etat, manches, Confirmations" --> IDB
    IDB -- "requêtes Flux<br/>(jeton lecture)" --> GF
    GF -- "HTTP POST<br/>/smartquiz/cmd<br/>/smartquiz/config" --> NR
    USER -- "consulte, clique Envoyer / Modifier" --> GF
```
