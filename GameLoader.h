#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "SaveGameData.h"
#include "FileValidator.h"

class GameLoader {
private:
    static std::string getValue(const std::string& json, const std::string& key, size_t startPos = 0) {
        size_t keyPos = json.find("\"" + key + "\":", startPos);
        if (keyPos == std::string::npos) return "0";
        size_t valStart = keyPos + key.length() + 3;
        size_t valEnd = json.find_first_of(",}", valStart);
        std::string val = json.substr(valStart, valEnd - valStart);
        if (val.front() == '"' && val.back() == '"') val = val.substr(1, val.length() - 2);
        return val;
    }

public:
    static bool load(const std::string& filename, GameMemento& memento) {
        try {
            std::ifstream file(filename);
            if (!file.is_open()) throw std::runtime_error("File not found!");

            std::string sig, verTag, chkTag; int version; unsigned int savedChecksum;
            file >> sig >> verTag >> version >> chkTag >> savedChecksum;
            file.ignore();

            if (sig != "GAME_SAVE_V1") throw std::runtime_error("Invalid signature!");
            if (version != 1) throw std::runtime_error("Invalid version!");

            std::stringstream buffer;
            buffer << file.rdbuf();
            std::string json = buffer.str();

            if (FileValidator::calculateChecksum(json) != savedChecksum) {
                throw std::runtime_error("Checksum mismatch! File corrupted.");
            }

            memento.unitsData.clear();
            size_t pos = 0;
            while ((pos = json.find("{\"type\":", pos)) != std::string::npos) {
                UnitData u;
                u.type = getValue(json, "type", pos);
                u.id = std::stoi(getValue(json, "id", pos));
                u.health = std::stoi(getValue(json, "hp", pos));
                u.x = std::stoi(getValue(json, "x", pos));
                u.y = std::stoi(getValue(json, "y", pos));
                memento.unitsData.push_back(u);
                pos = json.find("}", pos) + 1;
            }

            size_t basePos = json.find("\"base\"");
            if (basePos != std::string::npos) {
                memento.baseData.health = std::stoi(getValue(json, "hp", basePos));
                memento.baseData.wood = std::stoi(getValue(json, "wood", basePos));
                memento.baseData.metal = std::stoi(getValue(json, "metal", basePos)); 
            }

            size_t progPos = json.find("\"progress\"");
            if (progPos != std::string::npos) {
                memento.gameProgressData.turnNumber = std::stoi(getValue(json, "turn", progPos)); 
            }

            std::cout << "[Loader] Game loaded and validated successfully.\n";
            return true;
        }
        catch (const std::exception& e) {
            std::cout << "[Loader] Error: " << e.what() << "\n";
            return false;
        }
    }
};