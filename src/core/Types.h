#ifndef TYPES_H
#define TYPES_H

struct Point {
    int x, y;
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};

enum TileType {
    TILE_EMPTY = 0,
    TILE_WALL = 1,
    TILE_PLAYER = 2,
    TILE_GOAL = 3,
    TILE_PLATE = 4,
    TILE_PLATE_ACTIVE = 5,
    TILE_DOOR_CLOSED = 6,
    TILE_DOOR_OPEN = 7,
    TILE_GHOST = 8,
    // Queue mechanics
    TILE_KEY = 9,           // Collectible key (enqueue)
    TILE_KEY_SLOT = 10,     // Key slot (dequeue)
    // Linked List mechanics
    TILE_CHAIN_BLOCK = 11,  // Chain block node
    TILE_CHAIN_HEAD = 12,   // Chain head marker
    TILE_CHAIN_TAIL = 13    // Chain tail marker
};

struct KeyData {
    Point position;
    int colorId;  // 0=Red, 1=Blue, 2=Green, 3=Yellow
    bool collected;
    
    KeyData() : position({-1, -1}), colorId(0), collected(false) {}
    KeyData(Point pos, int color) : position(pos), colorId(color), collected(false) {}
};

#endif // TYPES_H
