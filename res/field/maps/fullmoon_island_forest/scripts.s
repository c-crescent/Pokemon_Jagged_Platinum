#include "macros/scrcmd.inc"
#include "res/text/bank/fullmoon_island_forest.h"
#include "res/field/maps/locals/fullmoon_island_forest.h"


    ScriptEntry FullmoonIslandForest_OnTransition
    ScriptEntry FullmoonIslandForest_Cresselia
    ScriptEntry FullmoonIslandForest_OnLoad
    ScriptEntryEnd

FullmoonIslandForest_OnTransition:
    GoToIfEq VAR_CRESSELIA_STATE, LEGENDARY_STATE_CAUGHT, FullmoonIslandForest_HideCresselia
    // The Lunar Wing lies where Cresselia stands, so it has to be picked up first.
    GoToIfUnset FLAG_OBTAINED_FULLMOON_ISLAND_FOREST_LUNAR_WING, FullmoonIslandForest_HideCresselia
    ClearFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_CRESSELIA
    End

FullmoonIslandForest_HideCresselia:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_CRESSELIA
    End

FullmoonIslandForest_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, FullmoonIslandForest_RemoveCresselia
    End

FullmoonIslandForest_RemoveCresselia:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_CRESSELIA
    RemoveObject LOCALID_CRESSELIA
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

FullmoonIslandForest_Cresselia:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_CRESSELIA
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_CRESSELIA, 68
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, FullmoonIslandForest_BlackOut
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, FullmoonIslandForest_CresseliaFlewOff
    SetVar VAR_CRESSELIA_STATE, LEGENDARY_STATE_CAUGHT
    GoTo FullmoonIslandForest_TryLeaveLunarWing
    End

FullmoonIslandForest_CresseliaFlewOff:
    SetVar VAR_CRESSELIA_STATE, LEGENDARY_STATE_GOT_AWAY
    Message FullmoonIslandForest_Text_FlewOff
    WaitButton
    CloseMessage
    GoTo FullmoonIslandForest_TryLeaveLunarWing
    End

FullmoonIslandForest_TryLeaveLunarWing:
    GoToIfSet FLAG_MET_CRESSELIA, FullmoonIslandForest_CresseliaEnd
    SetFlag FLAG_MET_CRESSELIA
    ClearFlag FLAG_OBTAINED_FULLMOON_ISLAND_FOREST_LUNAR_WING
    AddObject LOCALID_ITEM_LUNAR_WING
    Message FullmoonIslandForest_Text_SomethingSparkling
    WaitButton
    CloseMessage
FullmoonIslandForest_CresseliaEnd:
    ReleaseAll
    End

FullmoonIslandForest_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
