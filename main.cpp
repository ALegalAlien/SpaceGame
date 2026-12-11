#include <raylib.h>
#include <cmath>

#include "ParticleHandler.h"
#include "ProjectileHandler.h"
#include "Ship.h"
#include <string>


int main() {
	InitWindow(100, 100, "Game Window");
	ToggleBorderlessWindowed(); // Sets the window to full screen

	Ship player(Ships::baseShip());
	ParticleHandler particles;
	ProjectileHandler projectiles;

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		float dt = std::min(GetFrameTime(), 2.0f); // Clamps dt to avoid massive frame jumps and particle generation


		// Handle Input //
		if (IsKeyDown(KEY_W)) {
			player.applyThrust(dt, particles);
		} else {
			player.resetExhaustTimer();
		}
		if (IsKeyDown(KEY_A)) player.applyCCWRotation(dt);
		if (IsKeyDown(KEY_D)) player.applyCWRotation(dt);

		if (IsKeyDown(KEY_SPACE)) {
			player.shootProjectile(dt, projectiles);
		} else {
			player.updateProjectileTimer(dt);
		}

		// Update // 
		player.update(dt);
		particles.update(dt);
		projectiles.update(dt);

		// Render //
		BeginDrawing();
		ClearBackground(BLACK);

		particles.draw();
		projectiles.draw();
		player.draw();

		Vector2 v = player.getVelocity();
		float speed = std::sqrt(v.x * v.x + v.y * v.y);
		std::string text = std::to_string(speed);

		DrawText(text.c_str(), 20, 30, 30, WHITE);

		EndDrawing();

		// Clean Up //


	}

	CloseWindow();
}