#include "macros/btlcmd.inc"


_000:
    // The foe’s team is too nervous to eat Berries!
    PrintMessage BattleStrings_Text_TeamIsTooNervousToEatBerries_Ally, TAG_NICKNAME, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
    End 
