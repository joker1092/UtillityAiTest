#pragma once
#include <string>
#include <vector>
#include <memory>
#include <random>
#include "common.h"

class GameWorld; // Forward declaration
class Action
{
public :
	std::string name;
	std::vector<Considertation> considerations;
	Action(std::string _name) : name(_name) {}
	virtual ~Action() = default;

	float calculateUtility(const GameContext& context) const
	{
		float totalScore = 1.0f;
		for (const auto& consideration : considerations)
		{
			float score = consideration(context);
			totalScore *= score;
			if (totalScore == 0.0f)
				return 0.0f;
		}
		return totalScore;
	}
	virtual void execute(int selfId, GameWorld& world) = 0;
};

class Decision 
{
public:
	std::string name;
	std::vector<Considertation> considerations;
	std::vector<std::unique_ptr<Action>> actions;

	Decision(std::string _name) : name(_name) {}
	float calculateUtility(const GameContext& context) const
	{
		float totalScore = 1.0f;
		for (const auto& consideration : considerations)
		{
			float score = consideration(context);
			totalScore *= score;
			if (totalScore == 0.0f)
				return 0.0f;
		}
		return totalScore;
	}

	Action* getBestAction(const GameContext& context) const
	{
		float maxScore = -1.0f;
		Action* bestAction = nullptr;
		for (const auto& action : actions)
		{
			printf("      - Evaluating Actions in Decision Group '%s':\n", name.c_str());
			float score = action->calculateUtility(context);
			printf("        - Action '%-15s' -> Utility Score: %.4f\n", action->name.c_str(), score);
			if (score > maxScore)
			{
				maxScore = score;
				bestAction = action.get();
			}
		}
		return bestAction;
	}
};

class AIBrain
{
public:
	std::vector<std::unique_ptr<Decision>> decisions;
	Action* getBestAction(const GameContext& context)
	{
		float maxDecisionScore = -1.0f;
		Decision* bestDecision = nullptr;
		for (const auto& decision : decisions)
		{
			float score = decision->calculateUtility(context);
			if (score > maxDecisionScore)
			{
				maxDecisionScore = score;
				bestDecision = decision.get();
			}
		}
		return (bestDecision && maxDecisionScore > 0.0f) ? bestDecision->getBestAction(context) : nullptr;
	}
};
