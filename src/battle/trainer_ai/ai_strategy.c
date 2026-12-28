#include "battle/ai_strategy.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/battle/trainer_ai.h"
#include "constants/items.h"
#include "generated/abilities.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"

#include "battle/ai_context.h"
#include "battle/ai_forecast.h"
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/common.h"

#include "flags.h"
#include "pokemon.h"

#define AI_CONTEXT (battleCtx->aiContext)

#define SURE_KO_SCORE       30
#define FINISH_FIRST_SCORE  100 // Added if the user would faint before getting to act otherwise
#define PRIORITY_HIT_SCORE  6
#define USELESS_MOVE_SCORE  -15
#define HURTS_PARTNER_SCORE -60

// Attacks whose expected outcome is this close to the best one are picked from at random
#define SIMILAR_VALUE 5

// A KO that relies on luck is treated like any other attack
#define MIN_KO_ACCURACY 50

#define NO_ATTACK (-1000)

// Scores that setup moves are raised to. An ordinary best attack has 100, up to 103 if it may KO, and
// 106 if it is a priority move that gets in before the user faints. A sure KO has at least 130.
#define SETUP_SLEEP_SCORE       110
#define SETUP_HAZARD_SCORE      108
#define SETUP_LEECH_SEED_SCORE  105
#define SETUP_SUBSTITUTE_SCORE  104
#define SETUP_EXTRA_LAYER_SCORE 102

// Below this, something has already ruled the move out
#define RULED_OUT_SCORE 95

#define BAD_SUBSTITUTE_SCORE -4

enum MoveCost {
    MOVE_COST_NONE = 0,
    MOVE_COST_RECOIL,
    MOVE_COST_WEAKENED,
    MOVE_COST_FAINTS,
};

typedef struct ScoredAttack {
    AIMoveForecast forecast;
    BOOL isAttack;
    BOOL usable;
    BOOL surelyKills;
    s32 average; // Average damage, with accuracy counted
    s32 value; // Expected outcome in percent of the target's HP
} ScoredAttack;

static int MoveCost(u16 effect)
{
    switch (effect) {
    case BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE:
        return MOVE_COST_FAINTS;

    case BATTLE_EFFECT_USER_SP_ATK_DOWN_2:
    case BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF:
    case BATTLE_EFFECT_DEF_SP_DEF_DOWN_HIT:
    case BATTLE_EFFECT_SPEED_DOWN_HIT:
    case BATTLE_EFFECT_RECHARGE_AFTER:
    case BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF:
    case BATTLE_EFFECT_RECOIL_HALF:
        return MOVE_COST_WEAKENED;

    case BATTLE_EFFECT_RECOIL_QUARTER:
    case BATTLE_EFFECT_RECOIL_THIRD:
    case BATTLE_EFFECT_RECOIL_BURN_HIT:
    case BATTLE_EFFECT_RECOIL_PARALYZE_HIT:
        return MOVE_COST_RECOIL;

    default:
        return MOVE_COST_NONE;
    }
}

static BOOL HasTwoTurns(BattleSystem *battleSys, BattleContext *battleCtx, u16 effect)
{
    switch (effect) {
    case BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN:
        return !(NO_CLOUD_NINE && WEATHER_IS_SUN);

    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT:
    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH:
    case BATTLE_EFFECT_CHARGE_TURN_DEF_UP:
    case BATTLE_EFFECT_FLY:
    case BATTLE_EFFECT_DIG:
    case BATTLE_EFFECT_DIVE:
    case BATTLE_EFFECT_BOUNCE:
    case BATTLE_EFFECT_SHADOW_FORCE:
        return TRUE;

    default:
        return FALSE;
    }
}

static BOOL HasChoiceItem(BattleContext *battleCtx, int battler)
{
    int effect = Battler_HeldItemEffect(battleCtx, battler);

    return effect == HOLD_EFFECT_CHOICE_ATK
        || effect == HOLD_EFFECT_CHOICE_SPATK
        || effect == HOLD_EFFECT_CHOICE_SPEED;
}

static BOOL IsOpposing(BattleSystem *battleSys, int battler, int other)
{
    return BattleSystem_GetBattlerSide(battleSys, battler) != BattleSystem_GetBattlerSide(battleSys, other);
}

static int CountReserves(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    int count = 0;

    for (int slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (AIForecast_CanSendOut(battleSys, battleCtx, battler, slot)) {
            count++;
        }
    }

    return count;
}

/**
 * @brief Find the most dangerous attack on a battler from any of its opponents.
 */
static void WorstThreat(BattleSystem *battleSys, BattleContext *battleCtx, int battler, AIThreat *worst, int *source)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    worst->damage = -1;
    worst->killsWithPriority = FALSE;
    *source = BATTLER_NONE;

    for (int opponent = 0; opponent < maxBattlers; opponent++) {
        AIThreat threat;

        if (!IsOpposing(battleSys, battler, opponent) || battleCtx->battleMons[opponent].curHP == 0) {
            continue;
        }

        AIForecast_WorstThreat(battleSys, battleCtx, opponent, battler, &threat);

        if (threat.damage > worst->damage) {
            BOOL killsWithPriority = worst->killsWithPriority || threat.killsWithPriority;
            *worst = threat;
            worst->killsWithPriority = killsWithPriority;
            *source = opponent;
        }
    }

    if (worst->damage < 0) {
        worst->damage = 0;
    }
}

/**
 * @brief Count the opponent's Pokemon on the bench which the AI has seen and which are immune to a move.
 */
