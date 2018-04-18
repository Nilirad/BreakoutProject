#include "EndingScreen.h"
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

#include <BreakoutEngine/src/ImGui/imgui.h>

const sf::Time EndingScreen::MIN_ELAPSED_TIME = sf::seconds(4.5f);
const sf::Time EndingScreen::FULL_OPACITY_TIME = sf::seconds(2.f);
const sf::Time EndingScreen::SCORE_START_TIME = sf::seconds(1.f);
const float EndingScreen::ALPHA_FACTOR = 255.f / FULL_OPACITY_TIME.asSeconds();

EndingScreen::EndingScreen(PlayingState & state)
	: mState(state)
	, mElapsedTime(sf::Time::Zero)
	, mCongratText()
	, mFinishedGameText()
	, mScoreText()
	, mTryingQuit(false)
{
	mState.mWindow.setMouseCursorVisible(true);
	mState.mWindow.setMouseCursorGrabbed(false);

	mCongratText.setString(Localization::getSfmlString(StringID::Congratulations));
	mCongratText.setCharacterSize(80);
	mCongratText.setFillColor(sf::Color::Transparent);
	mCongratText.setFont(FontManager::font);
	auto bounds = mCongratText.getGlobalBounds();
	mCongratText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	mCongratText.setPosition(PX_WINDOW_WIDTH / 2.f, PX_WINDOW_HEIGHT / 2.f);

	mFinishedGameText.setString(Localization::getSfmlString(StringID::FinishedGame));
	mFinishedGameText.setCharacterSize(60);
	mFinishedGameText.setFillColor(sf::Color::Transparent);
	mFinishedGameText.setFont(FontManager::font);
	bounds = mFinishedGameText.getGlobalBounds();
	mFinishedGameText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	mFinishedGameText.setPosition(PX_WINDOW_WIDTH / 2.f, PX_WINDOW_HEIGHT / 2.f + mCongratText.getCharacterSize());

	mScoreText.setString(Localization::getSfmlString(StringID::Score) + std::to_string(mState.mScore));
	mScoreText.setCharacterSize(40);
	mScoreText.setFillColor(sf::Color::Transparent);
	mScoreText.setFont(FontManager::font);
	mScoreText.setPosition(0.f, 0.f);
}

void EndingScreen::handleInput(sf::Window& window) {
	if (mElapsedTime > MIN_ELAPSED_TIME) {
		if (KeyboardManager::getKey() != sf::Keyboard::Unknown
			|| MouseManager::getButton() != sf::Mouse::ButtonCount)
		{
			StateManager::requestStateChange(StateID::MainMenu);
		}
	}
}

void EndingScreen::update(sf::Time dt) {
	mElapsedTime += dt;
	int alphaSentence = (int)(mElapsedTime.asSeconds() * ALPHA_FACTOR);
	if (alphaSentence > 255) alphaSentence = 255;
	int alphaScore = (int)((mElapsedTime.asSeconds() - SCORE_START_TIME.asSeconds()) * ALPHA_FACTOR);
	if (alphaScore < 0) alphaScore = 0;
	if (alphaScore > 255) alphaScore = 255;

	mCongratText.setFillColor(sf::Color(255, 255, 255, alphaSentence));
	mFinishedGameText.setFillColor(sf::Color(255, 255, 255, alphaSentence));
	mScoreText.setFillColor(sf::Color(255, 255, 255, alphaScore));

	if (mTryingQuit) {
		ImGuiWindows::showQuitDialog(mState.mWindow, nullptr, &mTryingQuit);
	}
}

void EndingScreen::draw(sf::RenderWindow& window) {
	window.draw(mCongratText);
	window.draw(mFinishedGameText);
	window.draw(mScoreText);
}

void EndingScreen::processEvent(sf::Event& event) {
	if (event.type == sf::Event::Closed) {
		mTryingQuit = true;
	}
}
