#include "GameWorld.h"

Agent* GameWorld::getAgentById(int id)
{
    for (auto& agent : agents)
    {
        if (agent.id == id)
            return &agent;
    }
    return nullptr;
    
}

void GameWorld::setup()
{
    int agentIdCounter = 0;
    // 팀 1 생성
	

    agents.emplace_back(agentIdCounter++, 1, "AI_T1_Alpha", Vector3{ -50, 0, 0 });
    agents.emplace_back(agentIdCounter++, 1, "AI_T1_Bravo", Vector3{ -40, 0, 10 });
    agents.emplace_back(agentIdCounter++, 1, "AI_T1_Charlie", Vector3{ -50, 0, -10 });
    agents.emplace_back(agentIdCounter++, 2, "AI_T2_Delta", Vector3{ 50, 0, 0 });
    agents.emplace_back(agentIdCounter++, 2, "AI_T2_Echo", Vector3{ 40, 0, -10 });
    agents.emplace_back(agentIdCounter++, 2, "AI_T2_foxtrot", Vector3{ 50, 0, 10 });
    
    

    // 모든 에이전트에게 동일한 행동 패턴(뇌) 주입
    for (auto& agent : agents) {
        // --- 1. 배회 결정 그룹 ---
        auto explorationDecision = std::make_unique<Decision>("Exploration");
        explorationDecision->considerations.push_back([](const GameContext& ctx) {
            // 적이 보이지 않을 때만 배회하도록 수정
            return ctx.hasTarget ? 0.0f : 0.2f;
            });
        explorationDecision->actions.push_back(std::make_unique<WanderAction>());

        // --- 2. 전투 결정 그룹 (공격/접근) ---
        auto combatDecision = std::make_unique<Decision>("Combat");
        combatDecision->considerations.push_back([](const GameContext& ctx) { return ctx.hasTarget ? 1.0f : 0.0f; });

        auto attackAction = std::make_unique<AttackAction>();
        attackAction->considerations.push_back([](const GameContext& ctx) { return ctx.myCurrentAmmo > 0 ? 1.0f : 0.0f; });
        attackAction->considerations.push_back([](const GameContext& ctx) { return ctx.distanceToTarget < ctx.myAttackRange ? 1.0f : 0.0f; });
        attackAction->considerations.push_back([](const GameContext& ctx) { return Curve::Linear(ctx.myHealth, 30.0f, 80.0f); });

        auto moveToTargetAction = std::make_unique<MoveToTargetAction>();
        moveToTargetAction->considerations.push_back([](const GameContext& ctx) {
            return Curve::Linear(ctx.distanceToTarget, ctx.myAttackRange, ctx.myVisionRange);
            });

        combatDecision->actions.push_back(std::move(attackAction));
        combatDecision->actions.push_back(std::move(moveToTargetAction));

        // --- 3. 자기 관리 결정 그룹 (도주/재장전) ---
        auto selfCareDecision = std::make_unique<Decision>("SelfCare");
        selfCareDecision->considerations.push_back([](const GameContext& ctx) { 
            // 체력이 80 미만일 때부터 자기 관리가 필요해짐
            float lowHealthDesire = Curve::InverseLinear(ctx.myHealth, 50.0f, 80.0f);
            // 탄약이 8발 미만일 때부터 재장전을 고려함
            float lowAmmoDesire = Curve::InverseLinear(ctx.myCurrentAmmo, 0, 8);

            // 둘 중 더 시급한(점수가 높은) 것을 이 그룹의 중요도로 삼는다.
            return std::max(lowHealthDesire, lowAmmoDesire);
        });

        // ★★★ FleeAction 로직 수정 ★★★
        auto fleeAction = std::make_unique<FleeAction>();
        fleeAction->considerations.push_back([](const GameContext& ctx) {
            // 적이 없으면 도망칠 이유가 전혀 없으므로 0점 반환
            if (!ctx.hasTarget) {
                return 0.0f;
            }

            // '도망치고 싶은 욕구'를 계산
            float desire = 0.0f;

            // 조건 1: 체력이 낮을수록 도망치고 싶다 (체력 20~50 구간에서 점수 계산)
            float lowHealthDesire = Curve::InverseLinear(ctx.myHealth, 20.0f, 50.0f);

            // 조건 2: 수적으로 불리하고 체력도 위험하면(60미만) 도망치고 싶다
            float tacticalDisadvantageDesire = 0.0f;
            if (ctx.myHealth < 60.0f && ctx.nearbyEnemies > ctx.nearbyAllies) {
                tacticalDisadvantageDesire = 0.8f; // 높은 고정 점수 부여
            }

            // 두 욕구 중 더 큰 값을 최종 점수로 사용 (OR 논리 구현)
            desire = std::max(lowHealthDesire, tacticalDisadvantageDesire);

            return desire;
            });

        // 재장전 행동 로직은 그대로 유지
        auto reloadAction = std::make_unique<ReloadAction>();
        reloadAction->considerations.push_back([](const GameContext& ctx) { return Curve::InverseLinear(ctx.myCurrentAmmo, 0, 8); });
        reloadAction->considerations.push_back([](const GameContext& ctx) {
            if (!ctx.hasTarget || ctx.nearbyEnemies == 0) return 1.0f;
            if (ctx.nearbyAllies > ctx.nearbyEnemies) return 0.6f;
            return 0.1f;
            });

        selfCareDecision->actions.push_back(std::move(fleeAction));
        selfCareDecision->actions.push_back(std::move(reloadAction));

        // 뇌에 결정 그룹들 추가
        agent.brain->decisions.push_back(std::move(explorationDecision));
        agent.brain->decisions.push_back(std::move(combatDecision));
        agent.brain->decisions.push_back(std::move(selfCareDecision));
    }
}

