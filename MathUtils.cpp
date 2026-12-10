#include "MathUtils.h"
#include <cassert>
#include <cmath>

float wrapCoordinate(float pos, float wrapThreshold, float extent) {
	assert(!std::isnan(pos));

	if (std::isinf(pos)) return pos > 0 ? -wrapThreshold : wrapThreshold + extent;

	if (pos >= -wrapThreshold && pos <= wrapThreshold + extent) return pos;

	// Doing this so that no object will randomly appear directly on screen
	if (pos <= -wrapThreshold * 2 || pos >= extent + wrapThreshold * 2) {
		if (pos >= extent + wrapThreshold * 2) return -wrapThreshold;
		if (pos <= -wrapThreshold * 2) return extent + wrapThreshold;
	}

	if (pos > wrapThreshold + extent) return pos - extent - wrapThreshold * 2;

	return pos + extent + wrapThreshold * 2;


}