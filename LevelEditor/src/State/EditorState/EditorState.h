#pragma once

#include "../../ECS/Component.h"
#include <BreakoutEngine/src/State.h>
#include <BreakoutEngine/src/Common/BlockInfo.h>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <vector>

class EditorState : public State {
	friend class EditorScreen;
public:
	EditorState(sf::RenderWindow& window);
};