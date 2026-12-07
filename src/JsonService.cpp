#include "../include/services/JsonService.h"
#include <ArduinoJson.h>
#include "config/Config.h"

String JsonService::toJson(const SensorData data, String stateName)
{
    JsonDocument doc;
    doc["source"] = data.getSource();
    doc["type"] = data.getType();

    if (data.getType() == TYPE_ETAT)
    {
        doc["state"] = stateName;
    }
    else
    {
        doc["pressed"] = data.getValue() == 1;
    }

    doc["uptime_ms"] = data.getTimestamp();

    String json;
    serializeJson(doc, json);
    return json;
}

String JsonService::buildResult(int round, int winner)
{
    JsonDocument doc;
    doc["manche"] = round;
    doc["joueur"] = winner;
    doc["uptime_ms"] = millis();

    String json;
    serializeJson(doc, json);
    return json;
}

String JsonService::buildAck(const String &name, const String &statut, const String &message)
{
    JsonDocument doc;
    doc["recu"] = name;
    doc["statut"] = statut;
    doc["message"] = message;
    doc["uptime_ms"] = millis();

    String json;
    serializeJson(doc, json);
    return json;
}

Command JsonService::parseCommand(const String &topic, const String &payload)
{
    Command command;
    JsonDocument doc;

    if (deserializeJson(doc, payload))
    {
        command.error = "JSON invalide";
        return command;
    }

    if (topic == TOPIC_CMD)
    {
        if (!doc["cmd"].is<const char *>())
        {
            command.error = "champ cmd manquant";
            return command;
        }
        command.name = doc["cmd"].as<const char *>();

        if (command.name == "start")
            command.type = CommandType::START;
        else if (command.name == "reset")
            command.type = CommandType::RESET;
        else
            command.error = "commande inconnue";
        return command;
    }

    if (topic == TOPIC_CONFIG)
    {
        command.name = "config";

        if (!doc["dureeMaxS"].is<int>())
        {
            command.error = "champ dureeMaxS manquant ou non entier";
            return command;
        }
        int duree = doc["dureeMaxS"].as<int>();
        if (duree < DUREE_MIN_S || duree > DUREE_MAX_S)
        {
            command.error = "dureeMaxS hors limites";
            return command;
        }
        command.type = CommandType::CONFIG;
        command.dureeMaxS = duree;
        return command;
    }

    command.error = "topic inconnu";
    return command;
}