static int CountSeenImmune(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender)
{
    int count = 0;
    int partyCount = BattleSystem_GetPartyCount(battleSys, defender);

    for (int slot = 0; slot < partyCount; slot++) {
        AISeenMon *seen = AIForecast_SeenMon(battleSys, battleCtx, defender, slot);
        Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, defender, slot);

        if (slot == battleCtx->selectedPartySlot[defender]
            || !seen->seen
            || Pokemon_GetValue(mon, MON_DATA_HP, NULL) == 0) {
            continue;
        }

        u32 effectiveness = 0;

        BattleSystem_CalcEffectiveness(battleCtx,
            move,
            TYPE_NORMAL,
            Battler_Ability(battleCtx, attacker),
            seen->ability,
            HOLD_EFFECT_NONE,
            Pokemon_GetValue(mon, MON_DATA_TYPE_1, NULL),
            Pokemon_GetValue(mon, MON_DATA_TYPE_2, NULL),
            &effectiveness);

        if (effectiveness & MOVE_STATUS_IMMUNE) {
            count++;
        }
    }

    return count;
}

/**
 * @brief Forecast each move of a battler against one target.
 */
static void ForecastAttacks(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int invalidMoves, ScoredAttack *attacks)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        ScoredAttack *attack = &attacks[i];
        AIMoveForecast *forecast = &attack->forecast;

        attack->isAttack = AIForecast_Move(battleSys, battleCtx, mon->moves[i], attacker, defender, forecast);
        attack->usable = (invalidMoves & FlagIndex(i)) == FALSE && mon->ppCur[i] != 0;
        attack->average = (forecast->minDamage + forecast->maxDamage) / 2 * forecast->accuracy / 100;
        attack->surelyKills = attack->isAttack
            && attack->usable
            && forecast->minDamage >= battleCtx->battleMons[defender].curHP
            && forecast->accuracy >= MIN_KO_ACCURACY
            && !HasTwoTurns(battleSys, battleCtx, MOVE_DATA(mon->moves[i]).effect);
        attack->value = NO_ATTACK;
    }
}

/**
 * @brief Get the damage of the best attack for the turn after the given move has been used.
 */
static s32 BestFollowUp(BattleSystem *battleSys, BattleContext *battleCtx, const ScoredAttack *attacks, int attacker, int firstSlot)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    int firstEffect = MOVE_DATA(mon->moves[firstSlot]).effect;
    BOOL locked = HasChoiceItem(battleCtx, attacker) || firstEffect == BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF;
    s32 best = 0;

    if (firstEffect == BATTLE_EFFECT_RECHARGE_AFTER || firstEffect == BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE) {
        return 0;
    }

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        u16 move = mon->moves[i];
        int effect = MOVE_DATA(move).effect;
        s32 damage = attacks[i].average;

        if (!attacks[i].isAttack
            || !attacks[i].usable
            || (locked && i != firstSlot)
            || (i == firstSlot && mon->ppCur[i] < 2)
            || effect == BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE
            || effect == BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY) {
            continue;
        }

        if (HasTwoTurns(battleSys, battleCtx, effect)) {
            damage /= 2;
        }

        if (MOVE_DATA(move).class == CLASS_SPECIAL) {
            if (firstEffect == BATTLE_EFFECT_USER_SP_ATK_DOWN_2) {
                damage /= 2;
            }
        } else if (firstEffect == BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF) {
            damage = damage * 2 / 3;
        }

        if (damage > best) {
            best = damage;
        }
    }

    return best;
}

/**
 * @brief Compute what an attack is worth to an expert trainer, looking one turn ahead.
 */
static s32 ExpertValue(BattleSystem *battleSys, BattleContext *battleCtx, const ScoredAttack *attacks, int attacker, int defender, int slot, BOOL fainting)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    const BattleMon *target = &battleCtx->battleMons[defender];
    u16 move = mon->moves[slot];
    int effect = MOVE_DATA(move).effect;
    s32 damage = attacks[slot].average;
    s32 dealt = damage;
    s32 value;

    if (damage > target->curHP) {
        damage = target->curHP;
    }

    // With no turn after this one, only the immediate damage counts, whatever its cost
    if (fainting) {
        return HasTwoTurns(battleSys, battleCtx, effect) ? 0 : damage * 100 / target->curHP;
    }

    if (damage == 0) {
        return 0;
    }

    if (!HasTwoTurns(battleSys, battleCtx, effect)) {
        dealt += BestFollowUp(battleSys, battleCtx, attacks, attacker, slot);
    }

    if (dealt > target->curHP) {
        dealt = target->curHP;
    }

    // Damage that is dealt sooner is worth slightly more
    value = (dealt * 85 + damage * 15) / target->curHP;

    switch (effect) {
    case BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE:
        value -= 20 + mon->curHP * 100 / mon->maxHP;
        break;

    case BATTLE_EFFECT_RECOIL_QUARTER:
        value -= damage * 25 / 2 / mon->maxHP;
        break;

    case BATTLE_EFFECT_RECOIL_THIRD:
    case BATTLE_EFFECT_RECOIL_BURN_HIT:
    case BATTLE_EFFECT_RECOIL_PARALYZE_HIT:
        value -= damage * 33 / 2 / mon->maxHP;
        break;

    case BATTLE_EFFECT_RECOIL_HALF:
        value -= damage * 50 / 2 / mon->maxHP;
        break;

    case BATTLE_EFFECT_CRASH_ON_MISS:
    case BATTLE_EFFECT_SPEED_DOWN_HIT:
        value -= 3;
        break;

    case BATTLE_EFFECT_DEF_SP_DEF_DOWN_HIT:
    case BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF:
        value -= 6;
        break;

    // The lowered stats outlast the turn that the follow-up accounts for
    case BATTLE_EFFECT_USER_SP_ATK_DOWN_2:
        value -= 25;
        break;

    case BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF:
        value -= 12;
        break;

    case BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT:
    case BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP:
        if (mon->curHP < mon->maxHP) {
            value += damage * 50 / 2 / mon->maxHP;
        }
        break;

    case BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY:
        // A free hit on top of what can be done next turn
        if (Battler_Ability(battleCtx, defender) != ABILITY_INNER_FOCUS) {
            value += 30;
        }
        break;

    case BATTLE_EFFECT_LOWER_SPEED_HIT:
        if (!AIForecast_IsFaster(battleSys, battleCtx, attacker, defender)) {
            value += 8;
        }
        break;

    case BATTLE_EFFECT_SWITCH_HIT:
        if (AI_CONTEXT.wantsToLeave[attacker]) {
            value += 150;
        }
        break;

    default:
        break;
    }

    // Being stuck with a move is risky if the opponent has something that is immune to it
    if (HasChoiceItem(battleCtx, attacker) || effect == BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF) {
        value -= 10 * CountSeenImmune(battleSys, battleCtx, move, attacker, defender);
    }

    return value;
}

