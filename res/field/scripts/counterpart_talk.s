#include "macros/scrcmd.inc"
#include "res/text/bank/counterpart_talk.h"
#include "res/field/maps/locals/sandgem_town.h"


    ScriptEntry CounterpartTalk_Counterpart
    ScriptEntryEnd

CounterpartTalk_Counterpart:
    PlaySE SE_CONFIRM_sseq_3
    LockAll
    FacePlayer
    GetPlayerGender VAR_0x8004
    GoToIfEq VAR_SANDGEM_TOWN_LAB_STATE, 3, CounterpartTalk_CheckVisitedSunyshore
    GoTo CounterpartTalk_CounterpartMessage
    End

CounterpartTalk_CheckVisitedSunyshore:
    GoToIfUnset FLAG_FIRST_ARRIVAL_SUNYSHORE_CITY, CounterpartTalk_YouMetCreatorsOfSinnoh
    GoTo CounterpartTalk_CounterpartMessage
    End

CounterpartTalk_YouMetCreatorsOfSinnoh:
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnYouMetCreatorsOfSinnoh
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasYouMetCreatorsOfSinnoh
    WaitButton
    CloseMessage
    ReleaseAll
    End

CounterpartTalk_DawnYouMetCreatorsOfSinnoh:
    BufferPlayerName 0
    Message CounterpartTalk_Text_DawnYouMetCreatorsOfSinnoh
    Return

CounterpartTalk_LucasYouMetCreatorsOfSinnoh:
    BufferPlayerName 0
    Message CounterpartTalk_Text_LucasYouMetCreatorsOfSinnoh
    Return

CounterpartTalk_CounterpartMessage:
    CheckIsTodayPlayerBirthday VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, CounterpartTalk_PlayerBirthday
    CheckLocalDexCompleted VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, CounterpartTalk_CompletedLocalDex
    GoToIfUnset FLAG_UNLOCKED_DIALGA_PALKIA_SPEAR_PILLAR, CounterpartTalk_ElderHasSomethingToTell
    Call CounterpartTalk_CheckDialgaOrPalkiaAtSpearPillar
    GoToIfEq VAR_RESULT, FALSE, CounterpartTalk_CongratulationsChamp
    GoTo CounterpartTalk_DialgaOrPalkiaAtSpearPillar

CounterpartTalk_CompletedLocalDex:
    GetNationalDexEnabled VAR_RESULT
    GoToIfEq VAR_RESULT, FALSE, CounterpartTalk_SeenEverySinnohPokemon
    GoToIfUnset FLAG_TALKED_TO_COUNTERPART_SISTER_WITH_NATIONAL_DEX, CounterpartTalk_HaveYouTalkedToMySister
    GoToIfUnset FLAG_RECEIVED_HEARTHOME_CITY_NORTHWEST_HOUSE_EEVEE, CounterpartTalk_HaveYouMetBebe
    CheckNationalDexCompleted VAR_RESULT
    GoToIfEq VAR_RESULT, TRUE, CounterpartTalk_CompletedNationalDex
    GoTo CounterpartTalk_HelpingWithNationalPokedex
    End

CounterpartTalk_PlayerBirthday:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnIsTodayYourBirthday
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasIsItYourBirthdayToday
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_CompletedNationalDex:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnCompletedNationalDex
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasCompletedNationalDex
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_HelpingWithNationalPokedex:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnHelpingWithNationalPokedex
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasHelpingWithNationalPokedex
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_HaveYouMetBebe:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnAreYouAcquaintedWithBebe
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasHaveYouMetBebe
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_HaveYouTalkedToMySister:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnHaveYouChattedWithMySister
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasHaveYouSeenMySister
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_SeenEverySinnohPokemon:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnSeenEverySinnohPokemon
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasSeenEverySinnohPokemon
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_ElderHasSomethingToTell:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnElderHasSomethingToTell
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasElderHasSomethingToTell
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_DialgaOrPalkiaAtSpearPillar:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnDialgaOrPalkiaAtSpearPillar
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasDialgaOrPalkiaAtSpearPillar
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_CongratulationsChamp:
    BufferPlayerName 0
    CallIfEq VAR_0x8004, GENDER_MALE, CounterpartTalk_DawnCongratulationsChamp
    CallIfEq VAR_0x8004, GENDER_FEMALE, CounterpartTalk_LucasCongratulationsChamp
    GoTo CounterpartTalk_CounterpartEnd
    End

CounterpartTalk_CounterpartEnd:
    WaitButton
    CloseMessage
    ReleaseAll
    End

