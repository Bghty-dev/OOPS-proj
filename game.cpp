#include "game.h"
#include <stdexcept>
#include <cmath>
#include <cstdlib>
using namespace std;

static const int START_GOLD = 50;
static const int MIN_START_DISTANCE = 3;
static const int MAX_MESSAGES = 100;

static const char* CIV_NAMES[Game::MAX_CIVS] = { "India", "Rome", "Egypt", "China", "Greece", "Persia" };

static int chebyshev(int x1, int y1, int x2, int y2) {
    return max(abs(x1 - x2), abs(y1 - y2));
}

Game::Game(int worldSize, int civCount, int humanIndex, unsigned int seed) {
    srand(seed);
    if (civCount < MIN_CIVS || civCount > MAX_CIVS) throw invalid_argument("civilization count out of range");
    if (humanIndex < 0 || humanIndex >= civCount) throw invalid_argument("invalid civilization choice");

    world_ = new World(worldSize, seed);
    civCount_ = civCount;
    humanIndex_ = humanIndex;
    humanTurnStarted_ = false;
    logRead_ = 0;

    for (int i = 0; i < civCount_; i++) civs_[i] = new Civ(CIV_NAMES[i], START_GOLD);
    civs_[humanIndex_]->setHuman(true);
    placeCivs();

    manager_ = new TurnManager(civCount_, civs_, world_);
}

Game::~Game() {
    delete manager_;
    for (int i = 0; i < civCount_; i++) delete civs_[i];
    delete world_;
}

void Game::placeCivs() {
    int size = world_->size();
    double center = (size - 1) / 2.0;
    double radius = size * 0.33;
    int usedX[MAX_CIVS];
    int usedY[MAX_CIVS];

    for (int i = 0; i < civCount_; i++) {
        double angle = 2.0 * 3.14159265 * i / civCount_ - 3.14159265 / 2.0;
        int idealX = (int)floor(center + radius * cos(angle) + 0.5);
        int idealY = (int)floor(center + radius * sin(angle) + 0.5);
        int bestX = idealX;
        int bestY = idealY;
        bool found = false;

        for (int r = 0; r < size && !found; r++) {
            for (int dy = -r; dy <= r && !found; dy++) {
                for (int dx = -r; dx <= r && !found; dx++) {
                    int nx = idealX + dx;
                    int ny = idealY + dy;
                    if (!world_->inBounds(nx, ny)) continue;
                    char t = world_->at(nx, ny).type;
                    if (t != 'P' && t != 'F') continue;
                    bool tooClose = false;
                    for (int j = 0; j < i; j++) {
                        if (chebyshev(nx, ny, usedX[j], usedY[j]) < MIN_START_DISTANCE) tooClose = true;
                    }
                    if (tooClose) continue;
                    bestX = nx;
                    bestY = ny;
                    found = true;
                }
            }
        }

        usedX[i] = bestX;
        usedY[i] = bestY;
        civs_[i]->addCity(bestX, bestY)->update(*world_);
        civs_[i]->addUnit(createUnit(WARRIOR, bestX, bestY));
        civs_[i]->addUnit(createUnit(WORKER, bestX, bestY));
    }
}

void Game::advance() {
    while (!isOver()) {
        if (manager_->isHumanTurn()) {
            if (!humanTurnStarted_) {
                manager_->playTurn();
                humanTurnStarted_ = true;
            }
            break;
        }
        manager_->playTurn();
        collectEvents();
    }
    collectEvents();
}

void Game::endHumanTurn() {
    if (!humanTurnStarted_ || isOver()) return;
    humanTurnStarted_ = false;
    manager_->finishHumanTurn();
    collectEvents();
}

bool Game::findEnemyCity(int x, int y, int reach, Civ*& owner, int& cityIndex) const {
    for (int c = 0; c < civCount_; c++) {
        if (c == humanIndex_ || civs_[c]->isDefeated()) continue;
        for (int i = 0; i < civs_[c]->getCityCount(); i++) {
            City* city = civs_[c]->getCity(i);
            if (chebyshev(x, y, city->x(), city->y()) <= reach) {
                owner = civs_[c];
                cityIndex = i;
                return true;
            }
        }
    }
    return false;
}

string Game::moveHumanUnit(int unitIndex, int dx, int dy) {
    Civ* me = getHumanCiv();
    if (unitIndex < 0 || unitIndex >= me->getUnitCount()) return "You have no unit selected.";
    Unit* unit = me->getUnit(unitIndex);
    int nx = unit->x() + dx;
    int ny = unit->y() + dy;
    if (!world_->inBounds(nx, ny)) return "That is the edge of the map.";

    Civ* owner = NULL;
    int cityIndex = -1;
    if (findEnemyCity(nx, ny, 0, owner, cityIndex)) {
        return "That tile holds " + owner->getName() + "'s city. Use 'capture' with a warrior next to it.";
    }
    if (unit->hasMoved()) return "This unit already moved this turn.";
    me->stepUnit(unitIndex, dx, dy, *world_);
    return "";
}

