# DSA Project 1: Stack, Queue, and Linked List Game

## 1. Project Overview
This project is a 2D puzzle game built using C++ and wxWidgets. It gamifies core Data Structures and Algorithms (DSA) concepts, forcing the player to understand **Stacks**, **Queues**, and **Linked Lists** to solve puzzles.

*   **Stack (LIFO)**: Used for the "Time Rewind" mechanic. Every move is pushed onto a stack. Pressing `Z` pops the state, reversing time.
*   **Queue (FIFO)**: Used for Key/Lock mechanics. Keys collected are added to a queue. Locks must be opened in the exact order keys were collected.
*   **Linked List**: Used for "Chain Puzzles". Blocks are connected in a sequence. The player must traverse them from Head to Tail to activate the exit.

---

## 2. File Structure
The project is organized into modular directories based on functionality and data structures.

```text
stack-project/
├── levels/                 # Level design files (.txt)
│   ├── level1.txt          # Basic Movement
│   ├── level2.txt          # Stack/Rewind Intro
│   ├── level3.txt          # Queue Intro
│   └── level4.txt          # Linked List Intro
├── src/
│   ├── core/               # Core game logic
│   │   ├── GameEngine.cpp  # Main game loop, rendering, and input handling
│   │   ├── GameEngine.h    # Header for GameEngine class
│   │   ├── GameState.h     # Struct defining the state of the world (grid, player, DS)
│   │   ├── LevelGenerator.cpp # Procedural generation for Infinite Mode
│   │   ├── LevelGenerator.h   # Header for LevelGenerator
│   │   ├── LevelLoader.cpp # File parser for .txt levels
│   │   ├── LevelLoader.h   # Header for LevelLoader
│   │   └── Types.h         # Common types (Point, KeyData, etc.)
│   ├── stack/              # Stack implementation
│   │   └── TimeStack.h     # Wrapper around std::vector for LIFO operations
│   ├── queue/              # Queue implementation
│   │   └── ActionQueue.h   # Wrapper around std::deque for FIFO operations
│   ├── linked_list/        # Linked List implementation
│   │   ├── BlockChain.h    # Doubly Linked List manager
│   │   └── ChainBlock.h    # Node structure for the list
│   └── main.cpp            # Entry point (wxWidgets App)
├── CMakeLists.txt          # Build configuration
└── PROJECT_DOCUMENTATION.md # This file
```

---

## 3. Concepts & Implementation

### A. Stack (Time Rewind)
*   **Concept**: Last-In, First-Out (LIFO). The last state saved is the first one restored.
*   **File**: [TimeStack.h](src/stack/TimeStack.h)
*   **Usage**:
    *   Every time the player moves, `GameEngine::PushState()` calls `m_timeStack.Push(m_currentState)`.
    *   When `Z` is pressed, `GameEngine::PopState()` calls `m_timeStack.Pop()` to retrieve the previous state.
*   **Key Functions**:
    ```cpp
    void Push(const GameState& state); // Saves current world
    GameState Pop();                   // Restores previous world
    GameState Peek();                  // Looks at last state without restoring
    ```

### B. Queue (Key Collection)
*   **Concept**: First-In, First-Out (FIFO). The first key collected is the *only* one you can use first.
*   **File**: [ActionQueue.h](src/queue/ActionQueue.h)
*   **Usage**:
    *   When a player touches a key, it is added to `m_currentState.collectedKeys.Enqueue(color)`.
    *   When touching a lock, the game checks `m_currentState.collectedKeys.Front()`.
    *   If the lock matches the front key, `m_currentState.collectedKeys.Dequeue()` is called.
*   **Key Functions**:
    ```cpp
    void Enqueue(const T& item); // Adds item to back
    T Dequeue();                 // Removes item from front
    T Front();                   // Returns front item
    ```

### C. Linked List (Chain Puzzle)
*   **Concept**: Sequential access. You cannot access a node unless you traverse to it from the previous node.
*   **File**: [BlockChain.h](src/linked_list/BlockChain.h)
*   **Usage**:
    *   The level contains `ChainBlock` objects linked together.
    *   The player must step on the **Head** block first.
    *   Stepping on a block checks if its `prev` block is already activated.
    *   The goal only opens when `m_currentState.chain.IsFullyActivated()` returns true.
*   **Key Functions**:
    ```cpp
    void Append(ChainBlock* block); // Adds a node to the list
    bool IsFullyActivated();        // Checks if all nodes are active
    ChainBlock* GetHead();          // Returns the start of the list
    ```

### D. Game Loop & Rendering
*   **File**: [GameEngine.cpp](src/core/GameEngine.cpp)
*   **Concept**: Event-driven programming using wxWidgets.
*   **Flow**:
    1.  `InitGame()`: Sets up the window and loads the first level.
    2.  `OnTimer()`: Triggers every ~16ms to update animations and check logic.
    3.  `OnPaint()`: Clears the screen and draws the grid, player, and UI.
    4.  `OnKeyDown()`: Handles arrow keys for movement and `Z`/`R` for stack controls.

### E. Level System
*   **File**: [LevelLoader.cpp](src/core/LevelLoader.cpp)
*   **Format**: ASCII text files.
    *   `#`: Wall
    *   `.`: Floor
    *   `P`: Player Start
    *   `G`: Goal
    *   `K`: Key
    *   `L`: Lock
    *   `C`: Chain Block
*   **Infinite Mode**: [LevelGenerator.cpp](src/core/LevelGenerator.cpp) uses procedural generation algorithms (Maze Carving) to create endless random levels containing all three data structure puzzles.

---

## 4. How to Use Functions

### Adding a New Level
1.  Create a `.txt` file in `levels/`.
2.  Draw the map using the legend above.
3.  Add the filename to the `m_levels` vector in `GameEngine::InitGame`.

### Using the Data Structures
If you want to add a new mechanic (e.g., a teleport history), you can easily use the existing headers:

```cpp
#include "../stack/TimeStack.h"

// In your class:
TimeStack teleportHistory;

// When teleporting:
teleportHistory.Push(currentState);

// To go back:
GameState previousLoc = teleportHistory.Pop();
```

### Modifying Game Rules
*   **Win Condition**: Edit `GameEngine::OnKeyDown` inside the movement logic.
*   **Rendering**: Edit `GameEngine::Render` to change how blocks/player look.
*   **Input**: Edit `GameEngine::OnKeyDown` to add new keys (e.g., `SPACE` for a jump).
