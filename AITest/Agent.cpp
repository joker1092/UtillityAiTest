#include "Agent.h"


Agent::Agent(int id, int teamId, std::string _name, Vector3 pos)
	: id(id), teamId(teamId), name(_name), position(pos), brain(std::make_unique<AIBrain>())
{
}
