#pragma once
#include "Include.h"

class Player2;

// 보스 전용 상태 기본 클래스
class BossState {
public:
    virtual ~BossState() {}
    virtual void Update(Player2& boss, int playerX, int playerY) = 0;
};

// 추적 상태
class BossChaseState : public BossState {
public:
    void Update(Player2& boss, int playerX, int playerY) override;
};

// 전방향 1칸 공격
class BossAttackPattern1 : public BossState {
private:
    ULONGLONG startTime;
public:
    BossAttackPattern1();
    void Update(Player2& boss, int playerX, int playerY) override;
};

// 전방향 2칸 공격
class BossAttackPattern2 : public BossState {
private:
    ULONGLONG startTime;
public:
    BossAttackPattern2();
    void Update(Player2& boss, int playerX, int playerY) override;
};

// 원거리 공격 (플레이어가 멀리 있으면)
class BossRangedAttack : public BossState {
private:
    int targetX, targetY;
    ULONGLONG startTime;
public:
    BossRangedAttack(int x, int y);
    void Update(Player2& boss, int playerX, int playerY) override;
};

// 플레이어 위치에 1칸 공격
class BossTargetAttack : public BossState {
private:
    int targetX, targetY;
    ULONGLONG startTime;
public:
    BossTargetAttack(int x, int y);
    void Update(Player2& boss, int playerX, int playerY) override;
};