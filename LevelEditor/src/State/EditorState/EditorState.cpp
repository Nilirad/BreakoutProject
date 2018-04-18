#include "EditorState.h"
#include "../ScreenID.h"

EditorState::EditorState(sf::RenderWindow& window)
	: State(window)
{
	push(ScreenID::Editor);
}
