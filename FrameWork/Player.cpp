#include "Include.h"


Player player;

int stage = 0;

Player::Player()
{

	pos.x = 630;//620;
	pos.y = 330;//320; 
	P_PosX = 0;
	P_PosY = 0;
	gravity = 5.75f;
	grounded = true;

}

Player::~Player()
{

}

void Player::Init()
{

	setPX = 5;
	setPY = 38;
	player.stat = Stat(5, 5, 1, 5, 5,1000,0); //체력 최대체력,공격력,스태미나 최대스태미나,돈.
	
	ChangeMap(basecamp, setPX, setPY);

	move.Getid(5, 38); //초기 플레이어의 좌표값


	char FileName[256];

	sprintf_s(FileName, "./resource/Img/hero_1.png");
	playerimg[0].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);


	for (int i = 1; i < 9; i++)
	{
		sprintf_s(FileName, "./resource/Img/move/PlayerMove%02d.png", i);
		playerimg[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}

	for (int j= 0; j < 3; j++)
	{
		sprintf_s(FileName, "./resource/Img/Effects/ATKeffect%02d.png", j);
		Effects[j].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}

	m_rc.left = pos.x;
	m_rc.top = pos.y;
	m_rc.right = pos.x + imagesinfo.Width + 10;
	m_rc.bottom = pos.y + imagesinfo.Height + 30;

}

void Player::Update()
{
	if (GetTickCount64() - m_PlayerTime > 10)
	{
		if (!grounded) pos.y += gravity;

		if (m_rc.left < coll.m_rc.right && coll.m_rc.left < m_rc.right && m_rc.top < coll.m_rc.bottom && coll.m_rc.top < m_rc.bottom) grounded = true;

		m_rc.left = pos.x + 10;
		m_rc.top = pos.y + 12;
		m_rc.right = pos.x + imagesinfo.Width + 10;
		m_rc.bottom = pos.y + imagesinfo.Height + 20;

		m_PlayerTime = GetTickCount64();

	}

	if (stat.hp > stat.maxHp)
	{
		stat.hp = stat.maxHp;
	}
	if (stat.hp == 0)
	{
		stage = 0;
		ChangeMap(basecamp, 5, 38);
		stat.hp += 5;   
	}
	if (GetTickCount64() - RecoverTime > 1000) //1초마다
	{
		stat.ap = min(stat.ap + 1, stat.maxAp);

		RecoverTime = GetTickCount64();
	}
	Statinfo.GetStat(stat.hp, stat.ap, stat.maxHp, stat.maxAp,stat.def,stat.attack);

	//카메라 조절
	if (M_YCamcurrent < M_YCamtarget)
	{
		M_YCamcurrent += 5 + loadspeed;
		if (M_YCamcurrent > M_YCamtarget)
		{
			M_YCamcurrent = M_YCamtarget;
		}
		Camera::GetInstance()->SetYCam(M_YCamcurrent);
	}
	else if (M_YCamcurrent > M_YCamtarget)
	{
		M_YCamcurrent -= 5 + loadspeed;
		if (M_YCamcurrent < M_YCamtarget)
		{
			M_YCamcurrent = M_YCamtarget;
		}
		Camera::GetInstance()->SetYCam(M_YCamcurrent);
	}

	if (M_XCamcurrent < M_XCamtarget)
	{
		M_XCamcurrent += 5 + loadspeed;
		if (M_XCamcurrent > M_XCamtarget)
		{
			M_XCamcurrent = M_XCamtarget;
		}
		Camera::GetInstance()->SetXCam(M_XCamcurrent);
	}
	else if (M_XCamcurrent > M_XCamtarget)
	{
		M_XCamcurrent -= 5 + loadspeed;
		if (M_XCamcurrent < M_XCamtarget)
		{
			M_XCamcurrent = M_XCamtarget;
		}
		Camera::GetInstance()->SetXCam(M_XCamcurrent);
	}

	if (M_YCamcurrent == M_YCamtarget && M_XCamcurrent == M_XCamtarget)
	{
		loadspeed = 0;
	}
}


void Player::Draw()
{

	if (Gmanager.m_GameStart == true)
	{

		if (isJumping)
		{
			ULONGLONG elapsed = GetTickCount64() - jumpStartTime;

			if (elapsed < 150)
			{
				jumpOffsetY = -sin((elapsed / 150.0f) * 3.14159f) * 20.0f; //점프 높이
			}
			else
			{
				jumpOffsetY = 0;
				isJumping = false;
			}
		}
		else
		{
			jumpOffsetY = 0;
		}

		playerimg[M_num].SetColor(255, 255, 255, 255);

		x = 400 +  setPX* 50; //col * 50; rmap 의 좌표 받아올것. 맵이 변경되어지면 P_PosX에 현재위치 세팅.
		y = -1550 +  setPY * 50 + jumpOffsetY; //row * 50; 400 -1550 부분도 int로 한다음 값을 받아와야할듯;
		playerimg[M_num].Draw(x, y);//Render(x, y, 0, 1, 1);//Draw(x,y);


		// 공격 이펙트 출력
		if (attackEffect.active)
		{
			int elapsed = (int)(GetTickCount64() - attackEffect.startTime);
			int frameIndex = elapsed / 70; // 0 ~ 2

			if (frameIndex < 3)
			{
				Effects[frameIndex].Draw(attackEffect.x, attackEffect.y);
			}
			else
			{
				attackEffect.active = false;
			}
		}


		if (grounded)
		{
			coll.BoxSow(m_rc, 0, -5, 0xffff0000);
		}
		else
		{
			coll.BoxSow(m_rc, 0, -5);
		}
	}



}


