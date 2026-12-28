#include "battle/ai_forecast.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/battle/trainer_ai.h"
#include "constants/items.h"
#include "constants/species.h"
#include "generated/abilities.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"

#include "battle/ai_context.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_lib.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "data/battle/weight_to_power.h"
#include "data/hit_rate_stages.h"

#include "flags.h"
#include "party.h"
#include "pokemon.h"

#define AI_CONTEXT (battleCtx->aiContext)

#define MIN_DAMAGE_ROLL 85
#define AVG_DAMAGE_ROLL 92

// Chance given to moves that only work if the opponent plays along.
#define SUCKER_PUNCH_ODDS 75
#define FOCUS_PUNCH_ODDS  25

// Weight in the middle of the table for party members, since loading the real one is slow.
#define PARTY_MON_WEIGHT 500

#define SEMI_INVULNERABLE_MASK (MOVE_EFFECT_AIRBORNE | MOVE_EFFECT_SHADOW_FORCE | MOVE_EFFECT_UNDERGROUND | MOVE_EFFECT_UNDERWATER)

typedef struct MoveParams {
    int power; // 0 for the power in the move's data
    int type; // TYPE_NORMAL for the type in the move's data
    int powerMul; // In tenths
    int hits;
    s32 flatDamage;
} MoveParams;

static BOOL IsOpposing(BattleSystem *battleSys, int battler, int other)
{
    return BattleSystem_GetBattlerSide(battleSys, battler) != BattleSystem_GetBattlerSide(battleSys, other);
}

BOOL AIForecast_TrainerHasFlag(BattleSystem *battleSys, int battler, u32 flag)
{
    return (battleSys->battleType & BATTLE_TYPE_TRAINER)
        && (battleSys->trainers[battler].header.aiMask & flag) != FALSE;
}

static BOOL BattlerKnowsMove(BattleContext *battleCtx, int battler, u16 move)
{
    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (battleCtx->battleMons[battler].moves[i] == move) {
            return TRUE;
        }
    }

    return FALSE;
}

static void AddMoveToList(u16 *moves, u16 move)
{
    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (moves[i] == move) {
            return;
        }

        if (moves[i] == MOVE_NONE) {
            moves[i] = move;
            return;
        }
    }
}

AISeenMon *AIForecast_SeenMon(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int partySlot)
{
    // Unless each battler has its own party, both battlers of a side share the same one
    if ((battleSys->battleType & (BATTLE_TYPE_TAG | BATTLE_TYPE_2vs2)) == FALSE) {
        opponent &= 1;
    }

    return &AI_CONTEXT.seenMons[opponent][partySlot];
}

void AIForecast_UpdateKnowledge(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    for (int opponent = 0; opponent < maxBattlers; opponent++) {
        if (!IsOpposing(battleSys, battler, opponent) || battleCtx->battleMons[opponent].curHP == 0) {
            continue;
        }

        AISeenMon *seen = AIForecast_SeenMon(battleSys, battleCtx, opponent, battleCtx->selectedPartySlot[opponent]);
        BattleMon *mon = &battleCtx->battleMons[opponent];
        u16 lastMove = battleCtx->movePrevByBattler[opponent];

        seen->seen = TRUE;

        // Only count moves from the battler's own set, not those called by e.g. Metronome.
        if (lastMove != MOVE_NONE && BattlerKnowsMove(battleCtx, opponent, lastMove)) {
            AddMoveToList(seen->moves, lastMove);
        }

        for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (seen->moves[i] != MOVE_NONE) {
                AddMoveToList(AI_CONTEXT.battlerMoves[opponent], seen->moves[i]);
            }
        }

        if (AI_CONTEXT.battlerAbilities[opponent] != ABILITY_NONE) {
            seen->ability = AI_CONTEXT.battlerAbilities[opponent];
        } else if (seen->ability == mon->ability) {
            AI_CONTEXT.battlerAbilities[opponent] = seen->ability;
        }

        if (AI_CONTEXT.battlerHeldItems[opponent] != ITEM_NONE) {
            seen->heldItem = AI_CONTEXT.battlerHeldItems[opponent];
        } else if (seen->heldItem == mon->heldItem) {
            AI_CONTEXT.battlerHeldItems[opponent] = seen->heldItem;
        }
    }
}

/**
 * @brief Get the ability that a player would assume an unrevealed opponent to have.
 */
static int AssumedAbility(BattleContext *battleCtx, int battler)
{
    int ability = battleCtx->battleMons[battler].ability;

    if (AI_CONTEXT.battlerAbilities[battler] != ABILITY_NONE) {
        return ability;
    }

    // These announce themselves as soon as one tries to switch
    if (ability == ABILITY_SHADOW_TAG || ability == ABILITY_MAGNET_PULL || ability == ABILITY_ARENA_TRAP) {
        return ability;
    }

    int ability1 = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battler].species, SPECIES_DATA_ABILITY_1);
    int ability2 = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battler].species, SPECIES_DATA_ABILITY_2);

    if ((ability2 == ABILITY_NONE || ability1 == ability2) && ability == ability1) {
        return ability;
    }

    return ABILITY_NONE;
}

void AIForecast_HideUnknowns(BattleSystem *battleSys, BattleContext *battleCtx, int battler, AIHiddenInfo *hidden)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    for (int opponent = 0; opponent < maxBattlers; opponent++) {
        BattleMon *mon = &battleCtx->battleMons[opponent];

        hidden->ability[opponent] = mon->ability;
        hidden->heldItem[opponent] = mon->heldItem;

        if (IsOpposing(battleSys, battler, opponent)) {
            mon->ability = AssumedAbility(battleCtx, opponent);

            if (AI_CONTEXT.battlerHeldItems[opponent] != mon->heldItem) {
                mon->heldItem = ITEM_NONE;
            }
        }
    }
}

