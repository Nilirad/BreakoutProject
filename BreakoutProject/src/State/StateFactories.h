#pragma once

#include "MainMenuState/MainMenuState.h"
#include "PlayingState/PlayingState.h"

namespace sf {
	class RenderWindow;
}

static State* createMainMenuState(sf::RenderWindow& window) {
	return new MainMenuState(window);
}

static State* createPlayingState(sf::RenderWindow& window) {
	return new PlayingState(window);
}