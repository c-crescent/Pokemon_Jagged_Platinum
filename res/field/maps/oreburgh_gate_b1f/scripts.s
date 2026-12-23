#include "macros/scrcmd.inc"
#include "res/text/bank/oreburgh_gate_b1f.h"
#include "res/field/maps/locals/oreburgh_gate_b1f.h"


    ScriptEntry OreburghGateB1F_CyclistF
    ScriptEntry OreburghGateB1F_OnTransition
    ScriptEntry OreburghGateB1F_OnLoad
    ScriptEntry OreburghGateB1F_Mewtwo
    ScriptEntryEnd

OreburghGateB1F_OnTransition:
    GoToIfUnset FLAG_GAME_COMPLETED, OreburghGateB1F_HideMewtwo
    GoToIfSet FLAG_CAUGHT_MEWTWO, OreburghGateB1F_HideMewtwo
    ClearFlag FLAG_HIDE_OREBURGH_GATE_B1F_MEWTWO
    End

OreburghGateB1F_HideMewtwo:
    SetFlag FLAG_HIDE_OREBURGH_GATE_B1F_MEWTWO
    End

OreburghGateB1F_OnLoad:
    GoToIfSet FLAG_MAP_LOCAL_REMOVE_OBJECT, OreburghGateB1F_RemoveMewtwo
    End

OreburghGateB1F_RemoveMewtwo:
    SetFlag FLAG_HIDE_OREBURGH_GATE_B1F_MEWTWO
    RemoveObject LOCALID_MEWTWO
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    End

OreburghGateB1F_CyclistF:
    NPCMessage OreburghGateB1F_Text_DoYouSeeThoseBumps
    End

OreburghGateB1F_Mewtwo:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_MEWTWO
    Message OreburghGateB1F_Text_MewtwoCry
    CloseMessage
    WaitCry
    SetFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    StartLegendaryBattle SPECIES_MEWTWO, 70
    ClearFlag FLAG_MAP_LOCAL_REMOVE_OBJECT
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, OreburghGateB1F_BlackOutMewtwo
    CheckDidNotCapture VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, OreburghGateB1F_MewtwoDisappeared
    SetFlag FLAG_CAUGHT_MEWTWO
    ReleaseAll
    End

OreburghGateB1F_MewtwoDisappeared:
    Message OreburghGateB1F_Text_MewtwoDisappeared
    WaitButton
    CloseMessage
    ReleaseAll
    End

OreburghGateB1F_BlackOutMewtwo:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
