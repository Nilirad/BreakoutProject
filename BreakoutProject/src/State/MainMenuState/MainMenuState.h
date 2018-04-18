#pragma once

#include <BreakoutEngine/src/State.h>

class MainMenuState : public State {
	friend class MainMenuScreen;
public:
	MainMenuState(sf::RenderWindow& window);
};