#include"Include.h"
//#include"Dungeon_Map.h"

Dungeon dungeon;

Dungeon::Dungeon()
{
	Rmap[5][37] = -8;
	extern unsigned int init[15][40];
	
	for (int i = 0; i < 15; i++)
		for (int j = 0; j < 40; j++)
		{
			Background[i][j] = init[i][j];
		}
	
	
}

Dungeon::~Dungeon()
{
}

void Dungeon::Init()
{
	
	char FileName[256];
	for (int i = 0; i < 2; i++)
	{
		sprintf_s(FileName, "./resource/Img/tile/Dtile%02d.png",i+1); //타일 -1~-2
		Dmaping[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}
	
	sprintf_s(FileName, "./resource/Img/tile/Wall01.png"); //가로벽 -3
	Dmaping[3].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/tile/Wall03.png"); //왼쪽벽 -4
	Dmaping[4].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/tile/Wall02.png"); //오른쪽벽 -5
	Dmaping[5].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/tile/obstacle.png"); //기둥벽 -6
	Dmaping[6].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/tile/void.png");
	Dmaping[7].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));//공허-7

	
	sprintf_s(FileName, "./resource/Img/portal/Gate.png");
	Dmaping[8].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));//포탈 -8
	
	sprintf_s(FileName, "./resource/Img/portal/BossGate.png");
	Dmaping[9].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));// 보스 포탈 -9


	//////////////////////미니맵////////////////////////

	sprintf_s(FileName, "./resource/Img/minimap/tilemini.png"); //바닥타일
	Minimaping[0].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/minimap/wallmini.png"); //벽
	Minimaping[1].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/minimap/playermini.png"); //플레이어dot
	Minimaping[2].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/minimap/enemymini.png"); //몬스터dot
	Minimaping[3].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/minimap/voidmini.png");
	Minimaping[4].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));//공허

	sprintf_s(FileName, "./resource/Img/minimap/shopmini.png");
	Minimaping[5].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));//상점dot
}

bool Dungeon::AllMonstersDefeated()
{
	for (Player2* monster : player2List)
	{
		if (monster->IsAlive())
		{
			return false; // 아직 살아 있는 몬스터가 있음
		}
	}
	return true; // 모두 처치됨
}

void Dungeon::Update()
{
	if (AllMonstersDefeated())
	{
		// 승리 조건 달성 처리
		Rmap[7][0] = -9;

	}
}

void Dungeon::Draw()
{
	int x, y;
	int T_count=0;
	
	if(Gmanager.m_GameStart == true)
	{
		for (int col = 0; col < 15; col++)
		{
			for (int row = 0; row < 40; row++)
			{
				if (Background[col][row] == -1)
				{
					T_count++;
					if (T_count > 1) T_count = 0;
					Dmaping[T_count].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50;
					Dmaping[T_count].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
				if (Background[col][row] == -3)
				{
					Dmaping[3].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50;
					Dmaping[3].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
				if (Background[col][row] == -4)
				{
					Dmaping[4].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50;
					Dmaping[4].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
				if (Background[col][row] == -5)
				{
					Dmaping[5].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50;
					Dmaping[5].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
				if (Background[col][row] == -6)
				{
					Dmaping[6].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50;
					Dmaping[6].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
				if (Background[col][row] == -7)
				{
					Dmaping[7].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50; //400 -1550
					Dmaping[7].Render(x, y, 0, 1, 1);//Draw(x,y);

				}

				if (Rmap[col][row] == -8)
				{
					Dmaping[8].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50; //400 -1550
					Dmaping[8].Render(x, y, 0, 1, 1);//Draw(x,y);

				}

				if (Rmap[col][row] == -9)
				{
					Dmaping[9].SetColor(255, 255, 255, 255);
					x = posX + 400 + col * 50;
					y = posY + -1550 + row * 50; //400 -1550
					Dmaping[9].Render(x, y, 0, 1, 1);//Draw(x,y);

				}
			}
		}
		///////////미니맵//////////////////
		for (int col = 0; col < 15; col++)
		{
			for (int row = 0; row < 40; row++)
			{
				if (Rmap[col][row] == -1)
				{
					Minimaping[0].SetColor(255, 255, 255, 255);
					x = 1100 + col * 10;
					y =  row * 10;
					Minimaping[0].Draw(x, y);//Draw(x,y);

				}
				if (Rmap[col][row] == 1)
				{
					Minimaping[0].SetColor(255, 255, 255, 255);
					x = 1100 + col * 10;
					y = row * 10;
					Minimaping[2].Draw(x, y);//Draw(x,y);

				}
				if (Rmap[col][row] == 4)
				{
					Minimaping[0].SetColor(255, 255, 255, 255);
					x = 1100 + col * 10;
					y = row * 10;
					Minimaping[3].Draw(x, y);//Draw(x,y);

				}

				if (Rmap[col][row] == 7)
				{
					Minimaping[0].SetColor(255, 255, 255, 255);
					x = 1100 + col * 10;
					y = row * 10;
					Minimaping[5].Draw(x, y);//Draw(x,y);

				}
			}
		}
	}
}