#include "macros/scrcmd.inc"
#include "res/text/bank/eterna_city_south_house.h"
#include "res/field/maps/locals/eterna_city_south_house.h"
#include "res/field/maps/scripts_pokedex_ratings.h"


    ScriptEntry EternaCitySouthHouse_ProfOak
    ScriptEntryEnd

EternaCitySouthHouse_ProfOak:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GoToIfUnset FLAG_RECEIVED_ETERNA_CITY_SOUTH_HOUSE_UPGRADE, EternaCitySouthHouse_GiveUpgrade
    GoToIfUnset FLAG_GAME_COMPLETED, EternaCitySouthHouse_LegendaryBirds
    GoToIfSet FLAG_HO_OH_APPEARED, EternaCitySouthHouse_CheckLugia
    GoToIfUnset FLAG_CAUGHT_RAIKOU, EternaCitySouthHouse_CheckLugia
    GoToIfUnset FLAG_CAUGHT_ENTEI, EternaCitySouthHouse_CheckLugia
    GoToIfUnset FLAG_CAUGHT_SUICUNE, EternaCitySouthHouse_CheckLugia
    SetFlag FLAG_HO_OH_APPEARED
    Message EternaCitySouthHouse_Text_SightingOfHoOh
    GoTo EternaCitySouthHouse_ProfOakEnd
    End

EternaCitySouthHouse_CheckLugia:
    GoToIfSet FLAG_LUGIA_APPEARED, EternaCitySouthHouse_Reminders
    GoToIfSet FLAG_CAUGHT_LEGENDARY_BIRDS, EternaCitySouthHouse_LugiaAppears
    GoTo EternaCitySouthHouse_Reminders
    End

EternaCitySouthHouse_LugiaAppears:
    SetFlag FLAG_LUGIA_APPEARED
    Message EternaCitySouthHouse_Text_SightingOfLugia
    GoTo EternaCitySouthHouse_ProfOakEnd
    End

EternaCitySouthHouse_Reminders:
    Call EternaCitySouthHouse_LugiaReminder
    Call EternaCitySouthHouse_HoOhReminder
    GoTo EternaCitySouthHouse_LegendaryBirds
    End

EternaCitySouthHouse_LugiaReminder:
    GoToIfUnset FLAG_LUGIA_APPEARED, EternaCitySouthHouse_ReminderEnd
    GoToIfSet FLAG_CAUGHT_LUGIA, EternaCitySouthHouse_ReminderEnd
    Message EternaCitySouthHouse_Text_LugiaReminder
    Return

EternaCitySouthHouse_HoOhReminder:
    GoToIfUnset FLAG_HO_OH_APPEARED, EternaCitySouthHouse_ReminderEnd
    GoToIfSet FLAG_CAUGHT_HO_OH, EternaCitySouthHouse_ReminderEnd
    Message EternaCitySouthHouse_Text_HoOhReminder
    Return

EternaCitySouthHouse_ReminderEnd:
    Return

EternaCitySouthHouse_LegendaryBirds:
    GoToIfSet FLAG_CAUGHT_LEGENDARY_BIRDS, EternaCitySouthHouse_PokedexRatingsCheckOak
    Call EternaCitySouthHouse_CheckCaughtAllLegendaryBirds
    GoToIfEq VAR_RESULT, TRUE, EternaCitySouthHouse_CaughtAllLegendaryBirds
    GoToIfSet FLAG_LEGENDARY_BIRDS_APPEARED, EternaCitySouthHouse_LegendaryBirdsReminder
    GoTo EternaCitySouthHouse_PokedexRatingsCheckOak
    End

EternaCitySouthHouse_GiveUpgrade:
    BufferPlayerName 0
    Message EternaCitySouthHouse_Text_HowIsYourPokedex
    CloseMessage
    ApplyMovement LOCALID_PROF_OAK, EternaCitySouthHouse_Movement_EmoteExclamationMark
    WaitMovement
    Message EternaCitySouthHouse_Text_AcquaintanceSentSomething
    SetVar VAR_0x8004, ITEM_UPGRADE
    SetVar VAR_0x8005, 1
    GoToIfCannotFitItem VAR_0x8004, VAR_0x8005, VAR_RESULT, EternaCitySouthHouse_BagIsFull
    CallCommonScript CommonScript_AddItemQuantity
    SetFlag FLAG_RECEIVED_ETERNA_CITY_SOUTH_HOUSE_UPGRADE
    Message EternaCitySouthHouse_Text_PokemonThatEvolvesTradingWithUpgrade
    GoTo EternaCitySouthHouse_LegendaryBirdsAppear
    End

EternaCitySouthHouse_PokedexRatingsCheckOak:
    CallCommonScript PokedexRatings_CheckOak
    End

EternaCitySouthHouse_BagIsFull:
    CallCommonScript CommonScript_BagIsFull
    CloseMessage
    ReleaseAll
    End

EternaCitySouthHouse_LegendaryBirdsAppear:
    SetFlag FLAG_LEGENDARY_BIRDS_APPEARED
    Message EternaCitySouthHouse_Text_SightingsOfLegendaryBirds
    GoTo EternaCitySouthHouse_ProfOakEnd
    End

EternaCitySouthHouse_LegendaryBirdsReminder:
    Message EternaCitySouthHouse_Text_LegendaryBirdsExtremelyRare
    GoTo EternaCitySouthHouse_ProfOakEnd
    End

EternaCitySouthHouse_CaughtAllLegendaryBirds:
    Message EternaCitySouthHouse_Text_YouveCaughtLegendaryBirds
    SetFlag FLAG_CAUGHT_LEGENDARY_BIRDS
    GoToIfSet FLAG_GAME_COMPLETED, EternaCitySouthHouse_LugiaAppears
    CallCommonScript PokedexRatings_CheckNationalDex
    End

EternaCitySouthHouse_CheckCaughtAllLegendaryBirds:
    GoToIfNe VAR_MOLTRES_STATE, LEGENDARY_STATE_CAUGHT, EternaCitySouthHouse_DidNotCatchAllLegendaryBirds
    GoToIfNe VAR_ZAPDOS_STATE, LEGENDARY_STATE_CAUGHT, EternaCitySouthHouse_DidNotCatchAllLegendaryBirds
    GoToIfNe VAR_ARTICUNO_STATE, LEGENDARY_STATE_CAUGHT, EternaCitySouthHouse_DidNotCatchAllLegendaryBirds
    SetVar VAR_RESULT, TRUE
    Return

EternaCitySouthHouse_DidNotCatchAllLegendaryBirds:
    SetVar VAR_RESULT, FALSE
    Return

EternaCitySouthHouse_ProfOakEnd:
    WaitButton
    CloseMessage
    ReleaseAll
    End

    .balign 4, 0
EternaCitySouthHouse_Movement_EmoteExclamationMark:
    EmoteExclamationMark
    EndMovement
