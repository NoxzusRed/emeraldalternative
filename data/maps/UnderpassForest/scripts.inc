UnderpassForest_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnderpassForest_OnTransition
    map_script MAP_SCRIPT_ON_RESUME, UnderpassForest_OnResume
    map_script MAP_SCRIPT_ON_LOAD, UnderpassForest_OnLoad
    .byte 0

@ VAR_TEMP_0: 0 = uninitialized, 1 = Cradily (warp 0), 2 = Anorith (warp 1).

UnderpassForest_OnTransition:
    goto_if_ne VAR_TEMP_0, 0, UnderpassForest_RestoreVisit
    call UnderpassForest_HideSectionObjects
    specialvar VAR_RESULT, GetCurrentMapWarpId
    goto_if_eq VAR_RESULT, 0, UnderpassForest_EnterCradily
    goto_if_eq VAR_RESULT, 1, UnderpassForest_EnterAnorith
    end

UnderpassForest_EnterAnorith:
    setvar VAR_TEMP_0, 2
    setvar VAR_TEMP_5, 0
    cleartrainerflag TRAINER_RUIN_MANIAC_SILAS
    @ Arm each rescue scene once per Anorith visit.
    setvar VAR_TEMP_1, 1
    setvar VAR_TEMP_2, 1
    setvar VAR_TEMP_4, 1
    clearflag FLAG_TEMP_3 @ (28, 27)
    clearflag FLAG_TEMP_4 @ (28, 25)
    clearflag FLAG_TEMP_5 @ (67, 27)
    clearflag FLAG_TEMP_6 @ (67, 25)
    call_if_unset FLAG_UNDERPASS_ANORITH_TM_LEECH_LIFE_COLLECTED, UnderpassForest_ShowAnorithLeechLife
    end

UnderpassForest_EnterCradily:
    setvar VAR_TEMP_0, 1
    clearflag FLAG_TEMP_8 @ (9, 39)
    clearflag FLAG_TEMP_9 @ (40, 33)
    clearflag FLAG_TEMP_A @ (75, 49)
    clearflag FLAG_TEMP_C @ (40, 15)
    call_if_unset FLAG_UNDERPASS_CRADILY_BIG_NUGGET_COLLECTED, UnderpassForest_ShowCradilyBigNugget
    end

UnderpassForest_HideSectionObjects:
    setflag FLAG_TEMP_12 @ Fossil rival starts offscreen
    setflag FLAG_TEMP_3 @ (28, 27)
    setflag FLAG_TEMP_4 @ (28, 25)
    setflag FLAG_TEMP_5 @ (67, 27)
    setflag FLAG_TEMP_6 @ (67, 25)
    setflag FLAG_TEMP_7 @ (60, 35)
    setflag FLAG_TEMP_8 @ (9, 39)
    setflag FLAG_TEMP_9 @ (40, 33)
    setflag FLAG_TEMP_A @ (75, 49)
    setflag FLAG_TEMP_B @ (61, 58)
    return

@ Internal warps 2 and 3 preserve temporary flags, but reload object templates.
UnderpassForest_RestoreVisit:
    call_if_eq VAR_TEMP_0, 1, UnderpassForest_TryActivateMegaGolurk
    call_if_ge VAR_TEMP_5, 1, UnderpassForest_RestoreSilasPosition
    end

UnderpassForest_RestoreSilasPosition:
    clearflag FLAG_TEMP_12
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
    setobjectmovementtype LOCALID_UNDERPASS_ANORITH_SILAS, MOVEMENT_TYPE_FACE_UP
    return

UnderpassForest_ShowAnorithLeechLife:
    clearflag FLAG_TEMP_7
    return

UnderpassForest_ShowCradilyBigNugget:
    clearflag FLAG_TEMP_B
    return

@ Remove successful encounters before the field fades back in.
UnderpassForest_OnResume:
    call_if_set FLAG_SYS_CTRL_OBJ_DELETE, UnderpassForest_TryRemoveDefeatedEncounter
    end

UnderpassForest_TryRemoveDefeatedEncounter:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_RemoveDefeatedEncounter
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassForest_RemoveDefeatedEncounter
    return

