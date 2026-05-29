#pragma once

#include "Include.h"
#include <cstdlib>



class MonsterState
{
private:

public:
	virtual ~MonsterState(){}
	virtual void Update(Player2& monster, int playerX, int playerY) = 0;

	
};

class IdleState : public MonsterState
{
public:
	void Update(Player2& monster, int playerX, int playerY) override;

};
class Chase : public MonsterState
{
	
public:
	void Update(Player2& monster, int playerX, int playerY) override;

};
class Attack : public MonsterState
{
	DWORD Chasecount;
	DWORD ATKcount;
public:
	void Update(Player2& monster, int playerX, int playerY) override;

};

