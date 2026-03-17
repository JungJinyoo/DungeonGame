#pragma once
#include "Include.h"

class Dungeon
{
protected:
	Sprite Dmaping[255];
	Sprite Minimaping[50];
	
public:
	Dungeon();
	~Dungeon();
	unsigned int Background[15][40];
	int posX, posY;
	void Init();
	void Update();
	void Draw();
	bool AllMonstersDefeated();
  int Dstage;
  int Reminimap;
};
extern Dungeon dungeon;