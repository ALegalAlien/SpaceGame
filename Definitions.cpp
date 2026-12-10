#include "Definitions.h"
#include <raylib.h>
#include <vector>

namespace ThrustTrails {

	const ThrustTrailDefinition& baseThrustTrail() {
		static const ThrustTrailDefinition t = { 15.0f, ORANGE, 2.0f, true, .98f,
												{ { 0,.5f },{ 1,1 },{ 1,.5f },
												{ 0,.5f },{ 1,.5f },{ 0,0 },
												{ 0,.5f },{ 0,0 },{ -1,.5f },
												{ 0,.5f },{ -1,.5f },{ -1,1 } },
												150.0f, // exhaustSpeed
												0.05f }; // spawnInterval
		return t;
	}
}





namespace Ships {

	const ShipDefinition& baseShip() {
		// Nose of the ship is located at (0,-1), center-back is at (0,0.5)
		static const ShipDefinition d = { 10.0f, 5000.0f, 15.0f, 100.0f, BLUE, .99f, 2 * PI,
										 { { 0,-1 },{ 0, .5f },{ 1, 1 },
										 { -1, 1 },{ 0, .5f },{ 0, -1 } },
										 { 0,0.5 } ,ThrustTrails::baseThrustTrail() };
		return d;
	}
}