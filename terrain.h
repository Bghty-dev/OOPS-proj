#ifndef TERRAIN_H
#define TERRAIN_H

struct Productivity {
    int gold;
    int crop;
};

struct Tile {
    int x;
    int y;
    char type;
    Productivity productivity;
    int ownerId;
    Tile* neighbours[4]; // North, East, South, West; 0 at an edge.
};

class World {
public:
    explicit World(int size, unsigned int seed = 12345);

    int size() const;
    bool inBounds(int x, int y) const;
    const Tile& at(int x, int y) const;
    Tile& at(int x, int y);

private:
    static const int MAX_WORLD_SIZE = 24;
    int size_;
    unsigned int randomState_;
    Tile tiles_[MAX_WORLD_SIZE][MAX_WORLD_SIZE];

    int validSize(int requestedSize) const;
    unsigned int nextRandom();
    void initialiseTiles();
    void connectNeighbours();
    void generate();
    bool chance(int numerator, int denominator);
    void placeMountains();
    void carveRiver(int startY, int minY, int maxY);
    void placeForests();
    void placeDeserts();
    bool hasNeighbour(const Tile& tile, char type) const;
    void calculateProductivity();
};

#endif
