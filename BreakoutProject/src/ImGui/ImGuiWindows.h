#pragma once

namespace sf {
	class RenderWindow;
}

class ImGuiWindows {
public:
	static void showQuitDialog(sf::RenderWindow& window, bool* paused, bool* tryingQuit);
};