/**
 * @brief Forecast how much of a target's HP a move takes off, in percent.
 */
static s32 DamagePercent(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int target)
{
    AIMoveForecast forecast;
    s32 percent;

    if (battleCtx->battleMons[target].curHP == 0
        || !AIForecast_Move(battleSys, battleCtx, move, attacker, target, &forecast)
        || forecast.accuracy == 0) {
        return 0;
    }

    percent = forecast.maxDamage * 100 / battleCtx->battleMons[target].curHP;

    return percent > 100 ? 100 : percent;
}

/**
 * @brief Get the worth of what a move does to the battlers other than its target.
 */
static s32 SpreadValue(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender)
{
    int range = MOVE_DATA(move).range;
    s32 value = 0;

    if (range == RANGE_ADJACENT_OPPONENTS || range == RANGE_ALL_ADJACENT) {
        value += DamagePercent(battleSys, battleCtx, move, attacker, BattleSystem_GetPartner(battleSys, defender)) * 3 / 4;
    }

    if (range == RANGE_ALL_ADJACENT) {
        s32 toPartner = DamagePercent(battleSys, battleCtx, move, attacker, BattleSystem_GetPartner(battleSys, attacker));
        value -= toPartner * 3 / 2;
    }

    return value;
}

static BOOL PartnerWillKO(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int target)
{
    int partner = BattleSystem_GetPartner(battleSys, battler);

    return battleCtx->battleMons[partner].curHP != 0
        && AI_CONTEXT.plannedKOTurn[partner] == battleCtx->totalTurns + 1
        && AI_CONTEXT.plannedKOTarget[partner] == target;
}

static BOOL IsLastExchange(BattleSystem *battleSys, BattleContext *battleCtx, int attacker)
{
    return CountReserves(battleSys, battleCtx, attacker) == 0;
}

static void AddScore(BattleContext *battleCtx, int slot, int score)
{
    // A score of 0 marks a move that cannot be selected
    if (AI_CONTEXT.moveScore[slot] == 0) {
        return;
    }

    AI_CONTEXT.moveScore[slot] += score;

    if (AI_CONTEXT.moveScore[slot] < 1) {
        AI_CONTEXT.moveScore[slot] = 1;
    }
}

