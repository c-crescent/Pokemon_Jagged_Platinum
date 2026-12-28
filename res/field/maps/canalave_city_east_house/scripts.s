#include "constants/moves.h"
#include "macros/scrcmd.inc"
#include "res/text/bank/canalave_city_east_house.h"

#define LOCAL_FLAG_HIDE_MOVE_DELETER FLAG_MAP_LOCAL_0x02
#define LOCAL_FLAG_HIDE_CAITLIN FLAG_MAP_LOCAL_0x03
#define LOCAL_FLAG_BEAT_CAITLIN FLAG_MAP_LOCAL_0x04

    ScriptEntry CanalaveCityEastHouse_MoveDeleter
    ScriptEntry CanalaveCityEastHouse_OnTransition
    ScriptEntry CanalaveCityEastHouse_Caitlin
    ScriptEntryEnd

// Once Cynthia's rematch is beaten, the secret boss is here instead of the old resident. Both hide flags and the
// "beaten" flag reset on leaving the house, so the boss can be fought again on every visit.
CanalaveCityEastHouse_OnTransition:
    GoToIfSet FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH, CanalaveCityEastHouse_HideMoveDeleter
    SetFlag LOCAL_FLAG_HIDE_CAITLIN
    End

CanalaveCityEastHouse_HideMoveDeleter:
    SetFlag LOCAL_FLAG_HIDE_MOVE_DELETER
    End

CanalaveCityEastHouse_MoveDeleter:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_MAP_LOCAL_0x01, CanalaveCityEastHouse_AskForgetSomeMoves
    Message CanalaveCityEastHouse_Text_ImTheMoveDeleter
    SetFlag FLAG_MAP_LOCAL_0x01
    GoTo CanalaveCityEastHouse_AskForgetSomeMoves

CanalaveCityEastHouse_AskForgetSomeMoves:
    Message CanalaveCityEastHouse_Text_ForgetSomeMoves
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, CanalaveCityEastHouse_WhichPokemon
    GoToIfEq VAR_RESULT, MENU_NO, CanalaveCityEastHouse_RememberMe
    End

CanalaveCityEastHouse_WhichPokemon:
    Message CanalaveCityEastHouse_Text_WhichPokemon
    CloseMessage
    GoTo CanalaveCityEastHouse_TryForgetMove

CanalaveCityEastHouse_TryForgetMove:
    FadeScreenOut
    WaitFadeScreen
    SelectMoveTutorPokemon
    GetSelectedPartySlot VAR_0x8002
    ReturnToField
    FadeScreenIn
    WaitFadeScreen
    GoToIfEq VAR_0x8002, PARTY_SLOT_NONE, CanalaveCityEastHouse_RememberMe
    GetPartyMonSpecies VAR_0x8002, VAR_0x8001
    GoToIfEq VAR_0x8001, SPECIES_NONE, CanalaveCityEastHouse_NoEggKnowsMoves
    GetPartyMonMoveCount VAR_RESULT, VAR_0x8002
    GoToIfEq VAR_RESULT, 1, CanalaveCityEastHouse_KnowsOnlyOneMove
    Message CanalaveCityEastHouse_Text_WhichMove
    CloseMessage
    FadeScreenOut
    WaitFadeScreen
    SelectPartyMonMove VAR_0x8002
    GetSelectedPartyMonMove VAR_0x8001
    ReturnToField
    FadeScreenIn
    WaitFadeScreen
    GoToIfEq VAR_0x8001, MOVE_NOT_SELECTED, CanalaveCityEastHouse_WhichPokemon
    BufferPartyMoveName 0, VAR_0x8002, VAR_0x8001
    Message CanalaveCityEastHouse_Text_ShouldMoveBeForgotten
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, CanalaveCityEastHouse_ForgotMoveCompletely
    GoToIfEq VAR_RESULT, MENU_NO, CanalaveCityEastHouse_WhichPokemon
    End

CanalaveCityEastHouse_ForgotMoveCompletely:
    ClearPartyMonMoveSlot VAR_0x8002, VAR_0x8001
    Message CanalaveCityEastHouse_Text_ForgotMoveCompletely
    PlayFanfare SEQ_WASURE_sseq
    WaitFanfare
    WaitButton
    CloseMessage
    End

CanalaveCityEastHouse_NoEggKnowsMoves:
    Message CanalaveCityEastHouse_Text_NoEggKnowsMoves
    CloseMessage
    GoTo CanalaveCityEastHouse_TryForgetMove

CanalaveCityEastHouse_KnowsOnlyOneMove:
    Message CanalaveCityEastHouse_Text_KnowsOnlyOneMove
    CloseMessage
    GoTo CanalaveCityEastHouse_TryForgetMove

CanalaveCityEastHouse_RememberMe:
    Message CanalaveCityEastHouse_Text_RememberMe
    WaitButton
    CloseMessage
    ReleaseAll
    End

CanalaveCityEastHouse_Caitlin:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet LOCAL_FLAG_BEAT_CAITLIN, CanalaveCityEastHouse_CaitlinAfterBattle
    GoToIfDefeated TRAINER_CAITLIN_SECRET_BOSS, CanalaveCityEastHouse_CaitlinAgain
    Message CanalaveCityEastHouse_Text_CaitlinIntro
    GoTo CanalaveCityEastHouse_AskCaitlinBattle

CanalaveCityEastHouse_CaitlinAgain:
    GoToIfUnset FLAG_FOUND_ROUTE_203_MEW, CanalaveCityEastHouse_CaitlinAgainMew
    Message CanalaveCityEastHouse_Text_CaitlinAgain
    GoTo CanalaveCityEastHouse_AskCaitlinBattle

CanalaveCityEastHouse_CaitlinAgainMew:
    Message CanalaveCityEastHouse_Text_CaitlinAgainMew
    GoTo CanalaveCityEastHouse_AskCaitlinBattle

CanalaveCityEastHouse_AskCaitlinBattle:
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_NO, CanalaveCityEastHouse_CaitlinDeclined
    PlayTrainerEncounterBGM TRAINER_CAITLIN_SECRET_BOSS
    Message CanalaveCityEastHouse_Text_CaitlinStart
    CloseMessage
    StartTrainerBattle TRAINER_CAITLIN_SECRET_BOSS
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, CanalaveCityEastHouse_BlackOut
    SetTrainerFlag TRAINER_CAITLIN_SECRET_BOSS
    SetFlag LOCAL_FLAG_BEAT_CAITLIN
    GoTo CanalaveCityEastHouse_CaitlinAfterBattle

CanalaveCityEastHouse_CaitlinAfterBattle:
    // Beating her is what makes Mew appear on Route 203.
    CallIfUnset FLAG_FOUND_ROUTE_203_MEW, CanalaveCityEastHouse_SensedMew
    Message CanalaveCityEastHouse_Text_CaitlinAfterBattle
    WaitButton
    CloseMessage
    ReleaseAll
    End

CanalaveCityEastHouse_SensedMew:
    Message CanalaveCityEastHouse_Text_CaitlinSensedMew
    Return

CanalaveCityEastHouse_CaitlinDeclined:
    Message CanalaveCityEastHouse_Text_CaitlinDeclined
    WaitButton
    CloseMessage
    ReleaseAll
    End

CanalaveCityEastHouse_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
