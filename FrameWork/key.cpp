#include "Include.h"

Key key;


Key::Key(void)
{

	
}

Key::~Key(void)
{
}

// 동시 키를 위하여 KeyTime, KeyTime1,KeyTime2,KeyTime3 따로 처리

void Key::Update()
{
	// 시스템에 따라...GetTickCount/GetTickCount64
	if(KeyDown('1'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
	}

	if(KeyDown('2'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
		
	}

	if(KeyDown('3'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			Gmanager.m_Collision = true;
			KeyTime = GetTickCount64();
		}
		
	}
	
	if(KeyDown('4'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
		
	}

	if(KeyDown('5'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			Gmanager.Respawn = true;
			KeyTime = GetTickCount64();
		}
	
	}
	
	if(KeyDown('6'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			Gmanager.myList.clear();
			KeyTime = GetTickCount64();
		}
	}



	if(KeyDown('7'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
		
	}



	
	

	if(KeyDown('8'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{

		}
		
	}

	if(KeyDown('9'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{

			KeyTime = GetTickCount64();
		}
		
	}


	if(KeyDown('0'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{

			KeyTime = GetTickCount64();
		}
		
	}






	if(KeyDown(VK_F1))
	{
		if(GetTickCount64() - KeyTime1 > 200)
		{	
			Camera::GetInstance()->SetYCam(45); //카메라를 통해 이동을 구현한건 좋으나 
			KeyTime1 = GetTickCount64();		//배열또한 더하거나 빼줘서 플레이어의 위치값을 초기화해야함.
		}										//그러려면 어디에서나 접근 가능한 mapinfo 가 있으면 좋겠다.
	
	}

	
	if(KeyDown(VK_F2))
	{
		if(GetTickCount64() - KeyTime1 > 200)
		{	
			Camera::GetInstance()->SetYCam(-45);
			KeyTime1 = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F3))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			Camera::GetInstance()->SetXCam(45);
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F4))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			Camera::GetInstance()->SetXCam(-45);
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F5))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			player.ChangeMap(basecamp,5,37);
			
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F6))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F7))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
		
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F8))
	{
		if(GetTickCount64() - KeyTime > 200)
		{		
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F9))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F10))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F11))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			KeyTime = GetTickCount64();
		}
	
	}

	
	if(KeyDown(VK_F12))
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			KeyTime = GetTickCount64();
		}
	
	}

	


	if(KeyDown(VK_SPACE) ) 
	{
		
		if(GetTickCount64() - KeyTime2 > 200)
		{
			inventory.AddItem();
			KeyTime2 = GetTickCount64();
		}
		
	}



	/*if(KeyDown(VK_LEFT))
	{
		if(GetTickCount64() - KeyTime1 > 10)
		{
			KeyTime1 = GetTickCount64();
		}
	}*/

	//if(KeyDown(VK_RIGHT))
	//{

	//	if(GetTickCount64() - KeyTime1 > 10)
	//	{
	//	
	//		KeyTime1 = GetTickCount64();
	//	}
	//	
	//}

	
	if(KeyDown(VK_UP))
	{

		if(GetTickCount64() - KeyTime3 > 200)
		{	
			//player.MoveUp();
			player.AttackTry(0);
			

			//Camera::GetInstance()->SetYCam(50);
			KeyTime3 = GetTickCount64();
		}
		
	}

	if(KeyDown(VK_DOWN))
	{

		if(GetTickCount64() - KeyTime3 > 200)
		{
			//player.MoveDown();
			player.AttackTry(1);
		
			//Camera::GetInstance()->SetYCam(-50);
			KeyTime3 = GetTickCount64();
		}
		
	}

	if (KeyDown(VK_RIGHT))
	{

		if (GetTickCount64() - KeyTime3 > 200)
		{
			//player.MoveRight();
			player.AttackTry(3);
			
			//Camera::GetInstance()->SetXCam(-50);
			KeyTime3 = GetTickCount64();
		}

	}

	if (KeyDown(VK_LEFT))
	{

		if (GetTickCount64() - KeyTime3 > 200)
		{
			//player.MoveLeft();
			player.AttackTry(2);
			
			//Camera::GetInstance()->SetXCam(+50);
			KeyTime3 = GetTickCount64();
		}

	}

	if(KeyDown('B') )
	{
		if(GetTickCount64() - KeyTime1 > 200)
		{	
			shop.TryBuy();
			KeyTime1 = GetTickCount64();
		}
	}




	
	if(KeyDown('H'))
	{
		
		if(GetTickCount64() - KeyTime > 200)
		{			
			if (inventory.potionSlot.itemId != -1)
			{
				inventory.usecount+=2;
				player.stat.hp += itemdata.Allitem[2].Heal;
				if (inventory.usecount == 6)
				{
					inventory.usecount = 0;
					inventory.potionSlot.itemId = -1;
				}
				KeyTime = GetTickCount64();
			}
		}
	}

	
	if(KeyDown('F'))
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			sliderBGM.showSliderMenu = !sliderBGM.showSliderMenu;  // 메뉴창 On/Off
			sliderSE.showSliderMenu = !sliderSE.showSliderMenu;
			KeyTime = GetTickCount64();
		}
	}




	if(KeyDown('G') ) //체력올리는 치트키
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			player.stat.hp = 50;
			player.stat.maxHp = 50;
			KeyTime = GetTickCount64();
		}

	}


	if(KeyDown('E')  )
	{
		if(GetTickCount64() - KeyTime > 200)
		{	
			Statinfo.STinfoON = !Statinfo.STinfoON;
			KeyTime = GetTickCount64();
		}
		
	}


	if(KeyDown('R') )
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			for(int col=0;col<15;col++)
				for (int row = 0; row < 40; row++)
				{
					if (Rmap[col][row] == 4)
					{
						Rmap[col][row] = -1;
					}
				}
			Rmap[7][0] = -9;
			KeyTime = GetTickCount64();
		}
	}


	if(KeyDown('S') )
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			
			KeyTime = GetTickCount64();
		}
	}


	if(KeyDown('D') )
	{
		if(GetTickCount64() - KeyTime > 200)
		{
			
			KeyTime = GetTickCount64();
		}
	}


	if(KeyDown(VK_RETURN) ) 
	{
		
		if(GetTickCount64() - KeyTime1 > 200)
		{

			KeyTime1 = GetTickCount64();
		}
		
	}


}