#include "Include.h"


void BossChaseState::Update(Player2& boss, int playerX, int playerY)
{
    int bossX = boss.Px;
    int bossY = boss.Py;

    // 간단한 맨해튼 거리 기반 이동
    int dx = playerX - bossX;
    int dy = playerY - bossY;

    int moveX = bossX;
    int moveY = bossY;

    if (boss.IsAlive())
    {
        // 더 긴 축 방향을 먼저 움직임
        if (std::abs(dx) > std::abs(dy)) {
            moveX += (dx > 0) ? 1 : -1;
        }
        else if (dy != 0) {
            moveY += (dy > 0) ? 1 : -1;
        }

        // 이동 시도
        boss.MoveHere(moveX, moveY);

        int distance = std::abs(dx) + std::abs(dy);

        if (distance <= 1) {
            boss.SetBossState(new BossAttackPattern1());
        }
        else if (distance <= 4) {
            // 일정 시간마다 원거리 공격 시도 (랜덤하게 선택)
            if (rand() % 100 < 5) {  // 5% 확률로 패턴 시도
                int pattern = rand() % 2;
                if (pattern == 0)
                    boss.SetBossState(new BossRangedAttack(playerX, playerY));
                else
                    boss.SetBossState(new BossTargetAttack(playerX, playerY));
                return;
            }
        }

        // 추격 유지
        boss.MoveHere(moveX, moveY);
    }
}

BossAttackPattern1::BossAttackPattern1() {
    startTime = GetTickCount64();
}

void BossAttackPattern1::Update(Player2& boss, int playerX, int playerY)
{
    if (GetTickCount64() - startTime < 500) {
        // 전조 표시
        boss.ClearWarnings();
        int cx = boss.Px;
        int cy = boss.Py;
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) continue;
                int tx = cx + dx;
                int ty = cy + dy;
                if (tx >= 0 && tx < 15 && ty >= 0 && ty < 40) {
                    boss.AddWarning(tx, ty);
                }
            }
        }
        return;
    }

    // 실제 공격
    int cx = boss.Px;
    int cy = boss.Py;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int tx = cx + dx;
            int ty = cy + dy;
            if (tx >= 0 && tx < 15 && ty >= 0 && ty < 40) {
                if (Rmap[tx][ty] == 1) {
                    player.Damaged(boss.stat.attack);
                }
            }
        }
    }

    boss.ClearWarnings(); // 전조 해제
    boss.SetBossState(new BossChaseState());
}

BossAttackPattern2::BossAttackPattern2() {
    startTime = GetTickCount64();
}

void BossAttackPattern2::Update(Player2& boss, int playerX, int playerY) {
    if (GetTickCount64() - startTime < 500) {
        // 전조 표시
        boss.ClearWarnings();
        int cx = boss.Px;
        int cy = boss.Py;
        for (int dx = -2; dx <= 2; dx++) {
            for (int dy = -2; dy <= 2; dy++) {
                if (abs(dx) + abs(dy) > 2 || (dx == 0 && dy == 0)) continue;
                int tx = cx + dx;
                int ty = cy + dy;
                if (tx >= 0 && tx < 15 && ty >= 0 && ty < 40) {
                    boss.AddWarning(tx, ty);
                }
            }
        }
        return;
    }

    // 실제 공격
    for (int dx = -2; dx <= 2; dx++) {
        for (int dy = -2; dy <= 2; dy++) {
            if (abs(dx) + abs(dy) > 2 || (dx == 0 && dy == 0)) continue;
            int tx = boss.Px + dx;
            int ty = boss.Py + dy;
            if (tx == playerX && ty == playerY) {
                player.Damaged(boss.stat.attack + 1);
            }
        }
    }

    boss.ClearWarnings();
    boss.SetBossState(new BossChaseState());
}

BossRangedAttack::BossRangedAttack(int x, int y) {
    targetX = x;
    targetY = y;
    startTime = GetTickCount64();
}

void BossRangedAttack::Update(Player2& boss, int playerX, int playerY) {
    DWORD elapsed = GetTickCount64() - startTime;

    if (elapsed < 600) {
        boss.ClearWarnings();
        boss.AddWarning(targetX, targetY);
        return;
    }

    if (playerX == targetX && playerY == targetY) {
        player.Damaged(boss.stat.attack + 2);
    }

    boss.ClearWarnings();
    boss.SetBossState(new BossChaseState());
}

BossTargetAttack::BossTargetAttack(int x, int y) {
    targetX = x;
    targetY = y;
    startTime = GetTickCount64();
}

void BossTargetAttack::Update(Player2& boss, int playerX, int playerY) {
    if (GetTickCount64() - startTime < 400) {
        boss.ClearWarnings();
        boss.AddWarning(targetX, targetY);
        return;
    }

    if (playerX == targetX && playerY == targetY) {
        player.Damaged(boss.stat.attack + 1);
    }

    boss.ClearWarnings();
    boss.SetBossState(new BossChaseState());
}