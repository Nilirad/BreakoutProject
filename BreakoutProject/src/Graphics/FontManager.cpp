#include "FontManager.h"
#include <Windows.h>

sf::Font FontManager::font;

void FontManager::init() {
	TCHAR tFontPath[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, tFontPath);
	wcscat_s(tFontPath, L"\\res\\font.ttf");
	char fontPath[MAX_PATH];
	wcstombs(fontPath, tFontPath, MAX_PATH);

	if (!font.loadFromFile(fontPath)) {
		throw;
	}
}
