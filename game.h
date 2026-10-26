#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include "terrain.h"
#include "civ.h"
#include "TurnManager.h"
using namespace std;

class Game {
public:
    static const int MIN_CIVS = 2;
    static const int MAX_CIVS = 6;

    // Called by the display when the player presses Start.
    Game(int worldSize, int civCount, int humanIndex, unsigned int seed);
    ~Game();

    // Called by the display: plays AI turns until it is the human's turn or the game ends.
    void advance();
    // Called by the display when the human ends their turn.
    void endHumanTurn();
    // Called by the display after a human action, to pick up new events.
    void collectEvents();

    // Called by the display for the player's unit actions.
    // Each returns a message for the player ("" when nothing needs saying).
    string moveHumanUnit(int unitIndex, int dx, int dy);
    string foundHumanCity(int unitIndex);
    string captureWithHumanUnit(int unitIndex);

    bool isOver() const;
    bool humanWon() const;
    bool humanDefeated() const;
    bool isHumanTurn() const;

    // Read access for the display module.
    const World& getWorld() const;
    int getCivCount() const;
    Civ* getCiv(int i) const;
    int getHumanIndex() const;
    Civ* getHumanCiv() const;
    int getRound() const;
    int getCurrentPlayer() const;
    const vector<string>& getMessages() const;

    static string civName(int i);

private:
    World* world_;
    Civ* civs_[MAX_CIVS];
    int civCount_;
    int humanIndex_;
    TurnManager* manager_;
    bool humanTurnStarted_;
    int logRead_;
    vector<string> messages_;

    void placeCivs();
    void addMessage(string text);
    bool findEnemyCity(int x, int y, int reach, Civ*& owner, int& cityIndex) const;

    Game(const Game&);
    Game& operator=(const Game&);
};

#endif