void AIStrategy_ScoreAttacks(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int attacker = AI_CONTEXT.attacker;
    int defender = AI_CONTEXT.defender;
    BattleMon *mon = &battleCtx->battleMons[attacker];
    BOOL isExpert = AIForecast_TrainerHasFlag(battleSys, attacker, AI_FLAG_EXPERT);
    BOOL isDouble = (battleSys->battleType & BATTLE_TYPE_DOUBLES) != FALSE;
    BOOL fainting = FALSE;
    BOOL movesFirst = TRUE;
    BOOL last = FALSE;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int invalidMoves = BattleSystem_CheckInvalidMoves(battleSys, battleCtx, attacker, 0, CHECK_INVALID_ALL);
    ScoredAttack attacks[LEARNED_MOVES_MAX];
    s32 bestValue = NO_ATTACK;
    int i;

    if (!IsOpposing(battleSys, attacker, defender)) {
        return;
    }

    if (isExpert) {
        AIThreat threat;
        int source;

        WorstThreat(battleSys, battleCtx, attacker, &threat, &source);

        if (source != BATTLER_NONE) {
            fainting = threat.damage >= mon->curHP;
            movesFirst = !threat.killsWithPriority && AIForecast_IsFaster(battleSys, battleCtx, attacker, source);
        }

        last = IsLastExchange(battleSys, battleCtx, attacker);
    }

    // In a double battle, attacks on both opponents are measured against the same best value. The
    // current target goes last, so that its forecasts are kept.
    for (int pass = 0; pass < 2; pass++) {
        int target = pass == 0 ? defender ^ 2 : defender;

        if (pass == 0 && (!isDouble || target >= maxBattlers || battleCtx->battleMons[target].curHP == 0)) {
            continue;
        }

        ForecastAttacks(battleSys, battleCtx, attacker, target, invalidMoves, attacks);

        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            ScoredAttack *attack = &attacks[i];

            if (!attack->isAttack || !attack->usable) {
                continue;
            }

            if (isExpert) {
                attack->value = ExpertValue(battleSys, battleCtx, attacks, attacker, target, i, fainting);

                // An attack that only a priority move could get in before fainting
                if (fainting && !movesFirst && MOVE_DATA(mon->moves[i]).priority <= 0) {
                    attack->value /= 2;
                }

                if (isDouble) {
                    if (PartnerWillKO(battleSys, battleCtx, attacker, target)) {
                        attack->value /= 4;
                        attack->surelyKills = FALSE;
                    }

                    attack->value += SpreadValue(battleSys, battleCtx, mon->moves[i], attacker, target);
                }

                if (last && MOVE_DATA(mon->moves[i]).effect == BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE) {
                    attack->value = NO_ATTACK;
                }
            } else {
                s32 damage = attack->average;

                if (damage > battleCtx->battleMons[target].curHP) {
                    damage = battleCtx->battleMons[target].curHP;
                }

                if (MOVE_DATA(mon->moves[i]).effect == BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE
                    && mon->curHP > mon->maxHP / 4) {
                    damage /= 3;
                } else if (HasTwoTurns(battleSys, battleCtx, MOVE_DATA(mon->moves[i]).effect)
                    || MOVE_DATA(mon->moves[i]).effect == BATTLE_EFFECT_RECHARGE_AFTER) {
                    damage /= 2;
                }

                attack->value = damage * 100 / battleCtx->battleMons[target].curHP;
            }

            if (attack->value > bestValue) {
                bestValue = attack->value;
            }
        }
    }

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        ScoredAttack *attack = &attacks[i];
        const MoveTable *data = &MOVE_DATA(mon->moves[i]);
        int cost = MoveCost(data->effect);

        if (!attack->usable) {
            continue;
        }

        if (!attack->isAttack) {
            // The outcome of e.g. Counter is up to the opponent, so prefer a proper attack
            if (data->effect == BATTLE_EFFECT_SET_HP_EQUAL_TO_USER) {
                AddScore(battleCtx, i, USELESS_MOVE_SCORE);
            } else if (data->power != 0) {
                AddScore(battleCtx, i, -1);
            }

            continue;
        }

        if (attack->forecast.accuracy == 0 || attack->forecast.maxDamage == 0) {
            AddScore(battleCtx, i, USELESS_MOVE_SCORE);
            continue;
        }

        if (attack->surelyKills
            && (cost != MOVE_COST_FAINTS || (isExpert && !last && (fainting || mon->curHP < mon->maxHP / 3)))) {
            int score = SURE_KO_SCORE + attack->forecast.accuracy / 5 * 4 - cost;

            if (fainting && !movesFirst && data->priority > 0) {
                score += FINISH_FIRST_SCORE;
            }

            if (isExpert && isDouble && data->range == RANGE_ALL_ADJACENT) {
                s32 toPartner = DamagePercent(battleSys, battleCtx, mon->moves[i], attacker, BattleSystem_GetPartner(battleSys, attacker));

                if (toPartner == 100) {
                    score = HURTS_PARTNER_SCORE;
                } else {
                    score -= toPartner;
                }
            }

            AddScore(battleCtx, i, score);
            continue;
        }

        if (fainting && !movesFirst && data->priority > 0 && attack->value > 0) {
            AddScore(battleCtx, i, PRIORITY_HIT_SCORE);
        }

        // A lucky damage roll may be enough
        if (attack->forecast.maxDamage >= battleCtx->battleMons[defender].curHP
            && attack->forecast.accuracy >= MIN_KO_ACCURACY
            && attack->value + SIMILAR_VALUE >= bestValue) {
            AddScore(battleCtx, i, 3);
        }

        if (attack->value + SIMILAR_VALUE < bestValue) {
            int score = 1 + (bestValue - attack->value) / 10;

            AddScore(battleCtx, i, score > 10 ? -10 : -score);
        } else if (isExpert && !fainting && attack->value < 20) {
            // Even the best attack does next to nothing, so prefer doing something else
            AddScore(battleCtx, i, -2);
        }

        if (isExpert && attack->value < 0) {
            AddScore(battleCtx, i, HURTS_PARTNER_SCORE);
        }
    }
}

/**
 * @brief Get the HP that a move restores to its user, or 0 if it is not a healing move.
 */
static s32 HealingAmount(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int battler)
{
    const BattleMon *mon = &battleCtx->battleMons[battler];

    switch (MOVE_DATA(move).effect) {
    case BATTLE_EFFECT_RESTORE_HALF_HP:
    case BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE:
        return mon->maxHP / 2;

    case BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN:
        if (NO_CLOUD_NINE && WEATHER_IS_SUN) {
            return mon->maxHP * 2 / 3;
        }

        if (NO_CLOUD_NINE && (battleCtx->fieldConditionsMask & FIELD_CONDITION_WEATHER)) {
            return mon->maxHP / 4;
        }

        return mon->maxHP / 2;

    case BATTLE_EFFECT_REST:
        return mon->maxHP;

    default:
        return 0;
    }
}

/**
 * @brief Check if a move only pays off if its user is still around on the next turn.
 */
