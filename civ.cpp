#include "civ.h"
using namespace std;

static const int MAX_CITIES = 10;
static const int MIN_CITY_DISTANCE = 2;
static const int NO_CITY_DISTANCE = 1000;
static const int MAX_WORKERS_PER_CITY = 1;
static const int MAX_WARRIORS_PER_CITY = 5;

Civ::Civ(string name, int startingGold) {
    name_ = name;
    gold_ = startingGold;
    bankrupt_ = false;
    defeated_ = false;
    capitalLost_ = false;
    human_ = false;
    chooser_ = defaultProduction;
}

Civ::~Civ() {
    for (int i = 0; i < (int)cities_.size(); i++) delete cities_[i];
    for (int i = 0; i < (int)units_.size(); i++) delete units_[i];
}

void Civ::startTurn() {
    for (int i = 0; i < (int)units_.size(); i++) units_[i]->resetMove();
}

void Civ::foundCity(int x, int y) {
    addCity(x, y);
    events_.push_back(name_ + " founded a city at (" + to_string(x) + "," + to_string(y) + ")");
}

void Civ::moveUnits(const World& world, UnitType type) {
    if (human_) return;
    int i = 0;
    while (i < (int)units_.size()) {
        Unit* unit = units_[i];
        if (unit->type() != type || isGarrison(unit)) {
            i++;
            continue;
        }
        unit->move(world);
        if (unit->wantsToSettle() && distanceToNearestCity(unit->x(), unit->y()) >= MIN_CITY_DISTANCE) {
            foundCity(unit->x(), unit->y());
            delete unit;
            units_.erase(units_.begin() + i);
        } else {
            i++;
        }
    }
}

void Civ::moveUnits(const World& world) {
    moveUnits(world, SETTLER);
    moveUnits(world, WARRIOR);
    moveUnits(world, WORKER);
}

void Civ::runEconomy(const World& world) {
    for (int i = 0; i < (int)cities_.size(); i++) {
        City* city = cities_[i];
        city->update(world);
        if (!human_) city->setProduction(chooser_(*this, *city));
        Unit* unit = city->produce();
        if (unit != NULL) {
            units_.push_back(unit);
            events_.push_back(name_ + " built a " + unitName(unit->type()));
        }
    }

    gold_ += getIncome();
    if (gold_ < 0) {
        if (units_.size() > 0) {
            delete units_.back();
            units_.pop_back();
            gold_ = 0;
            events_.push_back(name_ + " ran out of gold and disbanded a unit");
        } else {
            bankrupt_ = true;
        }
    }
}

bool Civ::stepUnit(int index, int dx, int dy, const World& world) {
    if (index < 0 || index >= (int)units_.size()) return false;
    return units_[index]->step(dx, dy, world);
}

bool Civ::settleUnit(int index) {
    if (index < 0 || index >= (int)units_.size()) return false;
    Unit* unit = units_[index];
    if (unit->type() != SETTLER) return false;
    if (distanceToNearestCity(unit->x(), unit->y()) < MIN_CITY_DISTANCE) return false;
    foundCity(unit->x(), unit->y());
    delete unit;
    units_.erase(units_.begin() + index);
    return true;
}

bool Civ::isBankrupt() const {
    return bankrupt_;
}

bool Civ::isCapitalLost() const {
    return capitalLost_;
}

bool Civ::removeUnit(Unit* unit) {
    for (int i = 0; i < (int)units_.size(); i++) {
        if (units_[i] == unit) {
            delete unit;
            units_.erase(units_.begin() + i);
            return true;
        }
    }
    return false;
}

City* Civ::releaseCity(int index) {
    City* city = cities_[index];
    cities_.erase(cities_.begin() + index);
    if (index == 0) capitalLost_ = true;
    return city;
}

