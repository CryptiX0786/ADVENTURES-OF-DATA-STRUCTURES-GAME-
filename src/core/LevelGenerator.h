#ifndef LEVELGENERATOR_H
#define LEVELGENERATOR_H

#include "GameState.h"
#include <vector>

class LevelGenerator {
public:
    static void GenerateLevel(GameState& state, int width, int height);

private:
    static void CarveMaze(std::vector<std::vector<int>>& grid, int x, int y);
    static bool FindPath(const std::vector<std::vector<int>>& grid, Point start, Point end, std::vector<Point>& path);
    static void PlaceKeysAndLocks(GameState& state, const std::vector<Point>& path);
    static void PlaceChain(GameState& state, int width, int height);
};

#endif // LEVELGENERATOR_H
