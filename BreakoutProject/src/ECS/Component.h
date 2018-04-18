#pragma once

#include "../Physics/BodyUserData.h"
#include "../Physics/PhysicsSystem.h"
#include "../State/PlayingState/PaddleState.h"
#include <BreakoutEngine/src/Common/BlockInfo.h>
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <Box2D/Box2D.h>
#include <cassert>
#include <cmath>

#include <BreakoutEngine/src/ImGui/imgui.h>

class b2Body;

namespace sf {
	class Drawable;
}

const int MAX_ENTITIES = 512;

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

struct RigidBodyComponent {
	RigidBodyComponent()
		: body(nullptr)
		, cancelResponseFlags(0)
	{}

	b2Body* body;
	int cancelResponseFlags;
};

struct VisualComponent {
	VisualComponent() 
		: drawable(nullptr)
	{}

	sf::Drawable* drawable;
};

struct PowerUpComponent {
	PowerUpComponent()
		: powerUp(PowerUp::None)
	{}

	PowerUp powerUp;
};

struct HealthComponent {
	HealthComponent()
		: hp(0)
	{}

	int hp;
};

struct BallComponent {
	BallComponent()
		: isAttached(true)
		, isSticky(false)
		, isJustLaunched(false)
	{}

	bool isAttached;
	bool isSticky;
	bool isJustLaunched;
};

struct LifetimeComponent {
	LifetimeComponent()
		: time(sf::Time::Zero)
	{}
	
	sf::Time time;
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
		RigidBody = 1 << 1,
		Visual = 1 << 2,
		PowerUp = 1 << 3,
		Health = 1 << 4,
		Ball = 1 << 5,
		Lifetime = 1 << 6,
		Trigger = 1 << 7,
	};
}

namespace Tag {
	enum Tag {
		None = 0,
		Ball = 1 << 0,
		Paddle = 1 << 1,
		Block = 1 << 2,
		PowerUp = 1 << 3,
		Projectile = 1 << 4,
		Cannon = 1 << 5,
		ToDestroy = 1 << 6,
		Shard = 1 << 7,
	};
}

enum class Direction {
	Left,
	Right
};

struct World {
	int mask[MAX_ENTITIES] = { 0 };
	int tags[MAX_ENTITIES] = { 0 };
	TransformComponent transform[MAX_ENTITIES];
	RigidBodyComponent rigidBody[MAX_ENTITIES];
	VisualComponent visual[MAX_ENTITIES];
	PowerUpComponent powerUp[MAX_ENTITIES];
	HealthComponent health[MAX_ENTITIES];
	BallComponent ball[MAX_ENTITIES];
	LifetimeComponent lifetime[MAX_ENTITIES];
	TriggerComponent trigger[MAX_ENTITIES];
};

static int findTaggedEntity(World* world, Tag::Tag tag) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->tags[entity] & tag) {
			return entity;
		}
	}
	return -1;
}

static int allocateEntity(World* world) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] == Component::None) {
			return entity;
		}
	}

	return -1;
}

static void destroyEntity(World* world, b2World* physicsWorld, int& entity) {
	if (world->mask[entity] & Component::RigidBody) {
		physicsWorld->DestroyBody(world->rigidBody[entity].body);
	}
	world->mask[entity] = Component::None;
	world->tags[entity] = Tag::None;
	entity = -1;
}

static void destroyAllEntities(World* world, b2World* physicsWorld) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] & Component::RigidBody) {
			physicsWorld->DestroyBody(world->rigidBody[entity].body);
		}
		world->mask[entity] = Component::None;
		world->tags[entity] = Tag::None;
	}
}

static void destroyDesignedEntities(World* world, b2World* physicsWorld) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->tags[entity] & Tag::ToDestroy) {
			if (world->mask[entity] & Component::RigidBody) {
				physicsWorld->DestroyBody(world->rigidBody[entity].body);
			}
			world->mask[entity] = Component::None;
			world->tags[entity] = Tag::None;
		}
	}
}

