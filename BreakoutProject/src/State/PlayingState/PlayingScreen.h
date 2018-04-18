#pragma once

#include "../../Graphics/DebugDraw.h"
#include "../../Physics/PhysicsSystem.h"
#include "../../ECS/Component.h"
#include <BreakoutEngine/src/Screen.h>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Time.hpp>
#include <vector>

class PlayingState;
class b2Body;
struct BodyUserData;

struct HitBlock {
	b2Body* body;
	bool hitByBall;
};

class PlayingScreen : public Screen {
public:
	PlayingScreen(PlayingState& state);

	virtual void handleInput(sf::Window& window) override;
	virtual void update(sf::Time dt) override;
	virtual void draw(sf::RenderWindow& window) override;
	virtual void processEvent(sf::Event& event) override;

private:
	void loadLevel(unsigned int number);
	void processCollisions();
	void processStickyBallCollision(int tag1, int tag2, b2Body* body1, b2Body* body2, BodyUserData* bud1, BodyUserData* bud2);
	void processPowerUpCollision(int tag1, int tag2, BodyUserData* bud1, BodyUserData* bud2);
	void processHitBlocks(HitBlock blocks[], int count);
	void removePowerUpEffects();
	bool isLevelClear();
	void resetBallPaddle();
	void launchProjectile(Direction direction);
	void activateTrigger(Trigger trigger, float x, float y);

	PlayingState& mState;
	sf::Text mScoreText;
	sf::Text mLivesText;
	World mEcs;
	PhysicsSystem mPhysics;
	sf::Vector2i mMouseMove;
	DebugDraw mDebugDraw;
	sf::Time mGlobalTime;
	sf::Time mFireballTime;
	sf::Time mStickyBallTime;
	sf::Time mProjectileTime;
	int mPaddleID;
	bool mPaused;
	bool mJustPaused;
	bool mTryingQuit;
	int mNumLevels;
	std::vector<int> mBallIDs;
};