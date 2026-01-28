#pragma once
#include <iostream>
#include <thread>
#include "Agent.h"
#include "Actions.h"

class Agent;
class GameWorld
{
public: 
	const float fieldMinX = -60.0f;
	const float fieldMaxX = 60.0f;
	const float fieldMinZ = -60.0f;
	const float fieldMaxZ = 60.0f;

	std::vector<Agent> agents;
	Agent* getAgentById(int id);


	void setup();
	void run();
};