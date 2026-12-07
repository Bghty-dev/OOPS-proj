/*
1. TurnManager(int numberOfPlayers) — Constructor

Initializes the number of players, current player index, and round number.

Concept: Constructor — initializes an object when it is created.

2. startTurn()

Displays the current round number and player information at the beginning of a turn.

Concept: Encapsulation — accesses the object's internal state through a member function.

3. playTurn()

Coordinates turn execution by calling worker actions, unit actions, resource processing, and defeat-condition checks.

Concept: Abstraction — provides a single function to coordinate the turn-processing sequence.

4. processWorkerActions()

Acts as a placeholder for integrating worker-related operations.

Concept: Encapsulation — keeps internal helper functions private.

5. processUnitActions()

Acts as a placeholder for integrating unit actions and movement.

Concept: Encapsulation — hides internal coordination details from external code.

6. processResources()

Acts as a placeholder for integrating resource updates and maintenance costs.

Concept: Modularity — separates resource processing from turn management.

7. checkDefeatConditions()

Acts as a placeholder for checking defeat conditions, such as bankruptcy or enemy capture of the capital.

Concept: Modularity — separates defeat-condition checking from turn progression.

8. endTurn()

Ends the current player's turn and calls nextPlayer() to advance the game.

Concept: Abstraction — provides a single operation for handling turn completion.

9. nextPlayer()

Advances the current player index. When all players have completed their turns, it resets the index and increments the round number.

Concept: Encapsulation — manages turn progression through the class's member functions.

10. getCurrentPlayer() const

Returns the index of the current player without modifying the object's state.

Concept: Encapsulation and const-correctness.

11. getRoundNumber() const

Returns the current round number without modifying the object's state.

Concept: Encapsulation and const-correctness.

OOP Concepts and Design Principles

Encapsulation: Internal turn-management data is stored in private data members, and public member functions provide controlled access.

Abstraction: Functions such as playTurn() and endTurn() provide a simple interface for coordinating turn management.

Modularity: Worker actions, unit actions, resource processing, and defeat-condition checks are separated into individual functions.

Constructors: The constructor initializes the object's state when a TurnManager object is created.

Const-correctness: Getter functions use const to indicate that they do not modify the object's state.

Note: The worker, unit, resource, and defeat-checking functions are currently placeholders for future integration. Inheritance, runtime polymorphism, and composition have not yet been implemented in this prototype.
*/

#ifndef TURNMANAGER_H
// Prevents this header file from being included multiple times
// during compilation, which could otherwise cause redefinition errors.

#define TURNMANAGER_H
// Defines the header guard named TURNMANAGER_H.
// This is a C++ preprocessor directive, not an OOP feature.

#include "civ.h"
#include "terrain.h"
#include <string>
#include <vector>

class TurnManager
// Defines a class named TurnManager.
// OOP CONCEPT: ABSTRACTION — this class groups the data and operations
// required to manage turns behind a single interface.
{
private:
    // OOP CONCEPT: ENCAPSULATION — private members cannot be accessed
    // directly by unrelated classes or functions.

    int currentPlayerIndex;
    // Stores the index of the player whose turn is currently active.
    // Example: 0 = first player, 1 = second player, 2 = third player.
    // This is ordinary data storage, protected by encapsulation.

    int totalPlayers;
    // Stores the total number of players participating in the game.
    // Example: if there are India, Rome, and Egypt, this value is 3.
    // We use this value to determine when the player sequence finishes.

    int roundNumber;
    // Stores the current round number.
    // The game starts at round 1 and advances after all active players
    // have completed their turns.
    // Keeping it private protects the turn manager's internal state.

    Civ** civs;
    // The civilizations taking turns, indexed by player number.
    // NULL when the manager is created without any civilizations.

    World* world;
    // The map that the units and cities act on.

    vector<string> log;
    // Important events (such as defeats) for the display to show.

    void addLog(string line);

    // The following functions are private because they are internal
    // operations used by the TurnManager to coordinate a turn.
    // OOP CONCEPT: ENCAPSULATION — the implementation details are
    // hidden from other classes.

    void processWorkerActions();
    // Moves the current civilization's workers through Civ::moveUnits.

    void processUnitActions();
    // Moves the current civilization's settlers and warriors.
    // Settlers that settle found new cities through the Civ.

    void processResources();
    // Runs the current civilization's economy through Civ::runEconomy:
    // city growth, production, unit upkeep and gold.

    void checkDefeatConditions();
    // Marks a civilization as defeated when it goes bankrupt or when
    // its capital has been captured.

public:
    // OOP CONCEPT: ABSTRACTION — public functions provide the operations
    // that other parts of the game can request without accessing the
    // private variables directly.

    TurnManager(int numberOfPlayers);
    // Constructor: initializes the TurnManager when an object is created.
    // numberOfPlayers specifies how many players participate initially.
    // Example: TurnManager manager(3);

    TurnManager(int numberOfPlayers, Civ* civList[], World* theWorld);
    // Overloaded constructor: also connects the civilizations and the map.
    // Example: TurnManager manager(3, civs, &world);

    void startTurn();
    // Declares the function that announces or initializes the current
    // player's turn. Its implementation will be in TurnManager.cpp.

    void playTurn();
    // Declares the function that coordinates the current turn.
    // Initially, it will call placeholder functions.
    // Later, the human interface or AI system will control which actions
    // are actually performed during the turn.

    void endTurn();
    // Declares the function that finishes the current player's turn.
    // The implementation will eventually coordinate any required
    // end-of-turn processing.

    void nextPlayer();
    // Declares the function that selects the next eligible player.
    // It will also advance the round when the player sequence finishes.

    int getCurrentPlayer() const;
    // Getter function that returns the current player's index.
    // OOP CONCEPT: ENCAPSULATION — external code reads private state
    // through a public function rather than accessing the variable.
    // const promises that this function will not modify the object.

    int getRoundNumber() const;
    // Getter function that returns the current round number.
    // OOP CONCEPT: ENCAPSULATION — provides controlled read access.
    // const indicates that this function does not modify the object.

    int getActivePlayers() const;
    // Returns how many civilizations have not been defeated.

    void updateDefeats();
    // Called by the game module right after a capture so that a fallen
    // capital is noticed immediately.

    bool isHumanTurn() const;
    // True when the current player is controlled by a human.
    // playTurn() then only starts the turn and waits for the player.

    void finishHumanTurn();
    // Called by the display when the human ends their turn:
    // runs the economy, checks defeat, and moves on to the next player.

    const vector<string>& getLog() const;

    bool isGameOver() const;
    // True when at most one civilization is still active.

    int getWinner() const;
    // Returns the index of the last active civilization, or -1.
};

#endif
// Ends the header guard.
// This is a preprocessor directive, not an OOP feature.