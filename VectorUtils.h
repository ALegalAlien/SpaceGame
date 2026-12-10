#pragma once

#include <raylib.h>


inline Vector2 operator+(Vector2 v1, Vector2 v2) {
	return { v1.x + v2.x, v1.y + v2.y };
}
inline Vector2 operator*(Vector2 v, float s) {
	return { v.x * s, v.y * s };
}
inline Vector2 operator-(Vector2 v1, Vector2 v2) {
	return { v1.x - v2.x, v1.y - v2.y };
}
