#pragma once

#include"Include.h"
#include <vector>

using namespace std;


struct Item
{
    int id; //아이템 식별 번호
    int ATK; //공격력
    int DEF; //방어력
    int Heal;//회복력 //포션이나 붕대같은거.
    int type;
};

class ItemInit
{
private:
    Item item;
public:
    ItemInit();
    ~ItemInit();

    int P_posX, P_posY;//위치 조절용 xy
    Sprite Itemimg[50];

    D3DXIMAGE_INFO imagesinfo;
    DWORD weapon;

    void Init();
    void Update();
    void Draw();
  
    void MonsterDrop();
    void FieldDrop();
};

class ItemData
{
public:
    vector<Item>Allitem;

    void Init();

};

extern ItemInit iteminit;
extern ItemData itemdata;
extern unsigned int itemmap[15][40];