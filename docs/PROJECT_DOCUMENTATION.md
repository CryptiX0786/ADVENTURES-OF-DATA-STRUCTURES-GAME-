# Time-Loop Tower - Project Documentation

## 📚 Table of Contents
- [Project Overview](#project-overview)
- [Architecture](#architecture)
- [Stack Data Structure Implementation](#stack-data-structure-implementation)
- [Game Mechanics](#game-mechanics)
- [File Structure](#file-structure)
- [Build Instructions](#build-instructions)
- [Level Design](#level-design)
- [Code Examples](#code-examples)
- [Future Enhancements](#future-enhancements)

---

## 🎮 Project Overview

**Time-Loop Tower** is a puzzle game built in C++ using wxWidgets that demonstrates the **Stack (LIFO)** data structure through an innovative time-rewind mechanic. Players navigate through maze-like levels, solving puzzles by rewinding time and cooperating with their past selves (represented as ghosts).

### Key Features
- ✅ Stack-based time-rewind system
- ✅ Ghost replay of past actions
- ✅ Cooperative puzzle mechanics (player + ghost)
- ✅ Procedural maze generation
- ✅ Dual theme support (Light/Dark mode)
- ✅ Infinite level generation

### Educational Value
This project demonstrates:
- **LIFO (Last In, First Out)** principle
- Stack operations: Push, Pop, Peek
- State management and deep copying
- Recursive algorithms (maze generation)
- Pathfinding algorithms (BFS)

---

## 🏗️ Architecture

### Component Diagram

```mermaid
graph TD
    A[main.cpp] --> B[GameEngine]
    B --> C[GameState]
    B --> D[TimeStack]
    B --> E[LevelLoader]
    B --> F[LevelGenerator]
    C --> G[Grid Data]
    C --> H[Player Position]
    C --> I[Ghost State]
    D --> J[Stack Container]
    E --> K[Level Files]
    F --> L[Procedural Levels]
```

### Class Relationships

| Class | Purpose | Key Methods |
|-------|---------|-------------|
| `GameEngine` | Main game loop, rendering, input | `OnKeyDown()`, `Render()`, `Update()` |
| `GameState` | Stores complete game state | Grid, playerPos, ghostPos, ghostActive |
| `TimeStack` | Stack implementation for states | `Push()`, `Pop()`, `Peek()`, `IsEmpty()` |
| `LevelLoader` | Loads levels from text files | `LoadLevel()` |
| `LevelGenerator` | Creates procedural mazes | `GenerateLevel()`, `CarveMaze()` |

---

## 📦 Stack Data Structure Implementation

### TimeStack Class

The `TimeStack` class is a custom implementation that wraps `std::vector` to provide stack functionality:

```cpp
class TimeStack {
public:
    void Push(const GameState& state);    // Add state to top
    GameState Pop();                       // Remove and return top state
    GameState Peek() const;                // View top without removing
    bool IsEmpty() const;                  // Check if stack is empty
    size_t Size() const;                   // Get number of states
    
private:
    std::vector<GameState> m_stack;        // Underlying container
};
```

### LIFO Principle in Action

**Last In, First Out (LIFO)** means:
- The **last** state pushed is the **first** one popped
- The **first** state pushed is the **last** one popped
- Only the **top** element is accessible

#### Example Flow:

```
Player moves RIGHT → Push(State1)
Player moves DOWN  → Push(State2)
Player moves LEFT  → Push(State3)

Stack: [State1, State2, State3]
         ↑       ↑       ↑
       First   Second   Top (Last In)

Press R to Rewind:
Pop() returns State3 (Last In, First Out)
Pop() returns State2
Pop() returns State1 (First In, Last Out)
```

### Why Stack for Time Travel?

Stacks are perfect for undo/redo systems because:
1. **Natural ordering**: Most recent actions are most relevant
2. **Efficient**: O(1) push and pop operations
3. **Memory management**: Easy to limit history depth
4. **Intuitive**: Matches mental model of "going back in time"

---

## 🎯 Game Mechanics

### Core Gameplay Loop

```mermaid
graph LR
    A[Player Input] --> B[Move Player]
    B --> C[Push State to Stack]
    C --> D[Check Interactions]
    D --> E{On Goal?}
    E -->|Yes| F[Level Complete]
    E -->|No| A
    G[Press R] --> H[Pop State]
    H --> I[Create Ghost]
    I --> A
```

### Tile Types

| Tile | Symbol | Description |
|------|--------|-------------|
| `TILE_EMPTY` | `.` | Walkable floor |
| `TILE_WALL` | `#` | Impassable wall |
| `TILE_PLAYER` | `P` | Player start position |
| `TILE_GOAL` | `G` | Level objective (gold circle) |
| `TILE_PLATE` | `S` | Pressure plate (inactive) |
| `TILE_PLATE_ACTIVE` | - | Pressure plate (activated) |
| `TILE_DOOR_CLOSED` | `D` | Closed door (blocks movement) |
| `TILE_DOOR_OPEN` | `O` | Open door (walkable) |
| `TILE_GHOST` | - | Ghost replay entity |

### Interaction System

#### Pressure Plates
- Activate when player **OR** ghost stands on them
- Turn green when active
- Multiple entities can activate the same plate

#### Doors
- **Closed** when no plates are pressed (brown, blocks movement)
- **Open** when any plate is pressed (transparent, walkable)
- Won't close if player/ghost is standing in doorway

#### Ghost Mechanics
1. Press **R** to rewind
2. Current state is saved to `m_ghostReplayQueue`
3. Previous state is popped from `m_timeStack`
4. Ghost becomes active and replays recorded moves
5. Ghost advances one step each time player moves
6. Ghost can trigger pressure plates

---

## 📁 File Structure

```
stack-project/
├── docs/
│   └── PROJECT_DOCUMENTATION.md    # This file
├── .git/                           # Git repository
├── .vscode/                        # VS Code settings
├── build/                          # Build output (generated)
├── main.cpp                        # Application entry point
├── GameEngine.h                    # Game engine header
├── GameEngine.cpp                  # Game engine implementation
├── GameState.h                     # State data structures
├── TimeStack.h                     # Stack implementation
├── LevelLoader.h                   # Level loading header
├── LevelLoader.cpp                 # Level loading implementation
├── LevelGenerator.h                # Procedural generation header
├── LevelGenerator.cpp              # Procedural generation implementation
├── level1.txt                      # Tutorial level
├── CMakeLists.txt                  # Build configuration
├── Info.plist                      # macOS bundle info
├── main.exe.manifest               # Windows manifest
├── resources.rc                    # Windows resources
├── LICENSE                         # License file
└── README.md                       # Project readme
```

### Core Files Explained

#### [main.cpp](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/main.cpp)
- Creates wxWidgets application
- Initializes main window frame
- Instantiates GameEngine

#### [GameEngine.cpp](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/GameEngine.cpp) (462 lines)
- Main game loop (60 FPS)
- Event handling (keyboard input)
- Rendering system with dual themes
- Interaction logic (plates, doors, ghost)
- Layout calculations for responsive design

#### [GameState.h](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/GameState.h)
- `Point` struct for 2D coordinates
- `TileType` enum for all tile types
- `GameState` struct containing:
  - Player position
  - Grid data (2D vector)
  - Ghost position and active state

#### [TimeStack.h](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/TimeStack.h)
- Stack wrapper around `std::vector`
- Provides LIFO operations
- Stores complete `GameState` snapshots
- Includes history access for debugging

#### [LevelLoader.cpp](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/LevelLoader.cpp)
- Reads `.txt` level files
- Parses ASCII art into grid data
- Sets player start position
- Initializes game state

#### [LevelGenerator.cpp](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/LevelGenerator.cpp) (169 lines)
- Procedural maze generation
- Recursive backtracking algorithm
- BFS pathfinding
- Automatic door/plate placement

---

## 🔨 Build Instructions

### Prerequisites
- **CMake** 3.14 or higher
- **C++ Compiler** (GCC, Clang, or MSVC)
- **Git** (for fetching wxWidgets)

### Building the Project

#### Windows (PowerShell)
```powershell
# Configure
cmake -S. -Bbuild

# Build
cmake --build build -j

# Run
.\build\Debug\main.exe
```

#### macOS/Linux
```bash
# Configure
cmake -S. -Bbuild

# Build
cmake --build build -j

# Run
./build/main
```

### CMake Configuration

The project uses **FetchContent** to automatically download wxWidgets:

```cmake
FetchContent_Declare(
   wxWidgets
   GIT_REPOSITORY https://github.com/wxWidgets/wxWidgets.git
   GIT_SHALLOW ON
)
FetchContent_MakeAvailable(wxWidgets)
```

**Note**: First build may take 10-15 minutes to compile wxWidgets.

---

## 🗺️ Level Design

### Level File Format

Levels are stored as ASCII art in `.txt` files:

```
###############
#P...S.....D.#
#.#####.###.##
#.......#...G#
###############
```

### Creating Custom Levels

1. Create a new `.txt` file (e.g., `level2.txt`)
2. Use the tile symbols:
   - `#` = Wall
   - `.` = Floor
   - `P` = Player start (required, one per level)
   - `G` = Goal (required, one per level)
   - `S` = Pressure plate
   - `D` = Closed door
   - `O` = Open door

3. Add to level list in `GameEngine.cpp`:
```cpp
m_levels = {"level1.txt", "level2.txt", "level3.txt"};
```

4. Update `CMakeLists.txt` to copy the file:
```cmake
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/level2.txt 
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
```

### Level Design Tips

- **Start Simple**: Tutorial levels should introduce one mechanic
- **Require Rewind**: Design puzzles that need ghost cooperation
- **Clear Path**: Ensure goal is reachable with proper plate activation
- **Visual Balance**: Keep levels readable (15x10 recommended size)

### Example Puzzle Design

**Objective**: Door blocks path to goal, plate is behind player

```
###########
#P.......D#
#.#######.#
#S.......G#
###########
```

**Solution**:
1. Move to goal (blocked by door)
2. Press **R** to rewind to start
3. Move to plate (ghost moves toward door)
4. Ghost reaches plate → door opens
5. Player walks through open door to goal

---

## 💻 Code Examples

### Example 1: Pushing State on Movement

```cpp
void GameEngine::OnKeyDown(wxKeyEvent& event) {
    int dx = 0, dy = 0;
    
    // Determine movement direction
    switch (event.GetKeyCode()) {
        case 'W': dy = -1; break;
        case 'S': dy = 1; break;
        case 'A': dx = -1; break;
        case 'D': dx = 1; break;
    }
    
    if (dx != 0 || dy != 0) {
        int newX = m_currentState.playerPos.x + dx;
        int newY = m_currentState.playerPos.y + dy;
        
        if (IsWalkable(newX, newY)) {
            // STACK OPERATION: Save current state before moving
            PushState();
            
            // Update player position
            m_currentState.playerPos.x = newX;
            m_currentState.playerPos.y = newY;
            
            // Check for interactions
            CheckInteractions();
        }
    }
}

void GameEngine::PushState() {
    // Push complete game state onto stack
    m_timeStack.Push(m_currentState);
}
```

### Example 2: Popping State on Rewind

```cpp
void GameEngine::PopState() {
    if (m_timeStack.IsEmpty()) return;
    
    // Save current state for ghost replay
    m_ghostReplayQueue.insert(m_ghostReplayQueue.begin(), m_currentState);
    
    // STACK OPERATION: Restore previous state
    m_currentState = m_timeStack.Pop();
    
    // Activate ghost to replay recorded moves
    m_currentState.ghostActive = true;
    m_ghostFrameIndex = 0;
    
    Refresh();
}
```

### Example 3: Maze Generation with Recursive Backtracking

```cpp
void LevelGenerator::CarveMaze(std::vector<std::vector<int>>& grid, int x, int y) {
    // Mark current cell as empty
    grid[y][x] = TILE_EMPTY;
    
    // Four directions: Up, Down, Left, Right (2 cells away)
    int dirs[4][2] = {{0, -2}, {0, 2}, {-2, 0}, {2, 0}};
    
    // Shuffle directions for randomness
    std::vector<int> idx = {0, 1, 2, 3};
    std::shuffle(idx.begin(), idx.end(), std::mt19937(std::random_device()()));
    
    // Try each direction
    for (int i : idx) {
        int dx = dirs[i][0];
        int dy = dirs[i][1];
        int nx = x + dx;
        int ny = y + dy;
        
        // If neighbor is unvisited (still a wall)
        if (nx > 0 && nx < grid[0].size()-1 && 
            ny > 0 && ny < grid.size()-1 && 
            grid[ny][nx] == TILE_WALL) {
            
            // Carve path between current and neighbor
            grid[y + dy/2][x + dx/2] = TILE_EMPTY;
            
            // Recursively carve from neighbor
            CarveMaze(grid, nx, ny);
        }
    }
}
```

### Example 4: Interaction System

```cpp
void GameEngine::CheckInteractions() {
    bool platePressed = false;
    Point pPos = m_currentState.playerPos;
    
    // Check if player is on a plate
    if (m_currentState.grid[pPos.y][pPos.x] == TILE_PLATE || 
        m_currentState.grid[pPos.y][pPos.x] == TILE_PLATE_ACTIVE) {
        platePressed = true;
    }
    
    // Check if ghost is on a plate
    if (m_currentState.ghostActive) {
        Point gPos = m_currentState.ghostPos;
        if (gPos.x >= 0 && gPos.x < m_gridWidth && 
            gPos.y >= 0 && gPos.y < m_gridHeight) {
            if (m_currentState.grid[gPos.y][gPos.x] == TILE_PLATE || 
                m_currentState.grid[gPos.y][gPos.x] == TILE_PLATE_ACTIVE) {
                platePressed = true;
            }
        }
    }
    
    // Update all doors based on plate state
    for(int y = 0; y < m_gridHeight; ++y) {
        for(int x = 0; x < m_gridWidth; ++x) {
            int& tile = m_currentState.grid[y][x];
            
            // Open doors when plate is pressed
            if (tile == TILE_DOOR_CLOSED && platePressed) {
                tile = TILE_DOOR_OPEN;
            }
            // Close doors when plate is released (if not occupied)
            else if (tile == TILE_DOOR_OPEN && !platePressed) {
                bool occupied = (pPos.x == x && pPos.y == y) ||
                               (m_currentState.ghostActive && 
                                m_currentState.ghostPos.x == x && 
                                m_currentState.ghostPos.y == y);
                if (!occupied) {
                    tile = TILE_DOOR_CLOSED;
                }
            }
            
            // Update plate visuals
            if (tile == TILE_PLATE && platePressed) {
                tile = TILE_PLATE_ACTIVE;
            }
            else if (tile == TILE_PLATE_ACTIVE && !platePressed) {
                tile = TILE_PLATE;
            }
        }
    }
}
```

---

## 🎨 Visual Design

### Theme System

The game supports two themes that can be toggled with **T**:

#### Light Mode (Modern Clean)
- Background: `#F5F5FA` (Light gray)
- Walls: `#646E78` (Dark gray)
- Floor: `#FFFFFF` (White)
- Active Plate: `#64C864` (Soft green)
- Door: `#A06450` (Wood brown)
- Text: `#32323C` (Dark gray)
- Ghost: `#6496FF` (Light blue, transparent)

#### Dark Mode (Cyberpunk/Neon)
- Background: `#0A0A14` (Near black)
- Walls: `#28283C` (Dark blue-gray)
- Floor: `#14141E` (Very dark blue)
- Active Plate: `#00FF64` (Neon green)
- Door: `#FF3232` (Neon red)
- Text: `#00FFFF` (Cyan)
- Ghost: `#00FFFF` (Cyan, transparent)

### Visual Effects

- **Rounded corners** on all elements (4-8px radius)
- **Glow effects** on player and ghost
- **Drop shadows** for depth
- **Highlights** for 3D appearance
- **Color transitions** for active states

---

## 🚀 Future Enhancements

### Potential Features

1. **Multiple Ghosts**
   - Allow multiple rewinds
   - Stack of ghost replay queues
   - More complex cooperative puzzles

2. **Save/Load System**
   - Serialize stack state
   - Save progress between sessions
   - Replay entire level solutions

3. **Advanced Mechanics**
   - Movable blocks
   - One-way doors
   - Timed pressure plates
   - Teleporters

4. **Level Editor**
   - GUI-based level creation
   - Real-time testing
   - Export to `.txt` format

5. **Performance Optimizations**
   - Limit stack depth (memory management)
   - Compress state data
   - Delta encoding for states

6. **Sound Effects**
   - Movement sounds
   - Rewind effect
   - Door opening/closing
   - Success jingle

7. **Statistics**
   - Moves taken
   - Rewinds used
   - Time elapsed
   - Leaderboards

### Code Improvements

- **Unit Tests**: Test stack operations, pathfinding, maze generation
- **Documentation**: Doxygen comments for all classes
- **Error Handling**: Better file loading error messages
- **Refactoring**: Separate rendering from game logic
- **Configuration**: External config file for game settings

---

## 📊 Performance Characteristics

### Time Complexity

| Operation | Complexity | Notes |
|-----------|-----------|-------|
| Push State | O(n) | Deep copy of grid (n = grid size) |
| Pop State | O(n) | Deep copy of grid |
| Peek State | O(1) | Reference to top element |
| Check Interactions | O(w×h) | Iterate entire grid |
| Maze Generation | O(w×h) | Visit each cell once |
| Pathfinding (BFS) | O(w×h) | Visit each cell once |

### Space Complexity

| Component | Complexity | Notes |
|-----------|-----------|-------|
| Single GameState | O(w×h) | Grid storage |
| TimeStack | O(k×w×h) | k = number of moves |
| Ghost Replay Queue | O(m×w×h) | m = moves before rewind |

### Memory Optimization Ideas

1. **Delta Encoding**: Store only changes between states
2. **Stack Depth Limit**: Cap maximum undo history
3. **Grid Compression**: Use bitfields for tile types
4. **Lazy Copying**: Copy-on-write for unchanged data

---

## 🧪 Testing

### Manual Testing Checklist

- [ ] Player movement in all directions
- [ ] Wall collision detection
- [ ] Goal detection and level completion
- [ ] Pressure plate activation (player)
- [ ] Pressure plate activation (ghost)
- [ ] Door opening when plate pressed
- [ ] Door closing when plate released
- [ ] Rewind functionality (R key)
- [ ] Ghost replay accuracy
- [ ] Theme toggle (T key)
- [ ] Window resizing and layout
- [ ] Level loading from file
- [ ] Procedural level generation
- [ ] Stack visualization accuracy

### Edge Cases to Test

- Rewinding on first move (empty stack)
- Rewinding multiple times in succession
- Ghost walking through doors
- Player/ghost both on same plate
- Door closing with entity inside
- Very large levels (performance)
- Invalid level files
- Missing level files

---

## 📖 Learning Outcomes

### Data Structures
✅ **Stack (LIFO)** - Core mechanic implementation  
✅ **Vector** - Dynamic arrays for grid storage  
✅ **Queue** - BFS pathfinding  
✅ **2D Arrays** - Grid representation  

### Algorithms
✅ **Recursive Backtracking** - Maze generation  
✅ **Breadth-First Search** - Pathfinding  
✅ **State Management** - Game state copying  
✅ **Event-Driven Programming** - Input handling  

### Software Engineering
✅ **Object-Oriented Design** - Class hierarchy  
✅ **Separation of Concerns** - Modular architecture  
✅ **Build Systems** - CMake configuration  
✅ **Version Control** - Git repository  

---

## 📞 Contact & Credits

**Project**: Time-Loop Tower  
**Purpose**: DSA Project - Stack Data Structure Demonstration  
**Framework**: wxWidgets 3.x  
**Language**: C++20  
**Build System**: CMake 3.14+  

### License
See [LICENSE](file:///c:/Users/USER/OneDrive/Desktop/DSA%20PROJECT%201/stack-project/LICENSE) file for details.

---

**Last Updated**: January 17, 2026  
**Documentation Version**: 1.0