UnderpassForest_RemoveDefeatedEncounter:
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_FLYGON, UnderpassForest_RemoveAnorithFlygon
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_KROOKODILE, UnderpassForest_RemoveAnorithKrookodile
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_DRAPION, UnderpassForest_RemoveAnorithDrapion
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_WEST, UnderpassForest_RemoveGolurkWest
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_CENTER, UnderpassForest_RemoveGolurkCenter
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_EAST, UnderpassForest_RemoveGolurkEast
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK, UnderpassForest_RemoveMegaGolurk
    return

UnderpassForest_RemoveGolurkWest:
    setflag FLAG_TEMP_8
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_WEST
    return

UnderpassForest_RemoveGolurkCenter:
    setflag FLAG_TEMP_9
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_CENTER
    return

UnderpassForest_RemoveGolurkEast:
    setflag FLAG_TEMP_A
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_EAST
    return

UnderpassForest_RemoveMegaGolurk:
    setflag FLAG_TEMP_C
    removeobject LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK
    return

UnderpassForest_EventScript_GolurkWest::
UnderpassForest_EventScript_GolurkCenter::
UnderpassForest_EventScript_GolurkEast::
    lockall
    playmoncry SPECIES_GOLURK, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_GOLURK, 65
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_GolurkDefeated
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassForest_GolurkDefeated
    releaseall
    end

UnderpassForest_GolurkDefeated:
    call UnderpassForest_RemoveDefeatedEncounter
    goto_if_unset FLAG_TEMP_8, UnderpassForest_ShakeAfterGolurk
    goto_if_unset FLAG_TEMP_9, UnderpassForest_ShakeAfterGolurk
    goto_if_unset FLAG_TEMP_A, UnderpassForest_ShakeAfterGolurk
    call UnderpassForest_TryActivateMegaGolurk
    setvar VAR_0x8004, 3
    setvar VAR_0x8005, 3
    setvar VAR_0x8006, 12
    setvar VAR_0x8007, 5
    special ShakeCamera
    playmoncry SPECIES_GOLURK_MEGA, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    releaseall
    end

UnderpassForest_ShakeAfterGolurk:
    setvar VAR_0x8004, 2
    setvar VAR_0x8005, 2
    setvar VAR_0x8006, 8
    setvar VAR_0x8007, 5
    special ShakeCamera
    waitstate
    releaseall
    end

UnderpassForest_TryActivateMegaGolurk:
    goto_if_ne VAR_TEMP_0, 1, UnderpassForest_Return
    goto_if_set FLAG_TEMP_C, UnderpassForest_Return
    goto_if_unset FLAG_TEMP_8, UnderpassForest_Return
    goto_if_unset FLAG_TEMP_9, UnderpassForest_Return
    goto_if_unset FLAG_TEMP_A, UnderpassForest_Return
    setobjectmovementtype LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK, MOVEMENT_TYPE_WALK_IN_PLACE_DOWN
UnderpassForest_Return:
    return

UnderpassForest_EventScript_MegaGolurk::
    lockall
    goto_if_ne VAR_TEMP_0, 1, UnderpassForest_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_8, UnderpassForest_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_9, UnderpassForest_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_A, UnderpassForest_MegaGolurkDormant
    playmoncry SPECIES_GOLURK_MEGA, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_GOLURK_MEGA, 70
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_BATTLE_NO_CATCHING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    clearflag FLAG_BATTLE_NO_CATCHING
    specialvar VAR_RESULT, GetBattleOutcome
    call_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_RemoveMegaGolurk
    releaseall
    end

UnderpassForest_MegaGolurkDormant:
    msgbox UnderpassForest_Text_MegaGolurkDormant, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_MegaGolurkDormant:
    .string "Does not respond.$"

UnderpassForest_EventScript_AnorithLeechLife::
    callnative GetItemBallIdAndAmountFromTemplate
    finditem VAR_RESULT VAR_0x8009
    goto_if_unset FLAG_TEMP_7, UnderpassForest_ItemPickupEnd
    setflag FLAG_UNDERPASS_ANORITH_TM_LEECH_LIFE_COLLECTED
    end

UnderpassForest_EventScript_CradilyBigNugget::
    callnative GetItemBallIdAndAmountFromTemplate
    finditem VAR_RESULT VAR_0x8009
    goto_if_unset FLAG_TEMP_B, UnderpassForest_ItemPickupEnd
    setflag FLAG_UNDERPASS_CRADILY_BIG_NUGGET_COLLECTED
UnderpassForest_ItemPickupEnd:
    end