void AIForecast_RestoreUnknowns(BattleSystem *battleSys, BattleContext *battleCtx, int battler, const AIHiddenInfo *hidden)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    for (int opponent = 0; opponent < maxBattlers; opponent++) {
        if (IsOpposing(battleSys, battler, opponent)) {
            battleCtx->battleMons[opponent].ability = hidden->ability[opponent];
            battleCtx->battleMons[opponent].heldItem = hidden->heldItem[opponent];
        }
    }
}

BOOL AIForecast_IsFaster(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int opponent)
{
    return BattleSystem_CompareBattlerSpeed(battleSys, battleCtx, battler, opponent, TRUE) == COMPARE_SPEED_FASTER;
}

static int HiddenPowerType(const BattleMon *mon)
{
    int type = ((mon->hpIV & 1) >> 0)
        | ((mon->attackIV & 1) << 1)
        | ((mon->defenseIV & 1) << 2)
        | ((mon->speedIV & 1) << 3)
        | ((mon->spAttackIV & 1) << 4)
        | ((mon->spDefenseIV & 1) << 5);

    type = (type * 15 / 63) + 1;

    return type >= TYPE_MYSTERY ? type + 1 : type;
}

static int PlateType(int itemEffect)
{
    static const u8 sPlateTypes[][2] = {
        { HOLD_EFFECT_ARCEUS_FIGHTING, TYPE_FIGHTING },
        { HOLD_EFFECT_ARCEUS_FLYING, TYPE_FLYING },
        { HOLD_EFFECT_ARCEUS_POISON, TYPE_POISON },
        { HOLD_EFFECT_ARCEUS_GROUND, TYPE_GROUND },
        { HOLD_EFFECT_ARCEUS_ROCK, TYPE_ROCK },
        { HOLD_EFFECT_ARCEUS_BUG, TYPE_BUG },
        { HOLD_EFFECT_ARCEUS_GHOST, TYPE_GHOST },
        { HOLD_EFFECT_ARCEUS_STEEL, TYPE_STEEL },
        { HOLD_EFFECT_ARCEUS_FIRE, TYPE_FIRE },
        { HOLD_EFFECT_ARCEUS_WATER, TYPE_WATER },
        { HOLD_EFFECT_ARCEUS_GRASS, TYPE_GRASS },
        { HOLD_EFFECT_ARCEUS_ELECTRIC, TYPE_ELECTRIC },
        { HOLD_EFFECT_ARCEUS_PSYCHIC, TYPE_PSYCHIC },
        { HOLD_EFFECT_ARCEUS_ICE, TYPE_ICE },
        { HOLD_EFFECT_ARCEUS_DRAGON, TYPE_DRAGON },
        { HOLD_EFFECT_ARCEUS_DARK, TYPE_DARK },
    };

    for (int i = 0; i < NELEMS(sPlateTypes); i++) {
        if (sPlateTypes[i][0] == itemEffect) {
            return sPlateTypes[i][1];
        }
    }

    return TYPE_NORMAL;
}

/**
 * @brief Work out everything that a move's effect changes about its damage.
 *
 * @return FALSE if the move deals no damage, or an amount that cannot be forecast.
 */