static BOOL NeedsUserToSurvive(int effect)
{
    switch (effect) {
    case BATTLE_EFFECT_ATK_UP:
    case BATTLE_EFFECT_DEF_UP:
    case BATTLE_EFFECT_SPEED_UP:
    case BATTLE_EFFECT_ATK_SP_ATK_UP_MORE_IN_SUN:
    case BATTLE_EFFECT_SP_DEF_UP:
    case BATTLE_EFFECT_ACC_UP:
    case BATTLE_EFFECT_EVA_UP:
    case BATTLE_EFFECT_ATK_UP_2:
    case BATTLE_EFFECT_DEF_UP_2:
    case BATTLE_EFFECT_SPEED_UP_2:
    case BATTLE_EFFECT_SP_ATK_UP_2:
    case BATTLE_EFFECT_SP_DEF_UP_2:
    case BATTLE_EFFECT_ACC_UP_2:
    case BATTLE_EFFECT_EVA_UP_2:
    case BATTLE_EFFECT_EVA_UP_2_MINIMIZE:
    case BATTLE_EFFECT_CRIT_UP_2:
    case BATTLE_EFFECT_ATK_DEF_UP:
    case BATTLE_EFFECT_DEF_SP_DEF_UP:
    case BATTLE_EFFECT_SP_ATK_SP_DEF_UP:
    case BATTLE_EFFECT_ATK_SPEED_UP:
    case BATTLE_EFFECT_RANDOM_STAT_UP_2:
    case BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP:
    case BATTLE_EFFECT_COPY_STAT_CHANGES:
    case BATTLE_EFFECT_CURSE:
    case BATTLE_EFFECT_STOCKPILE:
    case BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER:
    case BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER:
    case BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS:
    case BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL:
    case BATTLE_EFFECT_RESTORE_HP_EVERY_TURN:
    case BATTLE_EFFECT_GIVE_GROUND_IMMUNITY:
    case BATTLE_EFFECT_CONVERSION:
    case BATTLE_EFFECT_CONVERSION2:
    case BATTLE_EFFECT_CAMOUFLAGE:
    case BATTLE_EFFECT_SWAP_ATK_DEF:
    case BATTLE_EFFECT_HEAL_STATUS:
    case BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN:
        return TRUE;

    default:
        return FALSE;
    }
}

/**
 * @brief Check if a move protects its user from fainting this turn, or works because it faints.
 */
static BOOL WorksWhenFainting(int effect)
{
    switch (effect) {
    case BATTLE_EFFECT_PROTECT:
    case BATTLE_EFFECT_SURVIVE_WITH_1_HP:
    case BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER:
    case BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT:
    case BATTLE_EFFECT_COUNTER:
    case BATTLE_EFFECT_MIRROR_COAT:
    case BATTLE_EFFECT_METAL_BURST:
    case BATTLE_EFFECT_APPLY_MAGIC_COAT:
        return TRUE;

    default:
        return FALSE;
    }
}

void AIStrategy_ScoreSafety(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int battler = AI_CONTEXT.attacker;
    BattleMon *mon = &battleCtx->battleMons[battler];
    AIThreat threat;
    int source;

    if (!AIForecast_TrainerHasFlag(battleSys, battler, AI_FLAG_EXPERT)
        || !IsOpposing(battleSys, battler, AI_CONTEXT.defender)) {
        return;
    }

    WorstThreat(battleSys, battleCtx, battler, &threat, &source);

    if (source == BATTLER_NONE) {
        return;
    }

    BOOL fainting = threat.damage >= mon->curHP;
    BOOL movesFirst = !threat.killsWithPriority && AIForecast_IsFaster(battleSys, battleCtx, battler, source);

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        u16 move = mon->moves[i];

        if (move == MOVE_NONE || MOVE_DATA(move).class != CLASS_STATUS) {
            continue;
        }

        int effect = MOVE_DATA(move).effect;
        BOOL actsFirst = movesFirst || MOVE_DATA(move).priority > 0;
        s32 healing = HealingAmount(battleSys, battleCtx, move, battler);

        if (healing) {
            s32 missing = mon->maxHP - mon->curHP;
            s32 damage = threat.damage;

            if (effect == BATTLE_EFFECT_REST) {
                // Sleeping gives the opponent two free turns
                damage *= 2;
            }

            if (healing > missing) {
                healing = missing;
            }

            if (missing == 0
                || healing <= damage / 2
                || (fainting && !actsFirst)
                || (actsFirst && mon->curHP + healing <= damage)) {
                AddScore(battleCtx, i, USELESS_MOVE_SCORE);
            } else if (threat.damage * 2 >= mon->curHP && healing > damage) {
                // The next two hits would be fatal otherwise
                AddScore(battleCtx, i, 4);
            } else if (mon->curHP * 2 > mon->maxHP || healing <= damage) {
                AddScore(battleCtx, i, -4);
            } else {
                AddScore(battleCtx, i, 2);
            }

            continue;
        }

        if (!fainting || WorksWhenFainting(effect)) {
            continue;
        }

        if (!actsFirst || NeedsUserToSurvive(effect)) {
            AddScore(battleCtx, i, USELESS_MOVE_SCORE);
        } else if (effect == BATTLE_EFFECT_STATUS_SLEEP && AI_CONTEXT.defender == source) {
            // Putting the opponent to sleep first saves the user
            AddScore(battleCtx, i, 4);
        }
    }
}

static void RaiseScore(BattleContext *battleCtx, int slot, int score)
{
    // A score of 0 marks a move that cannot be selected
    if (AI_CONTEXT.moveScore[slot] != 0 && AI_CONTEXT.moveScore[slot] < score) {
        AI_CONTEXT.moveScore[slot] = score;
    }
}

/**
 * @brief Get the score for laying an entry hazard, or 0 if there is no need to prefer it.
 */
static int HazardScore(BattleSystem *battleSys, BattleContext *battleCtx, int effect, int defender)
{
    int side = BattleSystem_GetBattlerSide(battleSys, defender);
    int layers = 0;

    switch (effect) {
    case BATTLE_EFFECT_STEALTH_ROCK:
        break;

    case BATTLE_EFFECT_SET_SPIKES:
        layers = battleCtx->sideConditions[side].spikesLayers;
        break;

    case BATTLE_EFFECT_TOXIC_SPIKES:
        layers = battleCtx->sideConditions[side].toxicSpikesLayers;
        break;

    default:
        return 0;
    }

    if (layers == 0) {
        return SETUP_HAZARD_SCORE;
    }

    // Laying every layer in a row would give away too many turns
    return (BattleSystem_RandNext(battleSys) & 1) ? SETUP_EXTRA_LAYER_SCORE : 0;
}

