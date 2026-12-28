#include "macros/scrcmd.inc"
#include "generated/tutor_locations.h"
#include "res/text/bank/survival_area_north_house.h"

#define LOCAL_FLAG_HIDE_HIKER FLAG_MAP_LOCAL_0x02
#define LOCAL_FLAG_HIDE_CYNTHIA FLAG_MAP_LOCAL_0x03
#define LOCAL_FLAG_BEAT_CYNTHIA FLAG_MAP_LOCAL_0x04

    ScriptEntry SurvivalAreaNorthHouse_Psychic
    ScriptEntry SurvivalAreaNorthHouse_Hiker
    ScriptEntry SurvivalAreaNorthHouse_Book
    ScriptEntry SurvivalAreaNorthHouse_OnTransition
    ScriptEntry SurvivalAreaNorthHouse_Cynthia
    ScriptEntryEnd

// Once Cynthia's rematch is beaten, the secret boss is here instead of the old resident. Both hide flags and the
// "beaten" flag reset on leaving the house, so the boss can be fought again on every visit.
SurvivalAreaNorthHouse_OnTransition:
    GoToIfSet FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH, SurvivalAreaNorthHouse_HideHiker
    SetFlag LOCAL_FLAG_HIDE_CYNTHIA
    End

SurvivalAreaNorthHouse_HideHiker:
    SetFlag LOCAL_FLAG_HIDE_HIKER
    End

SurvivalAreaNorthHouse_Psychic:
    GoToIfSet FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH, SurvivalAreaNorthHouse_PsychicCynthia
    NPCMessage SurvivalAreaNorthHouse_Text_LookingForwardToVisitors
    End

SurvivalAreaNorthHouse_PsychicCynthia:
    NPCMessage SurvivalAreaNorthHouse_Text_ChampionRentsRoom
    End

SurvivalAreaNorthHouse_Hiker:
    NPCMessage SurvivalAreaNorthHouse_Text_TeachingInSnowpoint
    End

SurvivalAreaNorthHouse_Book:
    EventMessage SurvivalAreaNorthHouse_Text_MoveNotes
    End

SurvivalAreaNorthHouse_Cynthia:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet LOCAL_FLAG_BEAT_CYNTHIA, SurvivalAreaNorthHouse_CynthiaAfterBattle
    GoToIfDefeated TRAINER_CYNTHIA_SECRET_BOSS, SurvivalAreaNorthHouse_CynthiaAgain
    Message SurvivalAreaNorthHouse_Text_CynthiaIntro
    GoTo SurvivalAreaNorthHouse_AskCynthiaBattle

SurvivalAreaNorthHouse_CynthiaAgain:
    // A save that beat her before the flute was her reward gets it without another battle.
    CheckItem ITEM_AZURE_FLUTE, 1, VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, SurvivalAreaNorthHouse_CynthiaAfterBattle
    Message SurvivalAreaNorthHouse_Text_CynthiaAgain
    GoTo SurvivalAreaNorthHouse_AskCynthiaBattle

SurvivalAreaNorthHouse_AskCynthiaBattle:
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_NO, SurvivalAreaNorthHouse_CynthiaDeclined
    PlayTrainerEncounterBGM TRAINER_CYNTHIA_SECRET_BOSS
    Message SurvivalAreaNorthHouse_Text_CynthiaStart
    CloseMessage
    StartTrainerBattle TRAINER_CYNTHIA_SECRET_BOSS
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, SurvivalAreaNorthHouse_BlackOut
    SetTrainerFlag TRAINER_CYNTHIA_SECRET_BOSS
    SetFlag LOCAL_FLAG_BEAT_CYNTHIA
    GoTo SurvivalAreaNorthHouse_CynthiaAfterBattle

SurvivalAreaNorthHouse_CynthiaAfterBattle:
    CheckItem ITEM_AZURE_FLUTE, 1, VAR_RESULT
    CallIfEq VAR_RESULT, FALSE, SurvivalAreaNorthHouse_GiveAzureFlute
    Message SurvivalAreaNorthHouse_Text_CynthiaAfterBattle
    WaitButton
    CloseMessage
    ReleaseAll
    End

SurvivalAreaNorthHouse_GiveAzureFlute:
    Message SurvivalAreaNorthHouse_Text_CynthiaGiveFlute
    SetVar VAR_0x8004, ITEM_AZURE_FLUTE
    SetVar VAR_0x8005, 1
    CallCommonScript CommonScript_AddItemQuantity
    Message SurvivalAreaNorthHouse_Text_CynthiaPlayAtSpearPillar
    Return

SurvivalAreaNorthHouse_CynthiaDeclined:
    Message SurvivalAreaNorthHouse_Text_CynthiaDeclined
    WaitButton
    CloseMessage
    ReleaseAll
    End

SurvivalAreaNorthHouse_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End
