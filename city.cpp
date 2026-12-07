#include "city.h"
#include <algorithm>
#include <cstdlib>
using namespace std;

static const int PRODUCTION_PER_POP = 2;
static const int MAINTENANCE_PER_DISTANCE = 1;
static const int MILITARY_COST_PERCENT = 75;
static const int ECONOMY_GOLD_PERCENT = 125;

static bool isMilitary(UnitType t) {
    return t == WARRIOR;
}

City::City(int x, int y) {
    x_ = x;
    y_ = y;
    population_ = 1;
    stored_ = 0;
    food_ = 0;
    gold_ = 0;
    producing_ = WARRIOR;
}

int City::unitCost(UnitType t) const {
    return unitBaseCost(t);
}

double City::goldMultiplier() const {
    return 1.0;
}

void City::update(const World& map) {
    int food = 0;
    int gold = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int px = x_ + dx;
            int py = y_ + dy;
            if (map.inBounds(px, py)) {
                food += map.at(px, py).productivity.crop;
                gold += map.at(px, py).productivity.gold;
            }
        }
    }
    food_ = food;
    gold_ = (int)(gold * goldMultiplier() + 0.5);

    if (population_ < food_) population_++;
    else if (population_ > food_) population_--;
    if (population_ < 1) population_ = 1;

    if (producing_ != NO_UNIT) stored_ += productionPerTurn();
}

Unit* City::produce() {
    if (producing_ == NO_UNIT) return NULL;
    int cost = unitCost(producing_);
    if (stored_ < cost) return NULL;
    stored_ -= cost;
    return createUnit(producing_, x_, y_);
}

void City::setProduction(UnitType t) {
    producing_ = t;
}

int City::x() const { return x_; }
int City::y() const { return y_; }
int City::population() const { return population_; }
int City::productionPerTurn() const { return population_ * PRODUCTION_PER_POP; }
int City::goldYield() const { return gold_; }
int City::stored() const { return stored_; }
UnitType City::producing() const { return producing_; }

int City::maintenance(const City& capital) const {
    return maintenance(capital.x_, capital.y_);
}

int City::maintenance(int capitalX, int capitalY) const {
    return MAINTENANCE_PER_DISTANCE * distanceTo(capitalX, capitalY);
}

int City::distanceTo(const City& other) const {
    return distanceTo(other.x_, other.y_);
}

int City::distanceTo(int px, int py) const {
    return max(abs(px - x_), abs(py - y_));
}

CityType CapitalCity::type() const {
    return CAPITAL;
}

CityType MilitaryCity::type() const {
    return MILITARY;
}

int MilitaryCity::unitCost(UnitType t) const {
    int cost = City::unitCost(t);
    if (isMilitary(t)) return cost * MILITARY_COST_PERCENT / 100;
    return cost;
}

CityType EconomyCity::type() const {
    return ECONOMY;
}

double EconomyCity::goldMultiplier() const {
    return ECONOMY_GOLD_PERCENT / 100.0;
}

City* makeCity(CityType type, int x, int y) {
    if (type == MILITARY) return new MilitaryCity(x, y);
    if (type == ECONOMY) return new EconomyCity(x, y);
    return new CapitalCity(x, y);
}
