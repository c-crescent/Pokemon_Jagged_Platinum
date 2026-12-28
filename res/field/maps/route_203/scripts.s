#include "macros/scrcmd.inc"
#include "res/text/bank/route_203.h"
#include "res/field/maps/locals/route_203.h"


    ScriptEntry Route203_Lass
    ScriptEntry Route203_ArrowSignpostJubilifeCity
    ScriptEntry Route203_ArrowSignpostOreburghCity
    ScriptEntry Route203_TrainerTipsSignpostEast
    ScriptEntry Route203_TrainerTipsSignpostWest
    ScriptEntry Route203_CoordEvent_Rival
    ScriptEntry Route203_OnTransition
    ScriptEntry Route203_DisguisedMew
    ScriptEntryEnd

Route203_OnTransition:
    Call Route203_SetMewVisibility
    End

Route203_SetMewVisibility:
    GoToIfUnset FLAG_DEFEATED_TRAINER_CAITLIN_SECRET_BOSS, Route203_HideMew
    GoToIfSet FLAG_FOUND_ROUTE_203_MEW, Route203_HideMew
    SetVar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_SHROOMISH
    ClearFlag FLAG_HIDE_ROUTE_203_MEW
    Return

Route203_HideMew:
    SetFlag FLAG_HIDE_ROUTE_203_MEW
    Return

Route203_Lass:
    NPCMessage Route203_Text_FavoritePokemonAtTheTop
    End

Route203_ArrowSignpostJubilifeCity:
    ShowArrowSign Route203_Text_SignJubilifeCity
    End

Route203_ArrowSignpostOreburghCity:
    ShowArrowSign Route203_Text_SignOreburghCity
    End

Route203_TrainerTipsSignpostEast:
    ShowScrollingSign Route203_Text_TrainerTipsEvolveCanBeStopped
    End

Route203_TrainerTipsSignpostWest:
    ShowScrollingSign Route203_Text_TrainerTipsMovesUsePowerPoints
    End

Route203_CoordEvent_Rival:
    LockAll
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalNoticePlayer
    WaitMovement
    CallCommonScript CommonScript_SetRivalBGM
    GetPlayerMapPos VAR_0x8004, VAR_0x8005
    GoToIfEq VAR_0x8005, 757, Route203_RivalWalkToPlayerZ757
    GoToIfEq VAR_0x8005, 758, Route203_RivalWalkToPlayerZ758
    GoToIfEq VAR_0x8005, 759, Route203_RivalWalkToPlayerZ759
    GoToIfEq VAR_0x8005, 760, Route203_RivalWalkToPlayerZ760
    End

Route203_RivalWalkToPlayerZ757:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalWalkToPlayerZ757
    WaitMovement
    GoTo Route203_RivalIntro

Route203_RivalWalkToPlayerZ758:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalWalkToPlayerZ758
    WaitMovement
    GoTo Route203_RivalIntro

Route203_RivalWalkToPlayerZ759:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalWalkToPlayerZ759
    WaitMovement
    GoTo Route203_RivalIntro

Route203_RivalWalkToPlayerZ760:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalWalkToPlayerZ760
    WaitMovement
    GoTo Route203_RivalIntro

Route203_RivalIntro:
    BufferRivalName 0
    BufferPlayerName 1
    Message Route203_Text_IGotTougher
    CloseMessage
    GetPlayerStarterSpecies VAR_RESULT
    GoToIfEq VAR_RESULT, SPECIES_TURTWIG, Route203_StartRivalBattleTurtwig
    GoToIfEq VAR_RESULT, SPECIES_CHIMCHAR, Route203_StartRivalBattleChimchar
    GoTo Route203_StartRivalBattlePiplup

Route203_StartRivalBattlePiplup:
    StartTrainerBattle TRAINER_RIVAL_ROUTE_203_PIPLUP
    GoTo Route203_RivalBattleEnd

Route203_StartRivalBattleTurtwig:
    StartTrainerBattle TRAINER_RIVAL_ROUTE_203_TURTWIG
    GoTo Route203_RivalBattleEnd

