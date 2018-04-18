#include "PauseScreen.h"
#include "PlayingState.h"
#include "../StateID.h"
#include "../../Graphics/FontManager.h"
#include "../../Const/WindowConstants.h"
#include "../../String/Localization.h"
#include "../../ImGui/ImGuiWindows.h"
#include <BreakoutEngine/src/StateManager.h>
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/ImGui/imgui.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

PauseScreen::PauseScreen(PlayingState& state)
	: mState(state)
	, mPauseText()
	, mBackground(sf::Vector2f((float)PX_WINDOW_WIDTH, (float)PX_WINDOW_HEIGHT))
	, mTryingQuit(false)
{
	mPauseText.setString(Localization::getSfmlString(StringID::Pause));
	mPauseText.setCharacterSize(50);
	mPauseText.setFillColor(sf::Color::White);
	mPauseText.setFont(FontManager::font);
	auto bounds = mPauseText.getGlobalBounds();
	mPauseText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	mPauseText.setPosition(PX_WINDOW_WIDTH / 2.f, PX_WINDOW_HEIGHT / 2.f);

	mBackground.setFillColor(sf::Color(0, 0, 0, 128));
}

void PauseScreen::handleInput(sf::Window& window) {
	if (KeyboardManager::isKeyPressedSingle(sf::Keyboard::Escape)) {
		mState.requestPop();
	}
}

void PauseScreen::update(sf::Time dt) {
	if (mTryingQuit) {
		ImGuiWindows::showQuitDialog(mState.mWindow, nullptr, &mTryingQuit);
	}

	ImGui::Begin("Pause Menu", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoScrollbar);
	ImGui::SetWindowPos(ImVec2(PX_WINDOW_WIDTH / 2.f - 55.f, PX_WINDOW_HEIGHT / 2.f + 40.f));
	if (ImGui::Button(Localization::getString(StringID::Continue))) {
		mState.requestPop();
	}
	ImGui::SameLine();
	if (ImGui::Button(Localization::getString(StringID::QuitPlaying))) {
		ImGui::OpenPopup(Localization::getString(StringID::QuitPlayingModal));
	}
	if (ImGui::BeginPopupModal(Localization::getString(StringID::QuitPlayingModal), NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::Text(Localization::getString(StringID::QuitPlayingModalText));
		if (ImGui::Button(Localization::getString(StringID::Ok), ImVec2(120, 0))) {
			StateManager::requestStateChange(StateID::MainMenu);
		}
		ImGui::SameLine();
		if (ImGui::Button(Localization::getString(StringID::Cancel), ImVec2(120, 0))) {
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
	ImGui::End();
}

void PauseScreen::draw(sf::RenderWindow& window) {
	window.draw(mBackground);
	window.draw(mPauseText);
}

void PauseScreen::processEvent(sf::Event& event) {
	if (event.type == sf::Event::Closed) {
		mTryingQuit = true;
	}
}