static BOOL GetMoveParams(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender, MoveParams *params)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    const BattleMon *target = &battleCtx->battleMons[defender];
    int basePower = MOVE_DATA(move).power;
    int i;

    params->power = 0;
    params->type = TYPE_NORMAL;
    params->powerMul = 10;
    params->hits = 1;
    params->flatDamage = 0;

    if (move == MOVE_NONE || basePower == 0) {
        return FALSE;
    }

    switch (MOVE_DATA(move).effect) {
    // Attacks that depend on what the opponent does, or that hit at some later point
    case BATTLE_EFFECT_ONE_HIT_KO:
    case BATTLE_EFFECT_COUNTER:
    case BATTLE_EFFECT_MIRROR_COAT:
    case BATTLE_EFFECT_METAL_BURST:
    case BATTLE_EFFECT_BIDE:
    case BATTLE_EFFECT_HIT_IN_3_TURNS:
    case BATTLE_EFFECT_BEAT_UP:
    case BATTLE_EFFECT_FLING:
    case BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL:
        return FALSE;

    case BATTLE_EFFECT_40_DAMAGE_FLAT:
        params->flatDamage = 40;
        break;

    case BATTLE_EFFECT_20_DAMAGE_FLAT:
        params->flatDamage = 20;
        break;

    case BATTLE_EFFECT_LEVEL_DAMAGE_FLAT:
    case BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL:
        params->flatDamage = mon->level;
        break;

    case BATTLE_EFFECT_HALVE_HP:
        params->flatDamage = target->curHP / 2;
        if (params->flatDamage == 0) {
            params->flatDamage = 1;
        }
        break;

    case BATTLE_EFFECT_SET_HP_EQUAL_TO_USER:
        if (target->curHP <= mon->curHP) {
            return FALSE;
        }
        params->flatDamage = target->curHP - mon->curHP;
        break;

    case BATTLE_EFFECT_POWER_BASED_ON_FRIENDSHIP:
        params->power = mon->friendship * 10 / 25;
        break;

    case BATTLE_EFFECT_POWER_BASED_ON_LOW_FRIENDSHIP:
        params->power = (255 - mon->friendship) * 10 / 25;
        break;

    case BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP:
        params->power = basePower * mon->curHP / mon->maxHP;
        break;

    case BATTLE_EFFECT_INCREASE_POWER_WITH_LESS_HP: {
        static const u8 sFlailPower[][2] = { { 1, 200 }, { 4, 150 }, { 9, 100 }, { 16, 80 }, { 32, 40 }, { 48, 20 } };
        int hpPixels = mon->curHP * 48 / mon->maxHP;

        for (i = 0; i < NELEMS(sFlailPower) - 1; i++) {
            if (hpPixels <= sFlailPower[i][0]) {
                break;
            }
        }

        params->power = sFlailPower[i][1];
        break;
    }

    case BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP:
        params->power = 1 + 120 * target->curHP / target->maxHP;
        break;

    case BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT:
        params->power = 120;

        for (i = 0; sWeightToPower[i][0] != 0xFFFF; i++) {
            if (sWeightToPower[i][0] >= Battler_Weight(battleCtx, attacker, defender)) {
                params->power = sWeightToPower[i][1];
                break;
            }
        }
        break;

    case BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED:
        // Comparing the battlers fills in their speed values
        BattleSystem_CompareBattlerSpeed(battleSys, battleCtx, attacker, defender, TRUE);
        if (battleCtx->monSpeedValues[attacker] == 0) {
            break;
        }

        params->power = 1 + 25 * battleCtx->monSpeedValues[defender] / battleCtx->monSpeedValues[attacker];
        if (params->power > 150) {
            params->power = 150;
        }
        break;

    case BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP:
        params->power = 60;

        for (i = BATTLE_STAT_HP; i < BATTLE_STAT_MAX; i++) {
            if (target->statBoosts[i] > DEFAULT_STAT_STAGE) {
                params->power += 20 * (target->statBoosts[i] - DEFAULT_STAT_STAGE);
            }
        }

        if (params->power > 200) {
            params->power = 200;
        }
        break;

    case BATTLE_EFFECT_MAGNITUDE: // Magnitude, by its average power
        params->power = 71;
        break;

    case BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP:
        params->power = 40;
        break;

    case BATTLE_EFFECT_SPIT_UP:
        if (mon->moveEffectsData.stockpileCount == 0) {
            return FALSE;
        }
        params->power = 100 * mon->moveEffectsData.stockpileCount;
        break;

    case BATTLE_EFFECT_NATURAL_GIFT:
        params->power = BattleSystem_GetItemData(battleCtx, mon->heldItem, ITEM_PARAM_NATURAL_GIFT_POWER);
        if (params->power == 0) {
            return FALSE;
        }
        params->type = BattleSystem_GetItemData(battleCtx, mon->heldItem, ITEM_PARAM_NATURAL_GIFT_TYPE);
        break;

    case BATTLE_EFFECT_JUDGMENT:
        params->type = PlateType(Battler_HeldItemEffect(battleCtx, attacker));
        break;

    case BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS:
        params->type = HiddenPowerType(mon);
        break;

    case BATTLE_EFFECT_CHANGE_TYPE_WITH_WEATHER:
        if (NO_CLOUD_NINE && (battleCtx->fieldConditionsMask & FIELD_CONDITION_WEATHER)) {
            params->powerMul = 20;

            if (WEATHER_IS_RAIN) {
                params->type = TYPE_WATER;
            } else if (WEATHER_IS_SAND) {
                params->type = TYPE_ROCK;
            } else if (WEATHER_IS_SUN) {
                params->type = TYPE_FIRE;
            } else if (WEATHER_IS_HAIL) {
                params->type = TYPE_ICE;
            }
        }
        break;

    case BATTLE_EFFECT_HIT_TWICE:
    case BATTLE_EFFECT_POISON_MULTI_HIT:
        params->hits = 2;
        break;

    case BATTLE_EFFECT_MULTI_HIT:
        params->hits = Battler_Ability(battleCtx, attacker) == ABILITY_SKILL_LINK ? 5 : 3;
        break;

    case BATTLE_EFFECT_HIT_THREE_TIMES:
        // Each hit is stronger than the last
        params->powerMul = 20;
        params->hits = 3;
        break;

    case BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED:
        if (mon->status & MON_CONDITION_FACADE_BOOST) {
            params->powerMul = 20;
        }
        break;

    case BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS:
        if (target->status & MON_CONDITION_PARALYSIS) {
            params->powerMul = 20;
        }
        break;

    case BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP:
        if (target->status & MON_CONDITION_SLEEP) {
            params->powerMul = 20;
        }
        break;

    case BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF:
        if (target->curHP <= target->maxHP / 2) {
            params->powerMul = 20;
        }
        break;

    case BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND:
    case BATTLE_EFFECT_DOUBLE_POWER_IF_HIT:
        if (!AIForecast_IsFaster(battleSys, battleCtx, attacker, defender)) {
            params->powerMul = 20;
        }
        break;

    case BATTLE_EFFECT_REMOVE_HELD_ITEM:
        if (target->heldItem != ITEM_NONE) {
            params->powerMul = 15;
        }
        break;

    case BATTLE_EFFECT_RECOIL_QUARTER:
    case BATTLE_EFFECT_RECOIL_THIRD:
    case BATTLE_EFFECT_RECOIL_HALF:
    case BATTLE_EFFECT_RECOIL_BURN_HIT:
    case BATTLE_EFFECT_RECOIL_PARALYZE_HIT:
    case BATTLE_EFFECT_CRASH_ON_MISS:
        if (Battler_Ability(battleCtx, attacker) == ABILITY_RECKLESS) {
            params->powerMul = 12;
        }
        break;

    default:
        break;
    }

    return TRUE;
}

