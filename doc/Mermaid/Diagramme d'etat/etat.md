# Machine à états — SmartQuiz

```mermaid
stateDiagram-v2
    [*] --> ATTENTE

    ATTENTE --> MANCHE : startRound()<br/>'s' ou MQTT {"cmd":"start"}
    MANCHE --> GAGNANT : onButtonPressed(1 ou 2)<br/>premier joueur
    MANCHE --> REINITIALISATION : délai expiré<br/>(maxRoundMs, défaut 15 s, config 5-120 s)
    MANCHE --> REINITIALISATION : reset()<br/>'r' ou MQTT {"cmd":"reset"}
    GAGNANT --> REINITIALISATION : reset()<br/>'r' ou MQTT {"cmd":"reset"}
    REINITIALISATION --> ATTENTE : après REINIT_DURATION_MS (1 s)<br/>winner = 0

    ATTENTE --> ERREUR : setError()<br/>donnée invalide (DataValidator)
    MANCHE --> ERREUR : setError()<br/>donnée invalide
    GAGNANT --> ERREUR : setError()<br/>donnée invalide
    REINITIALISATION --> ERREUR : setError()<br/>donnée invalide
    ERREUR --> ATTENTE : reset()<br/>'r' ou MQTT {"cmd":"reset"}

    note right of ATTENTE
        start refusé hors ATTENTE
        ack "refuse" : Manche deja en cours
    end note
    note right of GAGNANT
        Reste en GAGNANT jusqu'à reset
        Publie {"manche","joueur","timestamp"}
        sur ariane/smartquiz/data
    end note
```
