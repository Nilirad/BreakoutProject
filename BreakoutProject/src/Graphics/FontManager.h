#pragma once

#include <SFML/Graphics/Font.hpp>

class FontManager {
public:
	static void init();
	static sf::Font font;
};