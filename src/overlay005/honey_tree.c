#include "overlay005/honey_tree.h"

#include <nitro.h>

#include "constants/field/script_ranges.h"
#include "constants/fieldmap.h"
#include "constants/map_object.h"
#include "constants/versions.h"

#include "field/field_system.h"
#include "overlay005/land_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "heap.h"
#include "inlines.h"
#include "map_matrix.h"
#include "narc.h"
#include "player_avatar.h"
#include "save_player.h"
#include "special_encounter.h"
#include "terrain_collision_manager.h"

#include "res/field/props/models/prop_models.naix"

#define TREE_GROUP_A 1
#define TREE_GROUP_B 2
#define TREE_GROUP_C 3

static void GetTreeEncounterGroup(u8 *param1);
static void GetTreeEncounterSlot(u8 *slot);
static void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2);
static u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID);
static const int GetEncounterTableFromGroup(const u8 param0);
static const int GetShakesFromGroup(const u8 param0);
static const BOOL GetShakingValue(const int numShakes, u8 *value);
static const BOOL SixHoursSinceSlathered(const int param0);

static const int sHoneyTreeMapHeaderIDs[NUM_HONEY_TREES] = {
    MAP_HEADER_ROUTE_205_SOUTH,
    MAP_HEADER_ROUTE_205_NORTH,
    MAP_HEADER_ROUTE_206,
    MAP_HEADER_ROUTE_207,
    MAP_HEADER_ROUTE_208,
    MAP_HEADER_ROUTE_209,
    MAP_HEADER_ROUTE_210_SOUTH,
    MAP_HEADER_ROUTE_210_NORTH,
    MAP_HEADER_ROUTE_211_EAST,
    MAP_HEADER_ROUTE_212_NORTH,
    MAP_HEADER_ROUTE_212_SOUTH,
    MAP_HEADER_ROUTE_213,
    MAP_HEADER_ROUTE_214,
    MAP_HEADER_ROUTE_215,
    MAP_HEADER_ROUTE_218,
    MAP_HEADER_ROUTE_221,
    MAP_HEADER_ROUTE_222,
    MAP_HEADER_VALLEY_WINDWORKS_OUTSIDE,
    MAP_HEADER_ETERNA_FOREST_OUTSIDE,
    MAP_HEADER_FUEGO_IRONWORKS_OUTSIDE,
    MAP_HEADER_FLOAROMA_MEADOW
};

// Seems they considered having version exclusive Honey Tree encounters.
static const int sEncounterTableIndexes_DPt[] = {
    0x2,
    0x3,
    0x4
};

// These IDs ultimately point to the same encounters.
static const int sEncounterTableIndexes_P_Unused[] = {
    0x5,
    0x6,
    0x7
};

HoneyTreeShakeList *HoneyTree_ShakeDataInit(void)
{
    HoneyTreeShakeList *data = Heap_Alloc(HEAP_ID_FIELD1, sizeof(HoneyTreeShakeList));

    for (u8 i = 0; i < NUM_HONEY_TREES; i++) {
        data->trees[i].shakeValue = 0;
        data->trees[i].isShaking = FALSE;
    }

    return data;
}

void HoneyTree_FreeShakeData(HoneyTreeShakeList **data)
{
    Heap_Free(*data);
    *data = NULL;
}

BOOL HoneyTree_TryInteract(FieldSystem *fieldSystem, int *eventId)
{
    TerrainCollisionHitbox v0;
    int x, z;
    BOOL isFacingHoneyTree;

    *eventId = SCRIPT_ID(COMMON_SCRIPTS, 8);

    x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    z = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    if (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar) == DIR_NORTH) { // Honey Trees can only be interacted with from below.
        TerrainCollisionHitbox_Init(x, z, 0, -1, 1, 1, &v0);
        isFacingHoneyTree = FieldSystem_FindCollidingLoadedMapPropByModelID(fieldSystem, honey_tree_nsbmd, &v0, NULL);
    } else {
        isFacingHoneyTree = FALSE;
    }

    return isFacingHoneyTree;
}

