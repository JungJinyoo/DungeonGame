#pragma once

#include "Include.h"
#include <vector>
struct ShopItem
{
    int id;       // 아이템 ID
    int price;    // 아이템 가격
    int x, y;     // 아이템 위치 (맵 상 좌표)
};

class Shop
{
public:
    Sprite Shopimg;                 // 상인 이미지
    std::vector<ShopItem> Items;// 판매 아이템 목록

    void Init();                   // 상인 초기화 및 아이템 배치
    void GenerateItems(int x, int y); // 상인의 앞 3칸에 아이템 생성
    void Draw();                   // 상인, 아이템, 가격 출력
    void TryBuy();                 // 플레이어가 해당 위치에서 아이템 구매


    int S_posX=0, S_posY=0;
};

extern Shop shop;
extern unsigned int ShopMap[15][40];