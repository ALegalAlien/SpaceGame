#include "ProjectileHandler.h"
#include "Definitions.h"
#include "Transform2D.h"
#include <vector>
#include <cmath>
#include "VectorUtils.h"
#include <rlgl.h>

void ProjectileHandler::spawn(Transform2D t, Vector2 velocity, const ProjectileDefinition& def) {
	projectiles.push_back({.t = t, .velocity = velocity, .pDef = &def });
}

void ProjectileHandler::update(float dt) {
	for (Projectile& p : projectiles) {
		p.age += dt;
		float k = std::pow(p.pDef->drag, dt * 60.0f); // draw was tuned at 60 frames per second

		p.velocity = p.velocity + p.pDef->thrust; // Applying thrust if any

		p.t.tx += p.velocity.x * dt; // Calculating new positions for the transform
		p.t.ty += p.velocity.y * dt;

		p.velocity = p.velocity * k; // Applying drag
	}

	// Removing particles that have collided
	for (size_t i = projectiles.size(); i-- > 0;) {  // size_t cannont be less than zero so different decrementing structure
		if (projectiles[i].collided || projectiles[i].age >= projectiles[i].pDef->lifetime) {
			projectiles[i] = projectiles.back();
			projectiles.pop_back();
		}
	}
}

void ProjectileHandler::draw() const {
	rlBegin(RL_TRIANGLES);
	for (const Projectile& p : projectiles) {
		Color c = p.pDef->c;
		rlColor4ub(c.r, c.g, c.b, c.a);

		for (const Vector2& v : p.pDef->mesh) {
			Vector2 w = p.t.apply(v);
			rlVertex2f(w.x, w.y);
		}
	}
	rlEnd();
}