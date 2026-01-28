#include "Actions.h"

void WanderAction::execute(int selfId, GameWorld& world)
{
	Agent* self = world.getAgentById(selfId);
	if (!self) return;
	std::mt19937 gen(std::random_device{}());
	std::uniform_real_distribution<float> dist(-5.0f, 5.0f);
	self->position.x += dist(gen);
	self->position.z += dist(gen);
	self->position.clamp(world.fieldMinX, world.fieldMaxX, world.fieldMinZ, world.fieldMaxZ);
	
}

void AttackAction::execute(int selfId, GameWorld& world)
{
	
	Agent* self = world.getAgentById(selfId);
	if (!self || self->targetId == -1) return;
	Agent* target = world.getAgentById(self->targetId);
	if (target) {
		self->currentAmmo--;
		target->health -= 15.0f; // 공격력 증가
		printf("      >> %s attacks %s! (Enemy Health: %.1f)\n", self->name.c_str(), target->name.c_str(), target->health);
	}
	
}

void FleeAction::execute(int selfId, GameWorld& world)
{
	
	Agent* self = world.getAgentById(selfId);
	if (!self || self->targetId == -1) return;
	Agent* target = world.getAgentById(self->targetId);
	if (target) {
		Vector3 dir = { self->position.x - target->position.x, 0, self->position.z - target->position.z };
		float len = Vector3::distance(self->position, target->position);
		if (len > 0) {
			self->position.x += (dir.x / len) * 8.0f;
			self->position.z += (dir.z / len) * 8.0f;
		}
		self->position.clamp(world.fieldMinX, world.fieldMaxX, world.fieldMinZ, world.fieldMaxZ);
	}
	
}

void MoveToTargetAction::execute(int selfId, GameWorld& world)
{
	Agent* self = world.getAgentById(selfId);
	if (!self || self->targetId == -1) return;
	Agent* target = world.getAgentById(self->targetId);
	if (target) {
		Vector3 dir = { target->position.x - self->position.x, 0, target->position.z - self->position.z };
		float len = Vector3::distance(self->position, target->position);
		if (len > 0) {
			self->position.x += (dir.x / len) * 5.0f;
			self->position.z += (dir.z / len) * 5.0f;
		}
		self->position.clamp(world.fieldMinX, world.fieldMaxX, world.fieldMinZ, world.fieldMaxZ);
	}
}

void ReloadAction::execute(int selfId, GameWorld& world)
{
	Agent* self = world.getAgentById(selfId);
	if (!self) return;
	self->currentAmmo = self->maxAmmo;
	printf("      >> %s reloads! (Ammo: %d)\n", self->name.c_str(), self->currentAmmo);
}