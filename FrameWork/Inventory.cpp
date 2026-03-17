#include "include.h"

Inventory inventory;



void Inventory::AddItem()
{
	int x = -1, y = -1;

	// 플레이어 위치 주변 탐색
	for (int col = 0; col < 15; col++)
	{
		for (int row = 0; row < 40; row++)
		{
			if (Rmap[col][row] == 1)
			{
				x = col;
				y = row;
				break;
			}
		}
		if (x != -1) break;
	}

	// 아이템 존재 여부 확인
	int idOnGround = itemmap[x][y];
	if (idOnGround == -1) return;

	// Allitem에서 아이템 정보 검색
	for (const auto& item : itemdata.Allitem)
	{
		if (item.id == idOnGround)
		{
			int type = item.type;

			// 현재 슬롯 확인
			InventorySlot* targetSlot = nullptr;
			switch (type)
			{
			case 0: targetSlot = &weaponSlot; break;
			case 1: targetSlot = &armorSlot; break;
			case 2: targetSlot = &potionSlot; break;
			default: return;
			}

			// 기존 장비가 있다면 바닥에 드롭
			if (targetSlot->itemId != -1)
			{
				itemmap[x][y] = targetSlot->itemId;
			}
			else
			{
				itemmap[x][y] = -1; // 비우기
			}

			// 장비 교체 및 능력치 반영
			SetItem(item.id, type);

			break;
		}
	}
}


//void Inventory::SetItem()
//{
//	if (Itemtype == 0)
//	{
//		player.stat.attack = 0;
//		player.stat.attack += itemdata.Allitem[Itemid - 10].ATK; //컨테이너 위치랑 맞춰줘야해서.. -10 했음.
//	}
//}

void Inventory::SetItem(int id, int type)
{
	InventorySlot* targetSlot = nullptr;

	switch (type)
	{
	case 0:
		targetSlot = &weaponSlot;
		break;
	case 1:
		targetSlot = &armorSlot;
		break;
	case 2:
		targetSlot = &potionSlot;
		break;
	default:
		return;
	}

	// 기존 장착 아이템 있으면 현재 위치에 떨어뜨리기
	if (targetSlot->itemId != -1)
	{
		itemmap[player.P_PosX][player.P_PosY] = targetSlot->itemId;
	}

	// 새 아이템 장착
	targetSlot->itemId = id;
	targetSlot->itemType = type;

	// 능력치 적용
	if (type == 0)
	{
		int index = id - 10;
		if (index >= 0 && index < itemdata.Allitem.size())
		{
			player.stat.attack = itemdata.Allitem[index].ATK;
		}
	}
	else if (type == 1)
	{
		player.stat.def = itemdata.Allitem[id - 10].DEF;
	}
}


void Inventory::Init()
{
	char FileName[200];
	sprintf_s(FileName, "./resource/Img/slot/weaponslot.png");
	slotimg[0].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/slot/armorslot.png");
	slotimg[1].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

	sprintf_s(FileName, "./resource/Img/slot/potionslot.png");
	slotimg[2].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
}

void Inventory::Draw()
{
	int x = 110, y = 90;

	slotimg[0].Draw(x, y);          // 무기
	slotimg[1].Draw(x + 60, y);     // 방어구
	slotimg[2].Draw(x + 120, y);    // 포션

	if (weaponSlot.itemId != -1)
		iteminit.Itemimg[weaponSlot.itemId].Draw(x, y);
	if (armorSlot.itemId != -1)
		iteminit.Itemimg[armorSlot.itemId].Draw(x + 60, y);
	if (potionSlot.itemId != -1)
		iteminit.Itemimg[potionSlot.itemId+usecount].Draw(x + 120, y);
}
