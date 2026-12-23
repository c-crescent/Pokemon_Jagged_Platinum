#include "macros/scrcmd.inc"
#include "res/text/bank/fullmoon_island_forest.h"
#include "res/field/maps/locals/fullmoon_island_forest.h"


    ScriptEntry FullmoonIslandForest_OnTransition
    ScriptEntry FullmoonIslandForest_Cresselia
    ScriptEntry FullmoonIslandForest_OnLoad
    ScriptEntry FullmoonIslandForest_Latias
    ScriptEntry FullmoonIslandForest_Latios
    ScriptEntryEnd

FullmoonIslandForest_OnTransition:
    Call FullmoonIslandForest_SetLatiasVisibility
    Call FullmoonIslandForest_SetLatiosVisibility
    GoToIfEq VAR_CRESSELIA_STATE, LEGENDARY_STATE_CAUGHT, FullmoonIslandForest_HideCresselia
    // The Lunar Wing lies where Cresselia stands, so it has to be picked up first.
    GoToIfUnset FLAG_OBTAINED_FULLMOON_ISLAND_FOREST_LUNAR_WING, FullmoonIslandForest_HideCresselia
    ClearFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_CRESSELIA
    End

FullmoonIslandForest_HideCresselia:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_CRESSELIA
    End

FullmoonIslandForest_SetLatiasVisibility:
    GoToIfUnset FLAG_GAME_COMPLETED, FullmoonIslandForest_HideLatias
    GoToIfNe VAR_CRESSELIA_STATE, LEGENDARY_STATE_CAUGHT, FullmoonIslandForest_HideLatias
    GoToIfSet FLAG_CAUGHT_LATIAS, FullmoonIslandForest_HideLatias
    ClearFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIAS
    Return

FullmoonIslandForest_HideLatias:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIAS
    Return

FullmoonIslandForest_SetLatiosVisibility:
    GoToIfUnset FLAG_GAME_COMPLETED, FullmoonIslandForest_HideLatios
    GoToIfNe VAR_CRESSELIA_STATE, LEGENDARY_STATE_CAUGHT, FullmoonIslandForest_HideLatios
    GoToIfSet FLAG_CAUGHT_LATIOS, FullmoonIslandForest_HideLatios
    ClearFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIOS
    Return

FullmoonIslandForest_HideLatios:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIOS
    Return

FullmoonIslandForest_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, FullmoonIslandForest_RemoveCresselia
    GoToIfSet FLAG_MAP_LOCAL_0x01, FullmoonIslandForest_RemoveLatias
    GoToIfSet FLAG_MAP_LOCAL_0x02, FullmoonIslandForest_RemoveLatios
    End

FullmoonIslandForest_RemoveLatias:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIAS
    RemoveObject LOCALID_LATIAS
    ClearFlag FLAG_MAP_LOCAL_0x01
    End

FullmoonIslandForest_RemoveLatios:
    SetFlag FLAG_HIDE_FULLMOON_ISLAND_FOREST_LATIOS
    RemoveObject LOCALID_LATIOS
    ClearFlag FLAG_MAP_LOCAL_0x02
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

FullmoonIslandForest_Latias:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_LATIAS
    Message FullmoonIslandForest_Text_LatiasCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_0x01
    StartLegendaryBattle SPECIES_LATIAS, 68
    ClearFlag FLAG_MAP_LOCAL_0x01
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, FullmoonIslandForest_BlackOutLatias
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, FullmoonIslandForest_LatiasFlewOff
    SetFlag FLAG_CAUGHT_LATIAS
    ReleaseAll
    End

FullmoonIslandForest_LatiasFlewOff:
    Message FullmoonIslandForest_Text_LatiasFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

FullmoonIslandForest_BlackOutLatias:
    BlackOutFromBattle
    ReleaseAll
    End

FullmoonIslandForest_Latios:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_LATIOS
    Message FullmoonIslandForest_Text_LatiosCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_0x02
    StartLegendaryBattle SPECIES_LATIOS, 68
    ClearFlag FLAG_MAP_LOCAL_0x02
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, FullmoonIslandForest_BlackOutLatios
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, FullmoonIslandForest_LatiosFlewOff
    SetFlag FLAG_CAUGHT_LATIOS
    ReleaseAll
    End

FullmoonIslandForest_LatiosFlewOff:
    Message FullmoonIslandForest_Text_LatiosFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

FullmoonIslandForest_BlackOutLatios:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
