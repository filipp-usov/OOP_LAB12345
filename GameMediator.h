#pragma once
#include <iostream>
#include <string>
#include "Base.h"
#include "GameField.h"
#include "Systems.h"
#include "LogSystem.h"
#include "SaveGameData.h"

class GameMediator {
private:
    Base* base;
    GameField* field;
    CombatSystem combatSystem;
    ResourceSystem resourceSystem;

public:
    GameMediator(Base* b, GameField* f) : base(b), field(f) {}


    bool moveUnit(int unitId, int newX, int newY) {
        Unit* unit = base->getUnitById(unitId);
        if (!unit) return false;
        TerrainProxy proxy = field->getTerrainProxy(newX, newY);
        if (proxy.isPassable(*unit)) {
            unit->move(newX, newY);
            std::cout << "[Mediator] Unit " << unitId << " moved to (" << newX << "," << newY << ")\n";
            return true;
        }
        else {
            std::cout << "[Mediator] Path blocked!\n";
            return false;
        }
    }

    bool attack(int attackerId, int targetId) {
        Unit* att = base->getUnitById(attackerId);
        Unit* tgt = base->getUnitById(targetId);
        if (!att || !tgt) return false;
        combatSystem.resolveCombat(att, tgt);
        return true;
    }

    void createUnit(const std::string& type, int x, int y) {
        base->createUnit(type, x, y);
    }

    void collectResources(int unitId) {
        base->gatherResources();
    }

    void healUnit(int unitId) {
        Unit* u = base->getUnitById(unitId);
        if (u) u->getHealth().increase(30);
    }

    void buildBuilding(const std::string& type, int x, int y) {
        base->buildBuilding(type, x, y);
    }

    void produceUnit(const std::string& type, int id) {
        base->produceUnit(type, id);
    }

    void distributeResources(const std::string& res, int amt) {
        base->distributeResources(res, amt);
    }

    void printStats() {
        base->printStats();
        resourceSystem.printStats();
    }

    Base* getBase() {
        return base;
    }


    GameMemento createMemento() {
        GameMemento memento;
        memento.version = 1;

        for (int i = 0; i < 10; ++i) {
            Unit* u = base->getUnit(i);
            if (u) {
                memento.unitsData.push_back({
                    u->getType(),
                    u->getId(),
                    u->getHealth().getValue(),
                    u->getArmor().getValue(),
                    u->getAttack().getValue(),
                    u->getX(),
                    u->getY(),
                    0,  
                    10, 
                    "Active" 
                    });
            }
        }

        memento.baseData.health = base->getHealth();
        memento.baseData.wood = base->getWood();
        memento.baseData.metal = base->getMetal();
        memento.baseData.gold = 100;   
        memento.baseData.energy = 100; 


        memento.mapData.width = 10;
        memento.mapData.height = 10;

        memento.gameProgressData.turnNumber = base->getTurnCount();

        return memento;
    }

    void restoreMemento(const GameMemento& memento) {
        std::cout << "[Mediator] Restoring full game state...\n";

        base->setResources(memento.baseData.wood, memento.baseData.metal);

        int idx = 0;
        for (const auto& uData : memento.unitsData) {
            Unit* u = base->getUnit(idx++);
            if (u) {
                u->move(uData.x, uData.y);

                int currentHp = u->getHealth().getValue();
                if (uData.health > currentHp) {
                    u->getHealth().increase(uData.health - currentHp);
                }
                else if (uData.health < currentHp) {
                    u->getHealth().decrease(currentHp - uData.health);
                }

                std::cout << "  -> Restored " << u->getType() << " (ID=" << uData.id
                    << ") at (" << uData.x << "," << uData.y
                    << ") HP:" << u->getHealth().getValue() << "\n";
            }
        }

        std::cout << "  -> Base Resources: Wood=" << memento.baseData.wood
            << ", Metal=" << memento.baseData.metal << "\n";
        std::cout << "[Mediator] Restoration complete.\n";
    }
};