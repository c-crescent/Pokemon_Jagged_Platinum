#include "macros/scrcmd.inc"
#include "res/text/bank/route_209.h"
#include "res/field/maps/locals/route_209.h"


    ScriptEntry Route209_PokefanM
    ScriptEntry Route209_HallowedTower
    ScriptEntry Route209_ArrowSignpostHearthomeCity
    ScriptEntry Route209_ArrowSignpostSolaceonTown
    ScriptEntry Route209_Fisherman
    ScriptEntry Route209_JoggerRichard
    ScriptEntry Route209_JoggerRaul
    ScriptEntry Route209_OnTransition
    ScriptEntry Route209_TrainerTipsSignpost
    ScriptEntry Route209_DisguisedMew
    ScriptEntryEnd

Route209_OnTransition:
    Call Route209_SetMewVisibility
    GetTimeOfDay VAR_MAP_LOCAL_0x00
    GoToIfEq VAR_MAP_LOCAL_0x00, TIMEOFDAY_MORNING, Route209_SetJoggersBattle
    GoToIfInRange VAR_MAP_LOCAL_0x00, TIMEOFDAY_DAY, TIMEOFDAY_LATE_NIGHT, Route209_SetJoggersNoBattle
    End

Route209_SetMewVisibility:
    GoToIfUnset FLAG_FOUND_ROUTE_203_MEW, Route209_HideMew
    GoToIfSet FLAG_FOUND_ROUTE_209_MEW, Route209_HideMew
    SetVar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_BUNEARY
    ClearFlag FLAG_HIDE_ROUTE_209_MEW
    Return

Route209_HideMew:
    SetFlag FLAG_HIDE_ROUTE_209_MEW
    Return

Route209_SetJoggersBattle:
    ClearFlag FLAG_HIDE_ROUTE_209_JOGGER_RICHARD
    ClearFlag FLAG_HIDE_ROUTE_209_JOGGER_RAUL
    SetFlag FLAG_HIDE_ROUTE_209_JOGGER_RICHARD_NO_BATTLE
    SetFlag FLAG_HIDE_ROUTE_209_JOGGER_RAUL_NO_BATTLE
    End

Route209_SetJoggersNoBattle:
    ClearFlag FLAG_HIDE_ROUTE_209_JOGGER_RICHARD_NO_BATTLE
    ClearFlag FLAG_HIDE_ROUTE_209_JOGGER_RAUL_NO_BATTLE
    SetFlag FLAG_HIDE_ROUTE_209_JOGGER_RICHARD
    SetFlag FLAG_HIDE_ROUTE_209_JOGGER_RAUL
    End

Route209_PokefanM:
    NPCMessage Route209_Text_ThisIsTheLostTower
    End

Route209_HallowedTower:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    GoToIfEq VAR_HALLOWED_TOWER_STATE, 1, Route209_EncounterSpiritomb
    CheckItem ITEM_ODD_KEYSTONE, 1, VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route209_ThereIsABrokenTower
    Message Route209_Text_UseTheOddKeystone
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, Route209_UseOddKeystone
    CloseMessage
    ReleaseAll
    End

Route209_UseOddKeystone:
    BufferPlayerName 0
    Message Route209_Text_PlayerUsedTheOddKeystone
    WaitButton
    RemoveItem ITEM_ODD_KEYSTONE, 1, VAR_RESULT
    SetVar VAR_HALLOWED_TOWER_STATE, 1
    CloseMessage
    GoTo Route209_EncounterSpiritomb

Route209_EncounterSpiritomb:
    WaitSE SE_CONFIRM_sseq_3
    PlayCry SPECIES_SPIRITOMB
    Message Route209_Text_SpiritombCry
    WaitCry
    CloseMessage
    StartWildBattle SPECIES_SPIRITOMB, 25
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route209_BlackOut
    SetVar VAR_HALLOWED_TOWER_STATE, 0
    End

Route209_BlackOut:
    BlackOutFromBattle
    ReleaseAll
    End

Route209_ThereIsABrokenTower:
    Message Route209_Text_ThereIsABrokenTower
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209_Fisherman:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    SetVar VAR_0x8004, ITEM_GOOD_ROD
    BufferItemNameWithArticle 0, VAR_0x8004
    CapitalizeFirstLetter 0
    GoToIfSet FLAG_RECEIVED_GOOD_ROD, Route209_AskExplainHowToFish
    Message Route209_Text_GoodRodIsReallyGood
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, Route209_AcceptGoodRod
    GoToIfEq VAR_RESULT, MENU_NO, Route209_RefuseGoodRod
    End

Route209_AskExplainHowToFish:
    BufferItemName 0, VAR_0x8004
    Message Route209_Text_DoINeedToExplain
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, Route209_ExplainHowToFish
    GoToIfEq VAR_RESULT, MENU_NO, Route209_WhenYouReelYouBattle
    End

Route209_ExplainHowToFish:
    Message Route209_Text_ExplainHowToFish
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209_WhenYouReelYouBattle:
    Message Route209_Text_WhenYouReelYouBattle
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209_RefuseGoodRod:
    Message Route209_Text_YouDontLikeToFish
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209_AcceptGoodRod:
    BufferItemName 0, VAR_0x8004
    Message Route209_Text_TakeThisGoodRod
    SetVar VAR_0x8005, 1
    CallCommonScript CommonScript_AddItemQuantity
    SetFlag FLAG_RECEIVED_GOOD_ROD
    GoTo Route209_AskExplainHowToFish

Route209_ArrowSignpostHearthomeCity:
    ShowArrowSign Route209_Text_SignHearthomeCity
    End

Route209_ArrowSignpostSolaceonTown:
    ShowArrowSign Route209_Text_SignSolaceonTown
    End

Route209_TrainerTipsSignpost:
    ShowScrollingSign Route209_Text_TrainerTipsRegisterKeyItems
    End

Route209_JoggerRichard:
    NPCMessage Route209_Text_DoYouJogEveryMorning
    End

Route209_JoggerRaul:
    NPCMessage Route209_Text_PokemonChasedAfterMe
    End

Route209_DisguisedMew:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_BUNEARY
    Message Route209_Text_BunearyIsStaring
    CloseMessage
    WaitCry
    ReleaseObject LOCALID_DISGUISED_MEW
    FlickerObject LOCALID_DISGUISED_MEW, 6, 4
    RemoveObject LOCALID_DISGUISED_MEW
    SetVar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_MEW
    ClearFlag FLAG_HIDE_ROUTE_209_MEW
    AddObject LOCALID_DISGUISED_MEW
    LockObject LOCALID_DISGUISED_MEW
    PlayCry SPECIES_MEW
    Message Route209_Text_BunearyWasMew
    CloseMessage
    WaitCry
    ReleaseObject LOCALID_DISGUISED_MEW
    FlickerObject LOCALID_DISGUISED_MEW, 6, 4
    RemoveObject LOCALID_DISGUISED_MEW
    SetFlag FLAG_FOUND_ROUTE_209_MEW
    Message Route209_Text_MewFlewAway
    WaitButton
    CloseMessage
    ReleaseAll
    End

    .balign 4, 0
