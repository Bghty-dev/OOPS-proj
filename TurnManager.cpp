
#include <iostream>
// Includes the standard input/output library.
// We need this for cout and endl when displaying messages.
// This is a standard C++ library feature, not an OOP concept.

#include "TurnManager.h"
// Includes our own header file.
// This gives this file access to the TurnManager class declaration
// and ensures that the definitions match the declared functions.

using namespace std;
// Allows us to write cout and endl instead of std::cout and std::endl.
// This is a C++ namespace feature, not an OOP concept.

// ------------------------------------------------------------
// CONSTRUCTOR
// ------------------------------------------------------------

TurnManager::TurnManager(int numberOfPlayers)
// Defines the constructor declared in TurnManager.h.
// TurnManager:: tells the compiler that this constructor belongs
// to the TurnManager class.
// OOP CONCEPT: CLASS AND OBJECT INITIALIZATION.

{
    currentPlayerIndex = 0;
    // The first player is stored at index 0.
    // This assumes that players are numbered starting from zero.
    // Ordinary C++ assignment; not an OOP feature by itself.

    totalPlayers = numberOfPlayers;
    // Stores the number of players supplied when the object is created.
    // Example: TurnManager manager(3) sets totalPlayers to 3.
    // Encapsulation keeps this variable private to the class.

    roundNumber = 1;
    // Initializes the game at round 1.
    // Every new TurnManager object starts with its own round counter.
    // This is object initialization, not inheritance or polymorphism.

    civs = NULL;
    world = NULL;
}

TurnManager::TurnManager(int numberOfPlayers, Civ* civList[], World* theWorld)
// Overloaded constructor that connects the civilizations and the map.
// OOP CONCEPT: FUNCTION OVERLOADING.

{
    currentPlayerIndex = 0;
    totalPlayers = numberOfPlayers;
    roundNumber = 1;
    civs = civList;
    world = theWorld;
}

// ------------------------------------------------------------
// START THE CURRENT PLAYER'S TURN
// ------------------------------------------------------------

void TurnManager::startTurn()
// Resets the movement of the current civilization's units.

{
    if (civs != NULL) civs[currentPlayerIndex]->startTurn();
}

// ------------------------------------------------------------
// WORKER ACTIONS — PLACEHOLDER
// ------------------------------------------------------------

void TurnManager::processWorkerActions()
// Moves the current civilization's workers.

{
    if (civs == NULL || world == NULL) return;
    civs[currentPlayerIndex]->moveUnits(*world, WORKER);
}

// ------------------------------------------------------------
// UNIT ACTIONS — PLACEHOLDER
// ------------------------------------------------------------

void TurnManager::processUnitActions()
// Moves the current civilization's settlers and warriors.

{
    if (civs == NULL || world == NULL) return;
    civs[currentPlayerIndex]->moveUnits(*world, SETTLER);
    civs[currentPlayerIndex]->moveUnits(*world, WARRIOR);
}

// ------------------------------------------------------------
// RESOURCE PROCESSING — PLACEHOLDER
// ------------------------------------------------------------

void TurnManager::processResources()
// Runs the current civilization's economy: production, upkeep and gold.

{
    if (civs == NULL || world == NULL) return;
    civs[currentPlayerIndex]->runEconomy(*world);
}

// ------------------------------------------------------------
// DEFEAT CHECKING — PLACEHOLDER
// ------------------------------------------------------------

void TurnManager::checkDefeatConditions()
// Checks economic defeat (bankruptcy) and military defeat (capital captured).

{
    if (civs == NULL) return;

    for (int i = 0; i < totalPlayers; i++)
    {
        if (civs[i]->isDefeated()) continue;

        if (civs[i]->isBankrupt())
        {
            civs[i]->setDefeated();
            addLog(civs[i]->getName() + " is defeated by bankruptcy!");
            continue;
        }

        if (civs[i]->isCapitalLost())
        {
            civs[i]->setDefeated();
            addLog(civs[i]->getName() + " is defeated: capital captured!");
        }
    }
}

// ------------------------------------------------------------
// COORDINATE THE CURRENT TURN
// ------------------------------------------------------------

void TurnManager::playTurn()
// Defines the function that coordinates a turn.
// This function calls the operations in the order currently chosen
// for the prototype.
// OOP CONCEPT: ABSTRACTION — callers can request playTurn() without
// needing to know every internal operation it coordinates.

