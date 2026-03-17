#pragma once
#include "Include.h"

struct InventorySlot 
{
    int itemId = -1;
    int itemType = -1;
};

class Inventory 
{
private:

public:

    InventorySlot weaponSlot;
    InventorySlot armorSlot;
    InventorySlot potionSlot;


    Sprite slotimg[5];
    void AddItem(); 
    void Draw();
    void Init();
    void SetItem(int id, int type);
 
    int usecount=0;


};

extern Inventory inventory;

