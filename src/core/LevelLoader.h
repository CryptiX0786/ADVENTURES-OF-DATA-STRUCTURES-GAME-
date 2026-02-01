#ifndef LEVELLOADER_H
#define LEVELLOADER_H

#include <string>
#include "GameState.h"

class LevelLoader {
public:
    static bool LoadLevel(const std::string& filePath, GameState& state, int& width, int& height);
};

#endif // LEVELLOADER_H