void GameWorld::run()
{
    int turn = 0;
    while (turn < 200) { // 턴 수 증가
        turn++;
        printf("\n=============== Turn %d ===============\n", turn);

        // 각 에이전트가 순서대로 사고하고 행동
        for (auto& self : agents) {
            if (self.health <= 0) continue;

            printf("--- Processing for %s (Team %d, Health %.1f) ---\n", self.name.c_str(), self.teamId, self.health);

            // 1. 타겟팅 및 주변 상황 인식 (피아식별)
            self.targetId = -1;
            float minEnemyDist = 9999.0f;
            int nearbyAllies = 0, nearbyEnemies = 0;
            for (const auto& other : agents) {
                if (self.id == other.id || other.health <= 0) continue;
                float dist = Vector3::distance(self.position, other.position);
                if (self.teamId != other.teamId) {
                    if (dist < self.visionRange && dist < minEnemyDist) {
                        minEnemyDist = dist;
                        self.targetId = other.id;
                    }
                    if (dist < self.tacticalRadius) nearbyEnemies++;
                }
                else {
                    if (dist < self.tacticalRadius) nearbyAllies++;
                }
            }

            // 2. Context 동적 생성
            GameContext context;
            context.myHealth = self.health;
            context.nearbyAllies = nearbyAllies;
            context.nearbyEnemies = nearbyEnemies;
			context.myVisionRange = self.visionRange;
			context.myAttackRange = self.attackRange;
			context.myTacticalRadius = self.tacticalRadius;
			context.myCurrentAmmo = self.currentAmmo;

            Agent* target = getAgentById(self.targetId);
            if (target) {
                context.hasTarget = true;
                context.targetHealth = target->health;
                context.distanceToTarget = minEnemyDist;
            }
            else {
                context.hasTarget = false;
            }

            // 3. AI 의사결정
            Action* bestAction = self.brain->getBestAction(context);

            // 4. 행동 실행
            if (bestAction) {
                printf("    >> %s chose action: %s\n", self.name.c_str(), bestAction->name.c_str());
                bestAction->execute(self.id, *this);
            }
            else {
                printf("    >> %s decided to do nothing.\n", self.name.c_str());
            }
        }

        // 월드 상태 요약
        std::cout << "--- World State Summary ---\n";
        for (const auto& agent : agents) {
            if (agent.health > 0)
                printf("  - %s (Team %d): Health %.1f, Pos(%.1f, %.1f)\n", agent.name.c_str(), agent.teamId, agent.health, agent.position.x, agent.position.z);
            else
                printf("  - %s (Team %d): DEFEATED\n", agent.name.c_str(), agent.teamId);
        }

        // 팀 승리 조건 확인
        bool team1Alive = false, team2Alive = false;
        for (const auto& agent : agents) {
            if (agent.health > 0) {
                if (agent.teamId == 1) team1Alive = true;
                else if (agent.teamId == 2) team2Alive = true;
            }
        }
        if (!team1Alive) { printf("\n>> TEAM 2 WINS! <<\n"); break; }
        if (!team2Alive) { printf("\n>> TEAM 1 WINS! <<\n"); break; }


        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
    std::cout << "\n===== Simulation Over =====\n";
}
