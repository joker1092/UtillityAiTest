 # C++ 기반의 유틸리티 AI 시뮬레이션 프로젝트 (Utility AI Simulation in C++)

 ## 1. 프로젝트 개요

 이 프로젝트는 C++를 사용하여 유연하고 데이터 기반의 의사결정을 내릴 수 있는 **유틸리티 AI(Utility AI)** 시스템을 처음부터 구현해보는 과정을 기록합니다.

 간단한 콘솔 시뮬레이션에서 시작하여, 다대다 전투, 자원(탄약) 관리, 전술적 판단(시야, 공격 거리, 수적 우위) 등 점차 복잡한 기능을 추가하며 AI의 행동 로직을 발전시켰습니다. 최종적으로는 이 로직을 실제 게임
 엔진에서 사용할 수 있도록 언리얼 엔진 플러그인으로 확장하는 것을 목표로 합니다.

 ## 2. 핵심 개념: 유틸리티 AI (Utility AI)

 이 프로젝트의 AI는 정해진 스크립트가 아닌, 매 순간 자신에게 가장 '유용한(가치있는)' 행동이 무엇인지를 스스로 판단하여 결정합니다. 이 시스템은 다음과 같은 핵심 요소로 구성됩니다.

 *   **컨텍스트 (Context):** AI가 세상을 인식하는 데이터의 집합입니다. (예: 나의 체력, 적과의 거리, 남은 탄약 수)
 *   **고려사항 (Consideration):** 특정 컨텍스트 값을 0.0 ~ 1.0 사이의 점수로 변환하는 함수입니다. (예: '체력이 낮을수록' 점수가 1.0에 가까워짐)
 *   **행동 (Action):** AI가 수행할 수 있는 개별 행동 단위입니다. 각 행동은 여러 '고려사항'을 가지며, 이 점수들을 조합(주로 곱셈)하여 최종 '효용성(Utility)' 점수를 계산합니다.
 *   **결정 (Decision):** 관련 행동들의 묶음입니다. (예: '전투', '자기관리') 결정 그룹 자체도 중요도를 가질 수 있어, AI가 어떤 종류의 행동을 우선적으로 고려할지 결정합니다.
 *   **두뇌 (Brain):** 모든 '결정'과 그 안의 '행동'들의 점수를 비교하여, 현재 상황에서 가장 높은 점수를 받은 단 하나의 행동을 최종 선택합니다.

 ## 3. 프로젝트 발전 과정 (Evolution)

 ### Phase 1: 기본 유틸리티 AI 프레임워크 구축
 -   `Action`, `Consideration`, `Decision`, `AIBrain` 등 핵심 클래스 구조를 정의했습니다.
 -   정적인 `GameContext` 값을 수동으로 변경하며, AI가 상황에 따라 다른 행동을 선택하는지 확인하는 기본 콘솔 시뮬레이션을 구현했습니다.

 ### Phase 2: 동적 시뮬레이션과 1v1 전투 도입
 -   `GameWorld`와 메인 게임 루프를 도입하여 시간이 흐르는 동적인 환경을 구축했습니다.
 -   `Agent` 클래스를 만들어 위치, 체력 등의 상태를 갖게 하고, `Action`이 실제로 `Agent`의 상태를 변경하도록 `execute` 함수를 구현했습니다.
 -   1v1 전투 상황을 시뮬레이션하며 AI가 실시간으로 변화하는 `Context`에 반응하도록 만들었습니다.

 ### Phase 3: 다대다(Many-vs-Many) 전술 시뮬레이션
 -   `Agent`에 `teamId`를 부여하여 **피아식별** 기능을 구현했습니다.
 -   각 `Agent`가 자신만의 `AIBrain`을 갖도록 하여 독립적인 사고가 가능하게 했습니다.
 -   `Context`에 `nearbyAllies`(주변 아군 수), `nearbyEnemies`(주변 적군 수)와 같은 전술적 정보를 추가했습니다.
 -   AI가 **수적 우위/열세**를 판단하여 후퇴(`Flee`)하는 등 간단한 전술적 행동을 시작했습니다.

 ### Phase 4: 행동 로직 고도화 (자원 및 범위 관리)
 -   **시야 범위(`visionRange`)**와 **공격 가능 거리(`attackRange`)** 개념을 도입했습니다.
     -   AI는 시야에 들어온 적만 인식하고, 공격 거리 내에 있어야만 공격합니다.
     -   시야에는 있지만 공격 거리 밖에 있는 적을 향해 이동하는 `MoveToTargetAction`을 추가하여 행동의 자연스러움을 더했습니다.
 -   **탄약(`ammo`)** 자원 관리 시스템을 추가했습니다.
     -   `AttackAction`은 탄약을 소모합니다. 탄약이 없으면 공격할 수 없습니다.
     -   **재장전(`ReloadAction`)** 행동을 추가하고, 주변에 위협이 적을 때(안전할 때) 재장전하는 전술적 판단 로직을 구현했습니다.

 ### Phase 5: 에디터 및 플러그인 아키텍처 설계 (향후 목표)
 -   하드코딩된 AI 로직을 데이터 파일(예: JSON)로 분리하고, 에디터에서 AI 행동을 시각적으로 설계하는 **데이터 기반 아키텍처**를 논의했습니다.
 -   리플렉션(Reflection)을 이용해 `Context` 변수를 에디터에 노출하고, `Action`의 실행 로직을 스크립트(예: Lua)로 대체하는 방법을 구상했습니다.
 -   최종적으로 이 모든 개념을 통합하여 **언리얼 엔진용 유틸리티 AI 플러그인**을 제작하는 것을 다음 목표로 설정했습니다.

 ## 4. 최종 시스템 아키텍처 (C++ 기준)

 ```cpp
 // Agent: 게임 세계에 존재하는 모든 개체
 class Agent {
     int id;
     int teamId;
     float health;
     int currentAmmo, maxAmmo;
     Vector3 position;
     float visionRange, attackRange;
     std::unique_ptr<AIBrain> brain;
     // ...
 };

  // GameContext: 특정 순간, 한 Agent의 시점에서 바라본 세상
  struct GameContext {
      float myHealth;
      int myCurrentAmmo;
      bool hasTarget;
      float distanceToTarget;
      int nearbyAllies;
      int nearbyEnemies;
      // ...
  };

  // Action: AI가 수행할 수 있는 행동의 기반 클래스
  class Action {
      std::string name;
      std::vector<Consideration> considerations;
      float calculateUtility(const GameContext& context);
      virtual void execute(int selfId, GameWorld& world) = 0;
  };

  // Decision: 관련 행동들의 묶음 (전투, 자기관리 등)
  class Decision {
      std::string name;
      std::vector<Consideration> considerations; // 이 그룹의 중요도
      std::vector<std::unique_ptr<Action>> actions; // 그룹에 속한 행동들
  };

  // GameWorld: 모든 Agent와 시뮬레이션 루프를 관리하는 주체
  class GameWorld {
      std::vector<Agent> agents;
      void setup();
      void run();
  };

 ## 5. 컴파일 및 실행 방법

 이 프로젝트는 표준 C++20로 작성되었습니다. `g++`을 사용하여 컴파일할 수 있습니다.
  cd D:\workspace\UtillityTest\AITest
  
  모든 .cpp 파일을 함께 컴파일
   g++ -std=c++20 Actions.cpp Agent.cpp AITest.cpp common.cpp GameWorld.cpp -o utility_ai_demo.exe

  실행
  ./utility_ai_demo

 실행 시, 매 턴마다 각 AI 에이전트의 상태와 선택한 행동이 콘솔에 출력됩니다.