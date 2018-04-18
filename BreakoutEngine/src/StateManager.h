#pragma once

#include "Common.h"

#include <functional>
#include <map>
#include <vector>

enum class StateID : unsigned int;
enum class ScreenID : unsigned int;

class State;
class Screen;

namespace sf {
	class Window;
	class RenderWindow;
}

class BREAKOUT_ENGINE_API StateManager {
public:
	static void registerState(StateID stateID, std::function<State*(sf::RenderWindow&)> factory);
	static void setInitialState(StateID stateID);
	static void loadInitialState(sf::RenderWindow& window);
	static void loadState(StateID stateID, sf::RenderWindow& window);
	static void requestStateChange(StateID stateID);
	static void applyStateChange(sf::RenderWindow& window);
	static State* getCurrentState();
	static void registerScreen(ScreenID screenID, std::function<Screen*(State&)> factory);
	static std::vector<ScreenID> getScreenIDs(StateID stateID);
	static void setScreenIDs(StateID stateID, std::vector<ScreenID> screenIDs);
	static Screen* loadScreen(ScreenID screenID, State& state);

private:
	static State* mCurrentState;
#pragma warning(push)
#pragma warning(disable : 4251)
	static std::map<StateID, std::function<State*(sf::RenderWindow&)>> mStateFactories;
	static std::map<ScreenID, std::function<Screen*(State&)>> mScreenFactories;
	static std::map<StateID, std::vector<ScreenID>> mScreens;
#pragma warning(pop)
	static StateID mInitialState;
	static StateID mNextState;
};