/**
 * @brief Check if a battler with Analytic should expect to move after everyone else.
 */
static BOOL AnalyticBoostsAttack(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker)
{
    if (Battler_Ability(battleCtx, attacker) != ABILITY_ANALYTIC || MOVE_DATA(move).priority > 0) {
        return FALSE;
    }

    for (int i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (i != attacker
            && battleCtx->battleMons[i].curHP
            && MOVE_DATA(move).priority == 0
            && AIForecast_IsFaster(battleSys, battleCtx, attacker, i)) {
            return FALSE;
        }
    }

    return TRUE;
}

/**
 * @brief Check if a target's ability makes it immune to an attack, aside from those which the type
 * chart already covers.
 */
static BOOL AbilityBlocksAttack(BattleContext *battleCtx, u16 move, int moveType, int attacker, int defender)
{
    switch (Battler_Ability(battleCtx, defender)) {
    case ABILITY_TELEPATHY:
        return attacker != defender
            && (attacker & 1) == (defender & 1)
            && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_TELEPATHY);

    case ABILITY_VOLT_ABSORB:
    case ABILITY_MOTOR_DRIVE:
    case ABILITY_LIGHTNING_ROD:
        return moveType == TYPE_ELECTRIC
            && Battler_IgnorableAbility(battleCtx, attacker, defender, Battler_Ability(battleCtx, defender));

    case ABILITY_WATER_ABSORB:
    case ABILITY_STORM_DRAIN:
    case ABILITY_DRY_SKIN:
        return moveType == TYPE_WATER
            && Battler_IgnorableAbility(battleCtx, attacker, defender, Battler_Ability(battleCtx, defender));

    case ABILITY_SAP_SIPPER:
        return moveType == TYPE_GRASS
            && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_SAP_SIPPER);

    case ABILITY_FLASH_FIRE:
        return moveType == TYPE_FIRE
            && (battleCtx->battleMons[defender].status & MON_CONDITION_FREEZE) == FALSE
            && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_FLASH_FIRE);

    case ABILITY_DAMP:
        return MOVE_DATA(move).effect == BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE
            && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_DAMP);

    default:
        return FALSE;
    }
}

/**
 * @brief Get the critical hit type of an attack which always lands one, or 1 if it does not.
 */
static int CalcGuaranteedCritical(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender)
{
    int criticalStage = 0;

    switch (MOVE_DATA(move).effect) {
    case BATTLE_EFFECT_HIGH_CRITICAL:
    case BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT:
    case BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT:
    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT:
    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH:
        criticalStage = 1;
        break;
    }

    u32 sideConditions = battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, defender)];

    if (BattleSystem_CalcCriticalRate(battleCtx, attacker, defender, criticalStage, sideConditions) != 1) {
        return 1;
    }

    return Battler_Ability(battleCtx, attacker) == ABILITY_SNIPER ? 3 : 2;
}

/**
 * @brief Compute the highest damage roll of an attack, for a single hit. Counts a critical hit only if it is certain.
 */
static s32 CalcHitDamage(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, const MoveParams *params, int attacker, int defender)
{
    int attackerAbility = Battler_Ability(battleCtx, attacker);
    int itemEffect = Battler_HeldItemEffect(battleCtx, attacker);
    u32 effectiveness = 0;
    s32 damage;
    int moveType;

    if (attackerAbility == ABILITY_NORMALIZE) {
        moveType = TYPE_NORMAL;
    } else if (Move_IsRefrigerated(battleCtx, attackerAbility, move)) {
        moveType = TYPE_ICE;
    } else if (params->type != TYPE_NORMAL) {
        moveType = params->type;
    } else {
        moveType = MOVE_DATA(move).type;
    }

    if (AbilityBlocksAttack(battleCtx, move, moveType, attacker, defender)) {
        return 0;
    }

    if (params->flatDamage) {
        damage = params->flatDamage;
        battleCtx->battleStatusMask |= SYSCTL_IGNORE_TYPE_CHECKS;
    } else {
        int powerMul = battleCtx->powerMul;
        int criticalMul = CalcGuaranteedCritical(battleSys, battleCtx, move, attacker, defender);

        battleCtx->powerMul = params->powerMul;
        damage = BattleSystem_CalcMoveDamage(battleSys,
            battleCtx,
            move,
            battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, defender)],
            battleCtx->fieldConditionsMask,
            params->power,
            params->type,
            attacker,
            defender,
            criticalMul);
        damage = BattleSystem_ApplyCriticalMulti(damage, criticalMul);
        battleCtx->powerMul = powerMul;

        if (AnalyticBoostsAttack(battleSys, battleCtx, move, attacker)) {
            damage = damage * 13 / 10;
        }

        if (itemEffect == HOLD_EFFECT_HP_DRAIN_ON_ATK) {
            damage = damage * (100 + Battler_HeldItemPower(battleCtx, attacker, ITEM_POWER_CHECK_ALL)) / 100;
        } else if (itemEffect == HOLD_EFFECT_BOOST_REPEATED) {
            damage = damage * (10 + battleCtx->battleMons[attacker].moveEffectsData.metronomeTurns) / 10;
        }
    }

    damage = BattleSystem_ApplyTypeChart(battleSys, battleCtx, move, params->type, attacker, defender, damage, &effectiveness);
    battleCtx->battleStatusMask &= ~SYSCTL_IGNORE_TYPE_CHECKS;

    if (effectiveness & MOVE_STATUS_IMMUNE) {
        return 0;
    }

    return damage;
}

/**
 * @brief Compute the chance of a move to hit and to work, following the game's own accuracy check.
 */