static BOOL CanBeSeeded(BattleContext *battleCtx, int battler)
{
    int ability = Battler_Ability(battleCtx, battler);

    return (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_LEECH_SEED) == FALSE
        && (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) == FALSE
        && BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_1, NULL) != TYPE_GRASS
        && BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_2, NULL) != TYPE_GRASS
        && ability != ABILITY_MAGIC_GUARD
        && ability != ABILITY_LIQUID_OOZE;
}

/**
 * @brief Score Substitute for an expert trainer by whether the turn and the HP it costs pay off.
 */
static void ScoreSubstitute(BattleContext *battleCtx, int slot, int attacker, int defender, s32 threatDamage)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    const BattleMon *target = &battleCtx->battleMons[defender];
    s32 cost = mon->maxHP / 4;

    if ((mon->statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) || mon->curHP <= cost) {
        return;
    }

    BOOL lasts = threatDamage < cost;
    BOOL freeTurn = (target->status & MON_CONDITION_SLEEP) != FALSE;
    BOOL draining = (target->moveEffectsMask & MOVE_EFFECT_LEECH_SEED) || (target->status & MON_CONDITION_TOXIC);

    if (lasts || freeTurn || (draining && mon->curHP > mon->maxHP / 2)) {
        RaiseScore(battleCtx, slot, SETUP_SUBSTITUTE_SCORE);
    } else {
        AddScore(battleCtx, slot, BAD_SUBSTITUTE_SCORE);
    }
}

void AIStrategy_ScoreSetup(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int attacker = AI_CONTEXT.attacker;
    int defender = AI_CONTEXT.defender;
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    const BattleMon *target = &battleCtx->battleMons[defender];
    ScoredAttack attacks[LEARNED_MOVES_MAX];
    BOOL fainting = FALSE;
    BOOL wantsSetup = FALSE;
    s32 threatDamage = 0;
    s32 bestDamage = 0;
    int i;

    if (!AIForecast_TrainerHasFlag(battleSys, attacker, AI_FLAG_BASIC)
        || !IsOpposing(battleSys, attacker, defender)
        || target->curHP == 0
        || HasChoiceItem(battleCtx, attacker)) {
        return;
    }

    BOOL isExpert = AIForecast_TrainerHasFlag(battleSys, attacker, AI_FLAG_EXPERT);
    BOOL hasSetup = FALSE;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        switch (MOVE_DATA(mon->moves[i]).effect) {
        case BATTLE_EFFECT_STEALTH_ROCK:
        case BATTLE_EFFECT_SET_SPIKES:
        case BATTLE_EFFECT_TOXIC_SPIKES:
        case BATTLE_EFFECT_STATUS_LEECH_SEED:
        case BATTLE_EFFECT_SET_SUBSTITUTE:
            hasSetup = TRUE;
            break;
        }
    }

    // Forecasting is slow, so leave early if there is nothing to score
    if (!hasSetup) {
        return;
    }

    ForecastAttacks(battleSys, battleCtx, attacker, defender, BattleSystem_CheckInvalidMoves(battleSys, battleCtx, attacker, 0, CHECK_INVALID_ALL), attacks);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (!attacks[i].isAttack || !attacks[i].usable) {
            continue;
        }

        if (attacks[i].surelyKills && MoveCost(MOVE_DATA(mon->moves[i]).effect) != MOVE_COST_FAINTS) {
            return;
        }

        if (attacks[i].average > bestDamage) {
            bestDamage = attacks[i].average;
        }
    }

    BOOL hasReserves = CountReserves(battleSys, battleCtx, attacker) != 0;

    if (isExpert) {
        AIThreat threat;
        int source;

        WorstThreat(battleSys, battleCtx, attacker, &threat, &source);
        threatDamage = threat.damage;
        fainting = threatDamage >= mon->curHP;
    }

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        int effect = MOVE_DATA(mon->moves[i]).effect;

        if (mon->moves[i] == MOVE_NONE) {
            continue;
        }

        if (effect == BATTLE_EFFECT_SET_SUBSTITUTE) {
            if (isExpert && !fainting) {
                ScoreSubstitute(battleCtx, i, attacker, defender, threatDamage);
            }
        } else if (effect == BATTLE_EFFECT_STATUS_LEECH_SEED) {
            // The seed keeps healing whoever replaces its user, so it beats a weak last attack
            BOOL worthIt = fainting ? hasReserves && bestDamage < target->curHP / 2 : target->curHP > target->maxHP / 2;

            if (worthIt && CanBeSeeded(battleCtx, defender)) {
                RaiseScore(battleCtx, i, SETUP_LEECH_SEED_SCORE);
                wantsSetup |= !fainting;
            }
        } else if (AI_CONTEXT.moveScore[i] >= RULED_OUT_SCORE && hasReserves) {
            int score = HazardScore(battleSys, battleCtx, effect, defender);

            if (score != 0) {
                RaiseScore(battleCtx, i, score);
                wantsSetup |= score == SETUP_HAZARD_SCORE;
            }
        }
    }

    if (!wantsSetup || (target->moveEffectsMask & MOVE_EFFECT_YAWN)) {
        return;
    }

    // Setting up is free while the target sleeps
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        int effect = MOVE_DATA(mon->moves[i]).effect;

        if ((effect == BATTLE_EFFECT_STATUS_SLEEP || effect == BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN)
            && AI_CONTEXT.moveScore[i] >= RULED_OUT_SCORE
            && (target->statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) == FALSE) {
            RaiseScore(battleCtx, i, SETUP_SLEEP_SCORE);
        }
    }
}