static int createBall(World* world, b2World* physicsWorld, int paddleID) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual | Component::Ball;
	world->tags[entity] = Tag::Ball;
	
	// Transform
	float x = world->transform[paddleID].x;
	float y = world->transform[paddleID].y - PADDLE_HEIGHT / 2.f - BALL_RADIUS;
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	world->visual[entity].drawable = new sf::CircleShape(BALL_RADIUS);
	auto circle = ((sf::CircleShape*)(world->visual[entity].drawable));
	circle->setFillColor(sf::Color::White);
	circle->setOrigin(BALL_RADIUS, BALL_RADIUS);

	// Rigid Body
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.linearVelocity = b2Vec2_zero;
	bdef.type = b2_dynamicBody;
	bdef.allowSleep = false;
	bdef.fixedRotation = true;
	bdef.bullet = true;
	bdef.userData = new BodyUserData{ entity, GameObjectType::Ball };
	b2Body* body = physicsWorld->CreateBody(&bdef);
	b2CircleShape shape;
	shape.m_radius = BALL_RADIUS;
	b2FixtureDef fixture;
	fixture.shape = &shape;
	fixture.friction = BALL_FRICTION;
	fixture.density = BALL_DENSITY;
	fixture.restitution = BALL_RESTITUTION;
	body->CreateFixture(&fixture);
	world->rigidBody[entity].body = body;
	world->rigidBody[entity].cancelResponseFlags = Tag::Paddle;

	// Ball
	world->ball[entity] = BallComponent();

	return entity;
}

static int createFreeBall(World* world, b2World* physicsWorld, float x, float y, float angle) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual | Component::Ball;
	world->tags[entity] = Tag::Ball;

	// Transform
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	world->visual[entity].drawable = new sf::CircleShape(BALL_RADIUS);
	auto circle = ((sf::CircleShape*)(world->visual[entity].drawable));
	circle->setFillColor(sf::Color::White);
	circle->setOrigin(BALL_RADIUS, BALL_RADIUS);

	// Rigid Body
	b2Vec2 rotatedVel;
	rotatedVel.x = BALL_VEL.x * std::cos(angle) - BALL_VEL.y * std::sin(angle);
	rotatedVel.y = BALL_VEL.x * std::sin(angle) + BALL_VEL.y * std::cos(angle);

	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.linearVelocity = rotatedVel;
	bdef.type = b2_dynamicBody;
	bdef.allowSleep = false;
	bdef.fixedRotation = true;
	bdef.bullet = true;
	bdef.userData = new BodyUserData{ entity, GameObjectType::Ball };
	b2Body* body = physicsWorld->CreateBody(&bdef);
	b2CircleShape shape;
	shape.m_radius = BALL_RADIUS;
	b2FixtureDef fixture;
	fixture.shape = &shape;
	fixture.friction = BALL_FRICTION;
	fixture.density = BALL_DENSITY;
	fixture.restitution = BALL_RESTITUTION;
	body->CreateFixture(&fixture);
	world->rigidBody[entity].body = body;

	// Ball
	world->ball[entity] = BallComponent();
	world->ball[entity].isAttached = false;

	return entity;
}

static int createLevelEdge(World* world, b2World* physicsWorld) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody;

	// Transform
	world->transform[entity].x = 0.f;
	world->transform[entity].y = 0.f;

	// Rigid Body
	b2BodyDef bdef;
	bdef.userData = new BodyUserData{ entity, GameObjectType::Edge };
	b2Body* body = physicsWorld->CreateBody(&bdef);
	b2Vec2 vs[4];
	vs[0] = LEVEL_EDGE_BL;
	vs[1] = LEVEL_EDGE_TL;
	vs[2] = LEVEL_EDGE_TR;
	vs[3] = LEVEL_EDGE_BR;
	b2ChainShape levelEdgeShape;
	levelEdgeShape.CreateChain(vs, 4);
	body->CreateFixture(&levelEdgeShape, 0.f);
	world->rigidBody[entity].body = body;

	return entity;
}

