#pragma once

enum class BlockType {
	Soft,
	Medium,
	Hard,
};

enum class PowerUp {
	None,
	Fireball,
	LargePaddle,
	StickyBall,
	Life,
	Projectiles,
};

enum class Trigger {
	None,
	Bomb,
	Balls,
};

struct BlockInfo {
public:
	BlockInfo()
		: x(0)
		, y(0)
		, type(BlockType::Soft)
		, powerUp(PowerUp::None)
		, trigger(Trigger::None)
	{
	}

	int x;
	int y;
	BlockType type;
	PowerUp powerUp;
	Trigger trigger;
};