static int CalcAccuracy(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender)
{
    const BattleMon *mon = &battleCtx->battleMons[attacker];
    const BattleMon *target = &battleCtx->battleMons[defender];
    int attackerAbility = Battler_Ability(battleCtx, attacker);
    int effect = MOVE_DATA(move).effect;
    int odds = 100;

    // Moves which only work under certain conditions
    switch (effect) {
    case BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP:
        if ((target->status & MON_CONDITION_SLEEP) == FALSE) {
            return 0;
        }
        break;

    case BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP:
        if ((mon->status & MON_CONDITION_SLEEP) == FALSE) {
            return 0;
        }
        break;

    case BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY:
        if (mon->moveEffectsData.fakeOutTurnNumber - battleCtx->totalTurns < 0) {
            return 0;
        }
        break;

    case BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING:
        if (target->status & MON_CONDITION_SLEEP) {
            return 0;
        }
        odds = SUCKER_PUNCH_ODDS;
        break;

    case BATTLE_EFFECT_HIT_LAST_FAIL_IF_HIT:
        if ((target->status & MON_CONDITION_SLEEP) == FALSE
            && (mon->statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) == FALSE) {
            odds = FOCUS_PUNCH_ODDS;
        }
        break;
    }

    if (attackerAbility == ABILITY_NO_GUARD || Battler_Ability(battleCtx, defender) == ABILITY_NO_GUARD) {
        return odds;
    }

    // A faster attacker cannot reach a target that is still e.g. underground
    if ((target->moveEffectsMask & SEMI_INVULNERABLE_MASK)
        && AIForecast_IsFaster(battleSys, battleCtx, attacker, defender)) {
        return 0;
    }

    int hitRate = MOVE_DATA(move).accuracy;

    if (hitRate == 0
        || (NO_CLOUD_NINE && WEATHER_IS_RAIN && effect == BATTLE_EFFECT_THUNDER)
        || (NO_CLOUD_NINE && WEATHER_IS_HAIL && effect == BATTLE_EFFECT_BLIZZARD)) {
        return odds;
    }

    if (NO_CLOUD_NINE && WEATHER_IS_SUN && effect == BATTLE_EFFECT_THUNDER) {
        hitRate = 50;
    }

    int stage = mon->statBoosts[BATTLE_STAT_ACCURACY];
    if (attackerAbility != ABILITY_UNAWARE
        && !((target->statusVolatile & VOLATILE_CONDITION_FORESIGHT) && target->statBoosts[BATTLE_STAT_EVASION] > DEFAULT_STAT_STAGE)) {
        stage += DEFAULT_STAT_STAGE - target->statBoosts[BATTLE_STAT_EVASION];
    }

    if (stage < MIN_STAT_STAGE) {
        stage = MIN_STAT_STAGE;
    } else if (stage > MAX_STAT_STAGE) {
        stage = MAX_STAT_STAGE;
    }

    hitRate = hitRate * HitRateByStage[stage].numerator / HitRateByStage[stage].denominator;

    if (attackerAbility == ABILITY_COMPOUND_EYES) {
        hitRate = hitRate * 130 / 100;
    } else if (attackerAbility == ABILITY_HUSTLE && MOVE_DATA(move).class == CLASS_PHYSICAL) {
        hitRate = hitRate * 80 / 100;
    }

    if (NO_CLOUD_NINE) {
        if ((WEATHER_IS_SAND && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_SAND_VEIL))
            || (WEATHER_IS_HAIL && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_SNOW_CLOAK))) {
            hitRate = hitRate * 80 / 100;
        }

        if (battleCtx->fieldConditionsMask & FIELD_CONDITION_DEEP_FOG) {
            hitRate = hitRate * 6 / 10;
        }
    }

    if (Battler_HeldItemEffect(battleCtx, defender) == HOLD_EFFECT_ACC_REDUCE) {
        hitRate = hitRate * (100 - Battler_HeldItemPower(battleCtx, defender, ITEM_POWER_CHECK_ALL)) / 100;
    }

    if (Battler_HeldItemEffect(battleCtx, attacker) == HOLD_EFFECT_ACCURACY_UP) {
        hitRate = hitRate * (100 + Battler_HeldItemPower(battleCtx, attacker, ITEM_POWER_CHECK_ALL)) / 100;
    }

    if (battleCtx->fieldConditionsMask & FIELD_CONDITION_GRAVITY) {
        hitRate = hitRate * 10 / 6;
    }

    if (hitRate > 100) {
        hitRate = 100;
    }

    return hitRate * odds / 100;
}

/**
 * @brief Check if a battler would be left with 1 HP by a single hit that is strong enough to KO it,
 * or if a Substitute would take the hit.
 */
static BOOL SurvivesAnyHit(BattleContext *battleCtx, int attacker, int defender)
{
    const BattleMon *target = &battleCtx->battleMons[defender];

    if (target->statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) {
        return TRUE;
    }

    return target->curHP == target->maxHP
        && target->maxHP > 1
        && (Battler_HeldItemEffect(battleCtx, defender) == HOLD_EFFECT_ENDURE
            || Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_STURDY) == TRUE);
}

static s32 LimitToSurvivingHit(BattleContext *battleCtx, s32 damage, int hits, int attacker, int defender)
{
    s32 curHP = battleCtx->battleMons[defender].curHP;

    if (damage >= curHP
        && (hits == 1 || (battleCtx->battleMons[defender].statusVolatile & VOLATILE_CONDITION_SUBSTITUTE))
        && SurvivesAnyHit(battleCtx, attacker, defender)) {
        return curHP - 1;
    }

    return damage;
}

