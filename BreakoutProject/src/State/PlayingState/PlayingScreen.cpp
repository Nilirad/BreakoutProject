#include "PlayingScreen.h"
#include "PlayingState.h"
#include "../ScreenID.h"
#include "../../Const/WindowConstants.h"
#include "../../ECS/Component.h"
#include "../../Physics/PhysicsSystem.h"
#include "../../Graphics/DebugDraw.h"
#include "../../Graphics/FontManager.h"
#include "../../String/Localization.h"
#include "../../ImGui/ImGuiWindows.h"
#include "../../IO/HighScoresFile.h"
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/Input/MouseManager.h>
#include <BreakoutEngine/src/IO/LevelFileManager.h>
#include <SFML/Graphics/View.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <vector>
#include <cmath>

const float PI = 3.14159265358979f;

PlayingScreen::PlayingScreen(PlayingState& state)
	: mState(state)
	, mScoreText()
	, mLivesText()
	, mEcs()
	, mPhysics(&mEcs)
	, mDebugDraw(state.mWindow, state.mView)
	, mMouseMove(0, 0)
	, mFireballTime(sf::Time::Zero)
	, mStickyBallTime(sf::Time::Zero)
	, mProjectileTime(sf::Time::Zero)
	, mPaddleID(-1)
	, mPaused(false)
	, mJustPaused(false)
	, mTryingQuit(false)
	, mNumLevels(0)
	, mBallIDs()
{
	float viewLeft = (float)PX_PLAYFIELD_X / (float)PX_WINDOW_WIDTH;
	float viewTop = (float)PX_PLAYFIELD_Y / (float)PX_WINDOW_HEIGHT;
	float viewWidth = (float)PX_PLAYFIELD_WIDTH / (float)PX_WINDOW_WIDTH;
	float viewHeight = (float)PX_PLAYFIELD_HEIGHT / (float)PX_WINDOW_HEIGHT;
	mState.mView.setViewport(sf::FloatRect(viewLeft, viewTop, viewWidth, viewHeight));
	sf::Mouse::setPosition(sf::Vector2i(PX_WINDOW_WIDTH / 2, PX_WINDOW_HEIGHT / 2), mState.mWindow);

	createLevelEdge(&mEcs, mPhysics.getWorld());
	resetBallPaddle();

	loadLevel(1);

	mPhysics.getWorld()->SetDebugDraw(&mDebugDraw);
	mDebugDraw.SetFlags(b2Draw::e_shapeBit | b2Draw::e_centerOfMassBit | b2Draw::e_pairBit);

	mScoreText.setFont(FontManager::font);
	mScoreText.setCharacterSize(30);
	mScoreText.setFillColor(sf::Color::White);
	mScoreText.setPosition(sf::Vector2f(20.f, 50.f));

	mLivesText.setFont(FontManager::font);
	mLivesText.setCharacterSize(30);
	mLivesText.setFillColor(sf::Color::White);
	mLivesText.setPosition(sf::Vector2f(20.f, 100.f));

	mNumLevels = LevelFileManager::loadNumLevels();
}

