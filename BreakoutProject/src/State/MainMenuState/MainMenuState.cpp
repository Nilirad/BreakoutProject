#include "MainMenuState.h"
#include "../ScreenID.h"

MainMenuState::MainMenuState(sf::RenderWindow& window)
	: State(window)
{
	push(ScreenID::MainMenu);
}
