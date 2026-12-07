#include "display.h"
#include <cctype>
#include <ctime>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "game.h"
using namespace std;

static const int WORLD_SIZES[3] = { 12, 16, 24 };
static const int MAX_MAP = 24;
static const int MAX_MESSAGES_SHOWN = 6;

static int selUnit = 0;
static int selCity = 0;
static string hint;

struct Overlay {
    char symbol;
    int civ;
    bool selected;
};

static string paint(string text, int color, bool bold, bool reverse) {
    string codes = "38;5;" + to_string(color);
    if (bold) codes += ";1";
    if (reverse) codes += ";7";
    return "\033[" + codes + "m" + text + "\033[0m";
}

static int terrainColor(char t) {
    if (t == 'F') return 22;
    if (t == 'M') return 245;
    if (t == 'R') return 33;
    if (t == 'D') return 180;
    return 108;
}

static char terrainGlyph(char t) {
    if (t == 'F') return 'f';
    if (t == 'M') return '^';
    if (t == 'R') return '~';
    if (t == 'D') return ':';
    return '.';
}

static int civColor(int i) {
    if (i == 0) return 196;
    if (i == 1) return 201;
    if (i == 2) return 208;
    if (i == 3) return 51;
    if (i == 4) return 15;
    return 213;
}

static char unitSymbol(UnitType t) {
    if (t == SETTLER) return 's';
    if (t == WARRIOR) return 'w';
    return 'p';
}

static string cityTypeName(CityType t) {
    if (t == CAPITAL) return "Capital";
    if (t == MILITARY) return "Military";
    return "Economy";
}

static string signedNumber(int n) {
    if (n >= 0) return "+" + to_string(n);
    return to_string(n);
}

