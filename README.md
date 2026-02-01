# Data Structure Adventure - Enhanced Game with Queue & Linked List

A **comprehensive** GUI-based educational game implemented in C++ using wxWidgets that demonstrates **THREE fundamental data structures** through engaging puzzle mechanics:
- 🔄 **Stack (LIFO)** - Time rewind with ghost replay
- 📋 **Queue (FIFO)** - Ordered key collection and usage
- 🔗 **Linked List** - Chain block sequences

## 🎮 **Game Overview**

**Data Structure Adventure** transforms abstract computer science concepts into fun, interactive puzzles. Each data structure has its own unique, relatable game mechanic that makes learning intuitive and memorable!

## 🎯 **Three Data Structures, Three Mechanics**

### 1️⃣ **Stack (LIFO - Last In, First Out)**
**Mechanic: Time Rewind with Ghost Replay**
- Press **R** to rewind time
- Your past actions are replayed by a **ghost**
- Ghost can hold pressure plates to open doors
- **Real-world analogy**: Undo button, browser back button, function call stack

**Key Concepts**:
- ✅ Last In, First Out principle
- ✅ Push/Pop operations
- ✅ Top-only access
- ✅ State management

### 2️⃣ **Queue (FIFO - First In, First Out)**
**Mechanic: Ordered Key Collection**
- Collect colored **keys** (diamond shapes)
- Keys are **enqueued** in order collected
- Must use keys at **locks** in **SAME order** (FIFO enforcement)
- Wrong order = puzzle fails!
- **Real-world analogy**: Line at coffee shop, print queue, task scheduler

**Key Concepts**:
- ✅ First In, First Out principle
- ✅ Enqueue/Dequeue operations
- ✅ Order preservation
- ✅ Front/back access

### 3️⃣ **Linked List (Chain Traversal)**
**Mechanic: Chain Reaction Blocks**
- **Chain blocks** (orange hexagons) are linked together
- Visible **gold arrows** show connections
- Activate **head** block → entire chain activates in sequence
- **Real-world analogy**: Train cars, playlist, browser history

**Key Concepts**:
- ✅ Node-based structure
- ✅ Next/Previous pointers
- ✅ Sequential traversal
- ✅ Head/Tail markers

## 🎓 **Educational Value**

### What You'll Learn:

| Data Structure | Operations | Time Complexity | Use Cases |
|----------------|-----------|-----------------|-----------|
| **Stack** | Push, Pop, Peek | O(1) | Undo/Redo, Expression evaluation, DFS |
| **Queue** | Enqueue, Dequeue, Front | O(1) | Task scheduling, BFS, Print queue |
| **Linked List** | Insert, Remove, Traverse | O(n) | Dynamic lists, Music playlists, Undo history |

### Learning Progression:
1. **Level 1**: Stack only (Time rewind basics)
2. **Level 2**: Queue introduction (Key collection FIFO)
3. **Level 3**: Linked List introduction (Chain activation)
4. **Level 4**: **All three combined!** (Advanced puzzle)

## 🕹️ **How to Play**

### Controls:
- **WASD / Arrow Keys**: Move player
- **R**: Rewind time (Stack - Pop state)
- **T**: Toggle Light/Dark theme

### Game Elements:

| Symbol | Element | Description |
|--------|---------|-------------|
| `P` | Player | You (blue character) |
| `G` | Goal | Yellow circle - reach to win |
| `#` | Wall | Impassable obstacle |
| `.` | Floor | Walkable space |
| `S` | Pressure Plate | Activates when stepped on |
| `D` | Door (Closed) | Blocks path when plate not pressed |
| `K` | Key | Collectible (enqueued) |
| `L` | Lock | Requires key (dequeued in order) |
| `C` | Chain Block | Linked list node |

### Gameplay Tips:

**Stack (Rewind)**:
- Use rewind when stuck
- Ghost can help solve puzzles
- Plan ahead - ghost replays your exact moves

**Queue (Keys)**:
- Remember collection order!
- First key collected = First key used
- Color doesn't matter, **order does**

**Linked List (Chain)**:
- Find the head block (first in chain)
- Step on it to activate entire sequence
- Watch the chain reaction!

## 🚀 **Getting Started**

### Build Instructions:

```powershell
# Windows (PowerShell)
cmake  -S. -Bbuild
cmake --build build -j
.\build\Debug\main.exe
```

```bash
# macOS/Linux
cmake -S. -Bbuild
cmake --build build -j
./build/main
```

### System Requirements:
- **CMake** 3.14+
- **C++ Compiler** (MSVC, GCC, or Clang)
- **wxWidgets** (automatically fetched)

**Note**: First build may take 10-15 minutes to compile wxWidgets.

## 📊 **Data Structure Implementation Details**

### Stack Implementation (`TimeStack.h`)
```cpp
class TimeStack {
    void Push(const GameState& state);  // Add to top
    GameState Pop();                     // Remove from top
    GameState Peek() const;              // View top
    bool IsEmpty() const;
    size_t Size() const;
private:
    std::vector<GameState> m_stack;      // LIFO container
};
```

### Queue Implementation (`ActionQueue.h`)
```cpp
template<typename T>
class ActionQueue {
    void Enqueue(const T& item);         // Add to back
    T Dequeue();                         // Remove from front
    T Front() const;                     // View front
    bool IsEmpty() const;
    size_t Size() const;
private:
    std::deque<T> m_queue;               // FIFO container
};
```

