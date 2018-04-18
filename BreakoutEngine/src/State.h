#pragma once

#include "Common.h"
#include <SFML/System/Time.hpp>
#include <map>
#include <functional>
#include <vector>
#include <queue>

enum class ScreenID : unsigned int;

class Screen;
struct ImGuiIO;

namespace sf {
	class Window;
	class RenderWindow;
	class Event;
}
	
class BREAKOUT_ENGINE_API State {
public:
	State(sf::RenderWindow& window);
	
	/// \brief Handles the input for the current state.
	void handleInput(sf::Window& window, ImGuiIO& io);

	/// \brief Updates the current state.
	/// \param dt How much time to step the simulation.
	void update(sf::Time dt);

	/// \brief Renders the current state.
	void draw(sf::RenderWindow& window);

	void processEvent(sf::Event& event);

	void requestPop();
	void requestPush(ScreenID screenID);
	void push(ScreenID screenID);
	void pop();
	void addCommand(ScreenID command);
	void processPendingList();
	bool isEmpty();

protected:
	sf::RenderWindow& mWindow;
	std::vector<Screen*> mStack;
	std::queue<ScreenID> mPendingList;
};