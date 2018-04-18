#pragma once

#include "Common.h"
#include <SFML/System/Time.hpp>

namespace sf {
	class Window;
	class RenderWindow;
	class Event;
}

class BREAKOUT_ENGINE_API Screen {
public:
	/// \brief Handles the input for the current state.
	virtual void handleInput(sf::Window& window) = 0;

	/// \brief Updates the current state.
	/// \param dt How much time to step the simulation.
	virtual void update(sf::Time dt) = 0;

	/// \brief Renders the current state.
	virtual void draw(sf::RenderWindow& window) = 0;

	virtual void processEvent(sf::Event& event) = 0;
};