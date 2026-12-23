#include "macros/scrcmd.inc"
#include "res/text/bank/mt_coronet_b1f.h"
#include "res/field/maps/locals/mt_coronet_b1f.h"


    ScriptEntry MtCoronetB1F_OnTransition
    ScriptEntry MtCoronetB1F_OnLoad
    ScriptEntry MtCoronetB1F_Kyogre
    ScriptEntryEnd

MtCoronetB1F_OnTransition:
    GoToIfUnset FLAG_CAUGHT_LATIAS, MtCoronetB1F_HideKyogre
    GoToIfUnset FLAG_CAUGHT_LATIOS, MtCoronetB1F_HideKyogre
    GoToIfSet FLAG_CAUGHT_KYOGRE, MtCoronetB1F_HideKyogre
    ClearFlag FLAG_HIDE_MT_CORONET_B1F_KYOGRE
    End

MtCoronetB1F_HideKyogre:
    SetFlag FLAG_HIDE_MT_CORONET_B1F_KYOGRE
    End

MtCoronetB1F_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, MtCoronetB1F_RemoveKyogre
    End

MtCoronetB1F_RemoveKyogre:
    SetFlag FLAG_HIDE_MT_CORONET_B1F_KYOGRE
    RemoveObject LOCALID_KYOGRE
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

MtCoronetB1F_Kyogre:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_KYOGRE
    Message MtCoronetB1F_Text_KyogreCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_KYOGRE, 70
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, MtCoronetB1F_BlackOutKyogre
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, MtCoronetB1F_KyogreSwamOff
    SetFlag FLAG_CAUGHT_KYOGRE
    ReleaseAll
    End

MtCoronetB1F_KyogreSwamOff:
    Message MtCoronetB1F_Text_KyogreSwamOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

MtCoronetB1F_BlackOutKyogre:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
