#pragma once
#include "../Common/BlockInfo.h"
#include <vector>

class __declspec(dllexport) LevelFileManager {
public:
	static std::vector<BlockInfo> loadFromFile(unsigned int levelNumber);

	static void saveToFile(std::vector<BlockInfo> blockInfo, unsigned int levelNumber);

	static void saveNumLevels(int numLevels);

	static int loadNumLevels();
};