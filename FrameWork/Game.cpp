#include "Include.h"

Game::Game()
{
}

Game::~Game()
{
}

void Game::Init()
{

	sliderBGM.Init(SLIDER_BGM, 100, 200);
	sliderSE.Init(SLIDER_SE, 100, 250);
	backgd.Init();
	dungeon.Init();
	Statinfo.Init();
	iteminit.Init();
	itemdata.Init();
	inventory.Init();
	shop.Init();
	player2.Init();
	player.Init();
	coll.Init();
	sound.Init();
	Gmanager.Init();
	// 데이타 베이스///////////////////
	//sql.Init();
}

void Game::Draw()
{
	backgd.Draw();
	dungeon.Draw();
	shop.Draw();
	inventory.Draw();
	iteminit.Draw();
	for (Player2* monster : player2List) {
		monster->Draw();
	}
	player.Draw();
	Statinfo.Draw();
	sliderBGM.Draw();
	sliderSE.Draw();
	coll.Draw();
	Gmanager.Draw();
	// 데이타 베이스///////////////////
	//sql.Draw();
}

// Chap, 재정의 함수 호출
void Game::Update(double frame)
{
	//static int a = 0;
	//if(a == 0) 
	//{
	//	GameTime = GetTickCount();
	//	a = 1;
	//}
	static DWORD a = 0;

	if (GetTickCount64() - a > frame)
	{
		// 공부용
		Camera::GetInstance()->Update();
		key.Update();
		sliderBGM.Update(g_MouseX, g_MouseY, g_MouseDown);
		sliderSE.Update(g_MouseX, g_MouseY, g_MouseDown);
		Statinfo.Update();
		//boss.Update();
		player.Update();
		dungeon.Update();
		for (Player2* monster : player2List) {
				monster->Update();
		}
		//player2[1].Update();
		coll.Update();
		// 입 맛에 맞게
		Gmanager.Update();
		// 데이타 베이스///////////////////
		// 입 맛에 맞게 (여기선 안쓰임..프레임 값이 필요 할때만.. 그냥 방법만...)
		//sql.Update(frame+3000);

		a = GetTickCount64();
	}
	

}


void Game::OnMessage( MSG* msg )
{

}