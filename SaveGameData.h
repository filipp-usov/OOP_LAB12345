#pragma once
#include <vector>
#include <string>

struct UnitData {
    std::string type;
    int id;
    int health;
    int armor;
    int attack;
    int x, y;
    int currentOrder;
    int actionPoints;
    std::string state;
};

struct BuildingData {
    std::string type;
    int health;
    int x, y;
    int level;
    int buildProgress;
};

struct BaseData {
    int health;
    int defenseLevel;
    int maxUnits;
    int currentUnits;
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
    int researchProgress;
    int productionQueue;
    int turnNumber;
    int activeMissions;
};

class GameMemento {
public:
    std::vector<UnitData> unitsData;
    BaseData baseData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData gameProgressData;

    int version;
    unsigned int checksum;
};