#include "macros/scrcmd.inc"
#include "res/text/bank/solaceon_ruins_room_7.h"
#include "res/field/maps/locals/solaceon_ruins_room_7.h"


    ScriptEntry SolaceonRuinsRoom7_Inscription
    ScriptEntry SolaceonRuinsRoom7_OnTransition
    ScriptEntry SolaceonRuinsRoom7_OnLoad
    ScriptEntry SolaceonRuinsRoom7_Jirachi
    ScriptEntryEnd

SolaceonRuinsRoom7_OnTransition:
    GoToIfUnset FLAG_GAME_COMPLETED, SolaceonRuinsRoom7_HideJirachi
    GoToIfSet FLAG_CAUGHT_JIRACHI, SolaceonRuinsRoom7_HideJirachi
    ClearFlag FLAG_HIDE_SOLACEON_RUINS_ROOM_7_JIRACHI
    End

SolaceonRuinsRoom7_HideJirachi:
    SetFlag FLAG_HIDE_SOLACEON_RUINS_ROOM_7_JIRACHI
    End

SolaceonRuinsRoom7_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, SolaceonRuinsRoom7_RemoveJirachi
    End

SolaceonRuinsRoom7_RemoveJirachi:
    SetFlag FLAG_HIDE_SOLACEON_RUINS_ROOM_7_JIRACHI
    RemoveObject LOCALID_JIRACHI
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

SolaceonRuinsRoom7_Inscription:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    MessageUnown SolaceonRuinsRoom7_Text_AllLivesTouchOtherLives
    WaitButton
    CloseMessage
    ReleaseAll
    End

SolaceonRuinsRoom7_Jirachi:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_JIRACHI
    Message SolaceonRuinsRoom7_Text_JirachiCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_JIRACHI, 60
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, SolaceonRuinsRoom7_BlackOutJirachi
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, SolaceonRuinsRoom7_JirachiFlewOff
    SetFlag FLAG_CAUGHT_JIRACHI
    ReleaseAll
    End

SolaceonRuinsRoom7_JirachiFlewOff:
    Message SolaceonRuinsRoom7_Text_JirachiFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

SolaceonRuinsRoom7_BlackOutJirachi:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
