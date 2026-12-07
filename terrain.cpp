#include "terrain.h"
#include <stdexcept>

World::World(int size, unsigned int seed)
    : size_(validSize(size)), randomState_(seed) {
    initialiseTiles();
    connectNeighbours();
    generate();
}

int World::size() const {
    return size_;
}

bool World::inBounds(int x, int y) const {
    return x >= 0 && x < size_ && y >= 0 && y < size_;
}

const Tile& World::at(int x, int y) const {
    if (!inBounds(x, y)) throw std::out_of_range("tile outside the map");
    return tiles_[y][x];
}

Tile& World::at(int x, int y) {
    if (!inBounds(x, y)) throw std::out_of_range("tile outside the map");
    return tiles_[y][x];
}

int World::validSize(int requestedSize) const {
    if (requestedSize == 12 || requestedSize == 16 || requestedSize == 24) {
        return requestedSize;
    }
    return 12;
}

unsigned int World::nextRandom() {
    randomState_ = randomState_ * 1664525u + 1013904223u;
    return randomState_;
}

void World::initialiseTiles() {
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            Tile& tile = at(x, y);
            tile.x = x;
            tile.y = y;
            tile.type = 'P';
            tile.productivity = {1, 1};
            tile.ownerId = -1;
            for (int direction = 0; direction < 4; ++direction) {
                tile.neighbours[direction] = 0;
            }
        }
    }
}

void World::connectNeighbours() {
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            Tile& tile = at(x, y);
            for (int direction = 0; direction < 4; ++direction) {
                const int neighbourX = x + dx[direction];
                const int neighbourY = y + dy[direction];
                if (neighbourX >= 0 && neighbourX < size_ &&
                    neighbourY >= 0 && neighbourY < size_) {
                    tile.neighbours[direction] = &at(neighbourX, neighbourY);
                }
            }
        }
    }
}

void World::generate() {
    placeMountains();
    carveRiver(size_ / 3, 2, size_ / 2 - 2);
    carveRiver((2 * size_) / 3, size_ / 2 + 2, size_ - 3);
    placeForests();
    placeDeserts();
    calculateProductivity();
}

bool World::chance(int numerator, int denominator) {
    return static_cast<int>(nextRandom() % denominator) < numerator;
}

void World::placeMountains() {
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            if (chance(1, 8)) {
                at(x, y).type = 'M';
            }
        }
    }
}

// Two separately bounded, west-to-east paths guarantee at least two rivers.
void World::carveRiver(int startY, int minY, int maxY) {
    int y = startY;
    for (int x = 0; x < size_; ++x) {
        at(x, y).type = 'R';
        if (chance(1, 3)) {
            if (chance(1, 2) && y < maxY) {
                ++y;
            } else if (y > minY) {
                --y;
            }
        }
    }
}

void World::placeForests() {
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            Tile& tile = at(x, y);
            if (tile.type == 'P' && chance(1, 7)) {
                tile.type = 'F';
            }
        }
    }
}

void World::placeDeserts() {
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            Tile& tile = at(x, y);
            if (tile.type == 'P' && !hasNeighbour(tile, 'R') && chance(1, 9)) {
                tile.type = 'D';
            }
        }
    }
}

bool World::hasNeighbour(const Tile& tile, char type) const {
    for (int direction = 0; direction < 4; ++direction) {
        Tile* neighbour = tile.neighbours[direction];
        if (neighbour != 0 && neighbour->type == type) {
            return true;
        }
    }
    return false;
}

void World::calculateProductivity() {
    for (int y = 0; y < size_; ++y) {
        for (int x = 0; x < size_; ++x) {
            Tile& tile = at(x, y);
            const bool nextToMountain = hasNeighbour(tile, 'M');
            const bool nextToPlains = hasNeighbour(tile, 'P');
            const bool nextToRiver = hasNeighbour(tile, 'R');
            if (tile.type == 'M') {
                tile.productivity = {2, 0};
            } else if (tile.type == 'D') {
                tile.productivity = {0, 0};
            } else if (tile.type == 'R') {
                if (nextToMountain && nextToPlains) {
                    tile.productivity = {2, 2};
                } else if (nextToMountain) {
                    tile.productivity = {2, 0};
                } else {
                    tile.productivity = {0, 2};
                }
            } else if (tile.type == 'P') {
                tile.productivity = {1, nextToRiver ? 2 : 1};
            } else {
                tile.productivity = {nextToMountain ? 2 : 1, 1};
            }
        }
    }
}