BOOL AIStrategy_ReplacesExpertScript(BattleSystem *battleSys, BattleContext *battleCtx, u16 move)
{
    AIMoveForecast forecast;

    if (!IsOpposing(battleSys, AI_CONTEXT.attacker, AI_CONTEXT.defender)) {
        return FALSE;
    }

    return HealingAmount(battleSys, battleCtx, move, AI_CONTEXT.attacker) != 0
        || AIForecast_Move(battleSys, battleCtx, move, AI_CONTEXT.attacker, AI_CONTEXT.defender, &forecast);
}

/**
 * @brief Forecast a battler against all of its opponents at once, by the best target for its attacks
 * and the worst threat to itself.
 */
static BOOL OverallMatchup(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int invalidMoves, AIMatchup *overall)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BOOL found = FALSE;

    for (int opponent = 0; opponent < maxBattlers; opponent++) {
        AIMatchup matchup;

        if (!IsOpposing(battleSys, battler, opponent) || battleCtx->battleMons[opponent].curHP == 0) {
            continue;
        }

        AIForecast_Matchup(battleSys, battleCtx, battler, opponent, invalidMoves, &matchup);

        if (!found) {
            *overall = matchup;
            found = TRUE;
            continue;
        }

        if (matchup.turnsToKO < overall->turnsToKO) {
            overall->turnsToKO = matchup.turnsToKO;
            overall->bestDamage = matchup.bestDamage;
        }

        if (matchup.turnsToFaint < overall->turnsToFaint) {
            overall->turnsToFaint = matchup.turnsToFaint;
            overall->threatDamage = matchup.threatDamage;
        }

        overall->movesFirst = overall->movesFirst && matchup.movesFirst;
    }

    return found;
}

BOOL AIStrategy_ShouldSwitch(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    BattleMon *mon = &battleCtx->battleMons[battler];
    int invalidMoves = BattleSystem_CheckInvalidMoves(battleSys, battleCtx, battler, 0, CHECK_INVALID_ALL);
    int numUsable = 0;
    int numUsableStatus = 0;
    int pivotSlot = LEARNED_MOVES_MAX;
    int picked = MAX_PARTY_SIZE;
    BOOL result = FALSE;
    AIHiddenInfo hidden;
    AIMatchup current;
    AIThreat threat;
    int source;
    int i;

    AI_CONTEXT.wantsToLeave[battler] = FALSE;

    if (battleCtx->totalTurns < AI_CONTEXT.noSwitchUntilTurn[battler]) {
        return FALSE;
    }

    AIForecast_HideUnknowns(battleSys, battleCtx, battler, &hidden);

    if (!OverallMatchup(battleSys, battleCtx, battler, invalidMoves, &current)) {
        AIForecast_RestoreUnknowns(battleSys, battleCtx, battler, &hidden);
        return FALSE;
    }

    WorstThreat(battleSys, battleCtx, battler, &threat, &source);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if ((invalidMoves & FlagIndex(i)) || mon->moves[i] == MOVE_NONE || mon->ppCur[i] == 0) {
            continue;
        }

        numUsable++;

        if (MOVE_DATA(mon->moves[i]).class == CLASS_STATUS) {
            numUsableStatus++;
        } else if (MOVE_DATA(mon->moves[i]).effect == BATTLE_EFFECT_SWITCH_HIT
            && DamagePercent(battleSys, battleCtx, mon->moves[i], battler, source) > 0) {
            pivotSlot = i;
        }
    }

    BOOL locked = numUsable <= 1 && HasChoiceItem(battleCtx, battler);
    BOOL weakened = mon->statBoosts[BATTLE_STAT_ATTACK] <= DEFAULT_STAT_STAGE - 2
        || mon->statBoosts[BATTLE_STAT_SP_ATTACK] <= DEFAULT_STAT_STAGE - 2;
    BOOL stuck = (current.turnsToKO == AI_FORECAST_TURNS_NEVER && (numUsableStatus == 0 || locked))
        || ((locked || weakened) && current.turnsToKO > 2);
    int currentMargin = AIForecast_MatchupMargin(&current);

    // Stay to land a KO, unless the opponent gets there first
    if (current.turnsToKO == 1 && (current.movesFirst || current.turnsToFaint > 1)) {
        stuck = FALSE;
        currentMargin = 100;
    }

    // Regenerator heals a third of the HP on the way out, so a hurt Pokemon sometimes leaves for a
    // teammate that does at least as well, even when it is about to faint.
    BOOL regenerating = !stuck
        && currentMargin < 3
        && Battler_Ability(battleCtx, battler) == ABILITY_REGENERATOR
        && mon->curHP <= mon->maxHP * 2 / 3
        && (BattleSystem_RandNext(battleSys) & 1);

    if (stuck
        || regenerating
        || (currentMargin < 0
            && mon->curHP >= mon->maxHP * 2 / 5
            && (BattleSystem_RandNext(battleSys) & 1))) {
        // A stuck Pokemon can come back fresh later, which is worth a slightly worse matchup now.
        // Otherwise, switching must make up for the free turn it gives the opponent.
        int bestMargin = stuck ? currentMargin - 3 : currentMargin + 3;
        BattleMon saved = *mon;

        if (regenerating) {
            bestMargin = currentMargin;
        } else if (!stuck && bestMargin < 0) {
            bestMargin = 0;
        }

        for (int slot = 0; slot < MAX_PARTY_SIZE; slot++) {
            AIMatchup candidate;

            if (!AIForecast_CanSendOut(battleSys, battleCtx, battler, slot)) {
                continue;
            }

            AIForecast_LoadPartyMon(battleSys, battleCtx, battler, slot);

            // The opponent gets to use its attack on the Pokemon that comes in
            if (source != BATTLER_NONE && mon->curHP > 0) {
                s32 damage = AIForecast_ThreatDamage(battleSys, battleCtx, source, battler, &threat);
                mon->curHP = damage >= mon->curHP ? 0 : mon->curHP - damage;
            }

            if (mon->curHP <= 0 || !OverallMatchup(battleSys, battleCtx, battler, 0, &candidate)) {
                continue;
            }

            int margin = AIForecast_MatchupMargin(&candidate);

            if (regenerating && mon->curHP < mon->maxHP / 2) {
                continue;
            }

            // Do not send in a Pokemon that is just as helpless
            if (candidate.turnsToKO == AI_FORECAST_TURNS_NEVER) {
                continue;
            }

            if (margin > bestMargin) {
                bestMargin = margin;
                picked = slot;
            }
        }

        *mon = saved;
    }

    AIForecast_RestoreUnknowns(battleSys, battleCtx, battler, &hidden);

    if (picked != MAX_PARTY_SIZE) {
        // Leave by hitting the opponent on the way out, if possible
        if (pivotSlot != LEARNED_MOVES_MAX && (current.movesFirst || current.turnsToFaint > 1)) {
            AI_CONTEXT.wantsToLeave[battler] = TRUE;
        } else {
            battleCtx->aiSwitchedPartySlot[battler] = picked;
            result = TRUE;
        }
    }

    return result;
}

