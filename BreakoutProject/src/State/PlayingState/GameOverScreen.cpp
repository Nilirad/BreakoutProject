#include "GameOverScreen.h"
#include "PlayingState.h"
#include "../StateID.h"
#include "../../Graphics/FontManager.h"
#include "../../Const/WindowConstants.h"
#include "../../String/Localization.h"
#include "../../ImGui/ImGuiWindows.h"
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/Input/MouseManager.h>
#include <BreakoutEngine/src/StateManager.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <string>

const sf::Time GameOverScreen::MIN_ELAPSED_TIME = sf::seconds(2.f);
const float GameOverScreen::ALPHA_FACTOR = 255.f / MIN_ELAPSED_TIME.asSeconds();

GameOverScreen::GameOverScreen(PlayingState& state)
	: mState(state)
	, mElapsedTime(sf::Time::Zero)
	, mGameOverText()
	, mScoreText()
	, mTryingQuit(false)
{
	mState.mWindow.setMouseCursorVisible(true);
	mState.mWindow.setMouseCursorGrabbed(false);
	
	mGameOverText.setString(Localization::getSfmlString(StringID::GameOver));
	mGameOverText.setCharacterSize(80);
	mGameOverText.setFillColor(sf::Color(255, 255, 255, 0));
	mGameOverText.setFont(FontManager::font);
	auto bounds = mGameOverText.getGlobalBounds();
	mGameOverText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	mGameOverText.setPosition(PX_WINDOW_WIDTH / 2.f, PX_WINDOW_HEIGHT / 2.f);

	mScoreText.setCharacterSize(30);
	mScoreText.setFillColor(sf::Color(255, 255, 255, 0));
	mScoreText.setFont(FontManager::font);
}

void GameOverScreen::handleInput(sf::Window& window) {
	if (mElapsedTime > MIN_ELAPSED_TIME) {
		if (KeyboardManager::getKey() != sf::Keyboard::Unknown
			|| MouseManager::getButton() != sf::Mouse::ButtonCount)
		{
			StateManager::requestStateChange(StateID::MainMenu);
		}
	}
}

void GameOverScreen::update(sf::Time dt){
	mElapsedTime += dt;
	int alpha = (int)(mElapsedTime.asSeconds() * ALPHA_FACTOR);
	if (alpha > 255) {
		alpha = 255;
	}

	mGameOverText.setFillColor(sf::Color(255, 255, 255, alpha));
	mScoreText.setFillColor(sf::Color(255, 255, 255, alpha));
	mScoreText.setString(Localization::getSfmlString(StringID::YourScore) + std::to_string(mState.mScore));

	if (mTryingQuit) {
		ImGuiWindows::showQuitDialog(mState.mWindow, nullptr, &mTryingQuit);
	}
}

void GameOverScreen::draw(sf::RenderWindow& window) {
	window.draw(mGameOverText);
	window.draw(mScoreText);
}

void GameOverScreen::processEvent(sf::Event& event) {
	if (event.type == sf::Event::Closed) {
		mTryingQuit = true;
	}
}
