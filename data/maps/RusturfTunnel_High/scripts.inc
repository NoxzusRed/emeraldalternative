RusturfTunnel_High_MapScripts::
	.byte 0

RusturfTunnel_High_EventScript_Psychic::
    trainerbattle_single TRAINER_PSYCHIC_RUSTURF_HIGH, RusturfTunnel_High_Text_PsychicIntro, RusturfTunnel_High_Text_PsychicDefeat
    msgbox RusturfTunnel_High_Text_PsychicPostBattle, MSGBOX_AUTOCLOSE
    end

RusturfTunnel_High_EventScript_Gentleman::
    trainerbattle_single TRAINER_GENTLEMAN_RUSTURF_HIGH, RusturfTunnel_High_Text_GentlemanIntro, RusturfTunnel_High_Text_GentlemanDefeat
    msgbox RusturfTunnel_High_Text_GentlemanPostBattle, MSGBOX_AUTOCLOSE
    end

RusturfTunnel_High_Text_PsychicIntro:
    .string "I forsaw your coming long before you\n"
    .string "arrived in my dreams...$"

RusturfTunnel_High_Text_PsychicDefeat:
    .string "I didn't dream this outcome...$"

RusturfTunnel_High_Text_PsychicPostBattle:
    .string "Even psychic powers have their limits...$"

RusturfTunnel_High_Text_GentlemanIntro:
    .string "A true gentleman never refuses a\n"
    .string "challenge!$"

RusturfTunnel_High_Text_GentlemanDefeat:
    .string "What an impressive performance!$"

RusturfTunnel_High_Text_GentlemanPostBattle:
    .string "A splendid battle, indeed!\n"
    .string "You have my respect.$"

RusturfTunnel_High_EventScript_BugManiac::
    lock
    faceplayer
    goto_if_set FLAG_RUSTURF_HIGH_BUG_MANIAC_REWARD, RusturfTunnel_High_EventScript_BugManiacAfter
    goto_if_defeated TRAINER_BUG_MANIAC_RUSTURF_HIGH, RusturfTunnel_High_EventScript_BugManiacChoose
    trainerbattle_single TRAINER_BUG_MANIAC_RUSTURF_HIGH, RusturfTunnel_High_Text_BugManiacIntro, RusturfTunnel_High_Text_BugManiacDefeat, RusturfTunnel_High_EventScript_BugManiacChoose
    goto RusturfTunnel_High_EventScript_BugManiacChoose

RusturfTunnel_High_EventScript_BugManiacChoose::
    lock
    faceplayer
    message RusturfTunnel_High_Text_BugManiacQuestion
    waitmessage
    multichoice 18, 6, MULTI_BUG_MANIAC_FAVORITE, FALSE
    switch VAR_RESULT
    case 0, RusturfTunnel_High_EventScript_BugManiacDustox
    case 1, RusturfTunnel_High_EventScript_BugManiacBeautifly
    closemessage
    release
    end

RusturfTunnel_High_EventScript_BugManiacDustox::
    closemessage
    giveitem ITEM_MAGIC_POLLEN
    goto RusturfTunnel_High_EventScript_BugManiacReward

RusturfTunnel_High_EventScript_BugManiacBeautifly::
    closemessage
    giveitem ITEM_BEAUTY_WING
    goto RusturfTunnel_High_EventScript_BugManiacReward

RusturfTunnel_High_EventScript_BugManiacReward::
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_RUSTURF_HIGH_BUG_MANIAC_REWARD
    release
    end

RusturfTunnel_High_EventScript_BugManiacAfter::
    msgbox RusturfTunnel_High_Text_BugManiacAfter, MSGBOX_DEFAULT
    release
    end

RusturfTunnel_High_Text_BugManiacIntro:
    .string "DUSTOX and BEAUTIFLY may look alike\n"
    .string "at first, but they're very different!\p"
    .string "Let me show you what makes each\n"
    .string "of them special!$"

RusturfTunnel_High_Text_BugManiacDefeat:
    .string "Both of my beauties lost!$"

RusturfTunnel_High_Text_BugManiacQuestion:
    .string "So, which do you like more?\n"
    .string "DUSTOX or BEAUTIFLY?$"

RusturfTunnel_High_Text_BugManiacAfter:
    .string "Both DUSTOX and BEAUTIFLY are\n"
    .string "wonderful in their own way!$"
