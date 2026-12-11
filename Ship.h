#pragma once
#include <raylib.h>
#include <vector>
#include "Transform2D.h"

struct ShipDefinition;
class ParticleHandler;
class ProjectileHandler;

class Ship {
public:
	explicit Ship(const ShipDefinition& shipDef, Vector2 position = { (float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2 });

	// Updates based on timescale (should be tied to framerate)
	void update(float dt);

	Vector2 getPosition() const;

	Transform2D transform() const;

	const std::vector<Vector2>& worldVertices() const;

	void draw() const;

	void applyThrust(float dt, ParticleHandler& particles);

	void applyCCWRotation(float dt);

	void applyCWRotation(float dt);

	void resetExhaustTimer();
	void updateProjectileTimer(float dt);

	void shootProjectile(float dt, ProjectileHandler& projectiles);

	Vector2 getVelocity() const;

private:
	Vector2 forwardVector() const;

	void createExhaust(Vector2 forward, float dt, ParticleHandler& particles);

	void accelerate(Vector2 forward, float dt);

	void setPosition(Vector2 p);    // Allows for direct modification of position safely
	void setOrientation(float o);   // Allows for direct modification of orientation safely
	void setVelocity(Vector2 v);    // Allows for direct modification of velocity safely

	void rebuild() const;

	const ShipDefinition* defPointer;
	Vector2 position;
	Vector2 velocity = { 0.0f, 0.0f };
	float orientation = 0.0f;
	float exhaustSpawnTimer = 0.0f;
	float projectileSpawnTimer = 0.0f;


	mutable std::vector<Vector2> worldVerts; // Stores location of ship vertices in worldspace
	mutable bool stale = true; // Drives whether worldVertices needs to be recalulated based on if it has been modified
};