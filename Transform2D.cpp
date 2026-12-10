#include "Transform2D.h"
#include <cmath>

// | a b tx |
// | c d ty |

// First rotates, then scales, then translates (matrix multiplication equivelant)
Transform2D Transform2D::make(Vector2 position, float angleRad, float scale) {
	float cs = std::cos(angleRad);
	float sn = std::sin(angleRad);

	Transform2D t;
	t.a = scale * cs; t.b = -scale * sn; t.tx = position.x; // Matrix setting
	t.c = scale * sn; t.d = scale * cs; t.ty = position.y;
	return t;
}

// Takes local coordinate (v) and translates to world coordinates
Vector2 Transform2D::apply(Vector2 v) const {
	return { a * v.x + b * v.y + tx,
			c * v.x + d * v.y + ty };
}

// Takes world coordinate (w) and translates to local coordinates
Vector2 Transform2D::applyInverse(Vector2 w) const {
	float dx = w.x - tx;
	float dy = w.y - ty;

	float determinant = a * d - b * c;
	return { (d * dx - b * dy) / determinant,
			(-c * dx + a * dy) / determinant };
}

