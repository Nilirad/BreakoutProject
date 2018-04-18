#pragma once

#include "../../Physics/BodyUserData.h"
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <Box2D/Dynamics/b2Body.h>
#include <Box2D/Collision/Shapes/b2PolygonShape.h>

enum class PaddleState {
	Normal,
	Long,
};

static b2Body* createPaddleBody(b2World* physicsWorld, int entity, PaddleState state = PaddleState::Normal,
	float x = PADDLE_START_POS.x, float y = PADDLE_START_POS.y, float angle = 0.f)
{
	float paddleWidth = (state == PaddleState::Normal) ? PADDLE_WIDTH : PADDLE_LONG_WIDTH;
	
	b2BodyDef bdef;
	bdef.position.Set(x, y);
	bdef.angle = angle;
	bdef.type = b2_kinematicBody;
	bdef.userData = new BodyUserData{ entity, GameObjectType::Paddle };
	b2Body* body = physicsWorld->CreateBody(&bdef);

	b2CircleShape cannonShape;
	cannonShape.m_p.Set(paddleWidth / 2.f, 0.f);
	cannonShape.m_radius = 1.f;
	b2FixtureDef fdef;
	fdef.filter.maskBits = 0x0000;
	fdef.shape = &cannonShape;
	

	b2PolygonShape paddleShape;
	paddleShape.SetAsBox(paddleWidth / 2.f, PADDLE_HEIGHT / 2.f);
	body->CreateFixture(&fdef);
	cannonShape.m_p.Set(-paddleWidth / 2.f, 0.f);
	body->CreateFixture(&fdef);
	body->CreateFixture(&paddleShape, 0.f);
	return body;
}