#ifndef POKEPLATINUM_REGISTERED_ITEMS_H
#define POKEPLATINUM_REGISTERED_ITEMS_H

#include "constants/heap.h"

#include "savedata.h"

#define MAX_REGISTERED_ITEMS 4

/**
 * @brief Collects the Key Items registered to the Y Button, in the order that they were registered.
 *
 * Saved values which are not a registrable item in the player's Bag are left out.
 *
 * @param saveData
 * @param outItems  Receives the registered items; unused entries are set to ITEM_NONE
 * @param heapID
 * @return The number of registered items
 */
u32 RegisteredItems_GetAll(SaveData *saveData, u16 outItems[MAX_REGISTERED_ITEMS], enum HeapID heapID);

BOOL RegisteredItems_Contains(SaveData *saveData, u16 item);

/**
 * @brief Registers an item to the Y Button.
 *
 * @param saveData
 * @param item
 * @param heapID
 * @return FALSE if the maximum number of items is already registered, TRUE otherwise
 */
BOOL RegisteredItems_Add(SaveData *saveData, u16 item, enum HeapID heapID);
void RegisteredItems_Remove(SaveData *saveData, u16 item, enum HeapID heapID);

#endif // POKEPLATINUM_REGISTERED_ITEMS_H
