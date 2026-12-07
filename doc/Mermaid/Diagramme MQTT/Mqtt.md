# Diagramme MQTT — SmartQuiz

```mermaid
flowchart LR
    subgraph ESP["ESP32 — client smartQuizStation01"]
        MO[MqttOutput]
        APP[Application]
        MS[MqttService]
    end

    BR[(Broker Mosquitto<br/>159.203.53.201:3001<br/>authentification, QoS 0)]

    subgraph NR["Node-RED :3002"]
        IN1[mqtt in<br/>Résultats manches]
        IN2[mqtt in<br/>Confirmations]
        IN3[mqtt in<br/>État]
        OUT1[mqtt out<br/>cmd]
        OUT2[mqtt out<br/>config]
    end

    MO -- "ariane/smartquiz/state<br/>{source, type, state ou pressed, uptime_ms}<br/>à chaque changement + chaque 1 s en MANCHE" --> BR
    MO -- "ariane/smartquiz/data<br/>{manche, joueur, uptime_ms}<br/>une fois par manche gagnée" --> BR
    APP -- "ariane/smartquiz/ack<br/>{recu, statut, message, uptime_ms}<br/>ok / refuse / invalide" --> BR

    BR -- "ariane/smartquiz/cmd<br/>{cmd: start | reset}" --> MS
    BR -- "ariane/smartquiz/config<br/>{dureeMaxS: 5 à 120}" --> MS
    MS -- "parseCommand()" --> APP

    BR -- "ariane/smartquiz/data" --> IN1
    BR -- "ariane/smartquiz/ack" --> IN2
    BR -- "ariane/smartquiz/state" --> IN3
    OUT1 -- "ariane/smartquiz/cmd" --> BR
    OUT2 -- "ariane/smartquiz/config" --> BR
```