void AIStrategy_RecordSwitch(BattleContext *battleCtx, int battler)
{
    // The Pokemon that comes in gets to act at least once
    AI_CONTEXT.noSwitchUntilTurn[battler] = battleCtx->totalTurns + 2;
}

void AIStrategy_RecordChoice(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int moveSlot)
{
    int target = AI_CONTEXT.selectedTarget[battler];
    AIMoveForecast forecast;

    AI_CONTEXT.plannedKOTurn[battler] = 0;
    AI_CONTEXT.wantsToLeave[battler] = FALSE;

    if (moveSlot < LEARNED_MOVES_MAX
        && target < MAX_BATTLERS
        && IsOpposing(battleSys, battler, target)
        && AIForecast_Move(battleSys, battleCtx, battleCtx->battleMons[battler].moves[moveSlot], battler, target, &forecast)
        && forecast.minDamage >= battleCtx->battleMons[target].curHP
        && forecast.accuracy >= 80) {
        AI_CONTEXT.plannedKOTurn[battler] = battleCtx->totalTurns + 1;
        AI_CONTEXT.plannedKOTarget[battler] = target;
    }
}

static BOOL LowersTargetStat(int effect)
{
    switch (effect) {
    case BATTLE_EFFECT_ATK_DOWN:
    case BATTLE_EFFECT_DEF_DOWN:
    case BATTLE_EFFECT_SPEED_DOWN:
    case BATTLE_EFFECT_SP_ATK_DOWN:
    case BATTLE_EFFECT_SP_DEF_DOWN:
    case BATTLE_EFFECT_ACC_DOWN:
    case BATTLE_EFFECT_EVA_DOWN:
    case BATTLE_EFFECT_ATK_DOWN_2:
    case BATTLE_EFFECT_DEF_DOWN_2:
    case BATTLE_EFFECT_SPEED_DOWN_2:
    case BATTLE_EFFECT_SP_ATK_DOWN_2:
    case BATTLE_EFFECT_SP_DEF_DOWN_2:
    case BATTLE_EFFECT_ACC_DOWN_2:
    case BATTLE_EFFECT_EVA_DOWN_2:
    case BATTLE_EFFECT_ATK_DEF_DOWN:
        return TRUE;

    default:
        return FALSE;
    }
}

static BOOL AbilityFoilsStatusMove(BattleContext *battleCtx, u16 move, int defender)
{
    if (battleCtx->battleMons[defender].curHP == 0) {
        return FALSE;
    }

    switch (Battler_Ability(battleCtx, defender)) {
    case ABILITY_SAP_SIPPER:
        return MOVE_DATA(move).type == TYPE_GRASS && MOVE_DATA(move).range != RANGE_OPPONENT_SIDE;

    case ABILITY_MAGIC_BOUNCE:
        return (MOVE_DATA(move).flags & MOVE_FLAG_CAN_MAGIC_COAT) != 0;

    case ABILITY_CONTRARY:
    case ABILITY_DEFIANT:
    case ABILITY_COMPETITIVE:
        return LowersTargetStat(MOVE_DATA(move).effect);

    default:
        return FALSE;
    }
}

void AIStrategy_ScoreAbilities(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int attacker = AI_CONTEXT.attacker;
    int defender = AI_CONTEXT.defender;

    if ((attacker & 1) == (defender & 1) || Battler_Ability(battleCtx, attacker) == ABILITY_MOLD_BREAKER) {
        return;
    }

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        u16 move = battleCtx->battleMons[attacker].moves[i];

        if (move == MOVE_NONE || MOVE_DATA(move).class != CLASS_STATUS || AI_CONTEXT.moveScore[i] <= 1) {
            continue;
        }

        BOOL foiled;

        switch (MOVE_DATA(move).range) {
        case RANGE_SINGLE_TARGET:
        case RANGE_ADJACENT_OPPONENTS:
        case RANGE_ALL_ADJACENT:
            foiled = AbilityFoilsStatusMove(battleCtx, move, defender);
            break;

        case RANGE_OPPONENT_SIDE:
            foiled = AbilityFoilsStatusMove(battleCtx, move, defender)
                || ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)
                    && AbilityFoilsStatusMove(battleCtx, move, BattleSystem_GetPartner(battleSys, defender)));
            break;

        default:
            foiled = FALSE;
            break;
        }

        if (foiled) {
            AI_CONTEXT.moveScore[i] = 1;
        }
    }
}