void PlayingScreen::handleInput(sf::Window& window) {
	if (mPaused) {
		return;
	}
	
	mMouseMove = MouseManager::getMouseDelta(window, PX_WINDOW_WIDTH / 2, PX_WINDOW_HEIGHT / 2);


	if (MouseManager::isButtonPressedSingle(sf::Mouse::Left)) {
		for each (int ballID in mBallIDs) {
			if (mEcs.ball[ballID].isAttached) {
				mEcs.ball[ballID].isAttached = false;
				mEcs.ball[ballID].isJustLaunched = true;
				mEcs.rigidBody[ballID].cancelResponseFlags &= ~Tag::Paddle;
				mEcs.rigidBody[ballID].body->SetLinearVelocity(b2Vec2(10.f, -10.f));
			} else if (mStickyBallTime > sf::Time::Zero && mEcs.ball[ballID].isAttached) {
				mEcs.ball[ballID].isAttached = false;
				mEcs.ball[ballID].isJustLaunched = true;
				float angle = mEcs.rigidBody[mPaddleID].body->GetAngle() * 4.f;
				b2Vec2 vel(0.f, -50.f);
				b2Vec2 rotVel;
				rotVel.x = vel.x * cos(angle) - vel.y * sin(angle);
				rotVel.y = vel.x * sin(angle) + vel.y * cos(angle);
				mEcs.rigidBody[ballID].body->SetLinearVelocity(rotVel);
			}
		}
	}

	if (KeyboardManager::isKeyPressedSingle(sf::Keyboard::Escape)) {
		mState.requestPush(ScreenID::Pause);
		mPaused = true;
		mJustPaused = true;
	}

	if (KeyboardManager::isKeyPressedSingle(sf::Keyboard::A)) {
		destroyAllEntities(&mEcs, mPhysics.getWorld());
		mState.mCurrentLevel -= 1;
		if (mState.mCurrentLevel <= 0) {
			mState.mCurrentLevel = mNumLevels;
		}
		loadLevel(mState.mCurrentLevel);
		createLevelEdge(&mEcs, mPhysics.getWorld());
		resetBallPaddle();
	}

	if (KeyboardManager::isKeyPressedSingle(sf::Keyboard::D)) {
		destroyAllEntities(&mEcs, mPhysics.getWorld());
		mState.mCurrentLevel += 1;
		if (mState.mCurrentLevel > mNumLevels) {
			mState.mCurrentLevel = 1;
		}
		loadLevel(mState.mCurrentLevel);
		createLevelEdge(&mEcs, mPhysics.getWorld());
		resetBallPaddle();
	}
}

void PlayingScreen::update(sf::Time dt) {
	if (!mJustPaused && mState.mStack.back() == this && !mTryingQuit) {
		mPaused = false;
	}

	if (mTryingQuit) {
		ImGuiWindows::showQuitDialog(mState.mWindow, &mPaused, &mTryingQuit);
	}
	
	if (mPaused) {
		mState.mWindow.setMouseCursorVisible(true);
		mState.mWindow.setMouseCursorGrabbed(false);
		mJustPaused = false;
		return;
	}

	mState.mWindow.setMouseCursorVisible(false);
	mState.mWindow.setMouseCursorGrabbed(true);

	ballFunction(&mEcs, mPaddleID);
	physicsFunction(&mEcs, &mPhysics, dt);

	mFireballTime -= dt;
	mStickyBallTime -= dt;
	mProjectileTime -= dt;

	float moveX = mState.MOVE_FACTOR * (float)mMouseMove.x;
	paddleFunction(&mEcs, mPaddleID, moveX, dt);

	processCollisions();
	mPhysics.resetContactPointCount();

	removePowerUpEffects();

	// Balls processing
	for each (int ballID in mBallIDs) {
		mEcs.ball[ballID].isJustLaunched = false;
	}
	
	// Check ball falling
	bool done = false;
	outer_loop:
	while (!done) {
		for (auto itr = mBallIDs.begin(); itr != mBallIDs.end(); ++itr) {
			int ballID = *itr;

			if (mEcs.transform[ballID].y > PLAYFIELD_HEIGHT + 1.f) {
				mEcs.tags[ballID] |= Tag::ToDestroy;
				mBallIDs.erase(itr);
				goto outer_loop;
			}
		}
		done = true;
	}

	// Death
	if (mBallIDs.empty()) {
		mState.mLives -= 1;

		if (mState.mLives < 0) {
			HighScoresFile::tryInsertScore(mState.mScore);
			mState.requestPop();
			mState.requestPush(ScreenID::GameOver);
		}
		else {
			for (int entity = 0; entity < MAX_ENTITIES; entity++) {
				if (mEcs.tags[entity] & (Tag::PowerUp | Tag::Projectile)) {
					mEcs.tags[entity] |= Tag::ToDestroy;
				}
			}
			resetBallPaddle();
			mFireballTime = sf::Time::Zero;
			mStickyBallTime = sf::Time::Zero;
			mProjectileTime = sf::Time::Zero;
		}
	}

	if (isLevelClear()) {
		destroyAllEntities(&mEcs, mPhysics.getWorld());

		mState.mCurrentLevel += 1;
		if (mState.mCurrentLevel <= mNumLevels) {
			loadLevel(mState.mCurrentLevel);
		} else {
			HighScoresFile::tryInsertScore(mState.mScore);
			mState.requestPop();
			mState.requestPush(ScreenID::Ending);
		}

		createLevelEdge(&mEcs, mPhysics.getWorld());
		resetBallPaddle();
	}

	if (mProjectileTime > sf::Time::Zero) {
		float mod = std::fmod(mProjectileTime.asSeconds(), 0.5f);
		if (mod < 0.01f) {
			launchProjectile(Direction::Left);
		}
	}

	lifetimeFunction(&mEcs, dt);
	destroyDesignedEntities(&mEcs, mPhysics.getWorld());

	ImGui::Begin("Debug");
	ImGui::Text("Fireball: %.1fs", mFireballTime.asSeconds());
	ImGui::Text("Sticky ball: %.1fs", mStickyBallTime.asSeconds());
	ImGui::Text("Bodies: %d", mPhysics.getWorld()->GetBodyCount());
	ImGui::End();
}

