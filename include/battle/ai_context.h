#ifndef POKEPLATINUM_BATTLE_BATTLE_AI_CONTEXT_H
#define POKEPLATINUM_BATTLE_BATTLE_AI_CONTEXT_H

#include "constants/battle.h"
#include "constants/moves.h"

#include "item.h"
#include "move_table.h"

/**
 * @brief What the AI remembers about a Pokemon that the player has sent out.
 */
typedef struct AISeenMon {
    u16 moves[LEARNED_MOVES_MAX];
    u16 heldItem;
    u8 ability;
    u8 seen;
} AISeenMon;

typedef struct AIContext {
    u8 evalStep;
    u8 moveSlot;
    u16 move;

    s16 moveScore[4];

    int calcTemp;
    u32 thinkingMask;

    u8 stateFlags;
    u8 thinkingBitShift;
    u8 padding0012;
    u8 padding0013;
    int padding0014; // this does not match with a u32, weird

    u8 moveDamageRolls[LEARNED_MOVES_MAX];

    u16 battlerMoves[MAX_BATTLERS][LEARNED_MOVES_MAX];
    u8 battlerAbilities[MAX_BATTLERS];
    u16 battlerHeldItems[MAX_BATTLERS];

    u16 trainerItems[MAX_OPPONENTS][MAX_TRAINER_ITEMS];

    u32 scriptStackPointer[8];
    u8 scriptStackSize;

    u8 trainerItemCounts[MAX_BATTLERS_PER_SIDE];
    u8 attacker;
    u8 defender;
    u8 usedItemType[MAX_BATTLERS_PER_SIDE];
    u8 usedItemCondition[MAX_BATTLERS_PER_SIDE];
    u16 usedItem[MAX_BATTLERS_PER_SIDE];

    u8 selectedTarget[MAX_BATTLERS];

    AISeenMon seenMons[MAX_BATTLERS][MAX_PARTY_SIZE];
    u32 noSwitchUntilTurn[MAX_BATTLERS]; // Set after a voluntary switch
    u32 plannedKOTurn[MAX_BATTLERS]; // Turn (plus 1) for which a battler has chosen a move that is sure to KO...
    u8 plannedKOTarget[MAX_BATTLERS]; // ... this target
    u8 wantsToLeave[MAX_BATTLERS]; // Set if the battler should prefer a move that switches it out

    MoveTable moveTable[MAX_MOVES];
    ItemData *itemTable;

    u16 padding1DD0[4]; // unused
    u16 padding1DD8[4]; // unused
} AIContext;

#endif // POKEPLATINUM_BATTLE_BATTLE_AI_CONTEXT_H