u16 HoneyTree_GetTreeSlatherStatus(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    if (SixHoursSinceSlathered(tree->minutesRemaining)) {
        return TREE_STATUS_ENCOUNTER; // tree can have Pokemon
    } else if (tree->minutesRemaining != 0) {
        return TREE_STATUS_SLATHERED; // tree is slathered
    } else {
        return TREE_STATUS_BARE; // tree is bare
    }
}

void HoneyTree_SlatherTree(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    tree->minutesRemaining = (24 * 60); // slathering lasts for one day

    // Slathering the same tree twice in succession has a 90% chance to give the same group again.
    if (SpecialEncounter_GetLastSlatheredTreeId(treeDat) == treeId) {
        if ((LCRNG_RandMod(100)) < 90) {
            GetTreeEncounterSlot(&tree->encounterSlot);
            tree->numShakes = GetShakesFromGroup(tree->encounterGroup);
            return;
        }
    }

    GetTreeEncounterGroup(&tree->encounterGroup);
    GetTreeEncounterSlot(&tree->encounterSlot);
    tree->encounterTableIndex = GetEncounterTableFromGroup(tree->encounterGroup);
    tree->numShakes = GetShakesFromGroup(tree->encounterGroup);

    SpecialEncounter_SetLastSlatheredTreeId(treeId, treeDat);
}

void HoneyTree_StopShaking(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    if (fieldSystem->unk_A8->trees[treeId].isShaking) {
        MapPropManager *v3;

        u8 v1 = LandDataManager_GetTrackedTargetLoadedMapsQuadrant(fieldSystem->landDataMan);

        LandDataManager_GetLoadedMapPropManager(v1, fieldSystem->landDataMan, &v3);

        MapProp *v2 = MapPropManager_FindLoadedPropByModelID(v3, honey_tree_nsbmd);
        NNSG3dRenderObj *v4 = MapProp_GetRenderObj(v2);

        if (v2 != NULL) {
            MapPropAnimationManager_RemoveAnimationFromRenderObj(fieldSystem->mapPropAnimMan, v4, honey_tree_nsbmd, fieldSystem->unk_A8->trees[treeId].shakeValue);
        }

        fieldSystem->unk_A8->trees[treeId].isShaking = FALSE;
    }
}

// Group A is common (60%), group B is uncommon (30%), group C is rare (10%).
// There is no "no encounter" group: every slathered tree produces a Pokemon.
static void GetTreeEncounterGroup(u8 *group)
{
    int roll = LCRNG_RandMod(100);

    if (roll < 60) {
        *group = TREE_GROUP_A;
    } else if (roll < 90) {
        *group = TREE_GROUP_B;
    } else {
        *group = TREE_GROUP_C;
    }
}

// All slots in a tier share the same rate.
static void GetTreeEncounterSlot(u8 *slot)
{
    *slot = LCRNG_RandMod(6);
}

// Return value is used to read from the encounter table NARC. This is effectively group - 1.
static const int GetEncounterTableFromGroup(const u8 group)
{
    int table;

    if (group == TREE_GROUP_C) {
        table = 2;
    } else if (group == TREE_GROUP_B) {
        table = 1;
    } else {
        table = 0;
    }

    return table;
}

