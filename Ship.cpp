#include "Ship.h"
#include <raylib.h>
#include <vector>
#include <rlgl.h>
#include <cmath>
#include <cassert>
#include "Transform2D.h"
#include "Definitions.h"
#include "ParticleHandler.h"
#include "MathUtils.h"
#include "VectorUtils.h"
#include "ProjectileHandler.h"

Ship::Ship(const ShipDefinition& shipDef, Vector2 position) : defPointer(&shipDef), position(position) { assert(defPointer->thrustDef.spawnInterval >= .05f); }

// Updates based on timescale (should be tied to framerate)
void Ship::update(float dt) {

	float k = std::pow(defPointer->drag, dt * 60.0f); // drag was tuned at 60 frames per second

	setVelocity(velocity * k);

	float velocityThreshold = .05f;

	if (std::abs(velocity.x) < velocityThreshold && std::abs(velocity.y) < velocityThreshold) {
		setVelocity({ 0,0 });
	}

	if (velocity.x * dt != 0 || velocity.y * dt != 0) {
		float vx = wrapCoordinate((velocity.x * dt + position.x), defPointer->wrapThreshold, (float)GetScreenWidth());
		float vy = wrapCoordinate((velocity.y * dt + position.y), defPointer->wrapThreshold, (float)GetScreenHeight());

		setPosition({ vx, vy });
	}
}

Vector2 Ship::getPosition() const { return position; }

Transform2D Ship::transform() const {
	return Transform2D::make(position, orientation, defPointer->scale);
}

const std::vector<Vector2>& Ship::worldVertices() const {
	if (stale) rebuild();
	return worldVerts;
}

void Ship::draw() const {
	const std::vector<Vector2>& w = worldVertices();
	rlBegin(RL_TRIANGLES);
	rlColor4ub(defPointer->c.r, defPointer->c.g, defPointer->c.b, defPointer->c.a);
	for (const Vector2& v : w) {
		rlVertex2f(v.x, v.y);
	}
	rlEnd();
}

void Ship::applyThrust(float dt, ParticleHandler& particles) {

	Vector2 forward = forwardVector();
	createExhaust(forward, dt, particles);
	accelerate(forward, dt);

}

void Ship::applyCCWRotation(float dt) {
	setOrientation(orientation - defPointer->turnSpeed * dt);
}

void Ship::applyCWRotation(float dt) {
	setOrientation(orientation + defPointer->turnSpeed * dt);
}

void Ship::resetExhaustTimer() { exhaustSpawnTimer = 0; }
void Ship::updateProjectileTimer(float dt) {
	if (projectileSpawnTimer + dt > 0) projectileSpawnTimer = 0;
	else projectileSpawnTimer += dt;
}

Vector2 Ship::getVelocity() const {
	return velocity;
}
Vector2 Ship::forwardVector() const { return { std::sin(orientation), -std::cos(orientation) }; } // Forward direction is PI / 2 off from ship appearnce

void Ship::shootProjectile(float dt, ProjectileHandler& projectiles) {
	Vector2 forward = forwardVector();
	const ProjectileDefinition& pd = defPointer->projectileDef;
	const Transform2D shipT = transform();
	const Vector2 projectileSpawnPos = shipT.apply(defPointer->projectileSpawnPos);
	if (projectileSpawnTimer < 0) {
		projectileSpawnTimer += dt;
	}

	while (projectileSpawnTimer >= 0) {
		projectileSpawnTimer -= pd.spawnInterval;
		float sinceSpawn = projectileSpawnTimer + pd.spawnInterval;
		Vector2 start = projectileSpawnPos - forward * pd.projectileEjectionSpeed * sinceSpawn; // Since spawn allos for multiple projectiles in a single frame to be offset
		Vector2 projectileV = velocity + forward * pd.projectileEjectionSpeed;

		projectiles.spawn(Transform2D::make(start, orientation, pd.scale), projectileV, pd);
	}

}

void Ship::createExhaust(Vector2 forward, float dt, ParticleHandler& particles) {
	const ThrustTrailDefinition& td = defPointer->thrustDef;
	exhaustSpawnTimer += dt;
	const Transform2D shipT = transform();
	const Vector2 exhaustPort = shipT.apply(defPointer->thrustOutPos);

	while (exhaustSpawnTimer >= td.spawnInterval) {
		exhaustSpawnTimer -= td.spawnInterval;
		float sinceSpawn = exhaustSpawnTimer;
		Vector2 start = exhaustPort - forward * td.exhaustSpeed * sinceSpawn; // Since spawn allows for multiple thrust trails made during the same frame to be offset based on timing
		Vector2 exhaustV = velocity - forward * td.exhaustSpeed;

		particles.spawn(td.particleDefinition, Transform2D::make(start, orientation, td.particleDefinition.scale), exhaustV, defPointer->wrapThreshold);
	}
}

void Ship::accelerate(Vector2 forward, float dt) {
	float acceleration = defPointer->thrust / defPointer->mass;
	setVelocity(forward * acceleration * dt + velocity);
}

void Ship::setPosition(Vector2 p) { position = p; stale = true; }     // Allows for direct modification of position safely
void Ship::setOrientation(float o) { orientation = o; stale = true; } //Allows for direct modification of orientation safely
void Ship::setVelocity(Vector2 v) { velocity = v; }     // Allows for direct modification of velocity safely

void Ship::rebuild() const {
	Transform2D t = transform();
	worldVerts.resize(defPointer->mesh.size());

	for (size_t i = 0; i < defPointer->mesh.size(); i++) {
		worldVerts[i] = t.apply(defPointer->mesh[i]);
	}
	stale = false;
	//std::cout << counter << std::endl;
}