void PlayingScreen::draw(sf::RenderWindow& window) {
	window.setView(mState.mView);

	drawFunction(&mEcs, window);
	mPhysics.getWorld()->DrawDebugData();

	window.setView(window.getDefaultView());

	mScoreText.setString(Localization::getSfmlString(StringID::Score) + std::to_string(mState.mScore));
	mLivesText.setString(Localization::getSfmlString(StringID::Lives) + std::to_string(mState.mLives));
	window.draw(mScoreText);
	window.draw(mLivesText);
}

void PlayingScreen::processEvent(sf::Event& event) {
	if (mState.mStack.back() == this && event.type == sf::Event::Closed) {
		mTryingQuit = true;
		mPaused = true;
		mJustPaused = true;
	}
}

void PlayingScreen::loadLevel(unsigned int number) {
	std::vector<BlockInfo> blockInfo = LevelFileManager::loadFromFile(number);

	for each (BlockInfo bi in blockInfo) {
		assert(bi.x >= 0);
		assert(bi.y >= 0);
		assert(bi.x < 20);
		assert(bi.y < 40);
		createBlock(&mEcs, mPhysics.getWorld(), bi);
	}
}

void PlayingScreen::processCollisions() {
	const int maxTbd = 64;
	HitBlock hitBlocks[maxTbd];
	b2Body* hitBlocksOld[maxTbd];
	int hitCount = 0;
	ContactPoint* contactPoints = mPhysics.getContactPoints();

	for (int i = 0; i < mPhysics.getContactPointCount(); i++) {
		assert(hitCount < maxTbd);
		ContactPoint* point = contactPoints + i;
		b2Body* body1 = point->fixtureA->GetBody();
		b2Body* body2 = point->fixtureB->GetBody();
		BodyUserData* bud1 = (BodyUserData*)body1->GetUserData();
		BodyUserData* bud2 = (BodyUserData*)body2->GetUserData();
		int tag1 = mEcs.tags[bud1->entity];
		int tag2 = mEcs.tags[bud2->entity];

		// Add blocks to be destroyed
		if ((tag1 & Tag::Block) && (tag2 & (Tag::Ball | Tag::Projectile | Tag::Shard))) {
			if (tag2 & Tag::Projectile) {
				mEcs.tags[bud2->entity] |= Tag::ToDestroy;
				hitBlocks[hitCount].hitByBall = false;
			} else if (tag2 & Tag::Ball) {
				hitBlocks[hitCount].hitByBall = true;
			} else {
				hitBlocks[hitCount].hitByBall = false;
			}
			hitBlocks[hitCount].body = body1;
			hitBlocksOld[hitCount] = body1;
			hitCount += 1;
		}
		else if ((tag1 & (Tag::Ball | Tag::Projectile | Tag::Shard)) && (tag2 & Tag::Block)) {
			if (tag1 & Tag::Projectile) {
				mEcs.tags[bud1->entity] |= Tag::ToDestroy;
				hitBlocks[hitCount].hitByBall = false;
			} else if (tag1 & Tag::Ball) {
				hitBlocks[hitCount].hitByBall = true;
			} else {
				hitBlocks[hitCount].hitByBall = false;
			}
			hitBlocks[hitCount].body = body2;
			hitBlocksOld[hitCount] = body2;
			hitCount += 1;
		}

		processStickyBallCollision(tag1, tag2, body1, body2, bud1, bud2);
		processPowerUpCollision(tag1, tag2, bud1, bud2);
	}
	processHitBlocks(hitBlocks, hitCount);
}

