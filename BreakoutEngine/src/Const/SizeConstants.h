#pragma once

#include <Box2D/Box2D.h>

// SIZE
const float BALL_RADIUS = 0.5f;
const float PADDLE_WIDTH = 10.f;
const float PADDLE_LONG_WIDTH = 15.f;
const float PADDLE_HEIGHT = 0.5f;
const float PADDLE_DISTANCE_FROM_BOTTOM = 0.5f;
const float BLOCK_WIDTH = 2.f;
const float BLOCK_HEIGHT = 1.f;
const float PLAYFIELD_WIDTH = 40.f;
const float PLAYFIELD_HEIGHT = 40.f;
const float POWER_UP_WIDTH = 2.f;
const float POWER_UP_HEIGHT = 2.f;
const float PROJECTILE_WIDTH = 0.25f;
const float PROJECTILE_HEIGHT = 0.5f;

// POSITION
const b2Vec2 BALL_START_POS(20.f, 20.f);
const b2Vec2 BALL_VEL(0.f, -20.f);
const float BALL_SPEED = 20.f;
const b2Vec2 PADDLE_START_POS(PLAYFIELD_WIDTH / 2.f, PLAYFIELD_HEIGHT - PADDLE_DISTANCE_FROM_BOTTOM);
const b2Vec2 LEVEL_EDGE_TL(0.f, 0.f);
const b2Vec2 LEVEL_EDGE_TR(PLAYFIELD_WIDTH, 0.f);
const b2Vec2 LEVEL_EDGE_BR(PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT);
const b2Vec2 LEVEL_EDGE_BL(0.f, PLAYFIELD_HEIGHT);
const b2Vec2 POWER_UP_VELOCITY(0.f, 3.f);
const b2Vec2 PROJECTILE_VELOCITY(0.f, -10.f);

// FIXTURE
const float BALL_DENSITY = 1.f;
const float BALL_FRICTION = 0.0f;
const float BALL_RESTITUTION = 1.f;