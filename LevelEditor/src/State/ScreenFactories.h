#pragma once

#include "EditorState/EditorScreen.h"

class EditorState;

static Screen* createEditorScreen(State& state) {
	EditorState& specificTypeState = (EditorState&)state;
	return new EditorScreen(specificTypeState);
}