string Game::foundHumanCity(int unitIndex) {
    Civ* me = getHumanCiv();
    if (unitIndex < 0 || unitIndex >= me->getUnitCount()) return "You have no unit selected.";
    Unit* unit = me->getUnit(unitIndex);
    if (unit->type() != SETTLER) return "Only a settler can found a city. Select one with 'u N'.";

    Civ* owner = NULL;
    int cityIndex = -1;
    if (findEnemyCity(unit->x(), unit->y(), 2, owner, cityIndex)) return "Too close to " + owner->getName() + "'s city.";
    if (!me->settleUnit(unitIndex)) return "Too close to one of your own cities (needs 3+ tiles).";
    collectEvents();
    return "City founded.";
}

string Game::captureWithHumanUnit(int unitIndex) {
    Civ* me = getHumanCiv();
    if (unitIndex < 0 || unitIndex >= me->getUnitCount()) return "You have no unit selected.";
    Unit* unit = me->getUnit(unitIndex);
    warrior* attacker = dynamic_cast<warrior*>(unit);
    if (attacker == NULL) return "Only warriors can attack or capture cities.";
    if (unit->hasMoved()) return "This warrior has already acted this turn.";

    Civ* owner = NULL;
    int cityIndex = -1;
    if (!findEnemyCity(unit->x(), unit->y(), 1, owner, cityIndex)) {
        return "No enemy city next to this warrior. Move adjacent to one first.";
    }

    City* city = owner->getCity(cityIndex);
    string where = "(" + to_string(city->x()) + "," + to_string(city->y()) + ")";
    string name = owner->getName();

    Unit* defenderUnit = owner->getDefenderAt(city->x(), city->y());
    if (defenderUnit != NULL) {
        warrior* defender = dynamic_cast<warrior*>(defenderUnit);
        bool won = attacker->combat(*defender);
        string message;
        if (won) {
            attacker->markMoved();
            int hp = attacker->getHealth();
            owner->removeUnit(defenderUnit);
            int left = owner->countWarriorsAt(city->x(), city->y());
            message = "Your warrior beat a defender of " + name + "'s city " + where + " (hp left " + to_string(hp) + ").";
            if (left > 0) message += " " + to_string(left) + " defender(s) remain.";
            else message += " The city is now undefended!";
        } else {
            me->removeUnit(unit);
            message = "Your warrior was killed by a defender of " + name + "'s city " + where + ".";
        }
        addMessage(message);
        return message;
    }

    Unit* leftover = owner->getUnitAt(city->x(), city->y());
    while (leftover != NULL) {
        owner->removeUnit(leftover);
        leftover = owner->getUnitAt(city->x(), city->y());
    }

    City* captured = owner->releaseCity(cityIndex);
    captured->setProduction(NO_UNIT);
    me->addCity(captured);
    attacker->w_move(captured->x(), captured->y());
    attacker->markMoved();

    string message = "Your warrior captured " + name + "'s city at " + where + "!";
    if (owner->isCapitalLost()) message += " Their capital has fallen.";
    addMessage(message);
    manager_->updateDefeats();
    collectEvents();
    return message;
}

void Game::collectEvents() {
    for (int i = 0; i < civCount_; i++) {
        const vector<string>& events = civs_[i]->getEvents();
        for (int e = 0; e < (int)events.size(); e++) addMessage(events[e]);
        civs_[i]->clearEvents();
    }
    const vector<string>& log = manager_->getLog();
    while (logRead_ < (int)log.size()) {
        addMessage(log[logRead_]);
        logRead_++;
    }
}

void Game::addMessage(string text) {
    messages_.push_back("R" + to_string(manager_->getRoundNumber()) + " " + text);
    if ((int)messages_.size() > MAX_MESSAGES) messages_.erase(messages_.begin());
}

bool Game::humanDefeated() const {
    return civs_[humanIndex_]->isDefeated();
}

bool Game::isOver() const {
    return manager_->isGameOver() || humanDefeated();
}

bool Game::humanWon() const {
    return manager_->isGameOver() && !humanDefeated();
}

bool Game::isHumanTurn() const {
    return manager_->isHumanTurn() && humanTurnStarted_;
}

const World& Game::getWorld() const { return *world_; }
int Game::getCivCount() const { return civCount_; }
Civ* Game::getCiv(int i) const { return civs_[i]; }
int Game::getHumanIndex() const { return humanIndex_; }
Civ* Game::getHumanCiv() const { return civs_[humanIndex_]; }
int Game::getRound() const { return manager_->getRoundNumber(); }
int Game::getCurrentPlayer() const { return manager_->getCurrentPlayer(); }
const vector<string>& Game::getMessages() const { return messages_; }

string Game::civName(int i) {
    if (i < 0 || i >= MAX_CIVS) return "";
    return CIV_NAMES[i];
}
