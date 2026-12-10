#pragma once
#include <raylib.h>
#include <vector>

// Particle Definitions //

// Base Particle Struct
struct ParticleDefinition {
	float scale;    // in m
	Color c;
	float lifetime; // in seconds
	bool  fades;     // describes if it fades as it ages
	float drag;

	std::vector<Vector2> mesh; // Local space, triangles (3 each)
};

struct ThrustTrailDefinition : ParticleDefinition {
	float exhaustSpeed; // backward speed relative to the ship
	float spawnInterval; // seconds between generation - must be greater than 0
};

//Ship Definitions

struct ShipDefinition {
	float mass;                // in kg
	float thrust;              // expressed as a force
	float scale;               // in m
	float wrapThreshold;       // how far offscreen does it move from and to when wrapping;
	Color c;
	float drag;                // drag factor
	float turnSpeed;           // radians per second

	std::vector<Vector2> mesh; // Local Space,  stores as triangles (3 each)

	Vector2 thrustOutPos;
	const ThrustTrailDefinition& thrustDef;
};


// Definition Function Declarations
namespace ThrustTrails {
	const ThrustTrailDefinition& baseThrustTrail();
}

namespace Ships {
	const ShipDefinition& baseShip();
}