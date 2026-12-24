#include "macros/btlanimcmd.inc"

L_0:
    LoadParticleResource 0, assurance_spa
    Func_FadeBg FADE_BG_TYPE_BASE, 1, 0, 11, BATTLE_COLOR_DARK_PURPLE
    WaitForAnimTasks
    PlayPokemonCry 7, -117, 100
    CreateEmitter 0, 0, EMITTER_CB_SET_POS_TO_ATTACKER
    CreateEmitter 0, 1, EMITTER_CB_SET_POS_TO_ATTACKER
    Func_ScaleBattlerSprite BATTLE_ANIM_BATTLER_SPRITE_ATTACKER, 100, 90, 100, 85, 100, CYCLES(1), SCALE_F(5) | RESTORE_F(5)
    WaitForAnimTasks
    WaitForPokemonCries 0
    PlayPokemonCry 8, -117, 127
    CreateEmitter 0, 2, EMITTER_CB_SET_POS_TO_ATTACKER
    CreateEmitter 0, 3, EMITTER_CB_SET_POS_TO_ATTACKER
    Func_ScaleBattlerSprite BATTLE_ANIM_BATTLER_SPRITE_ATTACKER, 100, 120, 100, 120, 100, CYCLES(1), SCALE_F(5) | RESTORE_F(20)
    Delay 20
    Func_Shake 2, 0, 1, 8, BATTLE_ANIM_BATTLER_SPRITE_DEFENDER
    Func_Shake 2, 0, 1, 8, BATTLE_ANIM_BATTLER_SPRITE_DEFENDER_PARTNER
    Func_FadeBattlerSprite BATTLE_ANIM_DEFENDER, 0, 1, BATTLE_COLOR_DARK_PURPLE, 12, 10
    Func_FadeBattlerSprite BATTLE_ANIM_DEFENDER_PARTNER, 0, 1, BATTLE_COLOR_DARK_PURPLE, 12, 10
    WaitForAnimTasks
    WaitForPokemonCries 0
    WaitForAllEmitters
    UnloadParticleSystem 0
    Func_FadeBg FADE_BG_TYPE_BASE, 1, 11, 0, BATTLE_COLOR_DARK_PURPLE
    WaitForAnimTasks
    End
