#pragma once
#include "Include.h"

const int DIR_UP = 0;
const int DIR_DOWN = 1;
const int DIR_LEFT = 2;
const int DIR_RIGHT = 3;
class MonsterState; //전방선언


class Player2
{
	float gravity;
	bool grounded;
	Move move;

public:



	Player2();
	~Player2();
	Stat stat;
	MonsterState* state;
	class BossState* bossState = nullptr;

	Sprite playerimg2[20];
	Sprite bossimg[70];

	D3DXIMAGE_INFO imagesinfo;
	RECT m_rc;
	D3DXVECTOR2 pos;

	DWORD m_PlayerTime;
	DWORD M_ani;
	DWORD M_Motion;


	int M_PosX = 0;
	int M_PosY = 0;
	int x, y;
	int Px, Py; //포지션 세팅용
	int M_anicount;
	int M_count;
	int facing = DIR_DOWN;
	int monstertype=0;
	int type;


	void Init();
	void Update();
	void Draw();
	void SetMonster();
	void SetState(MonsterState* NewState);
	void MoveHere(int tx, int ty);
	void SetType(int t);
	void SpawnMonster(int type, int count);
	bool ThereUAre(int& outX, int& outY);

	void SetBossState(BossState* newState);

	bool M_chase = false;
	bool M_Attack = false;
	bool M_idle = false;
	

	void ItHurt(double D);//damage 의 D
	bool IsAlive();
	void InitImages();

	bool showAttackWarning = false;
	std::vector<std::pair<int, int>> warningTiles;  // 여러 위치 예고 가능

	void ClearWarnings();

	void AddWarning(int x, int y);
};

extern Player2 player2;
extern vector<Player2*> player2List;
