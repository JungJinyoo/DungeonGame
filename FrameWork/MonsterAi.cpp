#include "Include.h"
#include <cstdlib>

void IdleState::Update(Player2& monster, int playerX, int playerY)
{
	
	int targetX, targetY;
	if (monster.ThereUAre(targetX, targetY))
	{
		monster.SetState(new Chase());
		return;
	}
	int dir = rand() % 4;
	int nx = monster.Px, ny = monster.Py;

	switch (dir)
	{
	case 0:ny -= 1;
		break;
	case 1: ny += 1;
		break;
	case 2: nx -= 1;
		break;
	case 3: nx += 1;
		break;
	}

	monster.M_Attack = false;
	monster.M_idle = true;
	monster.M_chase = false;
	monster.MoveHere(nx, ny);
}



void Chase::Update(Player2& monster, int playerX, int playerY)
{
	if (!monster.ThereUAre(playerX, playerY))
	{
		monster.SetState(new IdleState());
	}

	if (abs/*절대값으로 계산*/(monster.Px - playerX) + abs(monster.Py - playerY) == 1) 
	{
		monster.SetState(new Attack());

		return;
	}

	monster.M_Attack = false;
	monster.M_idle = false;
	monster.M_chase = true;
	int dx = 0, dy = 0;
	if (playerX > monster.Px)
	{
		dx = 1;
	}
	else if (playerX < monster.Px)
	{
		dx = -1;
	}

	if (playerY > monster.Py)
	{
		dy = 1;
	}
	else if (playerY < monster.Py)
	{
		dy = -1;
	}
	
	// X축 우선 이동 시도
	if (dx != 0 && Rmap[monster.Px + dx][monster.Py] == -1)
	{
		monster.MoveHere(monster.Px + dx, monster.Py);
	
	}
	// Y축 이동 시도
	else if (dy != 0 && Rmap[monster.Px][monster.Py + dy] == -1)
	{
		monster.MoveHere(monster.Px, monster.Py + dy);
	
	}

}



void Attack::Update(Player2& monster, int playerX, int playerY)
{
	if (GetTickCount64() - Chasecount > 2500) 
	{
		if (abs(monster.Px - playerX) + abs(monster.Py - playerY) > 1)
		{
			monster.SetState(new Chase());
			return;

		}
		Chasecount = GetTickCount64();
	}

	monster.M_Attack = true;
	monster.M_idle = false;
	monster.M_chase = false;

	if (GetTickCount64()-ATKcount>3000&&monster.M_Motion == 5)
	{
		bool isPlayerInFront = false;
		switch (monster.facing) {
		case DIR_UP:
			isPlayerInFront = (monster.Px == playerX && monster.Py - 1 == playerY);
			break;
		case DIR_DOWN:
			isPlayerInFront = (monster.Px == playerX && monster.Py + 1 == playerY);
			break;
		case DIR_LEFT:
			isPlayerInFront = (monster.Px - 1 == playerX && monster.Py == playerY);
			break;
		case DIR_RIGHT:
			isPlayerInFront = (monster.Px + 1 == playerX && monster.Py == playerY);
			break;
		}

		if (isPlayerInFront && monster.IsAlive()) {
			ATKcount = GetTickCount64();
			player.Damaged(monster.stat.attack);
		}
	}
	if (monster.M_Motion == 6 && monster.IsAlive())
	{
		if (abs(monster.Px - playerX) > abs(monster.Py - playerY))
		{
			if (playerX < monster.Px) monster.facing = DIR_LEFT;
			else if (playerX > monster.Px) monster.facing = DIR_RIGHT;
		}
		else
		{
			if (playerY < monster.Py) monster.facing = DIR_UP;
			else if (playerY > monster.Py) monster.facing = DIR_DOWN;
		}
	}
}
