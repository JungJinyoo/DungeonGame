#pragma once
#include "Include.h"

extern unsigned int init[15][40];
extern unsigned int Rmap[15][40]; // 15 40
extern unsigned int basecamp[15][40];
extern unsigned int bossstage[15][40];

class Mapinfo
{
private:
	//static Mapinfo* m_pInstance2;
public:
	Mapinfo();
	~Mapinfo();

	int temp=0;
	//int col, row;
	int col = 15, row = 38;
	//int id;
};

extern Mapinfo mapinfo;