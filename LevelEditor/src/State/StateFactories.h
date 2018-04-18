#pragma once

#include "EditorState/EditorState.h"

namespace sf {
	class RenderWindow;
}

static State* createEditorState(sf::RenderWindow& window) {
	return new EditorState(window);
}