### Linked List Implementation (`BlockChain.h`)
```cpp
struct ChainBlock {
    Point position;
    ChainBlock* next;                    // Pointer to next
    ChainBlock* prev;                    // Pointer to previous
};

class BlockChain {
    void Append(ChainBlock* block);      // Add to tail
    void Prepend(ChainBlock* block);     // Add to head
    void Remove(ChainBlock* block);      // Remove node
    void ActivateChain();                // Traverse & activate
private:
    ChainBlock* m_head;                  // First node
    ChainBlock* m_tail;                  // Last node
};
```

## 🎨 **Visual Design**

### Themes:
- **Light Mode**: Clean, modern aesthetic
- **Dark Mode**: Cyberpunk neon style

### Visual Feedback:
- **Keys**: Diamond shapes with distinct colors
- **Locks**: Square outlines with "L" marker
- **Chain Blocks**: Orange hexagons with gold borders
- **Chain Connections**: Animated gold arrows
- **Ghost**: Translucent blue with glow effect

## 📁 **Project Structure**

```
stack-project/
├── ActionQueue.h          # Queue (FIFO) implementation
├── ChainBlock.h           # Linked list node structure
├── BlockChain.h           # Linked list implementation
├── TimeStack.h            # Stack (LIFO) implementation
├── GameState.h            # Game state data structures
├── GameEngine.h/cpp       # Main game logic & rendering
├── LevelLoader.h/cpp      # Level file parser
├── LevelGenerator.h/cpp   # Procedural level generation
├── main.cpp               # Application entry point
├── level1.txt             # Stack tutorial
├── level2.txt             # Queue tutorial
├── level3.txt             # Linked List tutorial
├── level4.txt             # Combined mechanics
├── CMakeLists.txt         # Build configuration
└── docs/
    └── PROJECT_DOCUMENTATION.md  # Comprehensive docs
```

## 🎯 **Level Design Guide**

### Creating Custom Levels:

Create a `.txt` file with ASCII art:

```
#####################
#P.K.K.L.L.C.C.C..G#
#####################
```

**Symbols**:
- `P` = Player start (required)
- `G` = Goal (required)
- `#` = Wall
- `.` = Floor
- `K` = Key (Queue mechanic)
- `L` = Lock (Queue mechanic)
- `C` = Chain block (Linked List mechanic)
- `S` = Pressure plate (Stack mechanic)
- `D` = Door closed (Stack mechanic)

**Tips**:
- Keys and locks are matched by order (not position)
- Chain blocks are linked in left-to-right, top-to-bottom order
- Test your level to ensure it's solvable!

## 🏆 **Why This Game is Educational**

### 1. **Concrete Visualization**
- See data structures in action
- Visual feedback for every operation
- Understand abstract concepts through gameplay

### 2. **Relatable Analogies**
- Stack = Undo button
- Queue = Coffee shop line
- Linked List = Train cars

### 3. **Progressive Learning**
- One concept at a time
- Gradual difficulty increase
- Combined challenges reinforce understanding

### 4. **Immediate Feedback**
- Wrong queue order? Instant error message
- Explains WHY it's wrong
- Teaches FIFO/LIFO principles through mistakes

### 5. **Fun & Engaging**
- Puzzle-solving satisfaction
- Multiple solutions possible
- Encourages experimentation

## 🔬 **Complexity Analysis**

### Time Complexity:

| Operation | Stack | Queue | Linked List |
|-----------|-------|-------|-------------|
| Insert | O(1) | O(1) | O(1) at head/tail |
| Remove | O(1) | O(1) | O(1) at head/tail |
| Access | O(1) top only | O(1) front/back | O(n) arbitrary |
| Search | O(n) | O(n) | O(n) |

### Space Complexity:
- **Stack**: O(k) where k = number of moves
- **Queue**: O(m) where m = number of keys
- **Linked List**: O(n) where n = number of chain blocks

## 🎓 **Learning Outcomes**

After playing this game, you will understand:

✅ **Stack (LIFO)**:
- Last In, First Out principle
- Push/Pop operations
- When to use stacks (undo, recursion, DFS)

✅ **Queue (FIFO)**:
- First In, First Out principle
- Enqueue/Dequeue operations
- When to use queues (scheduling, BFS, buffering)

✅ **Linked List**:
- Node-based data structures
- Pointer/reference concepts
- Traversal algorithms
- Dynamic memory allocation

✅ **General CS Concepts**:
- Data structure selection
- Time/space trade-offs
- Algorithm design
- Problem-solving strategies

## 🚧 **Future Enhancements**

Potential additions:
- **Priority Queue** mechanic (heap-based)
- **Binary Tree** traversal puzzles
- **Graph** pathfinding challenges
- **Hash Table** key-value matching
- **Multiplayer** cooperative mode
- **Level editor** with GUI
- **Achievement system**
- **Leaderboards** for speedruns

## 📖 **Documentation**

For detailed technical documentation, see:
- [`docs/PROJECT_DOCUMENTATION.md`](docs/PROJECT_DOCUMENTATION.md) - Full technical specs
- [`implementation_plan.md`](implementation_plan.md) - Design decisions

## 🎉 **Credits**

**Project**: Data Structure Adventure  
**Purpose**: Educational game demonstrating Stack, Queue, and Linked List  
**Framework**: wxWidgets 3.x  
**Language**: C++20  
**Build System**: CMake 3.14+  

---

**Learn data structures while having fun!** 🎮📚

This game proves that computer science concepts don't have to be boring. By turning abstract data structures into interactive puzzles, we make learning engaging, memorable, and actually enjoyable!

**Ready to become a Data Structure Master?** 🏆
