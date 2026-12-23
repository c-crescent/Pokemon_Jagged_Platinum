#include "macros/scrcmd.inc"
#include "res/text/bank/pokemon_league.h"
#include "res/field/maps/locals/pokemon_league.h"


    ScriptEntry PokemonLeague_ArrowSignpostPokemonleague
    ScriptEntry PokemonLeague_SignboardVictoryRoad
    ScriptEntry PokemonLeague_Statue
    ScriptEntry PokemonLeague_OnTransition
    ScriptEntry PokemonLeague_OnLoad
    ScriptEntry PokemonLeague_Rayquaza
    ScriptEntryEnd

PokemonLeague_OnTransition:
    GoToIfUnset FLAG_CAUGHT_KYOGRE, PokemonLeague_HideRayquaza
    GoToIfUnset FLAG_CAUGHT_GROUDON, PokemonLeague_HideRayquaza
    GoToIfSet FLAG_CAUGHT_RAYQUAZA, PokemonLeague_HideRayquaza
    ClearFlag FLAG_HIDE_POKEMON_LEAGUE_RAYQUAZA
    End

PokemonLeague_HideRayquaza:
    SetFlag FLAG_HIDE_POKEMON_LEAGUE_RAYQUAZA
    End

PokemonLeague_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, PokemonLeague_RemoveRayquaza
    End

PokemonLeague_RemoveRayquaza:
    SetFlag FLAG_HIDE_POKEMON_LEAGUE_RAYQUAZA
    RemoveObject LOCALID_RAYQUAZA
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

PokemonLeague_ArrowSignpostPokemonleague:
    ShowArrowSign PokemonLeague_Text_PokemonLeagueAhead
    End

PokemonLeague_SignboardVictoryRoad:
    ShowLandmarkSign PokemonLeague_Text_VictoryRoadAhead
    End

PokemonLeague_Statue:
    EventMessage PokemonLeague_Text_PinnacleOfTrainerdom
    End

PokemonLeague_Rayquaza:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_RAYQUAZA
    Message PokemonLeague_Text_RayquazaCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_RAYQUAZA, 70
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, PokemonLeague_BlackOutRayquaza
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, PokemonLeague_RayquazaFlewOff
    SetFlag FLAG_CAUGHT_RAYQUAZA
    ReleaseAll
    End

PokemonLeague_RayquazaFlewOff:
    Message PokemonLeague_Text_RayquazaFlewOff
    WaitButton
    CloseMessage
    ReleaseAll
    End

PokemonLeague_BlackOutRayquaza:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
