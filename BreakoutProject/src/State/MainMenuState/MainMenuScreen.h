#pragma once

#include <BreakoutEngine/src/Screen.h>
#include <SFML/Graphics/Text.hpp>

class MainMenuState;

enum class MenuType { Main, Options };

class MainMenuScreen : public Screen {
public:
	MainMenuScreen(MainMenuState& state);

	virtual void handleInput(sf::Window& window) override;
	virtual void update(sf::Time dt) override;
	virtual void draw(sf::RenderWindow& window) override;
	virtual void processEvent(sf::Event& event) override;

private:
	MainMenuState& mState;
	sf::Text mText;
	sf::Text mScoresText;
	MenuType mMenuType;
	bool mTryingQuit;
};