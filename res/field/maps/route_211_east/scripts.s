#include "macros/scrcmd.inc"
#include "res/text/bank/route_211_east.h"
#include "res/field/maps/locals/route_211_east.h"


    ScriptEntry Route211East_AceTrainerM
    ScriptEntry Route211East_ArrowSignpostMtCoronet
    ScriptEntry Route211East_TrainerTipsSignpost
    ScriptEntry Route211East_ArrowSignpostCelesticTown
    ScriptEntry Route211East_OnTransition
    ScriptEntry Route211East_OnLoad
    ScriptEntry Route211East_Entei
    ScriptEntryEnd

Route211East_OnTransition:
    GoToIfLt VAR_EXITED_DISTORTION_WORLD_STATE, 3, Route211East_HideEntei
    GoToIfSet FLAG_CAUGHT_ENTEI, Route211East_HideEntei
    ClearFlag FLAG_HIDE_ROUTE_211_EAST_ENTEI
    End

Route211East_HideEntei:
    SetFlag FLAG_HIDE_ROUTE_211_EAST_ENTEI
    End

Route211East_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, Route211East_RemoveEntei
    End

Route211East_RemoveEntei:
    SetFlag FLAG_HIDE_ROUTE_211_EAST_ENTEI
    RemoveObject LOCALID_ENTEI
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

Route211East_AceTrainerM:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    GoToIfSet FLAG_RECEIVED_ROUTE_211_EAST_TM77, Route211East_ExplainPsychUp
    Message Route211East_Text_ImStrong
    CloseMessage
    FacePlayer
    ApplyMovement VAR_LAST_TALKED, Route211East_Movement_ExclamationMark
    WaitMovement
    Message Route211East_Text_YouStartledMe
    SetVar VAR_0x8004, ITEM_TM77
    SetVar VAR_0x8005, 1
    GoToIfCannotFitItem VAR_0x8004, VAR_0x8005, VAR_RESULT, Route211East_BagIsFull
    CallCommonScript CommonScript_AddItemQuantity
    SetFlag FLAG_RECEIVED_ROUTE_211_EAST_TM77
    GoTo Route211East_ExplainPsychUp

Route211East_ExplainPsychUp:
    FacePlayer
    Message Route211East_Text_ExplainPsychUp
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route211East_BagIsFull:
    CallCommonScript CommonScript_BagIsFull
    CloseMessage
    ReleaseAll
    End

    .balign 4, 0
Route211East_Movement_ExclamationMark:
    EmoteExclamationMark
    EndMovement

Route211East_ArrowSignpostMtCoronet:
    ShowArrowSign Route211East_Text_SignMtCoronet
    End

Route211East_TrainerTipsSignpost:
    ShowScrollingSign Route211East_Text_TrainerTipsCheckSupply
    End

Route211East_ArrowSignpostCelesticTown:
    ShowArrowSign Route211East_Text_SignCelesticTown
    End

Route211East_Entei:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_ENTEI
    Message Route211East_Text_EnteiCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_ENTEI, 60
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route211East_BlackOutEntei
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, Route211East_EnteiRanOff
    SetFlag FLAG_CAUGHT_ENTEI
    ReleaseAll
    End

Route211East_EnteiRanOff:
    Message Route211East_Text_EnteiRanOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route211East_BlackOutEntei:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
