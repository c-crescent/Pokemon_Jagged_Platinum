#include "macros/scrcmd.inc"
#include "res/text/bank/mt_coronet_outside_north.h"
#include "res/field/maps/locals/mt_coronet_outside_north.h"


    ScriptEntry MtCoronetOutsideNorth_OnTransition
    ScriptEntry MtCoronetOutsideNorth_OnLoad
    ScriptEntry MtCoronetOutsideNorth_Articuno
    ScriptEntryEnd

MtCoronetOutsideNorth_OnTransition:
    GoToIfUnset FLAG_LEGENDARY_BIRDS_APPEARED, MtCoronetOutsideNorth_HideArticuno
    GoToIfEq VAR_ARTICUNO_STATE, LEGENDARY_STATE_CAUGHT, MtCoronetOutsideNorth_HideArticuno
    ClearFlag FLAG_HIDE_MT_CORONET_OUTSIDE_NORTH_ARTICUNO
    End

MtCoronetOutsideNorth_HideArticuno:
    SetFlag FLAG_HIDE_MT_CORONET_OUTSIDE_NORTH_ARTICUNO
    End

MtCoronetOutsideNorth_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, MtCoronetOutsideNorth_RemoveArticuno
    End

MtCoronetOutsideNorth_RemoveArticuno:
    SetFlag FLAG_HIDE_MT_CORONET_OUTSIDE_NORTH_ARTICUNO
    RemoveObject LOCALID_ARTICUNO
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

MtCoronetOutsideNorth_Articuno:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_ARTICUNO
    Message MtCoronetOutsideNorth_Text_ArticunoCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_ARTICUNO, 60
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, MtCoronetOutsideNorth_BlackOutArticuno
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, MtCoronetOutsideNorth_ArticunoFlewOff
    SetVar VAR_ARTICUNO_STATE, LEGENDARY_STATE_CAUGHT
    ReleaseAll
    End

MtCoronetOutsideNorth_ArticunoFlewOff:
    SetVar VAR_ARTICUNO_STATE, LEGENDARY_STATE_GOT_AWAY
    Message MtCoronetOutsideNorth_Text_ArticunoFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

MtCoronetOutsideNorth_BlackOutArticuno:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
