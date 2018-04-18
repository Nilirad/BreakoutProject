#include "State/StateID.h"
#include "State/ScreenID.h"
#include "State/StateFactories.h"
#include "State/ScreenFactories.h"
#include "State/PlayingState/PlayingState.h"
#include "Const/WindowConstants.h"
#include "Graphics/FontManager.h"
#include "String/Localization.h"
#include "IO/HighScoresFile.h"
#include <BreakoutEngine/src/Application.h>
#include <BreakoutEngine/src/StateManager.h>

int main() {
	StateManager::registerState(StateID::MainMenu, createMainMenuState);
	StateManager::registerState(StateID::Playing, createPlayingState);

	StateManager::setInitialState(StateID::MainMenu);

	StateManager::registerScreen(ScreenID::MainMenu, createMainMenuScreen);
	StateManager::registerScreen(ScreenID::Playing, createPlayingScreen);
	StateManager::registerScreen(ScreenID::Pause, createPauseScreen);
	StateManager::registerScreen(ScreenID::GameOver, createGameOverScreen);
	StateManager::registerScreen(ScreenID::Ending, createEndingScreen);
	
	FontManager::init();
	Localization::init();
	HighScoresFile::init();

	Application app(PX_WINDOW_WIDTH, PX_WINDOW_HEIGHT, L"Breakout");
	app.run();
}