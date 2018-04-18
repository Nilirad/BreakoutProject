#pragma once

#include "ContactPoint.h"
#include <Box2D/Box2D.h>
#include <SFML/System/Time.hpp>
#include <vector>

struct BlockInfo;
struct World;

class PhysicsSystem : public b2ContactListener {
public:
	PhysicsSystem(World* ecs);

	void update(sf::Time dt);
	b2World* getWorld();
	int getContactPointCount();
	void resetContactPointCount();
	ContactPoint* getContactPoints();

	// Callbacks
	virtual void BeginContact(b2Contact* contact) override;
	virtual void PreSolve(b2Contact* contact, const b2Manifold* oldManifold) override;
	
	static const float PIXEL_FACTOR;
	static const int MAX_CONTACT_POINTS;

private:
	b2World mWorld;
	ContactPoint mContactPoints[2048];
	int mContactPointCount;
	World* mEcs;
};