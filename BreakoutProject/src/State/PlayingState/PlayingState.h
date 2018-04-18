#pragma once

#include <BreakoutEngine/src/State.h>
#include <SFML/Graphics/View.hpp>
#include <vector>

class PlayingState : public State {
	friend class PlayingScreen;
	friend class PauseScreen;
	friend class GameOverScreen;
	friend class EndingScreen;
public:
	PlayingState(sf::RenderWindow& window);

private:
	static const float MOVE_FACTOR;

	int mCurrentLevel;
	sf::View mView;
	int mScore;
	int mLives;
};