UnderpassForest_EventScript_CradilyFossil::
    lock
    giveitem ITEM_ROOT_FOSSIL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_UNDERPASS_LOWER_FOREST_EXPLORED
    removeobject LOCALID_UNDERPASS_CRADILY_FOSSIL
    closemessage
UnderpassForest_FossilCollapse:
    @ Use the original Mirage Tower collapse effects without its story flags.
    setvar VAR_0x8004, 1
    setvar VAR_0x8005, 1
    setvar VAR_0x8006, 32
    setvar VAR_0x8007, 2
    special ShakeCamera
    waitstate
    special DoMirageTowerCeilingCrumble
    waitstate
    warp MAP_DESERT_UNDERPASS, 1
    waitstate
    end

@ Anorith rescue scenes: 0 = inactive, 1 = armed, 2 = triggered, 3 = rescued.
@ Internal warps preserve these variables; a new visit resets them.

UnderpassForest_EventScript_AnorithFlygonHelp::
    lockall
    setvar VAR_TEMP_1, 2
    call UnderpassForest_AnorithHelpShake
    playmoncry SPECIES_FLYGON, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassForest_Text_AnorithFlygonHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithFlygonHelp:
    .string "HELP! This FLYGON won't let me\n"
    .string "get away!$"

UnderpassForest_EventScript_AnorithKrookodileHelp::
    lockall
    setvar VAR_TEMP_2, 2
    call UnderpassForest_AnorithHelpShake
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassForest_Text_AnorithKrookodileHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithKrookodileHelp:
    .string "Somebody, help me! This KROOKODILE\n"
    .string "has me cornered!$"

UnderpassForest_EventScript_AnorithDrapionHelp::
    lockall
    setvar VAR_TEMP_4, 2
    call UnderpassForest_AnorithHelpShake
    playmoncry SPECIES_DRAPION, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassForest_Text_AnorithDrapionHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithDrapionHelp:
    .string "Please, help! This DRAPION\n"
    .string "won't let me work!$"

UnderpassForest_AnorithHelpShake:
    setvar VAR_0x8004, 2
    setvar VAR_0x8005, 2
    setvar VAR_0x8006, 8
    setvar VAR_0x8007, 5
    special ShakeCamera
    return

UnderpassForest_RemoveAnorithFlygon:
    setvar VAR_TEMP_1, 3
    setflag FLAG_TEMP_D
    removeobject LOCALID_UNDERPASS_ANORITH_FLYGON
    return

UnderpassForest_EventScript_AnorithFlygonBattle::
    lockall
    playmoncry SPECIES_FLYGON, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_FLYGON, 65
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_AnorithFlygonRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassForest_AnorithFlygonRescued
    releaseall
    end

UnderpassForest_AnorithFlygonRescued:
    call UnderpassForest_RemoveAnorithFlygon
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    msgbox UnderpassForest_Text_AnorithFlygonThanks, MSGBOX_DEFAULT
    closemessage
    call UnderpassForest_AnorithFlygonManiacRun
    setflag FLAG_TEMP_F
    removeobject LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    releaseall
    end

UnderpassForest_EventScript_AnorithFlygonManiac::
    lockall
    faceplayer
    msgbox UnderpassForest_Text_AnorithFlygonHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithFlygonThanks:
    .string "Thank you for saving me!\p"
    .string "I'm getting out of here!$"

UnderpassForest_RemoveAnorithKrookodile:
    setvar VAR_TEMP_2, 3
    setflag FLAG_TEMP_3
    removeobject LOCALID_UNDERPASS_ANORITH_KROOKODILE
    return

UnderpassForest_EventScript_AnorithKrookodileBattle::
    lockall
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_KROOKODILE, 65
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_AnorithKrookodileRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassForest_AnorithKrookodileRescued
    releaseall
    end

UnderpassForest_AnorithKrookodileRescued:
    call UnderpassForest_RemoveAnorithKrookodile
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    msgbox UnderpassForest_Text_AnorithKrookodileThanks, MSGBOX_DEFAULT
    closemessage
    call UnderpassForest_AnorithKrookodileManiacRun
    setflag FLAG_TEMP_4
    removeobject LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    releaseall
    end

UnderpassForest_EventScript_AnorithKrookodileManiac::
    lockall
    faceplayer
    msgbox UnderpassForest_Text_AnorithKrookodileHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithKrookodileThanks:
    .string "That was a close call! Thank you!\p"
    .string "I'm heading back outside.$"

