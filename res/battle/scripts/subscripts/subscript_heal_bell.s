#include "macros/btlcmd.inc"


_000:
    TryPartyStatusRefresh 
    CompareVarToValue OPCODE_EQU, BTLVAR_CURRENT_MOVE, MOVE_AROMATHERAPY, _010
    // A bell chimed!
    PrintMessage BattleStrings_Text_ABellChimed, TAG_NONE
    GoTo _013

_010:
    // A soothing aroma wafted through the area!
    PrintMessage BattleStrings_Text_ASoothingAromaWaftedThroughTheArea, TAG_NONE

_013:
    Wait 
    WaitButtonABTime 30
    SetHealthBoxStatusIcon BTLSCR_ATTACKER, BATTLE_ANIMATION_NONE
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_CALC_TEMP, 0x00000008, _065
    SetHealthBoxStatusIcon BTLSCR_ATTACKER_PARTNER, BATTLE_ANIMATION_NONE

_065:
    End 
