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


struct ThrustTrailDefinition {
	float exhaustSpeed; // backward speed relative to the ship
	float spawnInterval; // seconds between generation - must be greater than 0

	ParticleDefinition particleDefinition;
};

// Projectile Definitions // 

struct ProjectileDefinition {
	float scale;
	Color c;
	Vector2 thrust = { 0.0f, 0.0f};
	bool guidance = false;
	float guidanceStrength = 0.0f;
	float drag = 1.0f;             // Drag is effectively 0 when set to 1
	float projectileEjectionSpeed; // relative to the ship
	float spawnInterval;           // seconds between generation - must be greater than 0;
	float lifetime;

	std::vector<Vector2> mesh;
};

//Ship Definitions //

struct ShipDefinition {
	float mass;                // in kg
	float thrust;              // expressed as a force
	float scale;               // in m
	float wrapThreshold;       // how far offscreen does it move from and to when wrapping;
	Color c;
	float drag;                // drag factor
	float turnSpeed;           // radians per second

	Vector2 thrustOutPos;
	const ThrustTrailDefinition& thrustDef;

	Vector2 projectileSpawnPos;
	const ProjectileDefinition& projectileDef;

	std::vector<Vector2> mesh; // Local Space,  stores as triangles (3 each)

};


// Definition Function Declarations
namespace ThrustTrails {
	const ThrustTrailDefinition& baseThrustTrail();
}

namespace Projectiles {
	const ProjectileDefinition& baseProjectile();
}

namespace Ships {
	const ShipDefinition& baseShip();
}