UnderpassForest_RemoveAnorithDrapion:
    setvar VAR_TEMP_4, 3
    setflag FLAG_TEMP_5
    removeobject LOCALID_UNDERPASS_ANORITH_DRAPION
    return

UnderpassForest_EventScript_AnorithDrapionBattle::
    lockall
    playmoncry SPECIES_DRAPION, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_DRAPION, 65
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassForest_AnorithDrapionRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassForest_AnorithDrapionRescued
    releaseall
    end

UnderpassForest_AnorithDrapionRescued:
    call UnderpassForest_RemoveAnorithDrapion
    applymovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    msgbox UnderpassForest_Text_AnorithDrapionThanks, MSGBOX_DEFAULT
    closemessage
    goto UnderpassForest_AnorithCheckRescues
    end

UnderpassForest_EventScript_AnorithDrapionManiac::
    lockall
    faceplayer
    goto_if_eq VAR_TEMP_4, 3, UnderpassForest_AnorithDrapionWaiting
    msgbox UnderpassForest_Text_AnorithDrapionHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_Text_AnorithDrapionThanks:
    .string "Thank you!\p"
    .string "Please rescue the other two.\n"
    .string "I'll work on opening a passage.$"

UnderpassForest_AnorithDrapionWaiting:
    goto_if_ne VAR_TEMP_1, 3, UnderpassForest_AnorithStillWaiting
    goto_if_ne VAR_TEMP_2, 3, UnderpassForest_AnorithStillWaiting
    goto UnderpassForest_AnorithOpenPassage

UnderpassForest_AnorithStillWaiting:
    msgbox UnderpassForest_Text_AnorithStillWaiting, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_AnorithCheckRescues:
    goto_if_ne VAR_TEMP_1, 3, UnderpassForest_AnorithRescueEnd
    goto_if_ne VAR_TEMP_2, 3, UnderpassForest_AnorithRescueEnd
    goto UnderpassForest_AnorithOpenPassage

UnderpassForest_AnorithRescueEnd:
    releaseall
    end

UnderpassForest_AnorithOpenPassage:
    playse SE_PIN
    applymovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC, Common_Movement_ExclamationMark
    waitmovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    msgbox UnderpassForest_Text_AnorithAllRescued, MSGBOX_DEFAULT
    closemessage
    fadescreenswapbuffers FADE_TO_BLACK
    setflag FLAG_TEMP_10
    setflag FLAG_TEMP_6
    removeobject LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    call UnderpassForest_AnorithApplyPassageTiles
    special DrawWholeMapView
    fadescreenswapbuffers FADE_FROM_BLACK
    releaseall
    end

UnderpassForest_OnLoad:
    call_if_set FLAG_TEMP_10, UnderpassForest_AnorithApplyPassageTiles
    end

UnderpassForest_AnorithApplyPassageTiles:
    setmetatile 66, 23, 0x20B, TRUE
    setmetatile 67, 23, 0x20C, TRUE
    setmetatile 68, 23, 0x20D, TRUE
    setmetatile 66, 24, 0x213, TRUE
    setmetatile 67, 24, 0x214, FALSE
    setmetatile 68, 24, 0x215, TRUE
    return

UnderpassForest_Text_AnorithStillWaiting:
    .string "Please rescue the other two.\n"
    .string "I'll work on this passage.$"

UnderpassForest_Text_AnorithAllRescued:
    .string "You've already rescued the others?\n"
    .string "Wait here a moment!$"

@ Fossil rival: VAR_TEMP_5 = 0 (not approached), 1 (at fossil), 2 (defeated).
UnderpassForest_EventScript_AnorithFossil::
    lockall
    goto_if_eq VAR_TEMP_5, 2, UnderpassForest_TakeAnorithFossil
    goto_if_eq VAR_TEMP_5, 1, UnderpassForest_AnorithSilasBattle
    clearflag FLAG_TEMP_12
    addobject LOCALID_UNDERPASS_ANORITH_SILAS
    applymovement LOCALID_UNDERPASS_ANORITH_SILAS, UnderpassForest_Movement_SilasApproach
    waitmovement LOCALID_UNDERPASS_ANORITH_SILAS
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
	applymovement LOCALID_UNDERPASS_ANORITH_SILAS, Common_Movement_FaceUp
    setvar VAR_TEMP_5, 1
    playse SE_PIN
    applymovement LOCALID_UNDERPASS_ANORITH_SILAS, Common_Movement_ExclamationMark
    waitmovement LOCALID_UNDERPASS_ANORITH_SILAS
    goto UnderpassForest_AnorithSilasBattle
    end

