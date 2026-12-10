#include "ParticleHandler.h"
#include <raylib.h>
#include <rlgl.h>
#include <vector>
#include <cmath>
#include "MathUtils.h"
#include "VectorUtils.h"
#include "Transform2D.h"


void ParticleHandler::spawn(const ParticleDefinition& def, Transform2D t, Vector2 velocity, float wrapThreshold) {
	particles.push_back({ t, velocity, 0.0f, wrapThreshold, &def });
}

// Updates particle positions and age
void ParticleHandler::update(float dt) {

	for (Particle& p : particles) {
		float k = std::pow(p.pDef->drag, dt * 60.0f); // drag was tuned at 60 frames per second

		p.age += dt; // age the particle
		p.t.tx += p.velocity.x * dt;
		p.t.ty += p.velocity.y * dt;

		p.velocity = p.velocity * k;

		// Handle potential wrapping here to avoid needing to reloop over particles -- don't need to worry about staleness so can set the coordinate directly
		p.t.tx = wrapCoordinate(p.t.tx, p.wrapThreshold, (float)GetScreenWidth());
		p.t.ty = wrapCoordinate(p.t.ty, p.wrapThreshold, (float)GetScreenHeight());
	}

	// Handling the older particles
	for (size_t i = particles.size(); i-- > 0;) {              // size_t cannont be less than zero so different decrementing structure
		if (particles[i].age >= particles[i].pDef->lifetime) {
			particles[i] = particles.back();
			particles.pop_back();
		}
	}
}

void ParticleHandler::draw() const {
	rlBegin(RL_TRIANGLES);
	for (const Particle& p : particles) {
		float life = 1.0f;
		if (p.pDef->fades) life = 1.0f - p.age / p.pDef->lifetime; // Starts at 1 -> 0 as approaches lifetime
		const Color& c = p.pDef->c;

		rlColor4ub(c.r, c.g, c.b, (unsigned char)(c.a * life));
		for (const Vector2& v : p.pDef->mesh) {
			Vector2 w = p.t.apply(v);
			rlVertex2f(w.x, w.y);
		}
	}
	rlEnd();
}