BOOL AIForecast_Move(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender, AIMoveForecast *forecast)
{
    MoveParams params;

    forecast->minDamage = 0;
    forecast->maxDamage = 0;
    forecast->accuracy = 0;

    if (!GetMoveParams(battleSys, battleCtx, move, attacker, defender, &params)) {
        return FALSE;
    }

    s32 hit = CalcHitDamage(battleSys, battleCtx, move, &params, attacker, defender);

    forecast->maxDamage = hit * params.hits;
    forecast->minDamage = params.flatDamage ? hit : hit * MIN_DAMAGE_ROLL / 100 * params.hits;

    // Multiscale only softens the first of several hits
    if (params.hits > 1
        && params.flatDamage == 0
        && battleCtx->battleMons[defender].curHP == battleCtx->battleMons[defender].maxHP
        && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_MULTISCALE) == TRUE) {
        forecast->maxDamage += hit * (params.hits - 1);
        forecast->minDamage += hit * MIN_DAMAGE_ROLL / 100 * (params.hits - 1);
    }

    if (hit) {
        if (forecast->minDamage == 0) {
            forecast->minDamage = 1;
        }

        // These may roll lower than the averages used above
        if (MOVE_DATA(move).effect == BATTLE_EFFECT_MULTI_HIT && params.hits == 3) {
            forecast->minDamage = forecast->minDamage * 2 / 3;
        } else if (MOVE_DATA(move).effect == BATTLE_EFFECT_MAGNITUDE || MOVE_DATA(move).effect == BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL) {
            forecast->minDamage /= 2;
        }

        forecast->maxDamage = LimitToSurvivingHit(battleCtx, forecast->maxDamage, params.hits, attacker, defender);
        if (forecast->minDamage > forecast->maxDamage) {
            forecast->minDamage = forecast->maxDamage;
        }

        forecast->accuracy = CalcAccuracy(battleSys, battleCtx, move, attacker, defender);
    }

    return TRUE;
}

static BOOL CannotActThisTurn(BattleContext *battleCtx, int battler)
{
    const BattleMon *mon = &battleCtx->battleMons[battler];

    return (mon->status & MON_CONDITION_FREEZE)
        || (mon->status & MON_CONDITION_SLEEP) > 1
        || (mon->statusVolatile & VOLATILE_CONDITION_RECHARGING)
        || Battler_CheckTruant(battleCtx, battler);
}

s32 AIForecast_ThreatDamage(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int target, const AIThreat *threat)
{
    s32 damage;

    if (threat->move != MOVE_NONE) {
        AIMoveForecast forecast;
        AIForecast_Move(battleSys, battleCtx, threat->move, opponent, target, &forecast);
        return forecast.accuracy ? forecast.maxDamage : 0;
    }

    if (threat->damage == 0) {
        return 0;
    }

    // A plain attack without any side effects stands in for the unknown move
    MoveParams params;
    u16 move;

    if (threat->guessType == TYPE_NORMAL) {
        move = threat->guessClass == CLASS_PHYSICAL ? MOVE_POUND : MOVE_SWIFT;
    } else {
        move = threat->guessClass == CLASS_PHYSICAL ? MOVE_PECK : MOVE_POWER_GEM;
    }

    int level = battleCtx->battleMons[opponent].level;

    params.power = level < 18 ? 40 : (level < 30 ? 60 : 80);
    params.type = threat->guessType;
    params.powerMul = 10;
    params.hits = 1;
    params.flatDamage = 0;

    damage = CalcHitDamage(battleSys, battleCtx, move, &params, opponent, target);
    return LimitToSurvivingHit(battleCtx, damage, 1, opponent, target);
}

void AIForecast_WorstThreat(BattleSystem *battleSys, BattleContext *battleCtx, int opponent, int target, AIThreat *threat)
{
    const BattleMon *mon = &battleCtx->battleMons[opponent];
    AIThreat candidate;
    int numKnownMoves = 0;

    threat->damage = 0;
    threat->move = MOVE_NONE;
    threat->guessType = TYPE_NORMAL;
    threat->guessClass = CLASS_PHYSICAL;
    threat->killsWithPriority = FALSE;

    if (mon->curHP == 0 || CannotActThisTurn(battleCtx, opponent)) {
        return;
    }

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        candidate.move = AI_CONTEXT.battlerMoves[opponent][i];

        if (candidate.move == MOVE_NONE || !BattlerKnowsMove(battleCtx, opponent, candidate.move)) {
            continue;
        }

        numKnownMoves++;
        candidate.damage = AIForecast_ThreatDamage(battleSys, battleCtx, opponent, target, &candidate);

        if (candidate.damage >= battleCtx->battleMons[target].curHP
            && MOVE_DATA(candidate.move).priority > 0) {
            threat->killsWithPriority = TRUE;
        }

        if (candidate.damage > threat->damage) {
            threat->damage = candidate.damage;
            threat->move = candidate.move;
        }
    }

    if (numKnownMoves == LEARNED_MOVES_MAX) {
        return;
    }

    candidate.move = MOVE_NONE;
    candidate.guessClass = mon->attack >= mon->spAttack ? CLASS_PHYSICAL : CLASS_SPECIAL;

    for (int i = 0; i < 2; i++) {
        candidate.guessType = i == 0 ? mon->type1 : mon->type2;
        candidate.damage = 1;
        candidate.damage = AIForecast_ThreatDamage(battleSys, battleCtx, opponent, target, &candidate);

        if (candidate.damage > threat->damage) {
            threat->damage = candidate.damage;
            threat->move = MOVE_NONE;
            threat->guessType = candidate.guessType;
            threat->guessClass = candidate.guessClass;
        }
    }
}

