#ifndef POKEPLATINUM_OV6_CATCHABLE_LIST_H
#define POKEPLATINUM_OV6_CATCHABLE_LIST_H

#include "field/field_system_decl.h"

// Opens a list of the wild Pokemon on the current map. Returns FALSE if it can't be opened now.
BOOL CatchableList_TryOpen(FieldSystem *fieldSystem);

#endif // POKEPLATINUM_OV6_CATCHABLE_LIST_H
