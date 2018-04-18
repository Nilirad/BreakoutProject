#include "MouseManager.h"
#include <SFML/System/Vector2.hpp>
#include <algorithm>

int MouseManager::mButtonHolds[(int)sf::Mouse::ButtonCount];

void MouseManager::init() {
	std::fill_n(mButtonHolds, (int)sf::Mouse::ButtonCount, 0);
}

void MouseManager::checkButtonPresses() {
	for (int i = 0; i < (int)sf::Mouse::ButtonCount; i++) {
		if (sf::Mouse::isButtonPressed((sf::Mouse::Button)i)) {
			if (mButtonHolds[i] != -1) {
				mButtonHolds[i] += 1;
			}
		}
		else {
			mButtonHolds[i] = 0;
		}
	}
}

bool MouseManager::isButtonPressed(sf::Mouse::Button button, int firstRepeatDelay, int repeatDelay) {
	if (mButtonHolds[(int)button] == 1) {
		return true;
	}
	if (mButtonHolds[(int)button] == firstRepeatDelay - 1) {
		return true;
	}
	if (mButtonHolds[(int)button] > firstRepeatDelay - 1
		&& (mButtonHolds[(int)button] - firstRepeatDelay - 1) % repeatDelay == 0) {
		return true;
	}
	return false;
}

bool MouseManager::isButtonPressedSingle(sf::Mouse::Button button) {
	return mButtonHolds[(int)button] == 1;
}

sf::Vector2i MouseManager::getMouseDelta(sf::Window& window, int resetX, int resetY) {
	sf::Vector2i position = sf::Mouse::getPosition(window);
	position -= sf::Vector2i(resetX, resetY);
	sf::Mouse::setPosition(sf::Vector2i(resetX, resetY), window);
	return position;
}

sf::Mouse::Button MouseManager::getButton() {
	for (int i = 0; i < sf::Mouse::ButtonCount; i++) {
		if (isButtonPressedSingle((sf::Mouse::Button)i)) {
			return (sf::Mouse::Button)i;
		}
	}

	return sf::Mouse::Button::ButtonCount;
}
