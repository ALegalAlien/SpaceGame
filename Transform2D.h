#pragma once
#include <raylib.h>

struct Transform2D {
	// | a b tx |
	// | c d ty |

	// Identity matrix
	float a = 1, b = 0, tx = 0;
	float c = 0, d = 1, ty = 0;

	// First rotates, then scales, then translates (matrix multiplication equivelant)
	static Transform2D make(Vector2 position, float angleRad, float scale);

	// Takes local coordinate (v) and translates to world coordinates
	Vector2 apply(Vector2 v) const;

	// Takes world coordinate (w) and translates to local coordinates
	Vector2 applyInverse(Vector2 w) const;

};