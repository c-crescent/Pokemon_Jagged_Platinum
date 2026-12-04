#include "macros/scrcmd.inc"
#include "res/text/bank/route_202.h"
#include "res/field/maps/locals/route_202.h"


    ScriptEntry Route202_OnTransition
    ScriptEntry Route202_Youngster
    ScriptEntry Route202_ArrowSignpostSandgemTown
    ScriptEntry Route202_ArrowSignpostJubilifeCity
    ScriptEntry Route202_TrainerTipsSignpost
    ScriptEntry Route202_CoordEvent_CatchingTutorial
    ScriptEntry Route202_Counterpart
    ScriptEntryEnd

Route202_OnTransition:
    GetPlayerGender VAR_MAP_LOCAL_0x00
    GoToIfEq VAR_MAP_LOCAL_0x00, GENDER_MALE, Route202_SetCounterpartGraphicsDawn
    GoToIfEq VAR_MAP_LOCAL_0x00, GENDER_FEMALE, Route202_SetCounterpartGraphicsLucas
    End

Route202_SetCounterpartGraphicsDawn:
    SetVar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PLAYER_F
    End

Route202_SetCounterpartGraphicsLucas:
    SetVar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PLAYER_M
    End

Route202_Youngster:
    NPCMessage Route202_Text_SomePokemonOnlyInTheMorning
    End

Route202_ArrowSignpostSandgemTown:
    ShowArrowSign Route202_Text_SignSandgemTown
    End

Route202_ArrowSignpostJubilifeCity:
    ShowArrowSign Route202_Text_SignJubilifeCity
    End

Route202_TrainerTipsSignpost:
    ShowScrollingSign Route202_Text_TrainerTipsEarnExpPoints
    End

Route202_CoordEvent_CatchingTutorial:
    LockAll
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartNoticePlayer
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerDelay
    WaitMovement
    GetPlayerMapPos VAR_0x8004, VAR_0x8005
    GoToIfEq VAR_0x8005, 825, Route202_CounterpartWalkToPlayerZ825
    GoToIfEq VAR_0x8005, 826, Route202_CounterpartWalkToPlayerZ826
    GoToIfEq VAR_0x8005, 827, Route202_CounterpartWalkToPlayerZ827
    GoToIfEq VAR_0x8005, 828, Route202_CounterpartWalkToPlayerZ828
    GoToIfEq VAR_0x8005, 829, Route202_CounterpartWalkToPlayerZ829
    End

Route202_CounterpartWalkToPlayerZ825:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkToPlayerZ825
    WaitMovement
    GoTo Route202_CheckStartCatchingTutorial

Route202_CounterpartWalkToPlayerZ826:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkToPlayerZ826
    WaitMovement
    GoTo Route202_CheckStartCatchingTutorial

Route202_CounterpartWalkToPlayerZ827:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkToPlayerZ827
    WaitMovement
    GoTo Route202_CheckStartCatchingTutorial

Route202_CounterpartWalkToPlayerZ828:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkToPlayerZ828
    WaitMovement
    GoTo Route202_CheckStartCatchingTutorial

Route202_CounterpartWalkToPlayerZ829:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkToPlayerZ829
    WaitMovement
    GoTo Route202_CheckStartCatchingTutorial

Route202_CheckStartCatchingTutorial:
    GoToIfUnset FLAG_RECEIVED_PARCEL, Route202_TellYourFamily
    GetPlayerGender VAR_RESULT
    GoToIfEq VAR_RESULT, GENDER_MALE, Route202_DawnIllDemonstrateHowToCatch
    GoToIfEq VAR_RESULT, GENDER_FEMALE, Route202_LucasIllDemonstrateHowToCatch
    End

Route202_DawnIllDemonstrateHowToCatch:
    CallCommonScript CommonScript_SetCounterpartBGM
    BufferCounterpartName 0
    BufferPlayerName 1
    Message Route202_Text_DawnIllDemonstrateHowToCatch
    GoTo Route202_AskCatchingTutorial

Route202_LucasIllDemonstrateHowToCatch:
    CallCommonScript CommonScript_SetCounterpartBGM
    BufferCounterpartName 0
    BufferPlayerName 1
    Message Route202_Text_LucasIllDemonstrateHowToCatch
    GoTo Route202_AskCatchingTutorial

