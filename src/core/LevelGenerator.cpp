#include "LevelGenerator.h"
#include <random>
#include <algorithm>
#include <iostream>

void LevelGenerator::GenerateLevel(GameState &state, int width, int height)
{
    // 0. Clear previous state
    state.grid.clear();
    state.availableKeys.clear();
    state.collectedKeys.Clear();
    state.keySlots.clear();
    state.keySlotColors.clear();
    state.chain.Clear();
    state.chainPuzzleActive = false;
    state.currentKeySlotIndex = 0;

    // 1. Initialize Grid with Walls
    state.grid.resize(height, std::vector<int>(width, TILE_WALL));

    // 2. Carve Maze (Recursive Backtracking)
    CarveMaze(state.grid, 1, 1);

    // 3. Place Start and Goal
    state.grid[1][1] = TILE_EMPTY;
    state.grid[height - 2][width - 2] = TILE_EMPTY;

    state.playerPos = {1, 1};
    Point goalPos = {width - 2, height - 2};
    state.grid[goalPos.y][goalPos.x] = TILE_GOAL;

    // 4. Find Path to place obstacles
    std::vector<Point> path;
    if (FindPath(state.grid, state.playerPos, goalPos, path))
    {
        // We have a guaranteed path. Let's place obstacles on it.

        // A. Queue Mechanics (Key and Lock)
        // Need at least path of size 10 to place comfortably
        if (path.size() >= 10)
        {
            PlaceKeysAndLocks(state, path);
        }

        // B. Stack Mechanics (Ghost Plate and Door)
        // Try to place a door further down the path
        if (path.size() >= 15)
        {
            // ... Existing logic for Door/Plate could go here, or we simplify:
            // Let's rely on Keys/Locks for blocking path in this version,
            // and maybe place a Plate that requires a Ghost to reach?
            // For now, let's stick to the existing Door logic but make sure it doesn't conflict.

            int doorIndex = path.size() - 4; // Near end
            Point doorPos = path[doorIndex];

            // Only place if it's empty (might have been taken by Lock)
            if (state.grid[doorPos.y][doorPos.x] == TILE_EMPTY)
            {
                // Find spot for plate
                // ... (Simplified BFS for plate placement)
                // Reuse existing logic concept but condensed
                std::vector<Point> validSpots;
                std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
                std::vector<Point> q;
                q.push_back(state.playerPos);
                visited[state.playerPos.y][state.playerPos.x] = true;

                int head = 0;
                while (head < q.size())
                {
                    Point curr = q[head++];
                    if (state.grid[curr.y][curr.x] == TILE_EMPTY && !(curr == state.playerPos))
                    {
                        validSpots.push_back(curr);
                    }
                    int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
                    for (auto &d : dirs)
                    {
                        int nx = curr.x + d[0];
                        int ny = curr.y + d[1];
                        if (nx >= 0 && nx < width && ny >= 0 && ny < height &&
                            state.grid[ny][nx] != TILE_WALL && !visited[ny][nx])
                        {
                            if (nx == doorPos.x && ny == doorPos.y)
                                continue; // Blocked by door
                            visited[ny][nx] = true;
                            q.push_back({nx, ny});
                        }
                    }
                }

                if (!validSpots.empty())
                {
                    int idx = rand() % validSpots.size();
                    Point platePos = validSpots[idx];
                    state.grid[platePos.y][platePos.x] = TILE_PLATE;
                    state.grid[doorPos.y][doorPos.x] = TILE_DOOR_CLOSED;
                }
            }
        }
    }

    // C. Linked List Mechanics (Chain)
    // Scatter chain blocks. Win condition requires activating them.
    PlaceChain(state, width, height);

    state.ghostActive = false;
}

void LevelGenerator::CarveMaze(std::vector<std::vector<int>> &grid, int x, int y)
{
    grid[y][x] = TILE_EMPTY;
    int dirs[4][2] = {{0, -2}, {0, 2}, {-2, 0}, {2, 0}};
    std::vector<int> idx = {0, 1, 2, 3};
    std::shuffle(idx.begin(), idx.end(), std::mt19937(std::random_device()()));

    for (int i : idx)
    {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        if (nx > 0 && nx < grid[0].size() - 1 && ny > 0 && ny < grid.size() - 1 && grid[ny][nx] == TILE_WALL)
        {
            grid[y + dirs[i][1] / 2][x + dirs[i][0] / 2] = TILE_EMPTY;
            CarveMaze(grid, nx, ny);
        }
    }
}

bool LevelGenerator::FindPath(const std::vector<std::vector<int>> &grid, Point start, Point end, std::vector<Point> &path)
{
    int w = grid[0].size();
    int h = grid.size();
    std::vector<std::vector<Point>> parent(h, std::vector<Point>(w, {-1, -1}));
    std::vector<std::vector<bool>> visited(h, std::vector<bool>(w, false));
    std::vector<Point> q;

    q.push_back(start);
    visited[start.y][start.x] = true;

    int head = 0;
    while (head < q.size())
    {
        Point curr = q[head++];
        if (curr == end)
        {
            Point p = end;
            while (!(p == start))
            {
                path.push_back(p);
                p = parent[p.y][p.x];
            }
            path.push_back(start);
            std::reverse(path.begin(), path.end());
            return true;
        }

        int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (auto &d : dirs)
        {
            int nx = curr.x + d[0];
            int ny = curr.y + d[1];
            if (nx >= 0 && nx < w && ny >= 0 && ny < h && grid[ny][nx] != TILE_WALL && !visited[ny][nx])
            {
                visited[ny][nx] = true;
                parent[ny][nx] = curr;
                q.push_back({nx, ny});
            }
        }
    }
    return false;
}

void LevelGenerator::PlaceKeysAndLocks(GameState &state, const std::vector<Point> &path)
{
    // Place 1 Key and 1 Lock
    // Key at 1/3, Lock at 2/3 of path
    if (path.size() < 5)
        return;

    int keyIdx = path.size() / 3;
    int lockIdx = path.size() * 2 / 3;

    Point keyPos = path[keyIdx];
    Point lockPos = path[lockIdx];

    // Ensure tiles are empty
    if (state.grid[keyPos.y][keyPos.x] == TILE_EMPTY)
    {
        state.grid[keyPos.y][keyPos.x] = TILE_KEY;
        state.availableKeys.push_back(KeyData(keyPos, 0)); // Color 0
    }

    if (state.grid[lockPos.y][lockPos.x] == TILE_EMPTY)
    {
        state.grid[lockPos.y][lockPos.x] = TILE_KEY_SLOT;
        state.keySlots.push_back(lockPos);
        state.keySlotColors.push_back(0); // Color 0
    }
}

void LevelGenerator::PlaceChain(GameState &state, int width, int height)
{
    // Place 3 Chain Blocks randomly in empty spots
    int blocksPlaced = 0;
    int attempts = 0;

    while (blocksPlaced < 3 && attempts < 100)
    {
        int x = rand() % width;
        int y = rand() % height;

        if (state.grid[y][x] == TILE_EMPTY)
        {
            // Check it's not start or goal
            Point p = {x, y};
            if (p == state.playerPos)
                continue;
            // Goal check (simple manual check since goal is usually at end)
            if (state.grid[y][x] == TILE_GOAL)
                continue;

            state.grid[y][x] = TILE_CHAIN_BLOCK;
            state.chain.Append(new ChainBlock(p, wxColour(255, 165, 0), blocksPlaced));
            blocksPlaced++;
        }
        attempts++;
    }

    if (blocksPlaced > 0)
    {
        state.chainPuzzleActive = true;
    }
}
