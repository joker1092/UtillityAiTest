#pragma once
#include "AIBrain.h"

class Agent
{
public:
	int id;
	int teamId;
	std::string name;
	float health = 100.0f;
	Vector3 position;

	int targetId = -1;

	std::unique_ptr<AIBrain> brain;

	float visionRange = 70.0f;   // 기본 시야
	float attackRange = 15.0f;   // 기본 공격 거리
	float tacticalRadius = 40.0f; // 기본 전술 반경

	const int maxAmmo = 10;
	int currentAmmo = 10;

	Agent(int id, int teamId, std::string _name, Vector3 pos);

	Agent(const Agent&) = delete;
	Agent& operator=(const Agent&) = delete;

	Agent(Agent&&) = default;
	Agent& operator=(Agent&&) = default;

};
