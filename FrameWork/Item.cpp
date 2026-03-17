#include"Include.h"

unsigned int itemmap[15][40];

ItemData itemdata;
ItemInit iteminit;

ItemInit::ItemInit() {}
ItemInit::~ItemInit() {}

void ItemInit::MonsterDrop()
{
	//몬스터 죽이면 일정확률로 나오게 추가.
}
void ItemInit::FieldDrop()
{
	//나중에 보물상자나 어디 부수면 나오게 추가.
}

//아이템맵을 따로 만들어서 전역화.

void ItemInit::Init()
{
	//for (int col = 0; col < 15; col++)
	//	for (int row = 0; row < 40; row++)
	//	{
	//		itemmap[col][row] = init[col][row];
	//	}
	
	//itemmap[6][38] = 10; //테스트용 아이템 스폰.
	//itemmap[7][38] = 11;
	//itemmap[8][38] = 12;
	//itemmap[9][38] = 13;
	char FileName[200];
	sprintf_s(FileName, "./resource/Img/weapon/debug_stick.png");
	Itemimg[10].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/weapon/testweapon.png");
	Itemimg[11].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/HpAp/HPpotion01.png"); //포션인데 나중에 포션 이미지를 저기 먼곳에 혼자 외딴섬 하거나 따로해야할듯.
	Itemimg[12].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/HpAp/HPpotion02.png");
	Itemimg[14].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/HpAp/HPpotion03.png");
	Itemimg[16].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));


	sprintf_s(FileName, "./resource/Img/armor/IronArmor.png"); //방어구
	Itemimg[13].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
}
void ItemInit::Update()
{

}

void ItemInit::Draw()
{
	int x, y;
	//for (const auto& item : itemdata.Allitem)
		for(int col=0;col<15;col++)
			for (int row = 0; row < 40; row++)
			{
				if (itemmap[col][row] == itemdata.Allitem[0].id)
				{
					Itemimg[10].SetColor(255, 255, 255, 255);
					x = P_posX+400 + col * 50;
					y = P_posY+ -1550 + row * 50;
					//디버깅 막대 그리기
					Itemimg[10].Draw(x, y);
				}

				if (itemmap[col][row] == itemdata.Allitem[1].id)
				{
					Itemimg[11].SetColor(255, 255, 255, 255);
					x = P_posX + 400 + col * 50;
					y = P_posY + -1550 + row * 50;
					//검1 그리기.
					Itemimg[11].Draw(x, y);
				}

				if (itemmap[col][row] == itemdata.Allitem[2].id)
				{
					Itemimg[12].SetColor(255, 255, 255, 255);
					x = P_posX + 400 + col * 50;
					y = P_posY + -1550 + row * 50;
					//포션 그리기
					Itemimg[12].Draw(x, y);
				}

				if (itemmap[col][row] == itemdata.Allitem[3].id) //물약때문에 아이템 이미지는 15에 등록되어있음.
				{
					Itemimg[13].SetColor(255, 255, 255, 255);
					x = P_posX + 400 + col * 50;
					y = P_posY + -1550 + row * 50;
					
					Itemimg[13].Draw(x, y);
				}
			}
	
}

void ItemData::Init() //이곳에 아이템 정보 저장. 10 부터 시작.
{
	//아이템 id,ATK,DEF,HEAL,타입 순서    타입0은 무기 1은 방어구 2는 물약 나중에 enum해서 사용할것 지금은 임시로 넣은거.
	Allitem.push_back({10,50,0,0,0}); //디버깅막대 Allitem[0]
	Allitem.push_back({11,2,0,0,0 }); 
	Allitem.push_back({12,0,0,2,2 }); 
	//13
	//14 
	Allitem.push_back({13,0,5,0,1}); // 갑옷
}