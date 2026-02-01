#ifndef CHAINBLOCK_H
#define CHAINBLOCK_H

#include "../core/Types.h"
#include <wx/colour.h>

// Node structure for Linked List
// Represents a single block in a chain
struct ChainBlock {
    Point position;           // Grid position
    wxColour color;          // Visual color
    int id;                  // Unique identifier
    bool activated;          // Whether this block has been activated
    
    ChainBlock* next;        // Pointer to next block in chain
    ChainBlock* prev;        // Pointer to previous block in chain
    
    // Constructor
    ChainBlock(Point pos, wxColour col, int blockId) 
        : position(pos), color(col), id(blockId), activated(false), next(nullptr), prev(nullptr) {}
    
    // Copy constructor
    ChainBlock(const ChainBlock& other) 
        : position(other.position), color(other.color), id(other.id), 
          activated(other.activated), next(nullptr), prev(nullptr) {}
};

#endif // CHAINBLOCK_H
