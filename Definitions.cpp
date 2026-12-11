#include "Definitions.h"
#include <raylib.h>
#include <vector>

namespace ThrustTrails {
	const ThrustTrailDefinition& baseThrustTrail() {
		static const ThrustTrailDefinition tt = { 
			.exhaustSpeed = 150.0f,
			.spawnInterval = 0.05f,
			.particleDefinition = { 
				.scale = 15.0f,
				.c = ORANGE,
				.lifetime = 2.0f,
				.fades = true,
				.drag = 0.98f,
				.mesh = { 
					{ 0.0f,0.5f },{ 1.0f,1.0f },{ 1.0f,0.5f },
					{ 0.0f,0.5f },{ 1.0f,0.5f },{ 0.0f,0.0f },
					{ 0.0f,0.5f },{ 0.0f,0.0f },{ -1.0f,0.5f },
					{ 0.0f,0.5f },{ -1.0f,0.5f },{ -1.0f,1.0f }
				}
			}
		};

		return tt;
	}
}

namespace Projectiles {
	const ProjectileDefinition& baseProjectile() {
		static const ProjectileDefinition p = {
			.scale = 25.0f,
			.c = RED,
			.projectileEjectionSpeed = 1000.f,
			.spawnInterval = 0.2f,
			.lifetime = 20.0f,
			.mesh = { 
				{ 0.0f,-0.5f },{ -0.2f,0.0f },{ 0.2f,0.0f },
				{ 0.0f,-1.0f },{ -0.2f,-0.2f },{ 0.2f,-0.2f }
			}

		};

		return p;
	}
}

namespace Ships {

	const ShipDefinition& baseShip() {
		// Nose of the ship is located at (0,-1), center-back is at (0,0.5)
		static const ShipDefinition sd = {
			.mass = 10.0f,
			.thrust = 5000.0f,
			.scale = 15.0f,
			.c = BLUE,
			.drag = 0.99f,
			.turnSpeed = 2.0f * PI,
			.thrustOutPos = { 0.0f, 0.5f },
			.thrustDef = ThrustTrails::baseThrustTrail(),
			.projectileSpawnPos = { 0.0f,-1.0f },
			.projectileDef = Projectiles::baseProjectile(),
			.mesh = {
				{ 0.0f,-1.0f },{ 0.0f,0.5f },{ 1.0f, 1.0f },
				{ -1.0f,1.0f },{ 0.0f,0.5f },{ 0.0f,-1.0f }
			}
		};
		return sd;
	}
}