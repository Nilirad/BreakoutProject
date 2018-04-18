#pragma once

#include <BreakoutEngine/src/Screen.h>
#include <SFML/Graphics/Text.hpp>

class PlayingState;

class EndingScreen : public Screen {
public:
	EndingScreen(PlayingState& state);

	virtual void handleInput(sf::Window& window) override;
	virtual void update(sf::Time dt) override;
	virtual void draw(sf::RenderWindow& window) override;
	virtual void processEvent(sf::Event& event) override;

private:
	static const sf::Time MIN_ELAPSED_TIME;
	static const sf::Time FULL_OPACITY_TIME;
	static const sf::Time SCORE_START_TIME;
	static const float ALPHA_FACTOR;

	PlayingState& mState;
	sf::Time mElapsedTime;
	sf::Text mCongratText;
	sf::Text mFinishedGameText;
	sf::Text mScoreText;
	bool mTryingQuit;
};
