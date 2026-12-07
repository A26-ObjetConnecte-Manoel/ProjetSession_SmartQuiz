# Diagramme de classes — SmartQuiz

```mermaid
classDiagram
    class IInputSource {
        <<interface>>
        +begin()
        +update()
        +available() bool
        +read() SensorData
        +getName() String
    }

    class IOutputTarget {
        <<interface>>
        +begin()
        +send(SensorData data) bool
        +getName() String
    }

    class SensorData {
        -source : String
        -type : String
        -value : float
        -unit : String
        -timestamp : unsigned long
        +SensorData()
        +SensorData(String source, String type, float value, String unit, unsigned long timestamp)
        +getSource() String
        +getType() String
        +getValue() float
        +getUnit() String
        +getTimestamp() unsigned long
    }

    class Bouton {
        -pin : int
        -name : String
        -lastState : bool
        -debouncedState : bool
        -pressed : bool
        -lastDebounceTime : unsigned long
        -debounceDelay : unsigned long
        +Bouton(int pin, String name, unsigned long debounceDelay)
        +begin()
        +update()
        +available() bool
        +read() SensorData
        +getName() String
    }

    class SerialOutput {
        +SerialOutput()
        +begin()
        +send(SensorData data) bool
        +getName() String
    }

    class OledOutput {
        -display : DisplayService&
        -stateService : const QuizStateService&
        +OledOutput(DisplayService& display, const QuizStateService& stateService)
        +begin()
        +send(SensorData data) bool
        +getName() String
    }

    class MqttOutput {
        -mqttService : MqttService&
        -stateService : QuizStateService&
        -topic : const char*
        -lastResultRound : int
        +MqttOutput(MqttService& mqttService, QuizStateService& stateService, const char* topic)
        +begin()
        +send(SensorData data) bool
        +getName() String
    }

    class DisplayService {
        -display : Adafruit_SSD1306&
        -ready : bool
        +DisplayService(Adafruit_SSD1306& display)
        +begin()
        +isReady() bool
        +showMessage(String line1, String line2)
        +showGameState(QuizState state, int round, int winner, unsigned long remainingMs)
        -drawHeader(int round)
    }

    class DataValidator {
        +isValid(SensorData data)$ bool
        -isButtonValid(SensorData data)$ bool
        -isSourceValid(String source)$ bool
        -isTimestampValid(unsigned long timestamp)$ bool
    }

    class QuizState {
        <<enumeration>>
        ATTENTE
        MANCHE
        GAGNANT
        REINITIALISATION
        ERREUR
    }

    class QuizStateService {
        -currentState : QuizState
        -winner : int
        -roundNumber : int
        -roundStartMs : unsigned long
        -stateStartMs : unsigned long
        -maxRoundMs : unsigned long
        -changed : bool
        +QuizStateService(unsigned long maxRoundMs)
        +startRound() bool
        +reset() bool
        +setMaxRoundMs(unsigned long ms)
        +onButtonPressed(int player)
        +setError()
        +update()
        +getState() QuizState
        +getStateName() String
        +getWinner() int
        +getRoundNumber() int
        +getRemainingMs() unsigned long
        +hasChanged() bool
        -changeState(QuizState newState)
    }

    class Application {
        -inputs : IInputSource*[MAX_INPUTS]
        -outputs : IOutputTarget*[MAX_OUTPUTS]
        -stateService : QuizStateService&
        -mqttService : MqttService&
        -inputCount : int
        -outputCount : int
        -lastDiagnosticMs : unsigned long
        -diagnosticIntervalMs : unsigned long
        -lastStatePublishMs : unsigned long
        +Application(unsigned long diagnosticIntervalMs, QuizStateService& stateService, MqttService& mqttService)
        +addInput(IInputSource* input)
        +addOutput(IOutputTarget* output)
        +begin()
        +update()
        -updateCommands()
        -updateMqttCommands()
        -updateInputs()
        -updateState()
        -updateDiagnostics()
        -publishState()
        -playerFromSource(String source)$ int
    }

    class WifiService {
        -wm : WiFiManager
        -lastAttemptMs : unsigned long
        -wasConnected : bool
        +begin()
        +update()
        +isconnected() bool
    }

    class MqttService {
        -wifi : WifiService&
        -wifiClient : WiFiClient
        -client : PubSubClient
        -broker : const char*
        -port : uint16_t
        -clientId : const char*
        -username : const char*
        -password : const char*
        -lastAttemptMs : unsigned long
        -wasConnected : bool
        -pendingTopic : String
        -pendingPayload : String
        -messagePending : bool
        +MqttService(WifiService& wifi, const char* broker, uint16_t port, const char* clientId, const char* username, const char* password)
        +begin()
        +update()
        +publish(const char* topic, String payload) bool
        +isConnected() bool
        +hasMessage() bool
        +getMessageTopic() String
        +getMessagePayload() String
        +clearMessage()
        -onMessage(char* topic, byte* payload, unsigned int length)
    }

    class JsonService {
        +toJson(SensorData data, String stateName) String
        +buildResult(int round, int winner)$ String
        +buildAck(String name, String statut, String message)$ String
        +parseCommand(String topic, String payload)$ Command
    }

    class CommandType {
        <<enumeration>>
        START
        RESET
        CONFIG
        INVALID
    }

    class Command {
        <<struct>>
        +type : CommandType
        +name : String
        +dureeMaxS : unsigned long
        +error : String
    }

    class WinnerLedTask {
        -pin : int
        -player : int
        -stateService : const QuizStateService&
        +WinnerLedTask(int pin, int player, const QuizStateService& stateService)
        +begin()
        +update()
    }

    class BuzzerTask {
        -pin : int
        -stateService : const QuizStateService&
        -lastState : QuizState
        -active : bool
        -startMs : unsigned long
        -durationMs : unsigned long
        +BuzzerTask(int pin, const QuizStateService& stateService)
        +begin()
        +update()
        -beep(unsigned long ms)
    }

    IInputSource <|.. Bouton
    IOutputTarget <|.. SerialOutput
    IOutputTarget <|.. OledOutput
    IOutputTarget <|.. MqttOutput

    IInputSource ..> SensorData : produit
    IOutputTarget ..> SensorData : consomme
    DataValidator ..> SensorData : valide

    Application "1" o-- "0..10" IInputSource : agrège
    Application "1" o-- "0..10" IOutputTarget : agrège
    Application o-- QuizStateService : pilote
    Application ..> DataValidator : utilise
    Application --> MqttService : reçoit commandes, publie ack
    Application ..> JsonService : valide commandes

    OledOutput --> DisplayService : dessine avec
    OledOutput --> QuizStateService : lit l'état
    MqttOutput --> MqttService : publie via
    MqttOutput --> QuizStateService : lit l'état
    MqttOutput ..> JsonService : sérialise
    MqttService --> WifiService : vérifie la connexion
    JsonService ..> Command : produit
    Command --> CommandType : type
    WinnerLedTask --> QuizStateService : lit l'état
    BuzzerTask --> QuizStateService : lit l'état
    QuizStateService --> QuizState : état courant
```
