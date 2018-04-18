#include "State/StateID.h"
#include "State/ScreenID.h"
#include "State/EditorState/EditorState.h"
#include "Constants/WindowConstants.h"
#include "State/StateFactories.h"
#include "State/ScreenFactories.h"
#include "Graphics/TextureManager.h"
#include <BreakoutEngine/src/Application.h>
#include <BreakoutEngine/src/StateManager.h>

int main() {

	StateManager::registerState(StateID::Editor, createEditorState);
	StateManager::setInitialState(StateID::Editor);
	StateManager::registerScreen(ScreenID::Editor, createEditorScreen);
	TextureManager::init();

	Application app(PX_WINDOW_WIDTH, PX_WINDOW_HEIGHT, L"Breakout level editor");
	app.run();
}