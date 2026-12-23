#include "macros/scrcmd.inc"
#include "res/text/bank/route_208.h"
#include "res/field/maps/locals/route_208.h"


    ScriptEntry Route208_ArrowSignpostMtCoronet
    ScriptEntry Route208_ArrowSignpostHearthomeCity
    ScriptEntry Route208_SignboardBerryMastersHouse
    ScriptEntry Route208_BlackBelt
    ScriptEntry Route208_TrainerTipsSignpost
    ScriptEntry Route208_OnTransition
    ScriptEntry Route208_OnLoad
    ScriptEntry Route208_Raikou
    ScriptEntryEnd

Route208_OnTransition:
    GoToIfLt VAR_EXITED_DISTORTION_WORLD_STATE, 3, Route208_HideRaikou
    GoToIfSet FLAG_CAUGHT_RAIKOU, Route208_HideRaikou
    ClearFlag FLAG_HIDE_ROUTE_208_RAIKOU
    End

Route208_HideRaikou:
    SetFlag FLAG_HIDE_ROUTE_208_RAIKOU
    End

Route208_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, Route208_RemoveRaikou
    End

Route208_RemoveRaikou:
    SetFlag FLAG_HIDE_ROUTE_208_RAIKOU
    RemoveObject LOCALID_RAIKOU
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

Route208_ArrowSignpostMtCoronet:
    ShowArrowSign Route208_Text_SignMtCoronet
    End

Route208_ArrowSignpostHearthomeCity:
    ShowArrowSign Route208_Text_SignHearthomeCity
    End

Route208_SignboardBerryMastersHouse:
    ShowLandmarkSign Route208_Text_SignBerryMastersHouse
    End

Route208_TrainerTipsSignpost:
    ShowScrollingSign Route208_Text_TrainerTipsWatchBerrySoilColor
    End

Route208_BlackBelt:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_RECEIVED_ROUTE_208_ODD_KEYSTONE, Route208_GoToRoute209
    Message Route208_Text_JustTakeIt
    SetVar VAR_0x8004, ITEM_ODD_KEYSTONE
    SetVar VAR_0x8005, 1
    GoToIfCannotFitItem VAR_0x8004, VAR_0x8005, VAR_RESULT, Route208_BagIsFull
    SetFlag FLAG_RECEIVED_ROUTE_208_ODD_KEYSTONE
    CallCommonScript CommonScript_AddItemQuantityNoLineFeed
    CloseMessage
    ReleaseAll
    End

Route208_GoToRoute209:
    Message Route208_Text_GoToRoute209
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route208_BagIsFull:
    CallCommonScript CommonScript_BagIsFull
    CloseMessage
    ReleaseAll
    End

Route208_Raikou:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_RAIKOU
    Message Route208_Text_RaikouCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_RAIKOU, 60
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route208_BlackOutRaikou
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, Route208_RaikouRanOff
    SetFlag FLAG_CAUGHT_RAIKOU
    ReleaseAll
    End

Route208_RaikouRanOff:
    Message Route208_Text_RaikouRanOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route208_BlackOutRaikou:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