Route203_StartRivalBattleChimchar:
    StartTrainerBattle TRAINER_RIVAL_ROUTE_203_CHIMCHAR
    GoTo Route203_RivalBattleEnd

Route203_RivalBattleEnd:
    CheckWonBattle VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, Route203_BlackOutRivalBattle
    BufferRivalName 0
    Message Route203_Text_WhatDoYouMeanILost
    CloseMessage
    GetPlayerMapPos VAR_0x8004, VAR_0x8005
    GoToIfEq VAR_0x8005, 757, Route203_RivalLeaveZ757
    GoToIfEq VAR_0x8005, 758, Route203_RivalLeaveZ758
    GoToIfEq VAR_0x8005, 759, Route203_RivalLeaveZ759
    GoToIfEq VAR_0x8005, 760, Route203_RivalLeaveZ760
    End

Route203_RivalLeaveZ757:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalLeaveZ757
    WaitMovement
    GoTo Route203_RemoveRival

Route203_RivalLeaveZ758:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalLeaveZ758
    WaitMovement
    GoTo Route203_RemoveRival

Route203_RivalLeaveZ759:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalLeaveZ759
    WaitMovement
    GoTo Route203_RemoveRival

Route203_RivalLeaveZ760:
    ApplyMovement LOCALID_RIVAL, Route203_Movement_RivalLeaveZ760
    WaitMovement
    GoTo Route203_RemoveRival

Route203_RemoveRival:
    RemoveObject LOCALID_RIVAL
    SetVar VAR_ROUTE_203_RIVAL_STATE, 1
    ReleaseAll
    End

Route203_BlackOutRivalBattle:
    BlackOutFromBattle
    ReleaseAll
    End

    .balign 4, 0
Route203_Movement_RivalLeaveZ757:
    WalkFastEast 10
    EndMovement

    .balign 4, 0
Route203_Movement_RivalLeaveZ758:
    WalkFastEast 10
    EndMovement

    .balign 4, 0
Route203_Movement_RivalLeaveZ759:
    WalkFastEast 10
    EndMovement

    .balign 4, 0
Route203_Movement_RivalLeaveZ760:
    WalkFastEast 10
    EndMovement

    .balign 4, 0
Route203_Movement_RivalWalkToPlayerZ757:
    WalkFastWest 4
    EndMovement

    .balign 4, 0
Route203_Movement_RivalWalkToPlayerZ758:
    WalkFastWest 2
    WalkFastSouth
    WalkFastWest 2
    EndMovement

    .balign 4, 0
Route203_Movement_RivalWalkToPlayerZ759:
    WalkFastWest 2
    WalkFastSouth 2
    WalkFastWest 2
    EndMovement

    .balign 4, 0
Route203_Movement_RivalWalkToPlayerZ760:
    WalkFastWest 2
    WalkFastSouth 3
    WalkFastWest 2
    EndMovement

    .balign 4, 0
Route203_Movement_RivalNoticePlayer:
    Delay8
    EmoteExclamationMark
    Delay8
    EndMovement

Route203_DisguisedMew:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    PlayCry SPECIES_SHROOMISH
    Message Route203_Text_ShroomishIsStaring
    CloseMessage
    WaitCry
    ReleaseObject LOCALID_DISGUISED_MEW
    FlickerObject LOCALID_DISGUISED_MEW, 6, 4
    RemoveObject LOCALID_DISGUISED_MEW
    SetVar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_MEW
    ClearFlag FLAG_HIDE_ROUTE_203_MEW
    AddObject LOCALID_DISGUISED_MEW
    LockObject LOCALID_DISGUISED_MEW
    PlayCry SPECIES_MEW
    Message Route203_Text_ShroomishWasMew
    CloseMessage
    WaitCry
    ReleaseObject LOCALID_DISGUISED_MEW
    FlickerObject LOCALID_DISGUISED_MEW, 6, 4
    RemoveObject LOCALID_DISGUISED_MEW
    SetFlag FLAG_FOUND_ROUTE_203_MEW
    Message Route203_Text_MewFlewAway
    WaitButton
    CloseMessage
    ReleaseAll
    End

    .balign 4, 0
