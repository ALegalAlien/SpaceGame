#pragma once
#include "Transform2D.h"
#include "Definitions.h"
#include <vector>

struct Projectile {
	Transform t;
	Vector2 velocity;
	bool collided = false;
	
	const ProjectileDefinition* pDef;
};

class ProjectileHandler {
public:
	void spawn(Transform2D t, Vector2 velocity, Vector2 thrust, const ProjectileDefinition& def);

	void update(float dt);

	void draw() const;

private:
	std::vector<Projectile> projectiles;
};

