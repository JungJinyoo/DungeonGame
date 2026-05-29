#include "include.h"

statinfo Statinfo;

statinfo::statinfo(){}

statinfo::~statinfo(){}

void statinfo::Init()
{
	char FileName[256];

	sprintf_s(FileName, "./resource/Img/HpAp/HP.png");
	statimg[0].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);

	sprintf_s(FileName, "./resource/Img/HpAp/AP.png");
	statimg[1].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);

	sprintf_s(FileName, "./resource/Img/profil.png");
	statimg[2].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);

	sprintf_s(FileName, "./resource/Img/HpAp/DEF.png");
	statimg[3].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);

	sprintf_s(FileName, "./resource/Img/ST_info.png");
	statimg[4].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	D3DXGetImageInfoFromFile(FileName, &imagesinfo);
}

void statinfo::GetStat(int Hp, int Ap, int _MaxHP, int _MaxAP, int Def, int ATK)
{
	NowHP = Hp;
	NowAP = Ap;
	MaxHP = _MaxHP;
	MaxAP = _MaxAP;
	NowDEF = Def;
	NowATK = ATK;
}

void statinfo::Draw()
{
	int x, y;
	if (Gmanager.m_GameStart == true)
	{
		for (int i=1;i<=NowHP;i++)
		{
			statimg[0].SetColor(255, 255, 255, 255);

			x = 60 +i * 50;
			y = 50;
			statimg[0].Draw(x, y);
		}

		for (int k = 1; k <= NowDEF; k++)
		{
			statimg[3].SetColor(255, 255, 255, 255);

			x = 60 + k * 50;
			y = 50;
			statimg[3].Draw(x, y);
		}
	
		for (int j = 1; j <= NowAP; j++) //현재 ap가 0이어도 1인것처럼 표시되어짐. 해당문제는 고쳐짐.
		{
			statimg[1].SetColor(255, 255, 255, 255);

			x = 60 + j * 50;
			y = 70;
			statimg[1].Draw(x, y);
		}
	statimg[2].SetColor(255, 255, 255, 255);
	x = 50;
	y = 30;
	statimg[2].Draw(x, y);

	if (STinfoON == true)
	{
		statimg[4].SetColor(255, 255, 255, 200);
		x = 750;
		y = 60;
		statimg[4].Draw(x, y);
	}
	}

	char buf[64];
	sprintf_s(buf, "GOLD: %d", player.stat.gold);
	dv_font.DrawString(buf, 50, 150, D3DCOLOR_XRGB(255, 255, 0)); 

	sprintf_s(buf, "DEF: %d",NowDEF);
	dv_font.DrawString(buf, 50, 200, D3DCOLOR_XRGB(255, 255, 0)); 

	sprintf_s(buf, "ATK: %d", NowATK);
	dv_font.DrawString(buf, 50, 250, D3DCOLOR_XRGB(255, 255, 0)); 
}

void statinfo::Update()
{

}
