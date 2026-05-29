#include "Include.h"

Shop shop;
unsigned int ShopMap[15][40];

void Shop::Init()
{
    init[12][30] = 7;
    char FileName[256];
    sprintf_s(FileName, "./resource/Img/merchant.png"); // 상인 이미지
    Shopimg.Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

    Items.clear();

    for (int col = 0; col < 15; ++col)
    {
        for (int row = 0; row < 40; ++row)
        {
            if (Rmap[col][row] == 7)
            {
                GenerateItems(col, row); 
            }
        }
    }
}

void Shop::GenerateItems(int x, int y)
{
    srand((unsigned)time(NULL));
    if (itemdata.Allitem.size() < 3) return;

    std::vector<int> usedIndices;

    for (int i = 1; i <= 3; ++i)
    {
        int itemX = x;
        int itemY = y + i;

        int randIndex;

        // 중복 방지 반복
        do {
            randIndex = rand() % itemdata.Allitem.size();
        } while (std::find(usedIndices.begin(), usedIndices.end(), randIndex) != usedIndices.end());

        usedIndices.push_back(randIndex); // 사용한 인덱스 기록

        int itemId = itemdata.Allitem[randIndex].id;
        int price = 100 + rand() % 200;

        ShopMap[itemX][itemY] = itemId;

        ShopItem newItem = { itemId, price, itemX, itemY };
        Items.push_back(newItem);
    }
}

void Shop::Draw()
{
    // 상인 출력
    for (int col = 0; col < 15; ++col)
    {
        for (int row = 0; row < 40; ++row)
        {
            if (Rmap[col][row] == 7)
            {
                int sx = S_posX + 400 + col * 50;
                int sy = S_posY + -1550 + row * 50;
                Shopimg.SetColor(255, 255, 255, 255);
                Shopimg.Draw(sx, sy);
            }
        }
    }

    // 아이템과 가격 출력
    for (const auto& item : Items)
    {
        int screenX = S_posX + 400 + item.x * 50;
        int screenY = S_posY + -1550 + item.y * 50;

        iteminit.Itemimg[item.id].Draw(screenX, screenY);

        char buf[32];
        sprintf_s(buf, "%d G", item.price);
        dv_font.DrawString(buf, screenX, screenY + 45, D3DCOLOR_XRGB(255, 255, 255));
    }
}


void Shop::TryBuy()
{
    for (auto it = Items.begin(); it != Items.end(); ++it)
    {
        if (player.P_PosX == it->x && player.P_PosY == it->y)
        {
            if (player.stat.gold >= it->price)
            {
                player.stat.gold -= it->price;
            
                // 구매한 아이템의 type 확인
                int type = itemdata.Allitem[it->id-10].type;
                // 장착 (기존 아이템 바닥에 떨어짐)
                inventory.SetItem(it->id, type);
                ShopMap[it->x][it->y] = -1; // 상점에서는 제거
                Items.erase(it);
                break;
            }
        }
    }
}
