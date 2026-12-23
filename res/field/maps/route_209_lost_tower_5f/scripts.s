#include "macros/scrcmd.inc"
#include "res/text/bank/route_209_lost_tower_5f.h"
#include "res/field/maps/locals/route_209_lost_tower_5f.h"


    ScriptEntry Route209LostTower5F_OldWoman1
    ScriptEntry Route209LostTower5F_OldWoman2
    ScriptEntry Route209LostTower5F_OnTransition
    ScriptEntry Route209LostTower5F_OnLoad
    ScriptEntry Route209LostTower5F_HoOh
    ScriptEntryEnd

Route209LostTower5F_OnTransition:
    GoToIfUnset FLAG_GAME_COMPLETED, Route209LostTower5F_HideHoOh
    GoToIfUnset FLAG_HO_OH_APPEARED, Route209LostTower5F_HideHoOh
    GoToIfSet FLAG_CAUGHT_HO_OH, Route209LostTower5F_HideHoOh
    ClearFlag FLAG_HIDE_ROUTE_209_LOST_TOWER_5F_HO_OH
    End

Route209LostTower5F_HideHoOh:
    SetFlag FLAG_HIDE_ROUTE_209_LOST_TOWER_5F_HO_OH
    End

Route209LostTower5F_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, Route209LostTower5F_RemoveHoOh
    End

Route209LostTower5F_RemoveHoOh:
    SetFlag FLAG_HIDE_ROUTE_209_LOST_TOWER_5F_HO_OH
    RemoveObject LOCALID_HO_OH
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

Route209LostTower5F_OldWoman1:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_RECEIVED_ROUTE_209_LOST_TOWER_5F_SPELL_TAG, Route209LostTower5F_FantinaIsARegularVisitor
    Message Route209LostTower5F_Text_DontBeShyTakeIt
    SetVar VAR_0x8004, ITEM_SPELL_TAG
    SetVar VAR_0x8005, 1
    GoToIfCannotFitItem VAR_0x8004, VAR_0x8005, VAR_RESULT, Route209LostTower5F_BagIsFull
    CallCommonScript CommonScript_AddItemQuantity
    SetFlag FLAG_RECEIVED_ROUTE_209_LOST_TOWER_5F_SPELL_TAG
    GoTo Route209LostTower5F_FantinaIsARegularVisitor
    End

Route209LostTower5F_FantinaIsARegularVisitor:
    Message Route209LostTower5F_Text_FantinaIsARegularVisitor
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209LostTower5F_OldWoman2:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfSet FLAG_RECEIVED_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG, Route209LostTower5F_PokemonFindSolaceHere
    Message Route209LostTower5F_Text_TakeThis
    SetVar VAR_0x8004, ITEM_CLEANSE_TAG
    SetVar VAR_0x8005, 1
    GoToIfCannotFitItem VAR_0x8004, VAR_0x8005, VAR_RESULT, Route209LostTower5F_BagIsFull
    CallCommonScript CommonScript_AddItemQuantity
    SetFlag FLAG_RECEIVED_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG
    GoTo Route209LostTower5F_PokemonFindSolaceHere
    End

Route209LostTower5F_PokemonFindSolaceHere:
    Message Route209LostTower5F_Text_PokemonFindSolaceHere
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209LostTower5F_BagIsFull:
    CallCommonScript CommonScript_BagIsFull
    CloseMessage
    ReleaseAll
    End

Route209LostTower5F_HoOh:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_HO_OH
    Message Route209LostTower5F_Text_HoOhCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_HO_OH, 70
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route209LostTower5F_BlackOutHoOh
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, Route209LostTower5F_HoOhFlewOff
    SetFlag FLAG_CAUGHT_HO_OH
    ReleaseAll
    End

Route209LostTower5F_HoOhFlewOff:
    Message Route209LostTower5F_Text_HoOhFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

Route209LostTower5F_BlackOutHoOh:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