static int TurnsToDeal(s32 hp, s32 damagePerTurn)
{
    if (damagePerTurn <= 0 || hp > damagePerTurn * (AI_FORECAST_TURNS_NEVER - 1)) {
        return AI_FORECAST_TURNS_NEVER;
    }

    return (hp + damagePerTurn - 1) / damagePerTurn;
}

/**
 * @brief Get the share of its damage which a move deals per turn if it is used over and over, as a
 * percentage. Moves which cannot be relied on for a longer fight return 0.
 */
static int RepeatedUseRate(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker)
{
    switch (MOVE_DATA(move).effect) {
    case BATTLE_EFFECT_FAINT_SELF_HALVE_TARGET_DEFENSE:
    case BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY:
        return 0;

    case BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN:
        if (NO_CLOUD_NINE && WEATHER_IS_SUN) {
            return 100;
        }
        return 50;

    case BATTLE_EFFECT_RECHARGE_AFTER:
    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT:
    case BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH:
    case BATTLE_EFFECT_CHARGE_TURN_DEF_UP:
    case BATTLE_EFFECT_FLY:
    case BATTLE_EFFECT_DIG:
    case BATTLE_EFFECT_DIVE:
    case BATTLE_EFFECT_BOUNCE:
    case BATTLE_EFFECT_SHADOW_FORCE:
        return 50;

    default:
        return 100;
    }
}

void AIForecast_Matchup(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int opponent, int invalidMoves, AIMatchup *matchup)
{
    BattleMon *mon = &battleCtx->battleMons[battler];
    s32 opponentHP = battleCtx->battleMons[opponent].curHP;
    s32 bestSingleHit = 0;
    AIThreat threat;

    matchup->bestDamage = 0;

    for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
        AIMoveForecast forecast;

        if ((invalidMoves & FlagIndex(i))
            || mon->ppCur[i] == 0
            || !AIForecast_Move(battleSys, battleCtx, mon->moves[i], battler, opponent, &forecast)) {
            continue;
        }

        int rate = RepeatedUseRate(battleSys, battleCtx, mon->moves[i], battler);
        s32 damage = (forecast.minDamage + forecast.maxDamage) / 2;

        if (rate == 100 && forecast.accuracy >= 70 && damage > bestSingleHit) {
            bestSingleHit = damage;
        }

        damage = damage * forecast.accuracy / 100 * rate / 100;

        if (damage > matchup->bestDamage) {
            matchup->bestDamage = damage;
        }
    }

    matchup->turnsToKO = TurnsToDeal(opponentHP, matchup->bestDamage);

    // Do not let a slightly inaccurate move hide that a single hit is enough
    if (bestSingleHit >= opponentHP) {
        matchup->turnsToKO = 1;
    }

    AIForecast_WorstThreat(battleSys, battleCtx, opponent, battler, &threat);
    matchup->threatDamage = threat.damage;
    matchup->turnsToFaint = TurnsToDeal(mon->curHP, threat.damage);
    matchup->movesFirst = AIForecast_IsFaster(battleSys, battleCtx, battler, opponent) && !threat.killsWithPriority;
}

int AIForecast_MatchupMargin(const AIMatchup *matchup)
{
    return (matchup->turnsToFaint - matchup->turnsToKO) * 2 + (matchup->movesFirst ? 1 : -1);
}

static s32 EntryHazardDamage(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    const BattleMon *mon = &battleCtx->battleMons[battler];
    int side = BattleSystem_GetBattlerSide(battleSys, battler);
    int ability = Battler_Ability(battleCtx, battler);
    s32 damage = 0;

    if (ability == ABILITY_MAGIC_GUARD) {
        return 0;
    }

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_STEALTH_ROCK) {
        damage += mon->maxHP * BattleSystem_TypeMatchupMultiplier(TYPE_ROCK, mon->type1, mon->type2) / (TYPE_MULTI_BASE_DAMAGE * 8);
    }

    if (battleCtx->sideConditions[side].spikesLayers
        && ability != ABILITY_LEVITATE
        && mon->type1 != TYPE_FLYING
        && mon->type2 != TYPE_FLYING) {
        damage += mon->maxHP / ((5 - battleCtx->sideConditions[side].spikesLayers) * 2);
    }

    return damage;
}

