#pragma once

#include "Include.h"

class statinfo
{
public:

	statinfo();
	~statinfo();

	Sprite statimg[10];

	D3DXIMAGE_INFO imagesinfo;

	void Update();
	void Draw();
	void Init();
	void GetStat(int Hp,int Ap,int _MaxHP,int _MaxAP,int Def,int ATK);
	bool STinfoON = false;

	int NowHP = 0, NowAP = 0;
	int MaxHP = 0, MaxAP = 0;
	int NowDEF = 0, NowATK = 0;

};

extern statinfo Statinfo;