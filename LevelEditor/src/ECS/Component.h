#pragma once

#include "../Graphics/TextureManager.h"
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <BreakoutEngine/src/Common/BlockInfo.h>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

const int MAX_ENTITIES = 512;

namespace sf {
	class Drawable;
}

struct TransformComponent {
	TransformComponent()
		: x(0)
		, y(0)
		, rotation(0)
	{}

	float x;
	float y;
	float rotation;
};

struct VisualComponent {
	VisualComponent()
		: drawable(nullptr)
		, overlay(nullptr)
	{}

	sf::Drawable* drawable;
	sf::Drawable* overlay;
};

struct PowerUpComponent {
	PowerUpComponent()
		: powerUp(PowerUp::None)
	{}

	PowerUp powerUp;
};

struct BlockInfoIndexComponent {
	size_t idx;
};

struct TriggerComponent {
	TriggerComponent()
		: trigger(Trigger::None)
	{}

	Trigger trigger;
};

namespace Component {
	enum Component {
		None = 0,
		Transform = 1 << 0,
		Visual = 1 << 1,
		PowerUp = 1 << 2,
		BlockInfoIdx = 1 << 3,
		Trigger = 1 << 4,
	};
}

struct World {
	int mask[MAX_ENTITIES] = { 0 };
	TransformComponent transform[MAX_ENTITIES];
	VisualComponent visual[MAX_ENTITIES];
	PowerUpComponent powerUp[MAX_ENTITIES];
	BlockInfoIndexComponent blockInfoIndex[MAX_ENTITIES];
	TriggerComponent trigger[MAX_ENTITIES];
};

static int allocateEntity(World* world) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] == Component::None) {
			return entity;
		}
	}

	return -1;
}

static void destroyEntity(World* world, int entity) {
	world->mask[entity] = Component::None;
}

static void destroyAllEntities(World* world) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		world->mask[entity] = Component::None;
	}
}

static int createBlock(World* world, BlockInfo info, size_t index) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::Visual | Component::PowerUp | Component::BlockInfoIdx
		| Component::Trigger;

	// switch block type
	sf::Color color;
	switch (info.type) {
	case BlockType::Soft:
		color = sf::Color::Magenta;
		break;
	case BlockType::Medium:
		color = sf::Color::Cyan;
		break;
	case BlockType::Hard:
		color = sf::Color::Yellow;
		break;
	default:
		break;
	}
	TextureID textureID;
	switch (info.powerUp) {
	case PowerUp::Fireball:
		textureID = TextureID::Fireball;
		break;
	case PowerUp::LargePaddle:
		textureID = TextureID::LargePaddle;
		break;
	case PowerUp::StickyBall:
		textureID = TextureID::StickyBall;
		break;
	case PowerUp::Life:
		textureID = TextureID::Life;
		break;
	default:
		textureID = TextureID::None;
		break;
	}

	// Transform
	float x = info.x * BLOCK_WIDTH;
	float y = info.y * BLOCK_HEIGHT;
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	sf::Vector2f blockDims(BLOCK_WIDTH, BLOCK_HEIGHT);
	world->visual[entity].drawable = new sf::RectangleShape(blockDims);
	auto rect = ((sf::RectangleShape*)(world->visual[entity].drawable));
	rect->setFillColor(color);
	rect->setOutlineColor(sf::Color::Black);
	rect->setOutlineThickness(-0.05f);
	world->visual[entity].overlay = new sf::RectangleShape();
	auto sprite = ((sf::RectangleShape*)(world->visual[entity].overlay));
	sprite->setSize(sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT));
	sprite->setFillColor(sf::Color::White);
	sprite->setTexture(TextureManager::getTexture(textureID));

	// Power Up
	world->powerUp[entity].powerUp = info.powerUp;

	// Trigger
	world->trigger[entity].trigger = info.trigger;

	// BlockInfo index
	world->blockInfoIndex[entity].idx = index;

	return entity;
}

const int DRAW_MASK = Component::Transform | Component::Visual;

static void drawFunction(World* world, sf::RenderWindow& window) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if ((world->mask[entity] & DRAW_MASK) == DRAW_MASK)
		{
			float x = world->transform[entity].x;
			float y = world->transform[entity].y;
			float rot = world->transform[entity].rotation;
			sf::Transform transform;
			transform.translate(x, y);
			transform.rotate(rot);
			sf::RenderStates states(transform);
			window.draw(*(world->visual[entity].drawable), transform);
			window.draw(*(world->visual[entity].overlay), transform);
		}
	}
}