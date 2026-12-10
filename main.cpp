#include <raylib.h>
#include <cmath>

#include "VectorUtils.h"
#include "MathUtils.h"
#include "Transform2D.h"
#include "Definitions.h"
#include "ParticleHandler.h"
#include "Ship.h"


int main() {
	InitWindow(100, 100, "Game Window");
	ToggleBorderlessWindowed(); // Sets the window to full screen

	Ship player(Ships::baseShip());
	ParticleHandler particles;

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		float dt = std::min(GetFrameTime(),2.0f); // Clamps dt to avoid massive frame jumps and particle generation


		// Handle Input //
		if (IsKeyDown(KEY_W)) player.applyThrust(dt, particles);
		if (IsKeyDown(KEY_A)) player.applyCCWRotation(dt);
		if (IsKeyDown(KEY_D)) player.applyCWRotation(dt);

		if (IsKeyReleased(KEY_W)) player.resetExhaustTimer();

		// Update // 
		player.update(dt);
		particles.update(dt);

		// Render //
		BeginDrawing();
		ClearBackground(BLACK);

		particles.draw();
		player.draw();

		EndDrawing();

		// Clean Up //


	}

	CloseWindow();
}