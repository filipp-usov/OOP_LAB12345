#pragma once
#include <vector>
#include <string>

struct UnitData {
    std::string type;
    int id, health, armor, attack, x, y;
    int currentOrder, actionPoints;
    std::string state;
};

struct BuildingData {
    std::string type;
    int health, x, y, level, buildProgress;
};

struct BaseData {
    int health, defenseLevel, maxUnits, currentUnits;
    int wood, metal, gold, energy, leather;
    std::vector<BuildingData> buildings;
};

struct MapData {
    int width, height;
    std::vector<std::vector<int>> terrainTypes;
};

struct NeutralObjectData {
    std::string type;
    int x, y;
    bool isUsed;
    int charges;
};

struct GameProgressData {
    std::string currentResearch;
    int researchProgress, productionQueue, turnNumber, activeMissions;
};

class GameMemento {
public:
    std::vector<UnitData> unitsData;
    BaseData baseData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData gameProgressData;
    int version = 1;
    unsigned int checksum = 0;
};