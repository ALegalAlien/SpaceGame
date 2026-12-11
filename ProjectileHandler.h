#pragma once
#include "Transform2D.h"
#include "Definitions.h"
#include <vector>

struct Projectile {
	Transform2D t;
	Vector2 velocity;
	bool collided = false;
	float age = 0.0f;
	
	const ProjectileDefinition* pDef;
};

class ProjectileHandler {
public:
	void spawn(Transform2D t, Vector2 velocity, const ProjectileDefinition& def);

	void update(float dt);

	void draw() const;

private:
	std::vector<Projectile> projectiles;
};

