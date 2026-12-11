#pragma once
#include "Transform2D.h"
#include "Definitions.h"
#include <vector>

struct Particle {
	Transform2D t;
	Vector2 velocity;
	float age = 0;
	float wrapThreshold;

	const ParticleDefinition* pDef;
};

class ParticleHandler {
public:
	void spawn(const ParticleDefinition& def, Transform2D t, Vector2 velocity, float wrapThreshold);

	// Updates particle positions and age
	void update(float dt); 

	void draw() const;

private:
	std::vector<Particle> particles;
};

