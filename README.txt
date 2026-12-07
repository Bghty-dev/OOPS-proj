
To compile:

g++ main.cpp display.cpp game.cpp terrain.cpp unit.cpp city.cpp civ.cpp TurnManager.cpp -o civ


Project by:

CS25B1015 - Tanuj
CS25I1029 - Nikhil M
CS25I1033 - Aagash Vignesh S
CS25I1056 - Om Chouhan


Tutorial:

At the start of the game, you will be prmpted with world size, civ count and which civ you would like to play as
On the left, the whole map will be displayed with units and cities belonging to each civ being colored appropriately
On the right you will be able to see which city and which unit is currently selected

Every turn you will be given the option to command what your cities produce, and where your units move

Cities can produce units - warriors, settlers or workers
Warriors are military units that can attack other units or capture unguarded cities
Settlers can found a new city when far away from any other City

Game ends when all opposing civs are destroyed



The program is divided into the following modules:
- terrain.h
- civ.h
- city.h
- unit.h
- TurnManager.h
- game.h
- display.h

most modules were made independently of each other, and were joined together through linking functions for any data that 
needed to be passed between modules, a case of abstraction and modularization


The public functions and concepts in each module are as follow:

terrain.h:
    generates and stores the map
    public functions: World, size, inBounds, at
    concepts: encapsulation (grid and generation steps are private), function overloading,
    composition (World has Tiles)


civ.h:
    one civilization - owns its gold, cities and units and decides what they do each turn
    public functions: addCity, addUnit, startTurn, moveUnits, runEconomy, stepUnit, settleUnit, setProductionChooser,
    setHuman, isHuman, removeUnit, releaseCity, getUnitAt, getDefenderAt, countWarriorsAt, countUnits, isBankrupt,
    isCapitalLost, isDefeated, setDefeated, getName, getGold, getIncome, getCityCount, getCity, getUnitCount,
    getUnit, getEvents, clearEvents, defaultProduction
    concepts: composition (owns cities and units), function overloading (addCity, moveUnits),
    function pointer (swappable production chooser), polymorphism (calls move/update without knowing the type)


city.h:
    population, production, gold and upkeep of one city
    public functions: update, produce, setProduction, unitCost, goldMultiplier, maintenance, distanceTo, type,
    x, y, population, productionPerTurn, goldYield, stored, producing, makeCity
    classes: City (abstract), CapitalCity, MilitaryCity, EconomyCity
    concepts: inheritance and polymorphism (virtual unitCost and goldMultiplier overridden per city type),
    function overloading (maintenance, distanceTo), factory function (makeCity)


unit.h:
    handles everything for the units - controls warriors, workers and settlers
    implements encapsulation by being responsible for all unit actions with wrapper functions to let TurnManager call needed functions
    public functions: move, step, wantsToSettle, type, maintenance, x, y, hasMoved, markMoved, resetMove,
    combat, w_move, getHealth, getMaxHealth, createUnit, unitBaseCost, unitName
    classes: coor, Unit (abstract), settler, warrior, pop (the worker)
    concepts: inheritance (all units inherit from a unit base class), composition (units store their coordinates) and polymorphism 
    (virtual functions overridden by each unit type), operator overloading(coor assignment), factory function (createUnit), encapsulation


TurnManager.h:
    decides whose turn it is and the order of phases in a turn
    public functions: TurnManager, startTurn, playTurn, finishHumanTurn, endTurn, nextPlayer, updateDefeats,
    isHumanTurn, getCurrentPlayer, getRoundNumber, getActivePlayers, isGameOver, getWinner, getLog
    concepts: encapsulation (phase functions are private), abstraction (callers only use playTurn),
    function overloading (two constructors)

TurnManager.cpp:(described in dept as it is the main function)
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

**Note: The worker, unit, resource, and defeat-checking functions are currently placeholders for future integration. Inheritance, runtime polymorphism, and composition have not yet been implemented in this prototype.**

game.h:
    creates the game from the player's choices, runs the AI turns, and is the only module the display talks to
    public functions: Game, advance, endHumanTurn, collectEvents, moveHumanUnit, foundHumanCity,
    captureWithHumanUnit, isOver, humanWon, humanDefeated, isHumanTurn, getWorld, getCivCount, getCiv,
    getHumanIndex, getHumanCiv, getRound, getCurrentPlayer, getMessages, civName
    concepts: composition (owns World, Civs and TurnManager)
    static members


display.h:
    use to print the final output in the console, uses colored text using ANSI escape sequences
    implements abstraction as display does not know how the data is aquired, it just displays it
    public function: runDisplay