void PlayingScreen::processStickyBallCollision(int tag1, int tag2, b2Body* body1, b2Body* body2, BodyUserData* bud1, BodyUserData* bud2) {
	int ballID;
	if (mEcs.tags[bud1->entity] & Tag::Ball) {
		ballID = bud1->entity;
	} else if (mEcs.tags[bud2->entity] & Tag::Ball) {
		ballID = bud2->entity;
	} else {
		ballID = -1;
	}

	if (ballID > -1) {
		if (mStickyBallTime.asSeconds() > 0.f && !mEcs.ball[ballID].isJustLaunched) {
			if ((tag1 & Tag::Ball) && (tag2 & Tag::Paddle)) {
				body1->SetLinearVelocity(b2Vec2_zero);
				mEcs.ball[bud1->entity].isAttached = true;
			}
			else if ((tag1 & Tag::Paddle) && (tag2 & Tag::Ball)) {
				body2->SetLinearVelocity(b2Vec2_zero);
				mEcs.ball[bud2->entity].isAttached = true;
			}
		}
	}
}

void PlayingScreen::processPowerUpCollision(int tag1, int tag2, BodyUserData* bud1, BodyUserData* bud2) {
	if ((tag1 & Tag::Paddle && tag2 & Tag::PowerUp)
		|| (tag1 & Tag::PowerUp && tag2 & Tag::Paddle))
	{
		mState.mScore += 300;
		BodyUserData* itemPowerUp;
		BodyUserData* itemPaddle;
		if (tag1 & Tag::PowerUp) {
			itemPowerUp = bud1;
			itemPaddle = bud2;
		}
		else {
			itemPowerUp = bud2;
			itemPaddle = bud1;
		}

		// TODO: Wrap into a function.
		switch (mEcs.powerUp[itemPowerUp->entity].powerUp) {
		case PowerUp::Fireball: {
			printf("Picked FIREBALL!\n");
			for each (int ballID in mBallIDs) {
				mEcs.rigidBody[ballID].cancelResponseFlags |= Tag::Block;
				const sf::Time FIREBALL_TIME = sf::seconds(20.f);
				mFireballTime = FIREBALL_TIME;
				auto shape = (sf::CircleShape*)mEcs.visual[ballID].drawable;
				shape->setFillColor(sf::Color(255, 165, 0));
			}
			break;
		}
		case PowerUp::LargePaddle: {
			printf("Picked LARGE PADDLE!\n");
			b2Body* body = mEcs.rigidBody[mPaddleID].body;
			float x = body->GetPosition().x;
			float y = body->GetPosition().y;
			float angle = body->GetAngle();
			mPhysics.getWorld()->DestroyBody(body);
			mEcs.rigidBody[mPaddleID].body = createPaddleBody(mPhysics.getWorld(), mPaddleID,
				PaddleState::Long, x, y, angle);
			sf::RectangleShape* rect = (sf::RectangleShape*)(mEcs.visual[mPaddleID].drawable);
			sf::Vector2f rectSize(PADDLE_LONG_WIDTH, PADDLE_HEIGHT);
			rect->setSize(rectSize);
			rect->setOrigin(PADDLE_LONG_WIDTH / 2.f, PADDLE_HEIGHT / 2.f);
			break;
		}
		case PowerUp::StickyBall: {
			printf("Picked STICKY BALL!\n");
			const sf::Time STICKY_BALL_TIME = sf::seconds(10.f);
			mStickyBallTime = STICKY_BALL_TIME;
			for each (int ballID in mBallIDs) {
				mEcs.ball[ballID].isSticky = true;
				mEcs.rigidBody[ballID].cancelResponseFlags |= Tag::Paddle;
			}
			break;
		}
		case PowerUp::Life: {
			printf("Picked LIFE!\n");
			mState.mLives += 1;
			break;
		}
		case PowerUp::Projectiles: {
			printf("Picked PROJECTILES!\n");
			const sf::Time PROJECTILE_TIME = sf::seconds(10.f);
			mProjectileTime = PROJECTILE_TIME;
			break;
		}
		default:
			break;
		}

		mEcs.tags[itemPowerUp->entity] |= Tag::ToDestroy;
	}
}

