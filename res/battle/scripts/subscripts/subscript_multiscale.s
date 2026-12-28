#include "macros/btlcmd.inc"


_000:
    // {0}’s {1} weakened the attack!
    PrintMessage BattleStrings_Text_PokemonsAbilityWeakenedTheAttack_Ally, TAG_NICKNAME_ABILITY, BTLSCR_DEFENDER, BTLSCR_DEFENDER
    Wait 
    WaitButtonABTime 30
    End 
