#include "Include.h"

Move::Move()
{

}

Move::~Move()
{

}

void Move::Getid(int x,int y)
{
	col = x;
	row = y;

}
void Move::MoveUp()
{

	if (Rmap[col][row - 1] == -1)
	{
		temp = Rmap[col][row - 1];
		Rmap[col][row - 1] = Rmap[col][row];
		Rmap[col][row] = temp;
		row--;

	}

}
void Move::MoveDown()
{
	if (Rmap[col][row + 1] == -1)
	{
		temp = Rmap[col][row + 1];
		Rmap[col][row + 1] = Rmap[col][row];
		Rmap[col][row] = temp;
		row++;
	
	}
}
void Move::MoveLeft()
{
	if (Rmap[col - 1][row] == -1) 
	{
		temp = Rmap[col - 1][row];
		Rmap[col - 1][row] = Rmap[col][row];
		Rmap[col][row] = temp;
		col--;
	
	}
}
void Move::MoveRight()
{
	if (Rmap[col + 1][row] == -1)
	{
		temp = Rmap[col + 1][row];
		Rmap[col + 1][row] = Rmap[col][row];
		Rmap[col][row] = temp;
		col++;
	
	}

}