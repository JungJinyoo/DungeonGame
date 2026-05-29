#pragma once
#include "Include.h"

class BackGd
{
public:

	Sprite BackG;
	void Init()
	{
		char FileName[256];
		sprintf_s(FileName, "./resource/Img/map1/Background.png");
		BackG.Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	}
	void Draw()
	{
		BackG.SetColor(255, 255, 255, 255);

		BackG.Render(1,1, 0, 1, 1);//Draw(x,y);
	}
};

extern BackGd backgd;