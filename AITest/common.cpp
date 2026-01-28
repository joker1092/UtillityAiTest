#include "common.h"

namespace Curve
{
	float Linear(float value, float min, float max) {
		if (value <= min) return 0.0f;
		if (value >= max) return 1.0f;
		return (value - min) / (max - min);
	}

	float InverseLinear(float value, float min, float max) {
		return 1.0f - Linear(value, min, max);
	}
}