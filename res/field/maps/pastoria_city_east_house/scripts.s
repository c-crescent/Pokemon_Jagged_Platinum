#include "macros/scrcmd.inc"
#include "res/text/bank/pastoria_city_east_house.h"
#include "res/text/bank/special_met_location_names.h"

#define LOCAL_FLAG_HIDE_MOVE_MANIAC FLAG_MAP_LOCAL_0x02
#define LOCAL_FLAG_HIDE_DAHLIA FLAG_MAP_LOCAL_0x03
#define LOCAL_FLAG_BEAT_DAHLIA FLAG_MAP_LOCAL_0x04

    ScriptEntry PastoriaCityEastHouse_MoveManiac
    ScriptEntry PastoriaCityEastHouse_Youngster
    ScriptEntry PastoriaCityEastHouse_OnTransition
    ScriptEntry PastoriaCityEastHouse_Dahlia
    ScriptEntryEnd

// Once Cynthia's rematch is beaten, the secret boss is here instead of the old resident. Both hide flags and the
// "beaten" flag reset on leaving the house, so the boss can be fought again on every visit.
PastoriaCityEastHouse_OnTransition:
    GoToIfSet FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH, PastoriaCityEastHouse_HideMoveManiac
    SetFlag LOCAL_FLAG_HIDE_DAHLIA
    End

PastoriaCityEastHouse_HideMoveManiac:
    SetFlag LOCAL_FLAG_HIDE_MOVE_MANIAC
    End

PastoriaCityEastHouse_MoveManiac:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_TALKED_TO_PASTORIA_CITY_EAST_HOUSE_MOVE_MANIAC, PastoriaCityEastHouse_TryTeachMove
    SetFlag FLAG_TALKED_TO_PASTORIA_CITY_EAST_HOUSE_MOVE_MANIAC
    Message PastoriaCityEastHouse_Text_MoveManiacIntro
    GoTo PastoriaCityEastHouse_TryTeachMove

PastoriaCityEastHouse_ComeBackAnytime:
    Message PastoriaCityEastHouse_Text_ComeBackAnytime
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_TryTeachMove:
    Message PastoriaCityEastHouse_Text_WantMeToTeachAMove
    Message PastoriaCityEastHouse_Text_TutorWhichPokemon
    CloseMessage
    FadeScreenOut
    WaitFadeScreen
    SelectMoveTutorPokemon
    GetSelectedPartySlot VAR_0x8005
    ReturnToField
    FadeScreenIn
    WaitFadeScreen
    GoToIfEq VAR_0x8005, PARTY_SLOT_NONE, PastoriaCityEastHouse_ComeBackAnytime
    GetPartyMonSpecies VAR_0x8005, VAR_RESULT
    GoToIfEq VAR_RESULT, 0, PastoriaCityEastHouse_EggsCantLearnMoves
    CheckHasLearnableReminderMoves VAR_RESULT, VAR_0x8005
    GoToIfEq VAR_RESULT, FALSE, PastoriaCityEastHouse_NoMovesToTeach
    Message PastoriaCityEastHouse_Text_TeachWhichMove
    CloseMessage
    FadeScreenOut
    WaitFadeScreen
    OpenMoveReminderMenu VAR_0x8005
    CheckLearnedReminderMove VAR_RESULT
    ReturnToField
    FadeScreenIn
    WaitFadeScreen
    GoToIfEq VAR_RESULT, 0xFF, PastoriaCityEastHouse_ComeBackAnytime
    Message PastoriaCityEastHouse_Text_MoveTaught
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_NoMovesToTeach:
    Message PastoriaCityEastHouse_Text_NoMovesToTeach
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_EggsCantLearnMoves:
    Message PastoriaCityEastHouse_Text_EggsCantLearnMoves
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_Youngster:
    GoToIfSet FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH, PastoriaCityEastHouse_YoungsterDahlia
    NPCMessage PastoriaCityEastHouse_Text_NewspaperErrands
    End

PastoriaCityEastHouse_YoungsterDahlia:
    NPCMessage PastoriaCityEastHouse_Text_UncleOnVacation
    End

PastoriaCityEastHouse_Dahlia:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet LOCAL_FLAG_BEAT_DAHLIA, PastoriaCityEastHouse_DahliaAfterBattle
    GoToIfDefeated TRAINER_DAHLIA_SECRET_BOSS, PastoriaCityEastHouse_DahliaAgain
    Message PastoriaCityEastHouse_Text_DahliaIntro
    GoTo PastoriaCityEastHouse_AskDahliaBattle

PastoriaCityEastHouse_DahliaAgain:
    // The Egg is still waiting if the party was full after the battle.
    GoToIfUnset FLAG_RECEIVED_PHIONE_EGG, PastoriaCityEastHouse_DahliaTryGiveEgg
    Message PastoriaCityEastHouse_Text_DahliaAgain
    GoTo PastoriaCityEastHouse_AskDahliaBattle

PastoriaCityEastHouse_AskDahliaBattle:
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_NO, PastoriaCityEastHouse_DahliaDeclined
    PlayTrainerEncounterBGM TRAINER_DAHLIA_SECRET_BOSS
    Message PastoriaCityEastHouse_Text_DahliaStart
    CloseMessage
    StartTrainerBattle TRAINER_DAHLIA_SECRET_BOSS
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, PastoriaCityEastHouse_BlackOut
    SetTrainerFlag TRAINER_DAHLIA_SECRET_BOSS
    SetFlag LOCAL_FLAG_BEAT_DAHLIA
    GoTo PastoriaCityEastHouse_DahliaAfterBattle

PastoriaCityEastHouse_DahliaTryGiveEgg:
    GetPartyCount VAR_RESULT
    GoToIfEq VAR_RESULT, MAX_PARTY_SIZE, PastoriaCityEastHouse_DahliaPartyFull
    Message PastoriaCityEastHouse_Text_DahliaGiveEgg
    BufferPlayerName 0
    Message PastoriaCityEastHouse_Text_ReceivedEgg
    PlayFanfare SEQ_FANFA4_sseq
    WaitFanfare
    GiveEgg SPECIES_PHIONE, SPECIAL_METLOC_NAME_DAHLIA
    SetFlag FLAG_RECEIVED_PHIONE_EGG
    Message PastoriaCityEastHouse_Text_DahliaKeepEgg
    GoTo PastoriaCityEastHouse_DahliaAfterBattle

PastoriaCityEastHouse_DahliaPartyFull:
    Message PastoriaCityEastHouse_Text_DahliaPartyFull
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_DahliaAfterBattle:
    GoToIfUnset FLAG_RECEIVED_PHIONE_EGG, PastoriaCityEastHouse_DahliaTryGiveEgg
    Message PastoriaCityEastHouse_Text_DahliaAfterBattle
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_DahliaDeclined:
    Message PastoriaCityEastHouse_Text_DahliaDeclined
    WaitButton
    CloseMessage
    ReleaseAll
    End

PastoriaCityEastHouse_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End
