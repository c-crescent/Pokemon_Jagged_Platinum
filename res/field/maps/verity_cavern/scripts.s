#include "macros/scrcmd.inc"
#include "res/text/bank/verity_cavern.h"
#include "res/field/maps/locals/verity_cavern.h"


    ScriptEntry VerityCavern_OnTransition
    ScriptEntry VerityCavern_Mesprit
    ScriptEntry VerityCavern_OnLoad
    ScriptEntryEnd

VerityCavern_OnTransition:
    SetFlag FLAG_FIRST_ARRIVAL_VERITY_CAVERN
    GoToIfLt VAR_SANDGEM_TOWN_LAB_STATE, 3, VerityCavern_HideMesprit
    GoToIfEq VAR_MESPRIT_STATE, LEGENDARY_STATE_CAUGHT, VerityCavern_HideMesprit
    ClearFlag FLAG_HIDE_VERITY_CAVERN_MESPRIT
    End

VerityCavern_HideMesprit:
    SetFlag FLAG_HIDE_VERITY_CAVERN_MESPRIT
    End

VerityCavern_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, VerityCavern_RemoveMesprit
    End

VerityCavern_RemoveMesprit:
    SetFlag FLAG_HIDE_VERITY_CAVERN_MESPRIT
    RemoveObject LOCALID_MESPRIT
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

VerityCavern_Mesprit:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_MESPRIT
    Message VerityCavern_Text_MespritCry
    CloseMessage
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_MESPRIT, 50
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, VerityCavern_BlackOut
    // Prof. Rowan only comes in after the first battle.
    SetVar VAR_0x8004, VAR_MESPRIT_STATE
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, VerityCavern_MespritFlewOff
    SetVar VAR_MESPRIT_STATE, LEGENDARY_STATE_CAUGHT
    GoTo VerityCavern_TryEnterProfRowan
    End

VerityCavern_MespritFlewOff:
    SetVar VAR_MESPRIT_STATE, LEGENDARY_STATE_GOT_AWAY
    Message VerityCavern_Text_MespritFlewOff
    CloseMessage
    GoTo VerityCavern_TryEnterProfRowan
    End

VerityCavern_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End

VerityCavern_TryEnterProfRowan:
    GoToIfNe VAR_0x8004, LEGENDARY_STATE_NOT_BATTLED, VerityCavern_MespritEnd
    WaitTime 30, VAR_RESULT
    GetPlayerDir VAR_RESULT
    GoToIfEq VAR_RESULT, DIR_NORTH, VerityCavern_EnterProfRowanNorth
    GoToIfEq VAR_RESULT, DIR_SOUTH, VerityCavern_EnterProfRowanSouth
    GoToIfEq VAR_RESULT, DIR_WEST, VerityCavern_EnterProfRowanWest
    GoToIfEq VAR_RESULT, DIR_EAST, VerityCavern_EnterProfRowanEast
    End

VerityCavern_MespritEnd:
    ReleaseAll
    End

VerityCavern_EnterProfRowanNorth:
    SetObjectEventPos LOCALID_PROF_ROWAN, 12, 22
    GoTo VerityCavern_EnterProfRowan
    End

VerityCavern_EnterProfRowanSouth:
    SetObjectEventPos LOCALID_PROF_ROWAN, 12, 20
    GoTo VerityCavern_EnterProfRowan
    End

VerityCavern_EnterProfRowanWest:
    SetObjectEventPos LOCALID_PROF_ROWAN, 13, 21
    GoTo VerityCavern_EnterProfRowan
    End

VerityCavern_EnterProfRowanEast:
    SetObjectEventPos LOCALID_PROF_ROWAN, 11, 21
    GoTo VerityCavern_EnterProfRowan
    End

VerityCavern_EnterProfRowan:
    ClearFlag FLAG_HIDE_VERITY_CAVERN_PROF_OAK
    AddObject LOCALID_PROF_ROWAN
    ApplyMovement LOCALID_PROF_ROWAN, VerityCavern_Movement_ProfRowanEnter
    WaitMovement
    ApplyMovement LOCALID_PLAYER, VerityCavern_Movement_PlayerFaceSouth
    WaitMovement
    BufferPlayerName 0
    Message VerityCavern_Text_RowanThatWasMesprit
    CloseMessage
    ApplyMovement LOCALID_PROF_ROWAN, VerityCavern_Movement_ProfRowanWalkOnSpotSouthNorth
    WaitMovement
    BufferPlayerName 0
    Message VerityCavern_Text_RowanGoOn
    CloseMessage
    ApplyMovement LOCALID_PROF_ROWAN, VerityCavern_Movement_ProfRowanLeave
    WaitMovement
    RemoveObject LOCALID_PROF_ROWAN
    ReleaseAll
    End

    .balign 4, 0
VerityCavern_Movement_ProfRowanEnter:
    WalkNormalNorth 7
    EndMovement

    .balign 4, 0
VerityCavern_Movement_ProfRowanWalkOnSpotSouthNorth:
    WalkOnSpotNormalSouth
    Delay8 2
    WalkOnSpotNormalNorth
    EndMovement

    .balign 4, 0
VerityCavern_Movement_ProfRowanLeave:
    WalkNormalSouth 9
    EndMovement

    .balign 4, 0
VerityCavern_Movement_PlayerFaceSouth:
    FaceSouth
    EndMovement