void PlayingScreen::processHitBlocks(HitBlock blocks[], int count) {
	std::sort(blocks, blocks + count, [](HitBlock a, HitBlock b) { return b.body < a.body; }); // duplicates must be grouped.

	// process blocks skipping duplicates.
	int i = 0;
	while (i < count) {
		b2Body* b = blocks[i].body;

		i += 1;
		while (i < count && blocks[i].body == b) {
			i += 1;
		}

		int entity = ((BodyUserData*)b->GetUserData())->entity;
		mEcs.health[entity].hp -= 1;
		mState.mScore += 100;

		if (mEcs.health[entity].hp <= 0 || (mFireballTime > sf::Time::Zero && blocks[i].hitByBall)) {
			float blockX = mEcs.transform[entity].x;
			float blockY = mEcs.transform[entity].y;
			PowerUp powerUp = mEcs.powerUp[entity].powerUp;
			Trigger trigger = mEcs.trigger[entity].trigger;
			if (powerUp != PowerUp::None) {
				createPowerUpItem(&mEcs, mPhysics.getWorld(), blockX, blockY, powerUp);
			}
			if (trigger != Trigger::None) {
				activateTrigger(trigger, blockX, blockY);
			}
			mEcs.tags[entity] |= Tag::ToDestroy;
		}
	}
}

void PlayingScreen::removePowerUpEffects() {
	if (mFireballTime.asSeconds() < 0.f) {
		for each (int ballID in mBallIDs) {
			mEcs.rigidBody[ballID].cancelResponseFlags &= ~Tag::Block;
			auto shape = (sf::CircleShape*)mEcs.visual[ballID].drawable;
			shape->setFillColor(sf::Color::White);
		}
	}

	if (mStickyBallTime.asSeconds() < 0.f) {
		for each (int ballID in mBallIDs) {
			if (mEcs.ball[ballID].isSticky) {
				mEcs.ball[ballID].isSticky = false;
				mEcs.rigidBody[ballID].cancelResponseFlags &= ~Tag::Paddle;
				if (mEcs.ball[ballID].isAttached) {
					mEcs.ball[ballID].isAttached = false;
					mEcs.rigidBody[ballID].body->SetLinearVelocity(b2Vec2(10.f, -10.f));
				}
			}
		}
	}
}

bool PlayingScreen::isLevelClear() {
	return (findTaggedEntity(&mEcs, Tag::Block) == -1);
}

void PlayingScreen::resetBallPaddle() {
	if (!mBallIDs.empty()) {
		for each (int ballID in mBallIDs) {
			mEcs.tags[ballID] |= Tag::ToDestroy;
		}
		mBallIDs.clear();
	}

	if (mPaddleID > -1) {
		mEcs.tags[mPaddleID] |= Tag::ToDestroy;
	}

	mPaddleID = createPaddle(&mEcs, mPhysics.getWorld());
	int ballID = createBall(&mEcs, mPhysics.getWorld(), mPaddleID);
	mBallIDs.push_back(ballID);
	mFireballTime = sf::Time::Zero;
	mStickyBallTime = sf::Time::Zero;
	mProjectileTime = sf::Time::Zero;
}

void PlayingScreen::launchProjectile(Direction direction) {
	printf("Fire!\n");
	createProjectile(&mEcs, mPhysics.getWorld(), mPaddleID, Direction::Left);
}

void PlayingScreen::activateTrigger(Trigger trigger, float x, float y) {
	switch (trigger){
	case Trigger::Bomb: {
		const int NUM_PARTICLES = 64;
			for (int i = 0; i < NUM_PARTICLES; i++) {
				float angle = 2.f * PI * (float)i / NUM_PARTICLES;
				const float density = 1000.f / NUM_PARTICLES;
				createShard(&mEcs, mPhysics.getWorld(), x, y, angle, density);
			}
	}
		break;
	case Trigger::Balls:
		for (int i = 0; i < 4; i++) {
			float angle = 2.f * PI * (float)i / 10.f;
			int ballID = createFreeBall(&mEcs, mPhysics.getWorld(), x, y, angle);
			mBallIDs.push_back(ballID);
		}
		break;
	default:
		break;
	}
}