static int createPaddle(World* world, b2World* physicsWorld) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual;
	world->tags[entity] = Tag::Paddle;

	// Transform
	world->transform[entity].x = PADDLE_START_POS.x;
	world->transform[entity].y = PADDLE_START_POS.y;

	// Visual
	sf::Vector2f paddleDims(PADDLE_WIDTH, PADDLE_HEIGHT);
	world->visual[entity].drawable = new sf::RectangleShape(paddleDims);
	auto rect = ((sf::RectangleShape*)(world->visual[entity].drawable));
	rect->setFillColor(sf::Color::White);
	rect->setOrigin(PADDLE_WIDTH / 2.f, PADDLE_HEIGHT / 2.f);

	// Rigid Body
	b2Body* body = createPaddleBody(physicsWorld, entity);
	world->rigidBody[entity].body = body;

	return entity;
}

static int createBlock(World* world, b2World* physicsWorld, BlockInfo info) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual | Component::PowerUp
		| Component::Trigger | Component::Health;
	world->tags[entity] = Tag::Block;

	// switch block type
	int health;
	sf::Color color;
	switch (info.type) {
	case BlockType::Soft:
		color = sf::Color::Magenta;
		health = 1;
		break;
	case BlockType::Medium:
		color = sf::Color::Cyan;
		health = 2;
		break;
	case BlockType::Hard:
		color = sf::Color::Yellow;
		health = 3;
		break;
	default:
		health = 1;
		break;
	}

	// Transform
	float x = info.x * BLOCK_WIDTH + BLOCK_WIDTH / 2.f;
	float y = info.y * BLOCK_HEIGHT + BLOCK_HEIGHT / 2.f;
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	sf::Vector2f blockDims(BLOCK_WIDTH, BLOCK_HEIGHT);
	world->visual[entity].drawable = new sf::RectangleShape(blockDims);
	auto rect = ((sf::RectangleShape*)(world->visual[entity].drawable));
	rect->setFillColor(color);
	rect->setOrigin(BLOCK_WIDTH / 2.f, BLOCK_HEIGHT / 2.f);
	rect->setOutlineColor(sf::Color::Black);
	rect->setOutlineThickness(-0.05f);

	// Rigid Body
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.userData = new BodyUserData{ entity, GameObjectType::Block };
	b2Body* body = physicsWorld->CreateBody(&bdef);
	b2PolygonShape blockShape;
	blockShape.SetAsBox(BLOCK_WIDTH / 2.f, BLOCK_HEIGHT / 2.f);
	body->CreateFixture(&blockShape, 0.f);
	world->rigidBody[entity].body = body;

	// Power Up
	world->powerUp[entity].powerUp = info.powerUp;

	// Trigger
	world->trigger[entity].trigger = info.trigger;

	// Health
	world->health[entity].hp = health;
	
	return entity;
}

static int createPowerUpItem(World* world, b2World* physicsWorld, float x, float y, PowerUp powerUp) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual | Component::PowerUp;
	world->tags[entity] = Tag::PowerUp;

	// Transform
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	sf::Vector2f powerUpDims(POWER_UP_WIDTH, POWER_UP_HEIGHT);
	world->visual[entity].drawable = new sf::RectangleShape(powerUpDims);
	auto rect = ((sf::RectangleShape*)(world->visual[entity].drawable));
	rect->setFillColor(sf::Color::Green);
	rect->setOrigin(POWER_UP_WIDTH / 2.f, POWER_UP_HEIGHT / 2.f);
	rect->setOutlineColor(sf::Color::Black);
	rect->setOutlineThickness(0.05f);

	// Rigid Body
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.type = b2_dynamicBody;
	bdef.userData = new BodyUserData{ entity, GameObjectType::PowerUp };
	bdef.linearVelocity = POWER_UP_VELOCITY;
	b2Body* body = physicsWorld->CreateBody(&bdef);
	b2PolygonShape blockShape;
	blockShape.SetAsBox(POWER_UP_WIDTH / 2.f, POWER_UP_HEIGHT / 2.f);
	b2FixtureDef fixture;
	fixture.shape = &blockShape;
	fixture.isSensor = true;
	body->CreateFixture(&fixture);
	world->rigidBody[entity].body = body;

	// Power Up
	world->powerUp[entity].powerUp = powerUp;

	return entity;
}

