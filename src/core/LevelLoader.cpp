#include "LevelLoader.h"
#include <fstream>
#include <vector>
#include <iostream>
#include <wx/colour.h>

bool LevelLoader::LoadLevel(const std::string &filePath, GameState &state, int &width, int &height)
{
    std::ifstream file(filePath);
    if (!file.is_open())
        return false;

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
            lines.push_back(line);
    }

    if (lines.empty())
        return false;

    height = lines.size();
    width = 0;
    for (const auto &l : lines)
    {
        if (l.length() > width)
            width = l.length();
    }

    state.grid.clear();
    state.grid.resize(height, std::vector<int>(width, TILE_EMPTY));
    state.ghostActive = false;

    // Initialize Queue data
    state.availableKeys.clear();
    state.collectedKeys.Clear();
    state.keySlots.clear();
    state.keySlotColors.clear();
    state.currentKeySlotIndex = 0;

    // Initialize Linked List data
    state.chain.Clear();
    state.chainPuzzleActive = false;

    int keyColorCounter = 0;
    int lockColorCounter = 0;

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < lines[y].length(); ++x)
        {
            char c = lines[y][x];
            int tile = TILE_EMPTY;

            switch (c)
            {
            case '#':
                tile = TILE_WALL;
                break;
            case '.':
                tile = TILE_EMPTY;
                break;
            case 'P':
                tile = TILE_EMPTY;
                state.playerPos = {x, y};
                break;
            case 'G':
                tile = TILE_GOAL;
                break;
            case 'S':
                tile = TILE_PLATE;
                break; // Switch/Plate
            case 'D':
                tile = TILE_DOOR_CLOSED;
                break;
            case 'O':
                tile = TILE_DOOR_OPEN;
                break;

            // NEW: Queue mechanics
            case 'K':
                tile = TILE_KEY;
                state.availableKeys.push_back(KeyData({x, y}, keyColorCounter % 4));
                keyColorCounter++;
                break;
            case 'L':
                tile = TILE_KEY_SLOT;
                state.keySlots.push_back({x, y});
                state.keySlotColors.push_back(lockColorCounter % 4);
                lockColorCounter++;
                break;

            // NEW: Linked List mechanics
            case 'C':
                tile = TILE_CHAIN_BLOCK;
                // Append new block to chain (Orange color by default)
                state.chain.Append(new ChainBlock({x, y}, wxColour(255, 165, 0), state.chain.Size()));
                state.chainPuzzleActive = true;
                break;

            default:
                tile = TILE_EMPTY;
                break;
            }
            state.grid[y][x] = tile;
        }
    }

    return true;
}
