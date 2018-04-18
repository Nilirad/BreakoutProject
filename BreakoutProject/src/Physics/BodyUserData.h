#pragma once

enum class GameObjectType {
	Ball,
	Paddle,
	Block,
	Edge,
	PowerUp,
};

struct BodyUserData {
	int entity;
	GameObjectType type;
};