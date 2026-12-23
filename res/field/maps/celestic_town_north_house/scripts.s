#include "macros/scrcmd.inc"
#include "res/text/bank/celestic_town_north_house.h"


    ScriptEntry CelesticTownNorthHouse_ExpertM
    ScriptEntry CelesticTownNorthHouse_Elder
    ScriptEntry CelesticTownNorthHouse_Lass
    ScriptEntry CelesticTownNorthHouse_Scroll
    ScriptEntry CelesticTownNorthHouse_OnTransition
    ScriptEntry CelesticTownNorthHouse_Book
    ScriptEntryEnd

CelesticTownNorthHouse_OnTransition:
    End

CelesticTownNorthHouse_ExpertM:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    Message CelesticTownNorthHouse_Text_LikeToKnowMesprit
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_NO, CelesticTownNorthHouse_YouWouldnt
    Message CelesticTownNorthHouse_Text_MespritInfo
    GoTo CelesticTownNorthHouse_ExpertMEnd
    End

CelesticTownNorthHouse_YouWouldnt:
    Message CelesticTownNorthHouse_Text_YouWouldnt
    GoTo CelesticTownNorthHouse_ExpertMEnd
    End

CelesticTownNorthHouse_ExpertMEnd:
    WaitButton
    CloseMessage
    ReleaseAll
    End

CelesticTownNorthHouse_Elder:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_GAME_COMPLETED, CelesticTownNorthHouse_IDidSomeResearch
    GoToIfSet FLAG_FIRST_ARRIVAL_CANALAVE_CITY, CelesticTownNorthHouse_CelesticOldestTown
    Message CelesticTownNorthHouse_Text_UsingSurfGoPlaces
    GoTo CelesticTownNorthHouse_ElderEnd
    End

CelesticTownNorthHouse_IDidSomeResearch:
    SetFlag FLAG_UNLOCKED_DIALGA_PALKIA_SPEAR_PILLAR
    GetNationalDexEnabled VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, CelesticTownNorthHouse_OnlyResearch
    CheckItem ITEM_AZURE_FLUTE, 1, VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, CelesticTownNorthHouse_OnlyResearch
    SetVar VAR_0x8004, ITEM_FLAME_PLATE
CelesticTownNorthHouse_CheckNextPlate:
    CheckItem VAR_0x8004, 1, VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, CelesticTownNorthHouse_BookSpeaksOfPlates
    AddVar VAR_0x8004, 1
    GoToIfLe VAR_0x8004, ITEM_IRON_PLATE, CelesticTownNorthHouse_CheckNextPlate
    Message CelesticTownNorthHouse_Text_AllSixteenPlates
    SetVar VAR_0x8004, ITEM_AZURE_FLUTE
    SetVar VAR_0x8005, 1
    CallCommonScript CommonScript_AddItemQuantity
    Message CelesticTownNorthHouse_Text_PlayAtSpearPillar
    GoTo CelesticTownNorthHouse_ElderEnd
    End

CelesticTownNorthHouse_BookSpeaksOfPlates:
    Message CelesticTownNorthHouse_Text_IDidSomeResearch
    WaitButton
    CloseMessage
    Message CelesticTownNorthHouse_Text_BookSpeaksOfPlates
    GoTo CelesticTownNorthHouse_ElderEnd
    End

CelesticTownNorthHouse_OnlyResearch:
    Message CelesticTownNorthHouse_Text_IDidSomeResearch
    GoTo CelesticTownNorthHouse_ElderEnd
    End

CelesticTownNorthHouse_CelesticOldestTown:
    Message CelesticTownNorthHouse_Text_CelesticOldestTown
    GoTo CelesticTownNorthHouse_ElderEnd
    End

CelesticTownNorthHouse_ElderEnd:
    WaitButton
    CloseMessage
    ReleaseAll
    End

CelesticTownNorthHouse_Lass:
    NPCMessage CelesticTownNorthHouse_Text_MySisterStudiesMyths
    End

CelesticTownNorthHouse_Scroll:
    EventMessage CelesticTownNorthHouse_Text_InvaluableScroll
    End

CelesticTownNorthHouse_Book:
    BufferPlayerName 0
    NPCMessage CelesticTownNorthHouse_Text_OldBook
    End

    .balign 4, 0
