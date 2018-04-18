#include "Application.h"
#include "Input/KeyboardManager.h"
#include "Input/MouseManager.h"
#include "StateManager.h"
#include "State.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui-SFML.h"
#include <SFML/Window/Event.hpp>

Application::Application(int width, int height, const wchar_t* windowTitle)
	: mWindow(sf::VideoMode(width, height), windowTitle)
	, mWindowHasFocus(true)
{
	ImGui::SFML::Init(mWindow);
	KeyboardManager::init();
	MouseManager::init();
}

void Application::run() {
	StateManager::loadInitialState(mWindow);

	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	ImGui::SFML::Update(mWindow, FRAME_TIME);
	while (mWindow.isOpen()) {
		processEvents();
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > FRAME_TIME) {
			timeSinceLastUpdate -= FRAME_TIME;
			processEvents();
			handleInput();
			update(FRAME_TIME);
		}
		render();
	}
}

void Application::processEvents() {
	sf::Event event;
	while (mWindow.pollEvent(event)) {
		ImGui::SFML::ProcessEvent(event);

		if (mWindowHasFocus) {
			StateManager::getCurrentState()->processEvent(event);
		}
		
		switch (event.type)
		{
		case sf::Event::GainedFocus:
			mWindowHasFocus = true;
			break;
		case sf::Event::LostFocus:
			mWindowHasFocus = false;
			break;
		default:
			break;
		}

	}
}

void Application::handleInput() {
	ImGuiIO& io = ImGui::GetIO();

	KeyboardManager::checkKeyPresses();
	MouseManager::checkButtonPresses();
	StateManager::getCurrentState()->handleInput(mWindow, io);
}

void Application::render() {
	mWindow.clear();

	StateManager::getCurrentState()->draw(mWindow);
	ImGui::SFML::Render(mWindow);

	mWindow.display();
}

void Application::update(sf::Time dt) {
	ImGui::SFML::Update(mWindow, dt);

	StateManager::getCurrentState()->update(dt);
	StateManager::applyStateChange(mWindow);
}