Unit* Civ::getUnitAt(int x, int y) const {
    for (int i = 0; i < (int)units_.size(); i++) {
        if (units_[i]->x() == x && units_[i]->y() == y) return units_[i];
    }
    return NULL;
}

Unit* Civ::getDefenderAt(int x, int y) const {
    for (int i = 0; i < (int)units_.size(); i++) {
        if (units_[i]->type() == WARRIOR && units_[i]->x() == x && units_[i]->y() == y) return units_[i];
    }
    return NULL;
}

int Civ::countWarriorsAt(int x, int y) const {
    int count = 0;
    for (int i = 0; i < (int)units_.size(); i++) {
        if (units_[i]->type() == WARRIOR && units_[i]->x() == x && units_[i]->y() == y) count++;
    }
    return count;
}

bool Civ::isGarrison(Unit* unit) const {
    if (unit->type() != WARRIOR) return false;
    for (int i = 0; i < (int)cities_.size(); i++) {
        if (cities_[i]->x() == unit->x() && cities_[i]->y() == unit->y()) {
            return countWarriorsAt(unit->x(), unit->y()) == 1;
        }
    }
    return false;
}

bool Civ::isDefeated() const {
    return defeated_;
}
void Civ::setDefeated() {
    defeated_ = true;
}
void Civ::setHuman(bool human) {
    human_ = human;
}
bool Civ::isHuman() const {
    return human_;
}

CityType Civ::nextCityType() const {
    if (cities_.size() == 0) return CAPITAL;
    if (cities_.size() % 2 == 1) return MILITARY;
    return ECONOMY;
}

int Civ::distanceToNearestCity(int x, int y) const {
    int best = NO_CITY_DISTANCE;
    for (int i = 0; i < (int)cities_.size(); i++) {
        int d = cities_[i]->distanceTo(x, y);
        if (d < best) best = d;
    }
    return best;
}

City* Civ::addCity(City* city) {
    cities_.push_back(city);
    return city;
}

City* Civ::addCity(int x, int y, CityType type) {
    return addCity(makeCity(type, x, y));
}

City* Civ::addCity(int x, int y) {
    return addCity(x, y, nextCityType());
}

void Civ::addUnit(Unit* unit) {
    units_.push_back(unit);
}

void Civ::setProductionChooser(UnitType (*chooser)(const Civ&, const City&)) {
    chooser_ = chooser;
}

string Civ::getName() const { return name_; }
int Civ::getGold() const { return gold_; }
int Civ::getCityCount() const { return cities_.size(); }
City* Civ::getCity(int i) const { return cities_[i]; }
int Civ::getUnitCount() const { return units_.size(); }
Unit* Civ::getUnit(int i) const { return units_[i]; }
const vector<string>& Civ::getEvents() const { return events_; }
void Civ::clearEvents() { events_.clear(); }

int Civ::getIncome() const {
    int total = 0;
    for (int i = 0; i < (int)cities_.size(); i++) {
        total += cities_[i]->goldYield() - cities_[i]->maintenance(*cities_[0]);
    }
    for (int i = 0; i < (int)units_.size(); i++) {
        total -= units_[i]->maintenance();
    }
    return total;
}

int Civ::countUnits(UnitType type) const {
    int count = 0;
    for (int i = 0; i < (int)units_.size(); i++) {
        if (units_[i]->type() == type) count++;
    }
    return count;
}

UnitType defaultProduction(const Civ& civ, const City& city) {
    int cityCount = civ.getCityCount();
    if (city.type() == CAPITAL && cityCount + civ.countUnits(SETTLER) < MAX_CITIES) return SETTLER;
    if (civ.getIncome() < 0) return NO_UNIT;
    if (city.type() != MILITARY && civ.countUnits(WORKER) < cityCount * MAX_WORKERS_PER_CITY) return WORKER;
    if (civ.countUnits(WARRIOR) < cityCount * MAX_WARRIORS_PER_CITY) return WARRIOR;
    return NO_UNIT;
}