static const int GetShakesFromGroup(const u8 group)
{
    int numShakes;
    int roll = LCRNG_RandMod(100);

    if (group == TREE_GROUP_C) {
        if (roll < 5) {
            numShakes = 2;
        } else if (roll < 6) {
            numShakes = 1;
        } else if (roll < 7) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else if (group == TREE_GROUP_B) {
        if (roll < 75) {
            numShakes = 2;
        } else if (roll < 95) {
            numShakes = 1;
        } else if (roll < 96) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else if (group == TREE_GROUP_A) {
        if (roll < 19) {
            numShakes = 2;
        } else if (roll < 79) {
            numShakes = 1;
        } else if (roll < 99) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else {
        if (roll < 1) {
            numShakes = 2;
        } else if (roll < 19) {
            numShakes = 1;
        } else if (roll < 99) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    }

    return numShakes;
}

// Related to the Honey Tree shaking animation. Not sure what exactly this value represents. Number of times the anim repeats, maybe?
static const BOOL GetShakingValue(const int numShakes, u8 *value)
{
    u8 unused;
    BOOL isShaking = TRUE;

    if (numShakes == 3) {
        *value = 2;
    } else if (numShakes == 2) {
        *value = 1;
    } else if (numShakes == 1) {
        *value = 0;
    } else {
        isShaking = FALSE;
    }

    return isShaking;
}

static void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2)
{
    u16 mapId = MapMatrix_GetMapHeaderIDAtIndex(fieldSystem->mapMatrix, param2);
    u8 treeId = GetTreeIDFromMapHeaderID(mapId);

    if (treeId != NUM_HONEY_TREES) {
        PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
        HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

        if (SixHoursSinceSlathered(tree->minutesRemaining)) {
            u8 shakeValue;
            BOOL isShaking = GetShakingValue(tree->numShakes, &shakeValue);
            if (!isShaking) {
                return;
            }

            MapProp *v4 = MapPropManager_FindLoadedPropByModelID(param1, honey_tree_nsbmd);

            if (v4 != NULL) {
                NNSG3dRenderObj *v7 = MapProp_GetRenderObj(v4);

                MapPropAnimationManager_RemoveAnimationFromRenderObj(fieldSystem->mapPropAnimMan, v7, honey_tree_nsbmd, fieldSystem->unk_A8->trees[treeId].shakeValue);

                fieldSystem->unk_A8->trees[treeId].shakeValue = shakeValue;
                fieldSystem->unk_A8->trees[treeId].isShaking = isShaking;

                MapPropAnimationManager_AddAnimationToRenderObj(honey_tree_nsbmd, shakeValue, 1, v7, fieldSystem->mapPropAnimMan);
            }
        }
    }
}

// Returns NUM_HONEY_TREES if map does not have a Honey Tree.
static u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID)
{
    u8 i;
    for (i = 0; i < NUM_HONEY_TREES; i++) {
        if (mapHeaderID == sHoneyTreeMapHeaderIDs[i]) {
            return i;
        }
    }

    return i;
}

static const BOOL SixHoursSinceSlathered(const int minutesLeft)
{
    if ((0 < minutesLeft) && (minutesLeft <= (18 * 60))) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL HoneyTree_IsOnMap(enum MapHeaderID mapHeaderID)
{
    return GetTreeIDFromMapHeaderID(mapHeaderID) != NUM_HONEY_TREES;
}

int *HoneyTree_LoadGroupSpecies(u32 group, enum HeapID heapID)
{
    if ((GAME_VERSION == VERSION_DIAMOND) || (GAME_VERSION == VERSION_PLATINUM)) {
        return NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, sEncounterTableIndexes_DPt[group], heapID);
    }

    return NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, sEncounterTableIndexes_P_Unused[group], heapID);
}

int HoneyTree_GetSpecies(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    int *narcData;
    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    narcData = HoneyTree_LoadGroupSpecies(tree->encounterTableIndex, HEAP_ID_FIELD1);
    int species = narcData[tree->encounterSlot];
    Heap_Free(narcData);

    return species;
}

void ov5_021F0030(void *param0, const int param1, MapPropManager *const mapPropManager)
{
    if (param1 < 0) {
        return;
    }

    FieldSystem *fieldSystem = (FieldSystem *)param0;
    DoTreeShakingAnimation(fieldSystem, mapPropManager, param1);
}

void HoneyTree_Unslather(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    fieldSystem->unk_A8->trees[treeId].isShaking = FALSE;

    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    tree->minutesRemaining = 0;
}