static string toLower(string s) {
    for (int i = 0; i < (int)s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

static bool readLine(string& line) {
    if (!getline(cin, line)) return false;
    return true;
}

static bool askNumber(string prompt, int low, int high, int& result) {
    while (true) {
        cout << prompt << " (" << low << "-" << high << "): ";
        string line;
        if (!readLine(line)) return false;
        istringstream in(line);
        int value;
        if (in >> value && value >= low && value <= high) {
            result = value;
            return true;
        }
        cout << "Please enter a number from " << low << " to " << high << "." << endl;
    }
}

static void clampSelection(Game* game) {
    Civ* me = game->getHumanCiv();
    if (selUnit >= me->getUnitCount() || selUnit < 0) selUnit = 0;
    if (selCity >= me->getCityCount() || selCity < 0) selCity = 0;
}

static vector<string> buildMapLines(Game* game) {
    const World& world = game->getWorld();
    int n = world.size();
    Overlay overlay[MAX_MAP][MAX_MAP];
    for (int y = 0; y < MAX_MAP; y++) {
        for (int x = 0; x < MAX_MAP; x++) {
            overlay[y][x].symbol = ' ';
            overlay[y][x].civ = -1;
            overlay[y][x].selected = false;
        }
    }

    for (int c = 0; c < game->getCivCount(); c++) {
        Civ* civ = game->getCiv(c);
        if (civ->isDefeated()) continue;
        for (int i = 0; i < civ->getUnitCount(); i++) {
            Unit* unit = civ->getUnit(i);
            if (overlay[unit->y()][unit->x()].symbol == ' ') {
                overlay[unit->y()][unit->x()].symbol = unitSymbol(unit->type());
                overlay[unit->y()][unit->x()].civ = c;
            }
        }
    }
    for (int c = 0; c < game->getCivCount(); c++) {
        Civ* civ = game->getCiv(c);
        if (civ->isDefeated()) continue;
        for (int i = 0; i < civ->getCityCount(); i++) {
            City* city = civ->getCity(i);
            overlay[city->y()][city->x()].symbol = '#';
            overlay[city->y()][city->x()].civ = c;
        }
    }

    Civ* me = game->getHumanCiv();
    if (!game->isOver() && selUnit < me->getUnitCount()) {
        Unit* unit = me->getUnit(selUnit);
        overlay[unit->y()][unit->x()].symbol = unitSymbol(unit->type());
        overlay[unit->y()][unit->x()].civ = game->getHumanIndex();
        overlay[unit->y()][unit->x()].selected = true;
    }

    vector<string> lines;
    string header = "   ";
    for (int x = 0; x < n; x++) {
        if (x < 10) header += " ";
        header += to_string(x);
    }
    lines.push_back(header);

    for (int y = 0; y < n; y++) {
        string row = (y < 10 ? " " : "") + to_string(y) + " ";
        for (int x = 0; x < n; x++) {
            char terrain = world.at(x, y).type;
            row += paint(string(1, terrainGlyph(terrain)), terrainColor(terrain), false, false);
            Overlay o = overlay[y][x];
            if (o.symbol == ' ') row += " ";
            else row += paint(string(1, o.symbol), civColor(o.civ), true, o.selected);
        }
        lines.push_back(row);
    }
    return lines;
}

static vector<string> buildInfoLines(Game* game) {
    Civ* me = game->getHumanCiv();
    vector<string> info;

    string turn = "waiting";
    if (game->isOver()) turn = "game over";
    else if (game->isHumanTurn()) turn = "YOUR TURN";
    info.push_back("Round " + to_string(game->getRound()) + "   " + paint(me->getName(), civColor(game->getHumanIndex()), true, false) + " (you)   " + turn);
    info.push_back("Gold " + to_string(me->getGold()) + "  (" + signedNumber(me->getIncome()) + " per turn)");
    info.push_back("");

    info.push_back("Cities:");
    if (me->getCityCount() == 0) info.push_back("  none - found one with a settler");
    for (int i = 0; i < me->getCityCount(); i++) {
        City* city = me->getCity(i);
        string line = string(i == selCity ? " >" : "  ") + to_string(i + 1) + " " + cityTypeName(city->type()) + " (" + to_string(city->x()) + "," + to_string(city->y()) + ") pop " + to_string(city->population()) + "  building " + unitName(city->producing());
        if (city->producing() != NO_UNIT) line += " " + to_string(city->stored()) + "/" + to_string(city->unitCost(city->producing()));
        info.push_back(line);
    }
    info.push_back("");

    info.push_back("Units:");
    if (me->getUnitCount() == 0) info.push_back("  none");
    for (int i = 0; i < me->getUnitCount(); i++) {
        Unit* unit = me->getUnit(i);
        string line = string(i == selUnit ? " >" : "  ") + to_string(i + 1) + " " + unitName(unit->type()) + " (" + to_string(unit->x()) + "," + to_string(unit->y()) + ")";
        warrior* fighter = dynamic_cast<warrior*>(unit);
        if (fighter != NULL) line += " hp " + to_string(fighter->getHealth()) + "/" + to_string(fighter->getMaxHealth());
        line += unit->hasMoved() ? " acted" : " ready";
        info.push_back(line);
    }
    info.push_back("");

    info.push_back("Players:");
    for (int i = 0; i < game->getCivCount(); i++) {
        Civ* civ = game->getCiv(i);
        string line = "  " + paint(civ->getName(), civColor(i), true, false) + "  cities " + to_string(civ->getCityCount()) + "  units " + to_string(civ->getUnitCount());
        if (i == game->getHumanIndex()) line += "  (you)";
        if (civ->isDefeated()) line += "  (defeated)";
        info.push_back(line);
        if (i != game->getHumanIndex() && !civ->isDefeated()) {
            string cities = "      cities:";
            for (int c = 0; c < civ->getCityCount(); c++) {
                City* city = civ->getCity(c);
                cities += " (" + to_string(city->x()) + "," + to_string(city->y()) + ")";
                cities += civ->countWarriorsAt(city->x(), city->y()) > 0 ? "G" : "o";
            }
            info.push_back(cities);
        }
    }
    info.push_back("");

    info.push_back("Events:");
    const vector<string>& messages = game->getMessages();
    int start = (int)messages.size() - MAX_MESSAGES_SHOWN;
    if (start < 0) start = 0;
    for (int i = start; i < (int)messages.size(); i++) info.push_back("  " + messages[i]);
    info.push_back("");

    info.push_back("Terrain: " + paint(".", terrainColor('P'), false, false) + " plains  " + paint("f", terrainColor('F'), false, false) + " forest  " + paint("^", terrainColor('M'), false, false) + " mountain  " + paint("~", terrainColor('R'), false, false) + " river  " + paint(":", terrainColor('D'), false, false) + " desert");
    info.push_back("Marks (civ colour): # city  s settler  w warrior  p worker");
    info.push_back("Rival cities: G = guarded by a warrior, o = open");
    info.push_back("Commands: u N | c N | n s e w ne nw se sw | found | capture | build WHAT | end | help | quit");
    return info;
}

static void draw(Game* game) {
    clampSelection(game);
    vector<string> mapLines = buildMapLines(game);
    vector<string> info = buildInfoLines(game);
    int mapWidth = 3 + 2 * game->getWorld().size();
    int total = (int)mapLines.size();
    if ((int)info.size() > total) total = (int)info.size();

    cout << "\033[2J\033[H";
    for (int i = 0; i < total; i++) {
        string left = (i < (int)mapLines.size()) ? mapLines[i] : string(mapWidth, ' ');
        string right = (i < (int)info.size()) ? info[i] : "";
        cout << left << "   " << right << "\n";
    }
    cout << "\n";
    if (hint != "") cout << paint(hint, 226, true, false) << "\n";
}

static void showHelp() {
    hint = "u N/next select unit | c N select city | n s e w ne nw se sw move 1 tile | found = settler founds city | capture = warrior attacks adjacent enemy city | build [N] settler/warrior/worker/idle | end | quit";
}

static bool parseDirection(string word, int& dx, int& dy) {
    dx = 0;
    dy = 0;
    if (word == "n") dy = -1;
    else if (word == "s") dy = 1;
    else if (word == "e") dx = 1;
    else if (word == "w") dx = -1;
    else if (word == "ne") { dx = 1; dy = -1; }
    else if (word == "nw") { dx = -1; dy = -1; }
    else if (word == "se") { dx = 1; dy = 1; }
    else if (word == "sw") { dx = -1; dy = 1; }
    else return false;
    return true;
}

static int parseIndex(string word, int count) {
    istringstream in(word);
    int value;
    if (!(in >> value)) return -1;
    if (value < 1 || value > count) return -1;
    return value - 1;
}

static bool parseUnitType(string word, UnitType& result) {
    string names[4] = { "settler", "warrior", "worker", "idle" };
    UnitType types[4] = { SETTLER, WARRIOR, WORKER, NO_UNIT };
    int matches = 0;
    int found = 0;
    if (word == "") return false;
    for (int i = 0; i < 4; i++) {
        if (names[i].compare(0, word.size(), word) == 0) {
            matches++;
            found = i;
        }
    }
    if (matches != 1) return false;
    result = types[found];
    return true;
}

static void handleCommand(Game* game, string line, bool& quit) {
    istringstream in(line);
    string command;
    string argument;
    string argument2;
    in >> command;
    in >> argument;
    in >> argument2;
    command = toLower(command);
    argument = toLower(argument);
    argument2 = toLower(argument2);
    Civ* me = game->getHumanCiv();
    hint = "";

    int dx = 0;
    int dy = 0;
    if (command == "") {
        hint = "Type a command (help lists them). Use 'end' to end your turn.";
    } else if (command == "quit" || command == "q") {
        quit = true;
    } else if (command == "help" || command == "h") {
        showHelp();
    } else if (command == "end") {
        game->endHumanTurn();
        game->advance();
    } else if (command == "u") {
        int index = parseIndex(argument, me->getUnitCount());
        if (index < 0) hint = "Usage: u N  (N is a unit number from the Units list)";
        else selUnit = index;
    } else if (command == "next") {
        if (me->getUnitCount() > 0) selUnit = (selUnit + 1) % me->getUnitCount();
    } else if (command == "c") {
        int index = parseIndex(argument, me->getCityCount());
        if (index < 0) hint = "Usage: c N  (N is a city number from the Cities list)";
        else selCity = index;
    } else if (parseDirection(command, dx, dy)) {
        hint = game->moveHumanUnit(selUnit, dx, dy);
    } else if (command == "found") {
        hint = game->foundHumanCity(selUnit);
    } else if (command == "capture" || command == "attack") {
        hint = game->captureWithHumanUnit(selUnit);
    } else if (command == "build") {
        UnitType type;
        int cityIndex = selCity;
        string what = argument;
        if (argument2 != "") {
            cityIndex = parseIndex(argument, me->getCityCount());
            what = argument2;
        }
        if (me->getCityCount() == 0) hint = "You have no cities.";
        else if (cityIndex < 0) hint = "Usage: build [N] settler | warrior | worker | idle";
        else if (!parseUnitType(what, type)) hint = "Usage: build [N] settler | warrior | worker | idle";
        else {
            selCity = cityIndex;
            me->getCity(cityIndex)->setProduction(type);
            hint = "City " + to_string(cityIndex + 1) + " will now build: " + unitName(type) + ".";
        }
    } else {
        hint = "Unknown command '" + command + "'. Type help.";
    }
}

static bool playGame(Game* game) {
    selUnit = 0;
    selCity = 0;
    hint = "Type help for the command list.";
    game->advance();

    bool quit = false;
    while (!quit && !game->isOver()) {
        draw(game);
        cout << "> ";
        string line;
        if (!readLine(line)) return false;
        handleCommand(game, line, quit);
    }
    if (quit) return false;

    hint = "";
    draw(game);
    if (game->humanWon()) cout << paint("VICTORY! You are the last civilization standing.", 46, true, false) << endl;
    else cout << paint("DEFEAT. Your civilization has fallen.", 196, true, false) << endl;
    return true;
}

void runDisplay() {
    while (true) {
        cout << "\033[2J\033[H";
        cout << "=== CIVILIZATION ===" << endl << endl;

        int sizeChoice;
        cout << "World size:" << endl;
        for (int i = 0; i < 3; i++) cout << "  " << i + 1 << ") " << WORLD_SIZES[i] << " x " << WORLD_SIZES[i] << endl;
        if (!askNumber("Choose", 1, 3, sizeChoice)) return;

        int civCount;
        if (!askNumber("Number of civilizations", Game::MIN_CIVS, Game::MAX_CIVS, civCount)) return;

        cout << "Play as:" << endl;
        for (int i = 0; i < civCount; i++) cout << "  " << i + 1 << ") " << paint(Game::civName(i), civColor(i), true, false) << endl;
        int humanChoice;
        if (!askNumber("Choose", 1, civCount, humanChoice)) return;

        Game* game = NULL;
        bool finished = false;
        try {
            game = new Game(WORLD_SIZES[sizeChoice - 1], civCount, humanChoice - 1, (unsigned int)time(NULL));
            finished = playGame(game);
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        delete game;
        if (!finished) return;

        cout << endl << "Play again? (y/n): ";
        string answer;
        if (!readLine(answer)) return;
        if (toLower(answer) != "y") return;
    }
}
