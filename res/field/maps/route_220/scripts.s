#include "macros/scrcmd.inc"
#include "res/text/bank/route_220.h"
#include "res/field/maps/locals/route_220.h"


    ScriptEntry Route220_OnTransition
    ScriptEntry Route220_OnLoad
    ScriptEntry Route220_Lugia
    ScriptEntryEnd

Route220_OnTransition:
    GoToIfUnset FLAG_GAME_COMPLETED, Route220_HideLugia
    GoToIfUnset FLAG_LUGIA_APPEARED, Route220_HideLugia
    GoToIfSet FLAG_CAUGHT_LUGIA, Route220_HideLugia
    ClearFlag FLAG_HIDE_ROUTE_220_LUGIA
    End

Route220_HideLugia:
    SetFlag FLAG_HIDE_ROUTE_220_LUGIA
    End

Route220_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, Route220_RemoveLugia
    End

Route220_RemoveLugia:
    SetFlag FLAG_HIDE_ROUTE_220_LUGIA
    RemoveObject LOCALID_LUGIA
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

Route220_Lugia:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_LUGIA
    Message Route220_Text_LugiaCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_LUGIA, 70
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route220_BlackOutLugia
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, Route220_LugiaFlewOff
    SetFlag FLAG_CAUGHT_LUGIA
    ReleaseAll
    End

Route220_LugiaFlewOff:
    Message Route220_Text_LugiaFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route220_BlackOutLugia:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
