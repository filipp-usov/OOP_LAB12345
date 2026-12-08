#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "SaveGameData.h"
#include "FileValidator.h"

class GameLoader {
private:
    static int getInt(const std::string& json, const std::string& key, size_t startPos = 0) {
        size_t pos = json.find("\"" + key + "\":", startPos);
        if (pos == std::string::npos) return 0;
        size_t valStart = pos + key.length() + 3;
        return std::stoi(json.substr(valStart));
    }
    static std::string getStr(const std::string& json, const std::string& key, size_t startPos = 0) {
        size_t pos = json.find("\"" + key + "\":\"", startPos);
        if (pos == std::string::npos) return "";
        size_t valStart = pos + key.length() + 4;
        size_t valEnd = json.find("\"", valStart);
        return json.substr(valStart, valEnd - valStart);
    }

public:
    static bool load(const std::string& filename, GameMemento& m) {
        try {
            std::string json;
            if (!FileValidator::validate(filename, json)) {
                throw std::runtime_error("File validation failed.");
            }

            m.unitsData.clear();
            size_t pos = 0;
            while ((pos = json.find("{\"type\":", pos)) != std::string::npos) {
                UnitData u;
                u.type = getStr(json, "type", pos);
                u.id = getInt(json, "id", pos);
                u.health = getInt(json, "hp", pos);
                u.armor = getInt(json, "armor", pos);
                u.attack = getInt(json, "atk", pos);
                u.x = getInt(json, "x", pos);
                u.y = getInt(json, "y", pos);
                m.unitsData.push_back(u);
                pos = json.find("}", pos) + 1;
            }

            size_t basePos = json.find("\"base\":");
            if (basePos != std::string::npos) {
                m.baseData.health = getInt(json, "hp", basePos);
                m.baseData.wood = getInt(json, "wood", basePos);
                m.baseData.metal = getInt(json, "metal", basePos);
                m.baseData.gold = getInt(json, "gold", basePos);
                m.baseData.energy = getInt(json, "energy", basePos);
            }

            size_t progPos = json.find("\"progress\":");
            if (progPos != std::string::npos) {
                m.gameProgressData.turnNumber = getInt(json, "turn", progPos);
            }

            std::cout << "[Loader] Loaded successfully.\n";
            return true;
        }
        catch (const std::exception& e) {
            std::cout << "[Loader] Error: " << e.what() << "\n";
            return false;
        }
    }
};