void AIForecast_LoadPartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot)
{
    Pokemon *partyMon = BattleSystem_GetPartyPokemon(battleSys, battler, partySlot);
    BattleMon *mon = &battleCtx->battleMons[battler];
    int i;

    MI_CpuClear8(mon, sizeof(BattleMon));

    mon->species = Pokemon_GetValue(partyMon, MON_DATA_SPECIES, NULL);
    mon->attack = Pokemon_GetValue(partyMon, MON_DATA_ATK, NULL);
    mon->defense = Pokemon_GetValue(partyMon, MON_DATA_DEF, NULL);
    mon->speed = Pokemon_GetValue(partyMon, MON_DATA_SPEED, NULL);
    mon->spAttack = Pokemon_GetValue(partyMon, MON_DATA_SP_ATK, NULL);
    mon->spDefense = Pokemon_GetValue(partyMon, MON_DATA_SP_DEF, NULL);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        mon->moves[i] = Pokemon_GetValue(partyMon, MON_DATA_MOVE1 + i, NULL);
        mon->ppCur[i] = Pokemon_GetValue(partyMon, MON_DATA_MOVE1_PP + i, NULL);
    }

    for (i = 0; i < BATTLE_STAT_MAX; i++) {
        mon->statBoosts[i] = DEFAULT_STAT_STAGE;
    }

    mon->hpIV = Pokemon_GetValue(partyMon, MON_DATA_HP_IV, NULL);
    mon->attackIV = Pokemon_GetValue(partyMon, MON_DATA_ATK_IV, NULL);
    mon->defenseIV = Pokemon_GetValue(partyMon, MON_DATA_DEF_IV, NULL);
    mon->speedIV = Pokemon_GetValue(partyMon, MON_DATA_SPEED_IV, NULL);
    mon->spAttackIV = Pokemon_GetValue(partyMon, MON_DATA_SPATK_IV, NULL);
    mon->spDefenseIV = Pokemon_GetValue(partyMon, MON_DATA_SPDEF_IV, NULL);
    mon->type1 = Pokemon_GetValue(partyMon, MON_DATA_TYPE_1, NULL);
    mon->type2 = Pokemon_GetValue(partyMon, MON_DATA_TYPE_2, NULL);
    mon->gender = Pokemon_GetGender(partyMon);
    mon->formNum = Pokemon_GetValue(partyMon, MON_DATA_FORM, NULL);
    mon->ability = Pokemon_GetValue(partyMon, MON_DATA_ABILITY, NULL);
    mon->status = Pokemon_GetValue(partyMon, MON_DATA_STATUS, NULL);
    mon->heldItem = Pokemon_GetValue(partyMon, MON_DATA_HELD_ITEM, NULL);
    mon->level = Pokemon_GetValue(partyMon, MON_DATA_LEVEL, NULL);
    mon->friendship = Pokemon_GetValue(partyMon, MON_DATA_FRIENDSHIP, NULL);
    mon->curHP = Pokemon_GetValue(partyMon, MON_DATA_HP, NULL);
    mon->maxHP = Pokemon_GetValue(partyMon, MON_DATA_MAX_HP, NULL);
    mon->weight = PARTY_MON_WEIGHT;
    mon->moveEffectsData.fakeOutTurnNumber = battleCtx->totalTurns + 1;
    mon->moveEffectsData.slowStartTurnNumber = battleCtx->totalTurns + 1;

    if (battleCtx->sideConditions[BattleSystem_GetBattlerSide(battleSys, battler)].knockedOffItemsMask & FlagIndex(partySlot)) {
        mon->heldItem = ITEM_NONE;
    }

    mon->curHP -= EntryHazardDamage(battleSys, battleCtx, battler);
    if (mon->curHP < 0) {
        mon->curHP = 0;
    }
}

BOOL AIForecast_CanSendOut(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot)
{
    int partner = battler;

    if ((battleSys->battleType & (BATTLE_TYPE_TAG | BATTLE_TYPE_2vs2)) == FALSE) {
        partner = BattleSystem_GetPartner(battleSys, battler);
    }

    if (partySlot >= BattleSystem_GetPartyCount(battleSys, battler)
        || partySlot == battleCtx->selectedPartySlot[battler]
        || partySlot == battleCtx->selectedPartySlot[partner]
        || partySlot == battleCtx->aiSwitchedPartySlot[battler]
        || partySlot == battleCtx->aiSwitchedPartySlot[partner]) {
        return FALSE;
    }

    Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, battler, partySlot);
    int species = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);

    return species != SPECIES_NONE
        && species != SPECIES_EGG
        && Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0;
}

int AIForecast_PickReplacement(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int picked = MAX_PARTY_SIZE;
    int maxScore = 0;
    AIHiddenInfo hidden;
    BattleMon saved = battleCtx->battleMons[battler];

    AIForecast_UpdateKnowledge(battleSys, battleCtx, battler);
    AIForecast_HideUnknowns(battleSys, battleCtx, battler, &hidden);

    for (int slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (!AIForecast_CanSendOut(battleSys, battleCtx, battler, slot)) {
            continue;
        }

        AIForecast_LoadPartyMon(battleSys, battleCtx, battler, slot);

        BattleMon *mon = &battleCtx->battleMons[battler];
        int score = 0;
        int numOpponents = 0;
        BOOL suitable = TRUE;

        for (int opponent = 0; opponent < maxBattlers && mon->curHP > 0; opponent++) {
            AIMatchup matchup;

            if (!IsOpposing(battleSys, battler, opponent) || battleCtx->battleMons[opponent].curHP == 0) {
                continue;
            }

            AIForecast_Matchup(battleSys, battleCtx, battler, opponent, 0, &matchup);

            // When replacing a Pokemon mid-turn, the opponent may still get a hit in
            if (matchup.turnsToFaint < AI_FORECAST_TURNS_NEVER
                && Battler_MovedThisTurn(battleCtx, opponent) == FALSE) {
                matchup.turnsToFaint--;
            }

            int margin = AIForecast_MatchupMargin(&matchup);
            int tier = 0;

            if (matchup.turnsToFaint > 0 && matchup.movesFirst && matchup.turnsToKO == 1) {
                tier = 2000;
            } else if (matchup.turnsToFaint >= 2 && margin > 0) {
                tier = 1000;
            } else {
                suitable = FALSE;
            }

            score += tier + margin * 20 + mon->curHP * 10 / mon->maxHP;
            numOpponents++;
        }

        if (numOpponents == 0) {
            continue;
        }

        // Against two opponents, it is enough to do well overall
        score /= numOpponents;
        if ((suitable || (numOpponents > 1 && score >= 1000)) && score > maxScore) {
            maxScore = score;
            picked = slot;
        }
    }

    battleCtx->battleMons[battler] = saved;
    AIForecast_RestoreUnknowns(battleSys, battleCtx, battler, &hidden);

    return picked;
}
