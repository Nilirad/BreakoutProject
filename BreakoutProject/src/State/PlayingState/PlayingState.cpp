#include "PlayingState.h"
#include "../ScreenID.h"
#include "../../Const/WindowConstants.h"
#include "../../Physics/PhysicsSystem.h"
#include "../../Graphics/FontManager.h"
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/Input/MouseManager.h>
#include <BreakoutEngine/src/IO/LevelFileManager.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Mouse.hpp>
#include <vector>
#include <string>
#include <cassert>

const float PlayingState::MOVE_FACTOR = 0.06f;

PlayingState::PlayingState(sf::RenderWindow& window)
	: State(window)
	, mCurrentLevel(1)
	, mView(sf::FloatRect(0.f, 0.f, PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT))
	, mScore(0)
	, mLives(2)
{
	push(ScreenID::Playing);
}