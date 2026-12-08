#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include "SaveGameData.h"
#include "FileValidator.h"

class GameSaver {
public:
    static bool save(const std::string& filename, const GameMemento& m) {
        std::ofstream file(filename); 
        if (!file.is_open()) return false;

        std::ostringstream json;
        json << "{\n";

        json << "  \"units\":[";
        for (size_t i = 0; i < m.unitsData.size(); ++i) {
            auto& u = m.unitsData[i];
            json << "{\"type\":\"" << u.type << "\",\"id\":" << u.id
                << ",\"hp\":" << u.health << ",\"armor\":" << u.armor
                << ",\"atk\":" << u.attack << ",\"x\":" << u.x << ",\"y\":" << u.y << "}";
            if (i < m.unitsData.size() - 1) json << ",";
        }
        json << "],\n";

        json << "  \"base\":{\"hp\":" << m.baseData.health
            << ",\"def\":" << m.baseData.defenseLevel
            << ",\"maxU\":" << m.baseData.maxUnits
            << ",\"wood\":" << m.baseData.wood
            << ",\"metal\":" << m.baseData.metal
            << ",\"gold\":" << m.baseData.gold
            << ",\"energy\":" << m.baseData.energy << "},\n";

        json << "  \"map\":{\"width\":" << m.mapData.width << ",\"height\":" << m.mapData.height << "},\n";

        json << "  \"progress\":{\"turn\":" << m.gameProgressData.turnNumber << "}\n";

        json << "}";

        std::string data = json.str();
        unsigned int checksum = FileValidator::calculateChecksum(data);

        file << "GAME_SAVE_V1\n";
        file << "VERSION 1\n";
        file << "CHECKSUM " << checksum << "\n";
        file << data;

        return true; 
    }
};