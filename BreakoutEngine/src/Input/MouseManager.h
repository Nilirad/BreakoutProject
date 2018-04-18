#pragma once

#include "../Common.h"
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>

namespace sf {
	class Window;
}

class BREAKOUT_ENGINE_API MouseManager {
public:
	static void init();

	static void checkButtonPresses();

	static bool isButtonPressed(sf::Mouse::Button button, int firstRepeatDelay, int repeatDelay);

	static bool isButtonPressedSingle(sf::Mouse::Button button);

	static sf::Vector2i getMouseDelta(sf::Window& window, int resetX, int resetY);

	static sf::Mouse::Button getButton();

private:
	static int mButtonHolds[(int)sf::Mouse::ButtonCount];
};