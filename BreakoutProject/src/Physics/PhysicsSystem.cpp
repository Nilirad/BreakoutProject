#include "PhysicsSystem.h"
#include "BodyUserData.h"
#include "../ECS/Component.h"
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <algorithm>

const float PhysicsSystem::PIXEL_FACTOR = 20.f;
const int PhysicsSystem::MAX_CONTACT_POINTS = 2048;

PhysicsSystem::PhysicsSystem(World* ecs)
	: mWorld(b2Vec2_zero)
	, mContactPoints()
	, mContactPointCount(0)
	, mEcs(ecs)
{
	mWorld.SetContactListener(this);
}

void PhysicsSystem::update(sf::Time dt) {
	mWorld.Step(dt.asSeconds(), 8, 3);
}

b2World* PhysicsSystem::getWorld() {
	return &mWorld;
}

int PhysicsSystem::getContactPointCount() {
	return mContactPointCount;
}

void PhysicsSystem::resetContactPointCount() {
	mContactPointCount = 0;
}

ContactPoint* PhysicsSystem::getContactPoints() {
	return mContactPoints;
}

void PhysicsSystem::BeginContact(b2Contact* contact) {
	b2Fixture* fixtureA = contact->GetFixtureA();
	b2Fixture* fixtureB = contact->GetFixtureB();

	if (!fixtureA->IsSensor() && !fixtureB->IsSensor()) {
		return;
	}

	ContactPoint* cp = mContactPoints + mContactPointCount;
	cp->fixtureA = fixtureA;
	cp->fixtureB = fixtureB;
	mContactPointCount++;
}

void PhysicsSystem::PreSolve(b2Contact* contact, const b2Manifold* oldManifold) {
	const b2Manifold* manifold = contact->GetManifold();
	
	if (manifold->pointCount == 0) {
		return;
	}

	b2Fixture* fixtureA = contact->GetFixtureA();
	b2Fixture* fixtureB = contact->GetFixtureB();

	b2Body* body1 = fixtureA->GetBody();
	b2Body* body2 = fixtureB->GetBody();

	b2PointState state1[b2_maxManifoldPoints];
	b2PointState state2[b2_maxManifoldPoints];
	b2GetPointStates(state1, state2, oldManifold, manifold);

	b2WorldManifold worldManifold;
	contact->GetWorldManifold(&worldManifold);

	BodyUserData* bud1 = (BodyUserData*)body1->GetUserData();
	BodyUserData* bud2 = (BodyUserData*)body2->GetUserData();

	// Disable contact if contained in mask.
	if (mEcs->rigidBody[bud1->entity].cancelResponseFlags & mEcs->tags[bud2->entity]
		|| mEcs->rigidBody[bud2->entity].cancelResponseFlags & mEcs->tags[bud1->entity])
	{
		contact->SetEnabled(false);
	}

	for (int i = 0; i < manifold->pointCount && mContactPointCount < MAX_CONTACT_POINTS; i++) {
		ContactPoint* cp = mContactPoints + mContactPointCount;
		cp->fixtureA = fixtureA;
		cp->fixtureB = fixtureB;
		cp->position = worldManifold.points[i];
		cp->normal = worldManifold.normal;
		cp->state = state2[i];
		cp->normalImpulse = manifold->points[i].normalImpulse;
		cp->tangentImpulse = manifold->points[i].tangentImpulse;
		cp->separation = worldManifold.separations[i];
		mContactPointCount++;
	}
}