Route202_AskCatchingTutorial:
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, Route202_DoCatchingTutorial
    // Tutorial declined: hand over the Poke Balls right away.
    BufferPlayerName 0
    GetPlayerGender VAR_RESULT
    GoToIfEq VAR_RESULT, GENDER_MALE, Route202_DawnSkipTutorialGivePokeBalls
    Message Route202_Text_LucasSkipTutorialGivePokeBalls
    GoTo Route202_GivePokeballs

Route202_DawnSkipTutorialGivePokeBalls:
    Message Route202_Text_DawnSkipTutorialGivePokeBalls
    GoTo Route202_GivePokeballs

Route202_DoCatchingTutorial:
    CloseMessage
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkWestIntoTallGrass
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerWalkWestIntoTallGrass
    WaitMovement
    StartCatchingTutorial
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkOnSpotEastAfterCatchingTutorial
    WaitMovement
    GetPlayerGender VAR_RESULT
    GoToIfEq VAR_RESULT, GENDER_MALE, Route202_DawnIllGiveYouFivePokeBalls
    GoToIfEq VAR_RESULT, GENDER_FEMALE, Route202_LucasIllGiveYouFivePokeBalls
    End

Route202_DawnIllGiveYouFivePokeBalls:
    BufferPlayerName 0
    Message Route202_Text_DawnIllGiveYouFivePokeBalls
    GoTo Route202_GivePokeballs

Route202_LucasIllGiveYouFivePokeBalls:
    BufferPlayerName 0
    Message Route202_Text_LucasIllGiveYouFivePokeBalls
    GoTo Route202_GivePokeballs

Route202_GivePokeballs:
    SetVar VAR_0x8004, ITEM_POKE_BALL
    SetVar VAR_0x8005, 10
    CallCommonScript CommonScript_AddItemQuantity
    GetPlayerGender VAR_RESULT
    GoToIfEq VAR_RESULT, GENDER_MALE, Route202_DawnLeave
    GoToIfEq VAR_RESULT, GENDER_FEMALE, Route202_LucasLeave
    End

Route202_DawnLeave:
    BufferPlayerName 0
    Message Route202_Text_DawnByeNow
    GoTo Route202_CounterpartLeave

Route202_LucasLeave:
    Message Route202_Text_LucasSeeYouAround
    GoTo Route202_CounterpartLeave

Route202_CounterpartLeave:
    CloseMessage
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartLeaveCatchingTutorial
    WaitMovement
    RemoveObject LOCALID_COUNTERPART
    SetVar VAR_ROUTE_202_STATE, 1
    ReleaseAll
    End

Route202_TellYourFamily:
    GetPlayerGender VAR_RESULT
    GoToIfEq VAR_RESULT, GENDER_MALE, Route202_DawnTellYourFamily
    GoToIfEq VAR_RESULT, GENDER_FEMALE, Route202_LucasTellYourFamily
    End

Route202_DawnTellYourFamily:
    BufferCounterpartName 0
    BufferPlayerName 1
    CallIfUnset FLAG_TALKED_TO_ROUTE_202_COUNTERPART, Route202_DawnDidYouTellYourFamily
    CallIfSet FLAG_TALKED_TO_ROUTE_202_COUNTERPART, Route202_DawnGoTellYourFamily
    GoTo Route202_CloseMessageTellYourFamily

Route202_DawnDidYouTellYourFamily:
    Message Route202_Text_DawnDidYouTellYourFamily
    Return

Route202_DawnGoTellYourFamily:
    Message Route202_Text_DawnGoTellYourFamily
    Return

Route202_LucasTellYourFamily:
    BufferCounterpartName 0
    BufferPlayerName 1
    CallIfUnset FLAG_TALKED_TO_ROUTE_202_COUNTERPART, Route202_LucasDidYouTellYourFamily
    CallIfSet FLAG_TALKED_TO_ROUTE_202_COUNTERPART, Route202_LucasGoTellYourFamily
    GoTo Route202_CloseMessageTellYourFamily

Route202_LucasDidYouTellYourFamily:
    Message Route202_Text_LucasDidYouTellYourFamily
    Return

Route202_LucasGoTellYourFamily:
    Message Route202_Text_LucasGoTellYourFamily
    Return

