#include "macros/scrcmd.inc"
#include "generated/tutor_locations.h"
#include "res/text/bank/survival_area_north_house.h"


    ScriptEntry SurvivalAreaNorthHouse_Psychic
    ScriptEntry SurvivalAreaNorthHouse_Hiker
    ScriptEntry SurvivalAreaNorthHouse_Book
    ScriptEntryEnd

SurvivalAreaNorthHouse_Psychic:
    NPCMessage SurvivalAreaNorthHouse_Text_LookingForwardToVisitors
    End

SurvivalAreaNorthHouse_Hiker:
    NPCMessage SurvivalAreaNorthHouse_Text_TeachingInSnowpoint
    End

SurvivalAreaNorthHouse_Book:
    EventMessage SurvivalAreaNorthHouse_Text_MoveNotes
    End
