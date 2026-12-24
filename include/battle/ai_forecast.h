#ifndef POKEPLATINUM_BATTLE_AI_FORECAST_H
#define POKEPLATINUM_BATTLE_AI_FORECAST_H

#include "struct_decls/battle_system.h"

#include "battle/battle_context.h"

// Number of turns reported for something that takes too long to matter.
#define AI_FORECAST_TURNS_NEVER 6

/**
 * @brief What a single use of a move is expected to do to its target.
 */
typedef struct AIMoveForecast {
    s32 minDamage;
    s32 maxDamage;
    u8 accuracy; // Percentage chance for the move to work at all
} AIMoveForecast;

/**
 * @brief An attack that a battler is expected to make, which may be a guess.
 */
typedef struct AIThreat {
    s32 damage; // Highest damage roll
    u16 move; // The move, or MOVE_NONE if this is a guess
    u8 guessType; // Type of the guessed attack
    u8 guessClass; // Class of the guessed attack
    BOOL killsWithPriority; // TRUE if a known priority move is enough to KO the target
} AIThreat;

/**
 * @brief How a one-on-one between two battlers is expected to go.
 */
typedef struct AIMatchup {
    s32 bestDamage; // Average damage of the best attack, with accuracy counted
    s32 threatDamage; // Highest damage which the opponent is expected to deal in a single turn
    u8 turnsToKO; // Turns needed to KO the opponent
    u8 turnsToFaint; // Turns until the opponent KOs this battler
    BOOL movesFirst;
} AIMatchup;

/**
 * @brief Properties of the opposing battlers that the AI has not seen yet.
 */
typedef struct AIHiddenInfo {
    u8 ability[MAX_BATTLERS];
    u16 heldItem[MAX_BATTLERS];
} AIHiddenInfo;

/**
 * @brief Check if a battler is controlled by a trainer with a given AI flag.
 */
BOOL AIForecast_TrainerHasFlag(BattleSystem *battleSys, int battler, u32 flag);

/**
 * @brief Get what the AI remembers about a Pokemon in an opponent's party.
 */
AISeenMon *AIForecast_SeenMon(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int partySlot);

/**
 * @brief Remember what the opposing battlers have revealed so far, including anything that was
 * revealed before they were last switched out.
 */
void AIForecast_UpdateKnowledge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Hide the abilities and held items of the opposing battlers which have not been revealed,
 * so that anything computed for the AI only makes use of what a player would know.
 *
 * Must be followed by a call to AIForecast_RestoreUnknowns before the battle proceeds.
 */
void AIForecast_HideUnknowns(BattleSystem *battleSys, BattleContext *battleCtx, int battler, AIHiddenInfo *hidden);
void AIForecast_RestoreUnknowns(BattleSystem *battleSys, BattleContext *battleCtx, int battler, const AIHiddenInfo *hidden);

/**
 * @brief Forecast a move's effect on a target.
 *
 * @return FALSE if the move is not an attack whose damage can be forecast.
 */
BOOL AIForecast_Move(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender, AIMoveForecast *forecast);

/**
 * @brief Check if a battler acts before another if both use moves of the same priority.
 */
BOOL AIForecast_IsFaster(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int opponent);

/**
 * @brief Find the most damaging attack that an opponent may use, from the moves which it has
 * already shown plus a typical attack of each of its types.
 */
void AIForecast_WorstThreat(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int target, AIThreat *threat);

/**
 * @brief Compute the damage of a given threat, e.g. against a different target than it was found for.
 */
s32 AIForecast_ThreatDamage(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int target, const AIThreat *threat);

/**
 * @brief Forecast a one-on-one between an AI battler and an opponent.
 *
 * @param invalidMoves  Mask of the battler's move slots which it cannot use.
 */
void AIForecast_Matchup(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int opponent, int invalidMoves, AIMatchup *matchup);

/**
 * @brief Express a matchup as a single number. Positive if the battler is expected to win.
 */
int AIForecast_MatchupMargin(const AIMatchup *matchup);

/**
 * @brief Load a party member in place of a battler, as if it had just been sent out. The damage
 * from entry hazards is already taken off its HP.
 *
 * The caller must save the battler beforehand and restore it afterward.
 */
void AIForecast_LoadPartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

/**
 * @brief Check if a party slot holds a Pokemon that a battler could be switched to.
 */
BOOL AIForecast_CanSendOut(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

/**
 * @brief Pick the best party member to send out against the current opponents.
 *
 * Prefers a Pokemon that moves first and KOs, then one that survives a hit and wins the exchange.
 *
 * @return The chosen party slot, or MAX_PARTY_SIZE if no Pokemon meets those criteria.
 */
int AIForecast_PickReplacement(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

#endif // POKEPLATINUM_BATTLE_AI_FORECAST_H
