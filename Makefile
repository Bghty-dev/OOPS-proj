CXX = g++
CXXFLAGS = -std=c++11 -Wall
SRC = main.cpp display.cpp game.cpp terrain.cpp unit.cpp city.cpp civ.cpp TurnManager.cpp

civ: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o civ

clean:
	rm -f civ