static int createProjectile(World* world, b2World* physicsWorld, int paddleID, Direction direction) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Visual | Component::Lifetime;
	world->tags[entity] = Tag::Projectile;

	b2Vec2 paddlePos = world->rigidBody[paddleID].body->GetPosition();
	int fixtureIdx = (direction == Direction::Left) ? 1 : 2;
	auto fixture = (world->rigidBody[paddleID].body->GetFixtureList());
	for (int i = 0; i < fixtureIdx; i++, fixture = fixture->GetNext());
	auto cannonShape = (b2CircleShape*)(fixture->GetShape());
	float x = cannonShape->m_p.x + paddlePos.x;
	float y = cannonShape->m_p.y + paddlePos.y;

	// Transform
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Visual
	sf::Vector2f projectileDims(PROJECTILE_WIDTH, PROJECTILE_HEIGHT);
	world->visual[entity].drawable = new sf::RectangleShape(projectileDims);
	auto rect = ((sf::RectangleShape*)(world->visual[entity].drawable));
	rect->setFillColor(sf::Color::Green);
	rect->setOrigin(PROJECTILE_WIDTH / 2.f, PROJECTILE_HEIGHT / 2.f);

	// Rigid Body
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.type = b2_dynamicBody;
	bdef.userData = new BodyUserData{ entity };
	bdef.linearVelocity = PROJECTILE_VELOCITY;
	bdef.bullet = true;
	b2Body* body = physicsWorld->CreateBody(&bdef);
	world->rigidBody[entity].body = body;
	b2PolygonShape projectileShape;
	projectileShape.SetAsBox(PROJECTILE_WIDTH / 2.f, PROJECTILE_HEIGHT / 2.f);
	b2FixtureDef fdef;
	fdef.shape = &projectileShape;
	fdef.isSensor = true;
	body->CreateFixture(&fdef);

	// Lifetime
	world->lifetime[entity].time = sf::seconds(10.f);

	return entity;
}

static int createShard(World* world, b2World* physicsWorld, float x, float y, float angle, float density) {
	int entity = allocateEntity(world);
	world->mask[entity] = Component::Transform | Component::RigidBody | Component::Lifetime;
	world->tags[entity] = Tag::Shard;

	// Transform
	world->transform[entity].x = x;
	world->transform[entity].y = y;

	// Rigid Body
	b2Vec2 direction(std::sin(angle), std::cos(angle));
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.type = b2_dynamicBody;
	bdef.userData = new BodyUserData{ entity };
	bdef.linearVelocity = 1000.f * direction;
	bdef.bullet = true;
	bdef.linearDamping = 5.f;
	bdef.gravityScale = 0.f;
	bdef.fixedRotation = true;
	b2Body* body = physicsWorld->CreateBody(&bdef);
	world->rigidBody[entity].body = body;
	b2CircleShape shardShape;
	shardShape.m_radius = 0.05f;
	b2FixtureDef fdef;
	fdef.shape = &shardShape;
	fdef.density = density;
	fdef.friction = 0.f;
	fdef.restitution = 0.99f;
	fdef.filter.groupIndex = -1;
	body->CreateFixture(&fdef);

	// Lifetime
	world->lifetime[entity].time = sf::seconds(1.f);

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
		}
	}
}

static void physicsFunction(World* world, PhysicsSystem* physics, sf::Time dt) {
	// Update simulation
	physics->update(dt);

	// Update transform component
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] & Component::RigidBody) {
			float x = world->rigidBody[entity].body->GetPosition().x;
			float y = world->rigidBody[entity].body->GetPosition().y;
			float rotation = world->rigidBody[entity].body->GetAngle();
			if (world->mask[entity] & Component::Transform) {
				world->transform[entity].x = x;
				world->transform[entity].y = y;
				world->transform[entity].rotation = 57.2958f * rotation;
			}
		}
	}
}

const int PADDLE_MASK = Component::Transform | Component::RigidBody;

