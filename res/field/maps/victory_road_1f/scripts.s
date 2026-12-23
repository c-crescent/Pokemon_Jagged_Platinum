#include "macros/scrcmd.inc"
#include "res/text/bank/victory_road_1f.h"
#include "res/field/maps/locals/victory_road_1f.h"


    ScriptEntry VictoryRoad_OnTransition
    ScriptEntry VictoryRoad_Collector
    ScriptEntry VictoryRoad1F_OnLoad
    ScriptEntry VictoryRoad1F_Moltres
    ScriptEntryEnd

VictoryRoad_OnTransition:
    SetFlag FLAG_FIRST_ARRIVAL_VICTORY_ROAD
    GoToIfUnset FLAG_GAME_COMPLETED, VictoryRoad_DontHideCollector
    GetNationalDexEnabled VAR_MAP_LOCAL_0x00
    GoToIfEq VAR_MAP_LOCAL_0x00, FALSE, VictoryRoad_DontHideCollector
    SetFlag FLAG_HIDE_VICTORY_ROAD_1F_COLLECTOR
VictoryRoad_DontHideCollector:
    GoToIfUnset FLAG_LEGENDARY_BIRDS_APPEARED, VictoryRoad1F_HideMoltres
    GoToIfEq VAR_MOLTRES_STATE, LEGENDARY_STATE_CAUGHT, VictoryRoad1F_HideMoltres
    ClearFlag FLAG_HIDE_VICTORY_ROAD_1F_MOLTRES
    End

VictoryRoad1F_HideMoltres:
    SetFlag FLAG_HIDE_VICTORY_ROAD_1F_MOLTRES
    End

VictoryRoad1F_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, VictoryRoad1F_RemoveMoltres
    End

VictoryRoad1F_RemoveMoltres:
    SetFlag FLAG_HIDE_VICTORY_ROAD_1F_MOLTRES
    RemoveObject LOCALID_MOLTRES
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

VictoryRoad_Collector:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_GAME_COMPLETED, VictoryRoad1F_YoullMeetManyPokemon
    Message VictoryRoad1F_Text_AimForPokemonLeague
    GoTo VictoryRoad1F_CollectorEnd
    End

VictoryRoad1F_YoullMeetManyPokemon:
    Message VictoryRoad1F_Text_YoullMeetManyPokemon
    GoTo VictoryRoad1F_CollectorEnd
    End

VictoryRoad1F_CollectorEnd:
    WaitButton
    CloseMessage
    ReleaseAll
    End

VictoryRoad1F_Moltres:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_MOLTRES
    Message VictoryRoad1F_Text_MoltresCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_MOLTRES, 60
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, VictoryRoad1F_BlackOutMoltres
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, VictoryRoad1F_MoltresFlewOff
    SetVar VAR_MOLTRES_STATE, LEGENDARY_STATE_CAUGHT
    ReleaseAll
    End

VictoryRoad1F_MoltresFlewOff:
    SetVar VAR_MOLTRES_STATE, LEGENDARY_STATE_GOT_AWAY
    Message VictoryRoad1F_Text_MoltresFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

VictoryRoad1F_BlackOutMoltres:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
