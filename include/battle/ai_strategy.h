#ifndef POKEPLATINUM_BATTLE_AI_STRATEGY_H
#define POKEPLATINUM_BATTLE_AI_STRATEGY_H

#include "struct_decls/battle_system.h"

#include "battle/battle_context.h"

/**
 * @brief Score all attacks of the AI's battler against its current target.
 *
 * Attacks that are sure to KO outrank everything else, ordered by their accuracy and then by what
 * they cost the user. All others are compared by the damage they are expected to deal.
 */
void AIStrategy_ScoreAttacks(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Adjust the scores of moves other than attacks to whether the user would live to profit
 * from them. Only affects expert trainers.
 */
void AIStrategy_ScoreSafety(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Prefer entry hazards and Leech Seed over any attack that is not sure to KO, after a sleep
 * move if the user has one, and decide if Substitute pays off. Must come after all other scoring.
 */
void AIStrategy_ScoreSetup(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Never pick status moves which the target's Ability absorbs, sends back or turns into a
 * benefit, unless there is nothing else. Must come after all other scoring.
 */
void AIStrategy_ScoreAbilities(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a move is fully scored by the functions above, so that the expert script must not
 * score it a second time.
 */
BOOL AIStrategy_ReplacesExpertScript(BattleSystem *battleSys, BattleContext *battleCtx, u16 move);

/**
 * @brief Decide if an expert trainer switches its battler out. If so, the party slot to switch to
 * is stored in the battle context.
 */
BOOL AIStrategy_ShouldSwitch(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Remember that a battler has been switched, so that it is not switched again right away.
 */
void AIStrategy_RecordSwitch(BattleContext *battleCtx, int battler);

/**
 * @brief Remember if a battler has chosen a move that is sure to KO, so that its partner can pick
 * a different target.
 */
void AIStrategy_RecordChoice(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int moveSlot);

#endif // POKEPLATINUM_BATTLE_AI_STRATEGY_H
