# 🎮 Quick Start Guide - Data Structure Adventure

## ⚡ How to Run (3 Steps)

### 1. Open PowerShell in Project Directory
```powershell
cd "c:\Users\USER\OneDrive\Desktop\DSA PROJECT 1\stack-project"
```

### 2. Build the Game (if not already built)
```powershell
# Configure (first time only)
cmake -S. -Bbuild

# Compile
cmake --build build --config Debug -j
```
**⏱️ Time**: First build ~10-15 minutes (compiling wxWidgets)

### 3. Run the Game!
```powershell
.\build\Debug\main.exe
```

---

## 🎯 Game Controls

| Key | Action |
|-----|--------|
| **W/↑** | Move Up |
| **S/↓** | Move Down |
| **A/←** | Move Left |
| **D/→** | Move Right |
| **R** | Rewind Time (Stack - Pop) |
| **T** | Toggle Light/Dark Theme |

---

## 📚 What You'll Learn

### Level 1: Stack (LIFO)
- **Mechanic**: Time rewind with ghost
- **Concept**: Last In, First Out
- **Real-world**: Undo button

### Level 2: Queue (FIFO)
- **Mechanic**: Collect keys in order
- **Concept**: First In, First Out
- **Real-world**: Coffee shop line
- **Rule**: Use keys in SAME order collected!

### Level 3: Linked List
- **Mechanic**: Chain blocks
- **Concept**: Sequential nodes
- **Real-world**: Train cars
- **Rule**: Activate head to trigger chain

### Level 4: All Three Combined!
- Use Stack, Queue, AND Linked List
- Ultimate data structure challenge

---

## 🎨 Visual Guide

### Game Elements:
- **Blue Character** = You (Player)
- **Yellow Circle** = Goal (reach to win)
- **Gray Blocks** = Walls
- **Green Squares** = Pressure Plates
- **Brown Rectangles** = Doors
- **Diamond Shapes** = Keys (Queue)
- **Square Outlines** = Locks (Queue)
- **Orange Hexagons** = Chain Blocks (Linked List)
- **Gold Arrows** = Chain Connections

---

## 💡 Tips & Tricks

### Stack (Rewind):
✅ Use rewind when stuck  
✅ Ghost replays your exact moves  
✅ Ghost can hold pressure plates  

### Queue (Keys):
✅ Remember collection order!  
✅ First key collected = First key used  
✅ Wrong order = Puzzle fails  

### Linked List (Chain):
✅ Find the head block (first in chain)  
✅ Step on it to activate sequence  
✅ Watch the chain reaction!  

---

## 🐛 Troubleshooting

### Build Errors?
```powershell
# Clean and rebuild
rm -r build
cmake -S. -Bbuild
cmake --build build --config Debug -j
```

### Can't Find Executable?
```powershell
# Check if build succeeded
ls .\build\Debug\main.exe

# If not found, check for errors in build output
```

### Missing DLLs?
- wxWidgets is statically linked - no DLLs needed!
- Just run `main.exe` directly

---

## 🎓 Educational Value

After playing, you'll understand:
- ✅ **Stack (LIFO)**: Last In, First Out
- ✅ **Queue (FIFO)**: First In, First Out  
- ✅ **Linked List**: Node-based structures
- ✅ When to use each data structure
- ✅ Real-world applications

---

## 📖 More Info

- **Full Documentation**: `docs/PROJECT_DOCUMENTATION.md`
- **Implementation Details**: See walkthrough artifact
- **Level Design**: Edit `.txt` files to create custom levels

---

**Have fun learning data structures!** 🎮📚
