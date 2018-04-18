#pragma once

#include <BreakoutEngine/src/Screen.h>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

class PlayingState;

class PauseScreen : public Screen {
public:
	PauseScreen(PlayingState& state);

	virtual void handleInput(sf::Window& window) override;
	virtual void update(sf::Time dt) override;
	virtual void draw(sf::RenderWindow& window) override;
	virtual void processEvent(sf::Event& event) override;

private:
	PlayingState& mState;
	sf::Text mPauseText;
	sf::RectangleShape mBackground;
	bool mTryingQuit;
};