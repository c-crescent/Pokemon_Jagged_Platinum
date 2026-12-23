#include "macros/scrcmd.inc"
#include "res/field/maps/locals/iron_island_b3f.h"


    ScriptEntry IronIslandB3F_OnTransition
    ScriptEntry IronIslandB3F_CoordEvent_PlatformLift
    ScriptEntry IronIslandB3F_Dummy3
    ScriptEntry IronIslandB3F_OnLoad
    ScriptEntryEnd

IronIslandB3F_OnLoad:
    GoTo IronIslandB3F_RemoveWarpIronRuinsWithoutRegisteel
    End

IronIslandB3F_OnTransition:
    InitPersistedMapFeaturesForPlatformLift
    CallIfNe VAR_IRON_RUINS_STATE, RUINS_STATE_CAUGHT_REGI, IronIslandB3F_ResetIronRuinsState
    GoTo IronIslandB3F_RemoveWarpIronRuinsWithoutRegisteel
    End

IronIslandB3F_RemoveWarpIronRuinsWithoutRegisteel:
    SetWarpEventPos WARP_IRON_ISLAND_IRON_RUINS, 17, 1
    End

IronIslandB3F_CoordEvent_PlatformLift:
    TriggerPlatformLift
    End

IronIslandB3F_ResetIronRuinsState:
    SetVar VAR_IRON_RUINS_STATE, 0
    Return

IronIslandB3F_Dummy3:
    End

    .balign 4, 0
