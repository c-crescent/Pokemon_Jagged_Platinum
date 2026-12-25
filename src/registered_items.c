#include "registered_items.h"

#include <nitro.h>

#include "constants/heap.h"
#include "constants/items.h"
#include "constants/savedata/vars_flags.h"
#include "generated/items.h"

#include "bag.h"
#include "item.h"
#include "savedata.h"
#include "vars_flags.h"

// The first item stays in the Bag's own save field, so that saves from before there were several still work.
static u16 LoadSlot(SaveData *saveData, u32 slot)
{
    if (slot == 0) {
        return Bag_GetRegisteredItem(SaveData_GetBag(saveData));
    }

    return *VarsFlags_GetVarAddress(SaveData_GetVarsFlags(saveData), VAR_REGISTERED_ITEM_2 + slot - 1);
}

static void StoreSlot(SaveData *saveData, u32 slot, u16 item)
{
    if (slot == 0) {
        Bag_RegisterItem(SaveData_GetBag(saveData), item);
    } else {
        *VarsFlags_GetVarAddress(SaveData_GetVarsFlags(saveData), VAR_REGISTERED_ITEM_2 + slot - 1) = item;
    }
}

static BOOL IsUsableItem(SaveData *saveData, u16 item, enum HeapID heapID)
{
    return item != ITEM_NONE
        && item < MAX_ITEMS
        && Item_LoadParam(item, ITEM_PARAM_CAN_REGISTER, heapID)
        && Bag_GetItemQuantity(SaveData_GetBag(saveData), item, heapID) != 0;
}

u32 RegisteredItems_GetAll(SaveData *saveData, u16 outItems[MAX_REGISTERED_ITEMS], enum HeapID heapID)
{
    u32 count = 0;

    for (u32 slot = 0; slot < MAX_REGISTERED_ITEMS; slot++) {
        u16 item = LoadSlot(saveData, slot);
        outItems[slot] = ITEM_NONE;

        if (IsUsableItem(saveData, item, heapID)) {
            outItems[count] = item;
            count++;
        }
    }

    return count;
}

BOOL RegisteredItems_Contains(SaveData *saveData, u16 item)
{
    for (u32 slot = 0; slot < MAX_REGISTERED_ITEMS; slot++) {
        if (LoadSlot(saveData, slot) == item) {
            return TRUE;
        }
    }

    return FALSE;
}

BOOL RegisteredItems_Add(SaveData *saveData, u16 item, enum HeapID heapID)
{
    u16 items[MAX_REGISTERED_ITEMS];
    u32 count = RegisteredItems_GetAll(saveData, items, heapID);

    if (count == MAX_REGISTERED_ITEMS) {
        return FALSE;
    }

    items[count] = item;

    for (u32 slot = 0; slot < MAX_REGISTERED_ITEMS; slot++) {
        StoreSlot(saveData, slot, items[slot]);
    }

    return TRUE;
}

void RegisteredItems_Remove(SaveData *saveData, u16 item, enum HeapID heapID)
{
    u16 items[MAX_REGISTERED_ITEMS];
    u32 count = RegisteredItems_GetAll(saveData, items, heapID);
    u32 slot = 0;

    for (u32 i = 0; i < count; i++) {
        if (items[i] != item) {
            StoreSlot(saveData, slot, items[i]);
            slot++;
        }
    }

    for (; slot < MAX_REGISTERED_ITEMS; slot++) {
        StoreSlot(saveData, slot, ITEM_NONE);
    }
}