CounterpartTalk_DawnIsTodayYourBirthday:
    Message CounterpartTalk_Text_DawnIsTodayYourBirthday
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, CounterpartTalk_DawnCongratulations
    GoToIfEq VAR_RESULT, MENU_NO, CounterpartTalk_DawnWhatMadeMeThinkBirthday
    End

CounterpartTalk_DawnCongratulations:
    Message CounterpartTalk_Text_DawnCongratulations
    Return

CounterpartTalk_DawnWhatMadeMeThinkBirthday:
    Message CounterpartTalk_Text_DawnWhatMadeMeThinkBirthday
    Return

CounterpartTalk_LucasIsItYourBirthdayToday:
    Message CounterpartTalk_Text_LucasIsItYourBirthdayToday
    ShowYesNoMenu VAR_RESULT
    GoToIfEq VAR_RESULT, MENU_YES, CounterpartTalk_LucasCongratulations
    GoToIfEq VAR_RESULT, MENU_NO, CounterpartTalk_LucasWhatMadeMeThinkBirthday
    End

CounterpartTalk_LucasCongratulations:
    Message CounterpartTalk_Text_LucasCongratulations
    Return

CounterpartTalk_LucasWhatMadeMeThinkBirthday:
    Message CounterpartTalk_Text_LucasWhatMadeMeThinkBirthday
    Return

CounterpartTalk_DawnCongratulationsChamp:
    Message CounterpartTalk_Text_DawnCongratulationsChamp
    Return

CounterpartTalk_LucasCongratulationsChamp:
    Message CounterpartTalk_Text_LucasCongratulationsChamp
    Return

CounterpartTalk_DawnDialgaOrPalkiaAtSpearPillar:
    Message CounterpartTalk_Text_DawnDialgaOrPalkiaAtSpearPillar
    Return

CounterpartTalk_LucasDialgaOrPalkiaAtSpearPillar:
    Message CounterpartTalk_Text_LucasDialgaOrPalkiaAtSpearPillar
    Return

CounterpartTalk_DawnElderHasSomethingToTell:
    Message CounterpartTalk_Text_DawnElderHasSomethingToTell
    Return

CounterpartTalk_LucasElderHasSomethingToTell:
    Message CounterpartTalk_Text_LucasElderHasSomethingToTell
    Return

CounterpartTalk_DawnSeenEverySinnohPokemon:
    Message CounterpartTalk_Text_DawnSeenEverySinnohPokemon
    Return

CounterpartTalk_LucasSeenEverySinnohPokemon:
    Message CounterpartTalk_Text_LucasSeenEverySinnohPokemon
    Return

CounterpartTalk_DawnHaveYouChattedWithMySister:
    Message CounterpartTalk_Text_DawnHaveYouChattedWithMySister
    Return

CounterpartTalk_LucasHaveYouSeenMySister:
    Message CounterpartTalk_Text_LucasHaveYouSeenMySister
    Return

CounterpartTalk_DawnAreYouAcquaintedWithBebe:
    Message CounterpartTalk_Text_DawnAreYouAcquaintedWithBebe
    Return

CounterpartTalk_LucasHaveYouMetBebe:
    Message CounterpartTalk_Text_LucasHaveYouMetBebe
    Return

CounterpartTalk_DawnHelpingWithNationalPokedex:
    Message CounterpartTalk_Text_DawnHelpingWithNationalPokedex
    Return

CounterpartTalk_LucasHelpingWithNationalPokedex:
    Message CounterpartTalk_Text_LucasHelpingWithNationalPokedex
    Return

CounterpartTalk_DawnCompletedNationalDex:
    Message CounterpartTalk_Text_DawnCompletedNationalDex
    Return

CounterpartTalk_LucasCompletedNationalDex:
    Message CounterpartTalk_Text_LucasCompletedNationalDex
    Return

CounterpartTalk_CheckDialgaOrPalkiaAtSpearPillar:
    GoToIfEq VAR_SPEAR_PILLAR_DIALGA_STATE, 1, CounterpartTalk_DialgaOrPalkiaNotAtSpearPillar
    GoToIfEq VAR_SPEAR_PILLAR_PALKIA_STATE, 1, CounterpartTalk_DialgaOrPalkiaNotAtSpearPillar
    SetVar VAR_RESULT, TRUE
    Return

CounterpartTalk_DialgaOrPalkiaNotAtSpearPillar:
    SetVar VAR_RESULT, FALSE
    Return

    .balign 4, 0
