#include "MainMenuScreen.h"
#include "MainMenuState.h"
#include "../StateID.h"
#include "../ScreenID.h"
#include "../../Const/WindowConstants.h"
#include "../../Graphics/FontManager.h"
#include "../../String/Localization.h"
#include "../../ImGui/ImGuiWindows.h"
#include "../../IO/HighScoresFile.h"
#include <BreakoutEngine/src/ImGui/imgui.h>
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/StateManager.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

MainMenuScreen::MainMenuScreen(MainMenuState& state)
	: mState(state)
	, mText()
	, mScoresText()
	, mMenuType(MenuType::Main)
	, mTryingQuit(false)
{
	mText.setString(Localization::getSfmlString(StringID::Title));
	mText.setCharacterSize(30);
	mText.setFillColor(sf::Color::White);
	mText.setFont(FontManager::font);
	auto bounds = mText.getGlobalBounds();
	mText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	mText.setPosition(PX_WINDOW_WIDTH / 2.f, PX_WINDOW_HEIGHT / 2.f);

	mScoresText.setFont(FontManager::font);
	mScoresText.setFillColor(sf::Color::White);
	mScoresText.setCharacterSize(20);
	mScoresText.setPosition(sf::Vector2f(0.f, 0.f));
	std::string scoresString;
	for (int i = 0; i < NUM_SCORES; i++) {
		scoresString += std::to_string(HighScoresFile::getScore(i)) + "\n";
	}
	mScoresText.setString(scoresString);
}

void MainMenuScreen::handleInput(sf::Window& window) {
}

void MainMenuScreen::update(sf::Time dt) {
	ImGui::Begin("Main Menu", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoScrollbar);
	ImGui::SetWindowPos(ImVec2(PX_WINDOW_WIDTH / 2.f - 20.f, PX_WINDOW_HEIGHT / 2.f + 40.f));
	if (mMenuType == MenuType::Main) {
		if (ImGui::Button(Localization::getString(StringID::Play))) {
			StateManager::requestStateChange(StateID::Playing);
		}
		if (ImGui::Button(Localization::getString(StringID::Options))) {
			mMenuType = MenuType::Options;
		}
		if (ImGui::Button(Localization::getString(StringID::QuitApp))) {
			mTryingQuit = true;
		}
	} else if (mMenuType == MenuType::Options) {
		if (ImGui::Button(Localization::getString(StringID::Back))) {
			mMenuType = MenuType::Main;
		}
		auto langPtr = (int*)Localization::getLanguagePtr();
		if (ImGui::Combo(Localization::getString(StringID::Language), langPtr, "English\0Italiano\0\0")) {
			Localization::saveToFile();
		}
	}
	ImGui::End();

	if (mTryingQuit) {
		ImGuiWindows::showQuitDialog(mState.mWindow, nullptr, &mTryingQuit);
	}
}

void MainMenuScreen::draw(sf::RenderWindow& window) {
	window.setView(window.getDefaultView());
	window.draw(mText);
	window.draw(mScoresText);
}

void MainMenuScreen::processEvent(sf::Event& event) {
	if (event.type == sf::Event::Closed) {
		mTryingQuit = true;
	}
}
