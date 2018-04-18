#include "StateManager.h"
#include "State.h"

State* StateManager::mCurrentState;
std::map<StateID, std::function<State*(sf::RenderWindow&)>> StateManager::mStateFactories =
	std::map<StateID, std::function<State*(sf::RenderWindow&)>>();
std::map<ScreenID, std::function<Screen*(State&)>> StateManager::mScreenFactories =
	std::map<ScreenID, std::function<Screen*(State&)>>();
std::map<StateID, std::vector<ScreenID>> StateManager::mScreens =
	std::map<StateID, std::vector<ScreenID>>();
StateID StateManager::mInitialState;
StateID StateManager::mNextState;

void StateManager::registerState(StateID stateID, std::function<State*(sf::RenderWindow&)> factory) {
	mStateFactories[stateID] = factory;
}

void StateManager::setInitialState(StateID stateID) {
	mInitialState = stateID;
}

void StateManager::loadInitialState(sf::RenderWindow& window) {
	loadState(mInitialState, window);
}

void StateManager::loadState(StateID stateID, sf::RenderWindow& window) {
	delete mCurrentState;
	auto f = mStateFactories[stateID];
	mCurrentState = f(window);
}

void StateManager::requestStateChange(StateID stateID) {
	mNextState = stateID;
}

void StateManager::applyStateChange(sf::RenderWindow& window) {
	if (mNextState != (StateID)0) {
		loadState(mNextState, window);
		mNextState = (StateID)0;
	}
}

State* StateManager::getCurrentState() {
	return mCurrentState;
}

void StateManager::registerScreen(ScreenID screenID, std::function<Screen*(State&)> factory) {
	mScreenFactories[screenID] = factory;
}

std::vector<ScreenID> StateManager::getScreenIDs(StateID stateID){
	return mScreens[stateID];
}

void StateManager::setScreenIDs(StateID stateID, std::vector<ScreenID> screenIDs) {
	mScreens[stateID] = screenIDs;
}

Screen* StateManager::loadScreen(ScreenID screenID, State& state) {
	auto f = mScreenFactories[screenID];
	return f(state);
}