static void paddleFunction(World* world, int paddleID, float moveX, sf::Time dt) {
			// Validate paddle movement
			b2Body* paddleBody = world->rigidBody[paddleID].body;
			b2PolygonShape* shape = (b2PolygonShape*)paddleBody->GetFixtureList()->GetShape();
			float halfWidth = shape->m_vertices[1].x;

			float x = world->transform[paddleID].x;
			x += moveX;
			if (x + halfWidth > PLAYFIELD_WIDTH) {
				x = PLAYFIELD_WIDTH - halfWidth;
			}
			else if (x - halfWidth < 0) {
				x = halfWidth;
			}

			// Move rigid body
			float dx = x - paddleBody->GetPosition().x;
			float vx = dx / dt.asSeconds();
			b2Vec2 velocity(vx, 0.f);
			const float MAX_ANGLE = 0.261799f;
			const float NAV_FACTOR = 0.8f;
			const float RAV_FACTOR = 8.f;
			float curAngle = paddleBody->GetAngle();

			if ((abs(curAngle) > MAX_ANGLE) && dx * curAngle > 0.f) {
				paddleBody->SetAngularVelocity(0.f);
			} else if (dx != 0.f) {
				if (dx * curAngle >= 0.f) {
					paddleBody->SetAngularVelocity(NAV_FACTOR * dx);
				} else {
					float angVel = NAV_FACTOR * dx;
					angVel += RAV_FACTOR * (-curAngle);
					paddleBody->SetAngularVelocity(angVel);
				}
			} else {
				paddleBody->SetAngularVelocity(RAV_FACTOR * (-curAngle));
			}
			paddleBody->SetLinearVelocity(velocity);
}

const int BALL_MASK = Component::Transform | Component::RigidBody;

static void ballFunction(World* world, int paddleID) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] & Component::Ball) {
			if (!world->ball[entity].isAttached) {
				b2Body* ballBody = world->rigidBody[entity].body;
				b2Vec2 ballVelocity = ballBody->GetLinearVelocity();
				float speedSq = ballVelocity.LengthSquared();
				const float DAMPING_FACTOR = 4.f;
				const float BALL_SPEED_TOLERANCE = 0.1f;
				const float HORIZONTAL_TRESHOLD = 1.5f;
				const float ANGLE_MULTIPLIER = 3.f;
				const float BALL_FORCE = 2.f;
				if (speedSq != 0.f) {
					b2Vec2 force = ballVelocity;
					if (ballVelocity.y > 0.f && ballVelocity.y < HORIZONTAL_TRESHOLD) {
						float angle = ANGLE_MULTIPLIER * (HORIZONTAL_TRESHOLD - ballVelocity.y);
						b2Vec2 direction(std::sin(angle), std::cos(angle));
						b2Vec2 theForce = BALL_FORCE * direction;
						ballBody->ApplyForce(theForce, b2Vec2_zero, true);
					} else if (ballVelocity.y > -HORIZONTAL_TRESHOLD && ballVelocity.y < 0.f) {
						float angle = ANGLE_MULTIPLIER * (ballVelocity.y + HORIZONTAL_TRESHOLD);
						b2Vec2 direction(std::sin(angle), std::cos(angle));
						b2Vec2 theForce = BALL_FORCE * direction;
						ballBody->ApplyForce(theForce, b2Vec2_zero, true);
					}
					if (speedSq > BALL_SPEED * BALL_SPEED + BALL_SPEED_TOLERANCE) {
						force *= -DAMPING_FACTOR;
						ballBody->ApplyForce(force, b2Vec2_zero, true);
					}
					else if (speedSq < BALL_SPEED * BALL_SPEED - BALL_SPEED_TOLERANCE) {
						force *= DAMPING_FACTOR;
						ballBody->ApplyForce(force, b2Vec2_zero, true);
					}
				}

			}
			else {
				float ballX = world->transform[paddleID].x;
				float paddleY = world->transform[paddleID].y;
				float ballY = paddleY - PADDLE_HEIGHT / 2.f - BALL_RADIUS;
				world->rigidBody[entity].body->SetTransform(b2Vec2(ballX, ballY), 0.f);
			}
		}
	}
}

static void lifetimeFunction(World* world, sf::Time dt) {
	for (int entity = 0; entity < MAX_ENTITIES; entity++) {
		if (world->mask[entity] & Component::Lifetime) {
			world->lifetime[entity].time -= dt;
			if (world->lifetime[entity].time < sf::Time::Zero) {
				world->tags[entity] |= Tag::ToDestroy;
			}
		}
	}
}