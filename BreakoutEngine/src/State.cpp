#include "State.h"
#include "StateManager.h"
#include "Screen.h"
#include "ImGui/imgui.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

State::State(sf::RenderWindow& window) 
	: mStack()
	, mPendingList()
	, mWindow(window)
{
}

void State::handleInput(sf::Window& window, ImGuiIO& io) {
	if (io.WantCaptureMouse) {
		return;
	}

	for each (Screen* screen in mStack) {
		screen->handleInput(window);
	}
}

void State::update(sf::Time dt) {
	for each (Screen* screen in mStack) {
		screen->update(dt);
	}
	processPendingList();
}

void State::draw(sf::RenderWindow& window) {
	for each (Screen* screen in mStack) {
		screen->draw(window);
	}
}

void State::processEvent(sf::Event& event) {
	for each (Screen* screen in  mStack) {
		screen->processEvent(event);
	}
}

void State::requestPop() {
	mPendingList.push((ScreenID)0);
}

void State::requestPush(ScreenID screenID) {
	mPendingList.push(screenID);
}

void State::push(ScreenID screenID) {
	Screen* screenInstance = StateManager::loadScreen(screenID, *this);
	mStack.push_back(screenInstance);
}

void State::pop() {
	if (!mStack.empty()) {
		Screen* popped = mStack.back();
		mStack.pop_back();
		delete popped;
	}
}

void State::addCommand(ScreenID command) {
	mPendingList.push(command);
}

void State::processPendingList() {
	while (mPendingList.size() > 0) {
		ScreenID command = mPendingList.front();
		mPendingList.pop();

		if (command == (ScreenID)0) {
			pop();
		}
		else {
			push(command);
			//mStack.back()->start();
		}
	}
}

bool State::isEmpty() {
	return mStack.empty();
}