UnderpassForest_Movement_SilasApproach:
    walk_up
    walk_up
    walk_up
    walk_up
	walk_up
    step_end

UnderpassForest_EventScript_AnorithSilas::
    lockall
    faceplayer
    goto_if_eq VAR_TEMP_5, 2, UnderpassForest_AnorithSilasAfter
    goto UnderpassForest_AnorithSilasBattle
    end

UnderpassForest_AnorithSilasBattle:
    turnobject LOCALID_UNDERPASS_ANORITH_SILAS, DIR_NORTH
    msgbox UnderpassForest_Text_SilasIntro, MSGBOX_DEFAULT
    closemessage
    setvar VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_SILAS
    cleartrainerflag TRAINER_RUIN_MANIAC_SILAS
    trainerbattle_no_intro TRAINER_RUIN_MANIAC_SILAS, UnderpassForest_Text_SilasDefeat
	turnobject LOCALID_UNDERPASS_ANORITH_SILAS, DIR_NORTH
    goto UnderpassForest_AnorithSilasDefeated
    end

UnderpassForest_AnorithSilasDefeated:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_ne VAR_RESULT, B_OUTCOME_WON, UnderpassForest_AnorithRescueEnd
    setvar VAR_TEMP_5, 2
    cleartrainerflag TRAINER_RUIN_MANIAC_SILAS
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
    msgbox UnderpassForest_Text_SilasAfter, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_AnorithSilasAfter:
    msgbox UnderpassForest_Text_SilasAfter, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassForest_TakeAnorithFossil:
    giveitem ITEM_CLAW_FOSSIL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_UNDERPASS_UPPER_FOREST_EXPLORED
    removeobject LOCALID_UNDERPASS_ANORITH_FOSSIL
    closemessage
    goto UnderpassForest_FossilCollapse
    end

UnderpassForest_Text_SilasIntro:
    .string "Hey! Looks like we both found this\n"
    .string "fossil! But there's only one.\p"
    .string "How about we settle this with a Pokémon\n"
    .string "battle? Winner takes the fossil!$"

UnderpassForest_Text_SilasDefeat:
    .string "Well fought!\n"
    .string "I guess it's yours!$"

UnderpassForest_Text_SilasAfter:
    .string "A deal's a deal! Go ahead and take the\n"
    .string "fossil. You earned it!$"

UnderpassForest_AnorithFlygonManiacRun:
    getplayerxy VAR_0x8004, VAR_0x8005
    goto_if_eq VAR_0x8004, 12, UnderpassForest_AnorithFlygonManiacRunAlternate
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, UnderpassForest_Movement_FlygonManiacRun
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    return

UnderpassForest_AnorithFlygonManiacRunAlternate:
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, UnderpassForest_Movement_FlygonManiacRunAlternate
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    return

UnderpassForest_Movement_FlygonManiacRun:
    .rept 4
    walk_down
    .endr
    walk_right
    .rept 5
    walk_down
    .endr
    walk_left
    walk_left
    .rept 3
    walk_down
    .endr
    step_end

UnderpassForest_Movement_FlygonManiacRunAlternate:
    walk_right
    .rept 9
    walk_down
    .endr
    walk_left
    walk_left
    .rept 3
    walk_down
    .endr
    step_end

UnderpassForest_AnorithKrookodileManiacRun:
    getplayerxy VAR_0x8004, VAR_0x8005
    goto_if_eq VAR_0x8004, 28, UnderpassForest_AnorithKrookodileManiacRunAlternate
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, UnderpassForest_Movement_KrookodileManiacRun
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    return

UnderpassForest_AnorithKrookodileManiacRunAlternate:
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, UnderpassForest_Movement_KrookodileManiacRunAlternate
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    return

UnderpassForest_Movement_KrookodileManiacRun:
    .rept 6
    walk_down
    .endr
    walk_left
    .rept 7
    walk_down
    .endr
    step_end

UnderpassForest_Movement_KrookodileManiacRunAlternate:
    walk_left
    .rept 13
    walk_down
    .endr
    step_end
