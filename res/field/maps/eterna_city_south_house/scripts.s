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
    GoToIfSet FLAG_CAUGHT_LEGENDARY_BIRDS, EternaCitySouthHouse_PokedexRatingsCheckOak2
    Call EternaCitySouthHouse_CheckCaughtAllLegendaryBirds
    GoToIfEq VAR_RESULT, TRUE, EternaCitySouthHouse_CaughtAllLegendaryBirds
    GoToIfSet FLAG_LEGENDARY_BIRDS_APPEARED, EternaCitySouthHouse_LegendaryBirdsReminder
    GoToIfSet FLAG_RECEIVED_ETERNA_CITY_SOUTH_HOUSE_UPGRADE, EternaCitySouthHouse_PokedexRatingsCheckOak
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
    CallCommonScript PokedexRatings_CheckNationalDex
    End

EternaCitySouthHouse_PokedexRatingsCheckOak2:
    CallCommonScript PokedexRatings_CheckOak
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
