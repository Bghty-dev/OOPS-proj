
#ifndef TURNMANAGER_H
// Prevents this header file from being included multiple times
// during compilation, which could otherwise cause redefinition errors.

#define TURNMANAGER_H
// Defines the header guard named TURNMANAGER_H.
// This is a C++ preprocessor directive, not an OOP feature.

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

    // The following functions are private because they are internal
    // operations used by the TurnManager to coordinate a turn.
    // OOP CONCEPT: ENCAPSULATION — the implementation details are
    // hidden from other classes.

    void processWorkerActions();
    // Placeholder for coordinating worker actions during a turn.
    // Later, we will connect this function to the Worker interface
    // created by your teammate.

    void processUnitActions();
    // Placeholder for coordinating military and other unit actions.
    // Later, we will connect this function to the Unit interface.
    // The actual unit movement and combat rules belong to the Unit
    // or Combat system, not directly inside this function.

    void processResources();
    // Placeholder for coordinating economic updates.
    // Later, this will connect to the economy or city system to handle
    // income, production, and worker maintenance at the correct time.

    void checkDefeatConditions();
    // Placeholder for coordinating defeat checks.
    // Your game has two defeat conditions:
    // 1. Economic defeat due to bankruptcy.
    // 2. Military defeat when an enemy captures the capital.
    // The actual rules will be implemented through the appropriate
    // economy, combat, and civilization interfaces.

public:
    // OOP CONCEPT: ABSTRACTION — public functions provide the operations
    // that other parts of the game can request without accessing the
    // private variables directly.

    TurnManager(int numberOfPlayers);
    // Constructor: initializes the TurnManager when an object is created.
    // numberOfPlayers specifies how many players participate initially.
    // Example: TurnManager manager(3);
    // A later version will need to handle eliminated players safely.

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
};

#endif
// Ends the header guard.
// This is a preprocessor directive, not an OOP feature.