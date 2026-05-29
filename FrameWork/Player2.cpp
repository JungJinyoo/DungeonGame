#include "Include.h"

Player2 player2; //몬스터의 숫자만큼?
vector<Player2*> player2List;


Player2::Player2()
{
	pos.x = 700;
	pos.y = 50;
	gravity = 5.75f;
	grounded = false;
	M_PosX = 0;
	M_PosY = 0;
}

Player2::~Player2()
{
	if (state) delete state;
}

void Player2::SetState(MonsterState* newState)
{
	if (state == newState) return;
	if (state) {
		delete state;
		state = nullptr;
	}
	state = newState;
}

void Player2::Init()
{
	for (Player2* m : player2List) delete m;
	player2List.clear();
	if (stage == 2)
	{
		SpawnMonster(0, 10); // 스켈레톤 10마리
	}
	if (stage == 3)
	{
		SpawnMonster(6, 1); // 중간 보스 몬스터 1마리
	}
	
}

void Player2::InitImages()
{
	char FileName[256];
	sprintf_s(FileName, "./resource/Img/attackpoint.png");
	playerimg2[7].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);
	if (type == 0)
	{
		for (int i = 0; i < 2; i++)
		{
			sprintf_s(FileName, "./resource/Img/monster/Skeleton%02d.png", i + 1);
			playerimg2[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
		}

		sprintf_s(FileName, "./resource/Img/monster/Skeletonmove01.png");
		playerimg2[2].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
		sprintf_s(FileName, "./resource/Img/monster/Skeletonmove03.png");
		playerimg2[3].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

		sprintf_s(FileName, "./resource/Img/monster/Attack01.png");
		playerimg2[4].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
		sprintf_s(FileName, "./resource/Img/monster/Attack02.png");
		playerimg2[5].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
		playerimg2[6].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}
	else if (type == 6)
	{
		for (int i = 0; i < 13; i++) //boss idle //2~4 바닥공격 6~13 원거리 공격.
		{
			sprintf_s(FileName, "./resource/Img/boss/boss%02d.png", i + 1);
			bossimg[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0)); //중간보스임. 다시말하는데 이 건 보스랑 다른 중간보스임.
		}
	}
	//이 부근에 type 에 맞는 이미지 삽입. 다른몬스터의 경우 playerimg3 를 선언하든 해서 M_motion과의 합을 맞출것.

	D3DXGetImageInfoFromFile(FileName, &imagesinfo);
}

void Player2::SetBossState(BossState* newState) {
	if (bossState == newState) return;
	if (bossState) delete bossState;
	bossState = newState;
}

void Player2::SetType(int t)
{
	type = t;

	switch (type)
	{
	case 0: // 스켈레톤
		stat = Stat(3, 3, 1, 3, 3,0);
		break;
	case 1: // 미정 몬스터
		stat = Stat(6, 2, 2, 2, 2,0);
		break;
	case 2: // 보스 몬스터는 아니고 중간보스임.
		stat = Stat(50, 50, 1, 5, 5,0);
		break;
	case 6: // 최종 보스
		stat = Stat(100, 100, 2, 5, 5,0); // 예시 스탯
		break;
	default:
		stat = Stat(3, 3, 1, 3, 3,0);
		break;
	}
}

void Player2::SpawnMonster(int type, int count)
{
	for (int i = 0; i < count; ++i)
	{
		Player2* monster = new Player2();
		monster->SetState(new IdleState());
		monster->SetType(type);  // 능력치 세팅
		if (type == 6) {
			monster->SetBossState(new BossChaseState());
		}
		monster->InitImages();   // 이미지 세팅
		monster->SetMonster();
		player2List.push_back(monster);
	}
}

void Player2::SetMonster()
{
	//랜덤스폰
	do {
		Px = rand() % 15;  // 맵 가로 범위
		Py = rand() % 30;  // 맵 세로 범위
	} while (Rmap[Px][Py] != -1);
	if (type == 2)
		Rmap[Px][Py] = 5;  // 중간보스는 보스 그리기용 id
	else if(type==0)
		Rmap[Px][Py] = 4;  // 일반 몬스터
	else if (type == 6)
		Rmap[Px][Py] = 6; // 최종 보스 ID
}

void Player2::MoveHere(int tx, int ty)
{
	if (GetTickCount64() - m_PlayerTime > 500)
	{
		m_PlayerTime = GetTickCount64();
		if (tx < 0 || tx >= 15 || ty < 0 || ty >= 40)
		{
			return;
		}
		if (Rmap[tx][ty] != -1)
		{
			return;
		}

		move.Getid(Px, Py);

		if (tx == Px && ty == Py - 1)
		{
			move.MoveUp();
			facing = DIR_UP;
		}
		else if (tx == Px && ty == Py + 1)
		{
			move.MoveDown();
			facing = DIR_DOWN;
		}
		else if (tx == Px - 1 && ty == Py)
		{
			move.MoveLeft();
			facing = DIR_LEFT;
		}
		else if (tx == Px + 1 && ty == Py)
		{
			move.MoveRight();
			facing = DIR_RIGHT;
		}
		Px = tx;
		Py = ty;
	}
}

bool Player2::ThereUAre(int& outX, int& outY)
{

	for (int x = Px - 3; x <= Px + 3; ++x) // 3은 감지범위.
	{
		for (int y = Py - 3; y <= Py + 3; ++y)
		{
			if (x >= 0 && x < 15 && y >= 0 && y < 40)
			{
				if (Rmap[x][y] == 1) // 1은 플레이어 번호 id
				{
					outX = x;
					outY = y;
					return true;
				}
			}
		}
	}
	return false;
}