{
    startTurn();
    // Starts the current player's turn.
    // This calls another member function of the same object.

    if (isHumanTurn()) return;
    // A human player acts through the display; finishHumanTurn() completes the turn.

    processWorkerActions();
    // Calls the worker-action placeholder.
    // Currently, no worker actions are performed.

    processUnitActions();
    // Calls the unit-action placeholder.
    // Currently, no unit actions are performed.

    processResources();
    // Calls the resource-processing placeholder.
    // Currently, no resources are produced or spent.

    checkDefeatConditions();
    // Calls the defeat-checking placeholder.
    // Currently, bankruptcy and capital capture are not checked.

    endTurn();
    // Ends the current player's turn and advances the player index.
    // IMPORTANT: This automatic sequence is temporary.
    // In the real game, a human must be able to choose actions
    // and explicitly end their turn. AI turns will need separate
    // decision-making logic.
}

// ------------------------------------------------------------
// END THE CURRENT PLAYER'S TURN
// ------------------------------------------------------------

void TurnManager::endTurn()
// Defines the function that finishes the current player's turn.
// The current player is still the same player when this function
// begins executing.

{
    nextPlayer();
    // Calls the member function that selects the next player.
    // The nextPlayer function is responsible for handling the
    // transition between players and rounds.
}

// ------------------------------------------------------------
// SWITCH TO THE NEXT PLAYER
// ------------------------------------------------------------

void TurnManager::nextPlayer()
// Defines the function that advances the current player index.
// It also checks whether the current round has finished.
// Defeated civilizations are skipped.

{
    int attempts = 0;
    do
    {
        currentPlayerIndex++;
        // Moves to the next index.
        // Example: index 0 becomes index 1.

        if (currentPlayerIndex >= totalPlayers)
        // Checks whether the index has moved past the last player.
        // With three players, valid indices are 0, 1, and 2.

        {
            currentPlayerIndex = 0;
            // Resets the index to 0 when the player sequence finishes.
            // The first player will be next when the new round begins.

            roundNumber++;
            // Increments the round number.
            // Example: round 1 becomes round 2.

        }

        attempts++;
    } while (civs != NULL && civs[currentPlayerIndex]->isDefeated() && attempts < totalPlayers);
}

// ------------------------------------------------------------
// GET THE CURRENT PLAYER INDEX
// ------------------------------------------------------------

int TurnManager::getCurrentPlayer() const
// Defines a getter that returns the current player index.
// const guarantees that this member function will not modify
// the TurnManager object's member variables.

{
    return currentPlayerIndex;
    // Returns the value stored in the private variable.
    // OOP CONCEPT: ENCAPSULATION — other classes can read the
    // current player index without directly accessing the variable.
}

// ------------------------------------------------------------
// GET THE CURRENT ROUND NUMBER
// ------------------------------------------------------------

int TurnManager::getRoundNumber() const
// Defines a getter that returns the current round number.
// The const qualifier guarantees that this function does not
// modify the object's state.

{
    return roundNumber;
    // Returns the private roundNumber variable.
    // OOP CONCEPT: ENCAPSULATION — controlled access to private data.
}

// ------------------------------------------------------------
// ACTIVE PLAYERS, GAME OVER AND WINNER
// ------------------------------------------------------------

int TurnManager::getActivePlayers() const
// Counts the civilizations that have not been defeated.

{
    if (civs == NULL) return totalPlayers;
    int count = 0;
    for (int i = 0; i < totalPlayers; i++)
    {
        if (!civs[i]->isDefeated()) count++;
    }
    return count;
}

bool TurnManager::isGameOver() const
// The game ends when at most one civilization remains.

{
    return totalPlayers > 1 && getActivePlayers() <= 1;
}

int TurnManager::getWinner() const
// Returns the index of the last active civilization, or -1 if there is none.

{
    if (civs == NULL) return -1;
    for (int i = 0; i < totalPlayers; i++)
    {
        if (!civs[i]->isDefeated()) return i;
    }
    return -1;
}

// ------------------------------------------------------------
// HUMAN TURNS AND LOG
// ------------------------------------------------------------

bool TurnManager::isHumanTurn() const
{
    return civs != NULL && civs[currentPlayerIndex]->isHuman();
}

void TurnManager::updateDefeats()
{
    checkDefeatConditions();
}

void TurnManager::finishHumanTurn()
{
    processResources();
    checkDefeatConditions();
    endTurn();
}

void TurnManager::addLog(string line)
{
    log.push_back(line);
}

const vector<string>& TurnManager::getLog() const
{
    return log;
}
