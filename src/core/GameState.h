#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <vector>
#include "Types.h"
#include "../queue/ActionQueue.h"
#include "../linked_list/BlockChain.h"

struct GameState {
    Point playerPos;
    // We can store dynamic objects here. Static walls might not need to be in every stack frame, 
    // but for simplicity/innovation in "fully destructible/changing" worlds, we keep the grid here?
    // For now, let's keep the grid separate (static level) and state only tracks dynamic entities
    // to save memory, OR keep it simple and copy the small grid.
    // Let's store the whole grid for maximum "Time Loop" consistency (e.g. if a wall breaks).
    std::vector<std::vector<int>> grid; 
    
    // Ghost Logic (Stack mechanic)
    bool ghostActive;
    Point ghostPos; 
    
    // Queue Logic (FIFO)
    std::vector<KeyData> availableKeys;      // Keys in the level
    ActionQueue<int> collectedKeys;          // Queue of collected key colors (FIFO order)
    std::vector<Point> keySlots;             // Positions where keys must be used
    std::vector<int> keySlotColors;          // Required colors for each slot
    int currentKeySlotIndex;                 // Which slot to unlock next (FIFO enforcement)
    
    // Linked List Logic
    BlockChain chain;                        // The chain of blocks
    bool chainPuzzleActive;                  // Whether chain puzzle is in this level
    int chainHeadIndex;                      // Index of chain head (-1 if none) - maybe unused if BlockChain manages it?
                                             // We might still need to know "which block is head" if the level defines it by ID.
};

#endif // GAMESTATE_H