void Player2::ItHurt(double D)
{
	stat.hp -= D;
	if (stat.hp < 0)
	{
		stat.hp = 0;
	}


	sound.SetSEVolume(sound.seVolume);
	sound.m_Shot->Play(0, 0, -1, -1, 0);
}

bool Player2::IsAlive()
{
	return stat.hp > 0;
}

void Player2::Update()
{
	/*if (GetTickCount() - m_PlayerTime > 10)*/
	/*{
		if (!grounded) pos.y += gravity;

		if (m_rc.left < coll.m_rc.right && coll.m_rc.left < m_rc.right && m_rc.top < coll.m_rc.bottom && coll.m_rc.top < m_rc.bottom) grounded = true;

		for (auto Iter = Gmanager.myList.begin(); Iter != Gmanager.myList.end(); Iter++)
		{
			if ((*Iter)!= this && m_rc.left < (*Iter)->m_rc.right && (*Iter)->m_rc.left < m_rc.right && m_rc.top < (*Iter)->m_rc.bottom && (*Iter)->m_rc.top < m_rc.bottom) grounded = true;
		}

		m_rc.left = pos.x;
		m_rc.top = pos.y;
		m_rc.right = pos.x + imagesinfo.Width + 10;
		m_rc.bottom = pos.y + imagesinfo.Height + 30;

		m_PlayerTime = GetTickCount();
	}*/
	if (M_idle == true)
	{

		if (GetTickCount64() - M_ani > 1000)
		{
			M_Motion++;
			if (M_Motion > 1)
			{
				M_Motion = 0;
			}

			M_ani = GetTickCount64();
		}
	}

	if (M_Attack == true)
	{

		if (GetTickCount64() - M_ani > 500)
		{
			M_Motion++;
			if (M_Motion > 6)
			{
				M_Motion = 4;
			}

			M_ani = GetTickCount64();
		}
	}
	//공격중에는 이동을 비활성화하자.
	if (M_chase == true)
	{

		if (GetTickCount64() - M_ani > 200)
		{
			M_Motion++;
			if (M_Motion > 3)
			{
				M_Motion = 2;
			}

			M_ani = GetTickCount64();
		}
	}
	//case switch 로 바꿀것
	int playerX = -1, playerY = -1;
	for (int x = 0; x < 15; ++x)
	{
		for (int y = 0; y < 40; ++y)
		{
			if (Rmap[x][y] == 1)
			{
				playerX = x;
				playerY = y;
				break;
			}
		}
		if (playerX != -1) break;
	}
	if (playerX != -1) {
		if (type == 6 && bossState) {
			bossState->Update(*this, playerX, playerY); // 보스 FSM 실행
		}
		else if (state) {
			state->Update(*this, playerX, playerY); // 일반 몬스터 FSM 실행
		}
	}

}
void Player2::ClearWarnings() 
{
	showAttackWarning = false;
	warningTiles.clear();
}

void Player2::AddWarning(int x, int y)
{
	showAttackWarning = true;
	warningTiles.emplace_back(x, y);
}

void Player2::Draw()
{
	
	if (Gmanager.m_GameStart == true)
	{

		if (!IsAlive() || !Gmanager.m_GameStart) return;
		{
			if (type == 0) {  // 일반 몬스터
				if (Rmap[Px][Py] == 4) {

					x = M_PosX + 400 + Px * 50;
					y = M_PosY + -1550 + Py * 50;
					playerimg2[M_Motion].SetColor(255, 255, 255, 255);
					playerimg2[M_Motion].Draw(x, y);
				}
			}
			else if (type == 6) { //보스
				if (Rmap[Px][Py] == 6) {

					x = M_PosX + 400 + Px * 50 -25;
					y = M_PosY + -1550 + Py * 50 -25;
					bossimg[0].SetColor(255, 255, 255, 255);
					bossimg[0].Draw(x, y);
				}
			}

			if (M_Attack && IsAlive()) {
				switch (facing) {
				case DIR_UP:
					if (M_Motion == 5 || M_Motion == 4)
						playerimg2[7].Draw(x, y - 50);
					break;
				case DIR_DOWN:
					if (M_Motion == 5 || M_Motion == 4)
						playerimg2[7].Draw(x, y + 50);
					break;
				case DIR_LEFT:
					if (M_Motion == 5 || M_Motion == 4)
						playerimg2[7].Draw(x - 50, y);
					break;
				case DIR_RIGHT:
					if (M_Motion == 5 || M_Motion == 4)
						playerimg2[7].Draw(x + 50, y);
					break;
				}
			}
		}
		if (showAttackWarning) {
			for (auto& pos : warningTiles) {
				int tx = pos.first;
				int ty = pos.second;

				int drawX = M_PosX + 400 + tx * 50;
				int drawY = M_PosY - 1550 + ty * 50;

				playerimg2[7].SetColor(255, 255, 255, 255); // 혹시 불투명도 문제 있을까봐 추가
				playerimg2[7].Draw(drawX, drawY);
			}
		}
	}
}



/*
	동적 할당으로 게임을 만들려면, 배운것을 활용하여 오브젝트들에 관한 공통 분모 클래스를 뽑아내서(이미지 정보등)
	상속으로 다양성을 활용하여 제작해야함.. 여기선 동적 할당 그 방법만 보여 줌.
*/