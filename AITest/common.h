#pragma once
#include <algorithm> // For std::clamp (C++17)
#include <cmath> // For std::sqrt, std::pow
#include <functional>

struct Vector3 
{
	float x = 0.0f, y = 0.0f, z = 0.0f;
	static float distance(const Vector3& a, const Vector3& b)
	{
		return std::sqrt(std::pow(b.x - a.x, 2) + std::pow(b.y - a.y, 2) + std::pow(b.z - a.z, 2));
	}
	void clamp(float minX, float maxX,float minZ, float maxZ)
	{
		x = std::clamp(x, minX, maxX);
		z = std::clamp(z, minZ, maxZ);
	}
};


struct GameContext
{
	float myHealth;
	bool hasTarget = false;
	float targetHealth = 0.0f;
	float distanceToTarget = 0.0f;
	int nearbyAllies = 0;
	int nearbyEnemies = 0;

	float myVisionRange;
	float myAttackRange;
	float myTacticalRadius;

	int myCurrentAmmo;
};

using Considertation = std::function<float(const GameContext&)>;

namespace Curve 
{
	float Linear(float value, float min, float max);

	float InverseLinear(float value, float min, float max);
}