Route202_CloseMessageTellYourFamily:
    CloseMessage
    GoToIfEq VAR_0x8005, 825, Route202_CounterpartWalkBackZ825
    GoToIfEq VAR_0x8005, 826, Route202_CounterpartWalkBackZ826
    GoToIfEq VAR_0x8005, 827, Route202_CounterpartWalkBackZ827
    GoToIfEq VAR_0x8005, 828, Route202_CounterpartWalkBackZ828
    GoToIfEq VAR_0x8005, 829, Route202_CounterpartWalkBackZ829
    End

Route202_CounterpartWalkBackZ825:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartPushPlayerAndWalkBackZ825
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerStepBackEast
    WaitMovement
    GoTo Route202_TellYourFamilyEnd

Route202_CounterpartWalkBackZ826:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartPushPlayerAndWalkBackZ826
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerStepBackEast
    WaitMovement
    GoTo Route202_TellYourFamilyEnd

Route202_CounterpartWalkBackZ827:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartPushPlayerAndWalkBackZ827
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerStepBackEast
    WaitMovement
    GoTo Route202_TellYourFamilyEnd

Route202_CounterpartWalkBackZ828:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartPushPlayerAndWalkBackZ828
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerStepBackEast
    WaitMovement
    GoTo Route202_TellYourFamilyEnd

Route202_CounterpartWalkBackZ829:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartPushPlayerAndWalkBackZ829
    ApplyMovement LOCALID_PLAYER, Route202_Movement_PlayerStepBackEast
    WaitMovement
    GoTo Route202_TellYourFamilyEnd

Route202_TellYourFamilyEnd:
    ApplyMovement LOCALID_COUNTERPART, Route202_Movement_CounterpartWalkOnSpotEast
    WaitMovement
    SetFlag FLAG_TALKED_TO_ROUTE_202_COUNTERPART
    ReleaseAll
    End

    .balign 4, 0
Route202_Movement_CounterpartNoticePlayer:
    WalkOnSpotNormalEast
    EmoteExclamationMark
    Delay16
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkToPlayerZ825:
    WalkNormalEast 4
    WalkNormalNorth 2
    WalkNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkToPlayerZ826:
    WalkNormalEast 4
    WalkNormalNorth
    WalkNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkToPlayerZ827:
    WalkNormalEast 4
    WalkNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkToPlayerZ828:
    WalkNormalEast 4
    WalkNormalSouth
    WalkNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkToPlayerZ829:
    WalkNormalEast 4
    WalkNormalSouth 2
    WalkNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartPushPlayerAndWalkBackZ825:
    WalkNormalEast
    WalkNormalWest 4
    WalkNormalWest 2
    WalkNormalSouth 2
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartPushPlayerAndWalkBackZ826:
    WalkNormalEast
    WalkNormalWest 4
    WalkNormalWest 2
    WalkNormalSouth
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartPushPlayerAndWalkBackZ827:
    WalkNormalEast
    WalkNormalWest 4
    WalkNormalWest 2
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartPushPlayerAndWalkBackZ828:
    WalkNormalEast
    WalkNormalWest 4
    WalkNormalWest 2
    WalkNormalNorth
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartPushPlayerAndWalkBackZ829:
    WalkNormalEast
    WalkNormalWest 4
    WalkNormalWest 2
    WalkNormalNorth 2
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkOnSpotEast:
    WalkOnSpotNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkWestIntoTallGrass:
    WalkNormalWest 2
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartWalkOnSpotEastAfterCatchingTutorial:
    WalkOnSpotNormalEast
    EndMovement

    .balign 4, 0
Route202_Movement_CounterpartLeaveCatchingTutorial:
    WalkNormalWest 12
    EndMovement

    .balign 4, 0
Route202_Movement_PlayerDelay:
    Delay8
    FaceWest
    EndMovement

    .balign 4, 0
Route202_Movement_PlayerStepBackEast:
    LockDir
    WalkNormalEast
    UnlockDir
    EndMovement

    .balign 4, 0
Route202_Movement_PlayerWalkWestIntoTallGrass:
    WalkNormalWest 2
    EndMovement

Route202_Counterpart:
    End

    .balign 4, 0
Route202_Movement_Unused:
    WalkOnSpotNormalEast
    EndMovement

Route202_Movement_Unused2:
    Delay8
    WalkOnSpotNormalWest
    EndMovement

Route202_Movement_Unused3:
    Delay8
    WalkOnSpotNormalSouth
    EndMovement

Route202_Movement_Unused4:
    WalkOnSpotNormalEast
    EndMovement
