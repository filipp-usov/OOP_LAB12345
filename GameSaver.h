#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include "SaveGameData.h"
#include "FileValidator.h"

class GameSaver {
public:
    static bool save(const std::string& filename, const GameMemento& memento) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cout << "[Saver] Error: Cannot open file!\n";
            return false;
        }

        std::ostringstream json;
        json << "{";

        json << "\"units\":[";
        for (size_t i = 0; i < memento.unitsData.size(); ++i) {
            auto& u = memento.unitsData[i];
            json << "{\"type\":\"" << u.type << "\",\"id\":" << u.id
                << ",\"hp\":" << u.health << ",\"x\":" << u.x << ",\"y\":" << u.y << "}";
            if (i < memento.unitsData.size() - 1) json << ",";
        }
        json << "],";

        json << "\"base\":{\"hp\":" << memento.baseData.health
            << ",\"wood\":" << memento.baseData.wood
            << ",\"metal\":" << memento.baseData.metal << "},";

        json << "\"map\":{\"width\":" << memento.mapData.width
            << ",\"height\":" << memento.mapData.height << "},";

        json << "\"progress\":{\"turn\":" << memento.gameProgressData.turnNumber << "}";

        json << "}";

        std::string dataBlock = json.str();
        unsigned int checksum = FileValidator::calculateChecksum(dataBlock);

        file << "GAME_SAVE_V1\n";
        file << "VERSION 1\n";
        file << "CHECKSUM " << checksum << "\n";
        file << dataBlock;

        file.close();
        std::cout << "[Saver] Game saved successfully (JSON format).\n";
        return true;
    }
};