#pragma once
#include "AIBrain.h"
#include "GameWorld.h"

class Agent;
class GameWorld; // Forward declaration
class WanderAction : public Action
{
public:
	WanderAction() : Action("Wander") {}
	void execute(int selfId, GameWorld& world) override;
};


class AttackAction : public Action
{
public:
	AttackAction() : Action("Attack") {}
	void execute(int selfId, GameWorld& world) override;
	
};

class FleeAction : public Action
{
public:
	FleeAction() : Action("Flee") {}
	void execute(int selfId, GameWorld& world) override;
};

class MoveToTargetAction : public Action
{
public:
	MoveToTargetAction() : Action("MoveToTarget") {}
	void execute(int selfId, GameWorld& world) override;
};

class ReloadAction : public Action
{
public:
	ReloadAction() : Action("Reload") {}
	void execute(int selfId, GameWorld& world) override;
};