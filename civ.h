#pragma once
#include <string>
#include <vector>
#include "city.h"
#include "terrain.h"
#include "unit.h"
using namespace std;

class Civ {
public:
    Civ(string name, int startingGold);
    ~Civ();

    // Called by the game module during initialization (starting capital / units).
    City* addCity(City* city);
    City* addCity(int x, int y, CityType type);
    City* addCity(int x, int y);
    void addUnit(Unit* unit);

    // Called by TurnManager: resets unit movement at the start of this civ's turn.
    void startTurn();
    // Called by TurnManager: moves units of one type (settlers may found cities).
    void moveUnits(const World& world, UnitType type);
    // Called by TurnManager: moves every unit.
    void moveUnits(const World& world);
    // Called by TurnManager: cities grow and produce units, then gold is updated.
    void runEconomy(const World& world);

    // Called by TurnManager for the defeat checks.
    bool isBankrupt() const;
    bool isCapitalLost() const;
    bool isDefeated() const;
    void setDefeated();

    // Called by the game module for combat and city capture.
    bool removeUnit(Unit* unit);
    City* releaseCity(int index);
    Unit* getUnitAt(int x, int y) const;
    Unit* getDefenderAt(int x, int y) const;
    int countWarriorsAt(int x, int y) const;

    // Called by the game module for the player's own civ.
    bool stepUnit(int index, int dx, int dy, const World& world);
    bool settleUnit(int index);

    void setHuman(bool human);
    bool isHuman() const;
    void setProductionChooser(UnitType (*chooser)(const Civ&, const City&));

    // Read access for the display module.
    string getName() const;
    int getGold() const;
    int getIncome() const;
    int getCityCount() const;
    City* getCity(int i) const;
    int getUnitCount() const;
    Unit* getUnit(int i) const;
    const vector<string>& getEvents() const;
    void clearEvents();

    int countUnits(UnitType type) const;

private:
    CityType nextCityType() const;
    int distanceToNearestCity(int x, int y) const;
    void foundCity(int x, int y);
    bool isGarrison(Unit* unit) const;

    string name_;
    int gold_;
    bool bankrupt_;
    bool defeated_;
    bool capitalLost_;
    bool human_;
    vector<City*> cities_;
    vector<Unit*> units_;
    vector<string> events_;
    UnitType (*chooser_)(const Civ&, const City&);
};

UnitType defaultProduction(const Civ& civ, const City& city);