void Player::SetCameraToPlayer()
{
	player.M_YCamtarget = 0;
	player.M_XCamtarget = 0;
	loadspeed += 1000;
}

void Player::ChangeMap(unsigned int newMap[15][40], int startX, int startY)
{
	for (int i = 0; i < 15; i++)
		for (int j = 0; j < 40; j++)
		{
			Rmap[i][j] = newMap[i][j];
			dungeon.Background[i][j] = Rmap[i][j];
			itemmap[i][j] = Rmap[i][j];
			ShopMap[i][j] = Rmap[i][j];

		}
	
	move.Getid(startX, startY);
	setPX = startX;
	setPY = startY;
	Rmap[setPX][setPY] = 1;
	stage+=1;
	SetCameraToPlayer();

	for (auto& m : player2List)
		delete m;
	player2List.clear();
	shop.Init();
	if (stage != 1) 
	{
		player2.Init(); 
	}
}



void Player::UseAp(int U)
{
	stat.ap -= U;
	if (stat.ap < 0)
	{
		stat.ap = 0;

	}
}
bool Player::Canattack()
{
	return stat.ap > 0;
}

void Player::AttackTry(int A)
{
	int dx = 0, dy = 0;
	switch (A)
	{
	case 0:
		dy = -1;
		M_num = 3;
		break; //위
	case 1:
		dy = 1; 
		M_num = 7;
		break; //아래
	case 2:
		dx = -1; 
		M_num = 1;
		break; //왼쪽
	case 3:
		dx = +1;
		M_num = 5;
		break; //오른쪽
	}
	
	int cx = move.col; //5
	int cy = move.row; //38
	int nx = cx + dx; //내 이동방향
	int ny = cy + dy;


	if (Rmap[nx][ny] == -1 || Rmap[nx][ny] == -8|| Rmap[nx][ny] == -9)
	{
		move.Getid(cx, cy);
		switch (A)
		{
		case 0:move.MoveUp();
	
			M_YCamtarget = M_YCamcurrent + 50;
		
			break;
		case 1: move.MoveDown();
			M_YCamtarget = M_YCamcurrent - 50;

			break;
		case 2: move.MoveLeft();
			M_XCamtarget = M_XCamcurrent + 50;

			break;
		case 3: move.MoveRight();
			M_XCamtarget = M_XCamcurrent - 50;

			break;
		}
		isJumping = true;
		jumpStartTime = GetTickCount64();

		P_PosX = nx;
		P_PosY = ny;

	
		if (Rmap[P_PosX][P_PosY] == -8) 
		{
			if (stage == 1)
			{
				ChangeMap(init, 5, 38); 
			}

		}
		if (Rmap[P_PosX][P_PosY] == -9)
		{
			
			ChangeMap(bossstage, 5, 38);
			
			
		}
	}

	if (!Canattack())
	{
		return;
	}

	if (Rmap[nx][ny] == 4|| Rmap[nx][ny] == 6) 
	{
		for (auto& monster : player2List)
		{
			if (monster->Px == nx && monster->Py == ny && monster->IsAlive())
			{
				monster->ItHurt(stat.attack);
				UseAp(1);

				attackEffect.x =  (nx - move.col) * 50 + 400 + 5 * 50;
				attackEffect.y =  (ny - move.row) * 50 - 1550 + 38 * 50;
				attackEffect.startTime = GetTickCount64();
				attackEffect.frame = 0;
				attackEffect.active = true;

				if (!monster->IsAlive())
				{
					Rmap[nx][ny] = -1;
					player.stat.gold += 100; //죽이면 돈 얻기.
				}

				return;
			}
		}
	}
}



void Player::Damaged(double D)
{
	int remainDamage = D;

	if (GetTickCount64() - Invincible > 1000) //이거는 무적시간.
	{
		Invincible = GetTickCount64();
		if (stat.def > 0)
		{
			if (stat.def >= remainDamage)
			{
				stat.def -= remainDamage;
				remainDamage = 0;
				
			}
			else
			{
				remainDamage -= stat.def;
				stat.def = 0;
				
			}
		}
		if (stat.def == 0)
		{
			inventory.armorSlot.itemId = -1;
		}

		if (remainDamage > 0)
		{
			stat.hp -= remainDamage;
			
			if (stat.hp < 0)
			{
				stat.hp = 0;
				stage = 0;
			}
		}
	}
}
