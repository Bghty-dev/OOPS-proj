#pragma once
#include "terrain.h"
#include "unit.h"
using namespace std;

enum CityType { CAPITAL, MILITARY, ECONOMY };

class City {
public:
    City(int x, int y);
    virtual ~City() {}

    virtual CityType type() const = 0;
    virtual int unitCost(UnitType t) const;
    virtual double goldMultiplier() const;

    // Called by Civ once per turn: recalculates food/gold from the 3x3 area, adjusts population, adds production.
    void update(const World& map);

    // Called by Civ after update(): returns a finished unit built with the unit module's createUnit, or NULL.
    Unit* produce();

    void setProduction(UnitType t);

    int x() const;
    int y() const;
    int population() const;
    int productionPerTurn() const;
    int goldYield() const;
    int stored() const;
    UnitType producing() const;

    int maintenance(const City& capital) const;
    int maintenance(int capitalX, int capitalY) const;
    int distanceTo(const City& other) const;
    int distanceTo(int px, int py) const;

private:
    int x_;
    int y_;
    int population_;
    int stored_;
    int food_;
    int gold_;
    UnitType producing_;
};

class CapitalCity : public City {
public:
    CapitalCity(int x, int y) : City(x, y) {}
    CityType type() const;
};

class MilitaryCity : public City {
public:
    MilitaryCity(int x, int y) : City(x, y) {}
    CityType type() const;
    int unitCost(UnitType t) const;
};

class EconomyCity : public City {
public:
    EconomyCity(int x, int y) : City(x, y) {}
    CityType type() const;
    double goldMultiplier() const;
};

City* makeCity(CityType type, int x, int y);
