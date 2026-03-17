#pragma once
#include "Include.h"

class Move
{
public:
	Move();
	~Move();


	void MoveUp();
	void MoveDown();
	void MoveLeft();
	void MoveRight();
	void Init();
	void Getid(int x,int y);
	
	int temp = 0;
	int col, row;
};

