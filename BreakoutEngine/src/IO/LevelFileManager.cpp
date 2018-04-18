#include "LevelFileManager.h"
#include <fstream>

std::vector<BlockInfo> LevelFileManager::loadFromFile(unsigned int levelNumber){
	using namespace std;
	char levelName[32];
	sprintf_s(levelName, 32, "res/Level%d.bin", levelNumber);
	ifstream file(levelName, ios::in | ios::binary);
	vector<BlockInfo> blockInfo;

	if (file.is_open()) {
		size_t numElements;
		file.read((char*)(&numElements), sizeof(size_t));

		for (size_t i = 0; i < numElements; i++) {
			BlockInfo bi;
			file.read((char*)(&bi), sizeof(BlockInfo));
			blockInfo.push_back(bi);
		}
	} else {
		printf("ERROR: Cannot open file \"%s\" for reading.\n", levelName);
	}

	return blockInfo;
}

void LevelFileManager::saveToFile(std::vector<BlockInfo> blockInfo, unsigned int levelNumber) {
	using namespace std;
	char levelName[32];
	sprintf_s(levelName, 32, "res/Level%d.bin", levelNumber);
	fstream file(levelName, ios::out | ios::binary | ios::trunc);

	if (file.is_open()) {
		size_t numElements = blockInfo.size();
		file.write((const char*)(&numElements), sizeof(size_t));
		for each (BlockInfo bi in blockInfo) {
			file.write((const char*)(&bi), sizeof(BlockInfo));
		}
	} else {
		printf("ERROR: Cannot open file for writing.\n");
	}
}

void LevelFileManager::saveNumLevels(int numLevels) {
	using namespace std;
	fstream file("res/num-levels.bin", ios::out | ios::binary | ios::trunc);

	if (file.is_open()) {
		file.write((const char*)(&numLevels), sizeof(int));
	}
	else {
		printf("ERROR: Cannot open file for writing.\n");
	}
}

int LevelFileManager::loadNumLevels() {
	using namespace std;
	fstream file("res/num-levels.bin", ios::in | ios::binary);

	int numLevels = 0;
	if (file.is_open()) {
		file.read((char*)(&numLevels), sizeof(int));
	}
	
	return numLevels;
}
