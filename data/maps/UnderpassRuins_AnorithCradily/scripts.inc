UnderpassRuins_AnorithCradily_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnderpassRuins_AnorithCradily_OnTransition
    map_script MAP_SCRIPT_ON_RESUME, UnderpassRuins_AnorithCradily_OnResume
    map_script MAP_SCRIPT_ON_LOAD, UnderpassRuins_AnorithCradily_OnLoad
    .byte 0

@ VAR_TEMP_0: 0 = uninitialized, 1 = Cradily (warp 0), 2 = Anorith (warp 1).

UnderpassRuins_AnorithCradily_OnTransition:
    goto_if_ne VAR_TEMP_0, 0, UnderpassRuins_AnorithCradily_RestoreVisit
    call UnderpassRuins_AnorithCradily_HideSectionObjects
    specialvar VAR_RESULT, GetCurrentMapWarpId
    goto_if_eq VAR_RESULT, 0, UnderpassRuins_AnorithCradily_EnterCradily
    goto_if_eq VAR_RESULT, 1, UnderpassRuins_AnorithCradily_EnterAnorith
    end

UnderpassRuins_AnorithCradily_EnterAnorith:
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
    call_if_unset FLAG_UNDERPASS_ANORITH_TM_LEECH_LIFE_COLLECTED, UnderpassRuins_AnorithCradily_ShowAnorithLeechLife
    end

UnderpassRuins_AnorithCradily_EnterCradily:
    setvar VAR_TEMP_0, 1
    clearflag FLAG_TEMP_8 @ (9, 39)
    clearflag FLAG_TEMP_9 @ (40, 33)
    clearflag FLAG_TEMP_A @ (75, 49)
    clearflag FLAG_TEMP_C @ (40, 15)
    call_if_unset FLAG_UNDERPASS_CRADILY_BIG_NUGGET_COLLECTED, UnderpassRuins_AnorithCradily_ShowCradilyBigNugget
    end

UnderpassRuins_AnorithCradily_HideSectionObjects:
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
UnderpassRuins_AnorithCradily_RestoreVisit:
    call_if_eq VAR_TEMP_0, 1, UnderpassRuins_AnorithCradily_TryActivateMegaGolurk
    call_if_ge VAR_TEMP_5, 1, UnderpassRuins_AnorithCradily_RestoreSilasPosition
    end

UnderpassRuins_AnorithCradily_RestoreSilasPosition:
    clearflag FLAG_TEMP_12
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
    setobjectmovementtype LOCALID_UNDERPASS_ANORITH_SILAS, MOVEMENT_TYPE_FACE_UP
    return

UnderpassRuins_AnorithCradily_ShowAnorithLeechLife:
    clearflag FLAG_TEMP_7
    return

UnderpassRuins_AnorithCradily_ShowCradilyBigNugget:
    clearflag FLAG_TEMP_B
    return

@ Remove successful encounters before the field fades back in.
UnderpassRuins_AnorithCradily_OnResume:
    call_if_set FLAG_SYS_CTRL_OBJ_DELETE, UnderpassRuins_AnorithCradily_TryRemoveDefeatedEncounter
    end

UnderpassRuins_AnorithCradily_TryRemoveDefeatedEncounter:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_RemoveDefeatedEncounter
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_RemoveDefeatedEncounter
    return

UnderpassRuins_AnorithCradily_RemoveDefeatedEncounter:
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_FLYGON, UnderpassRuins_AnorithCradily_RemoveAnorithFlygon
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_KROOKODILE, UnderpassRuins_AnorithCradily_RemoveAnorithKrookodile
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_DRAPION, UnderpassRuins_AnorithCradily_RemoveAnorithDrapion
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_WEST, UnderpassRuins_AnorithCradily_RemoveGolurkWest
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_CENTER, UnderpassRuins_AnorithCradily_RemoveGolurkCenter
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_GOLURK_EAST, UnderpassRuins_AnorithCradily_RemoveGolurkEast
    goto_if_eq VAR_LAST_TALKED, LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK, UnderpassRuins_AnorithCradily_RemoveMegaGolurk
    return

UnderpassRuins_AnorithCradily_RemoveGolurkWest:
    setflag FLAG_TEMP_8
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_WEST
    return

UnderpassRuins_AnorithCradily_RemoveGolurkCenter:
    setflag FLAG_TEMP_9
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_CENTER
    return

UnderpassRuins_AnorithCradily_RemoveGolurkEast:
    setflag FLAG_TEMP_A
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_EAST
    return

UnderpassRuins_AnorithCradily_RemoveMegaGolurk:
    setflag FLAG_TEMP_C
    removeobject LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK
    return

UnderpassRuins_AnorithCradily_EventScript_GolurkWest::
UnderpassRuins_AnorithCradily_EventScript_GolurkCenter::
UnderpassRuins_AnorithCradily_EventScript_GolurkEast::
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
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_GolurkDefeated
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_GolurkDefeated
    releaseall
    end

UnderpassRuins_AnorithCradily_GolurkDefeated:
    call UnderpassRuins_AnorithCradily_RemoveDefeatedEncounter
    goto_if_unset FLAG_TEMP_8, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
    goto_if_unset FLAG_TEMP_9, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
    goto_if_unset FLAG_TEMP_A, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
    call UnderpassRuins_AnorithCradily_TryActivateMegaGolurk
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

UnderpassRuins_AnorithCradily_ShakeAfterGolurk:
    setvar VAR_0x8004, 2
    setvar VAR_0x8005, 2
    setvar VAR_0x8006, 8
    setvar VAR_0x8007, 5
    special ShakeCamera
    waitstate
    releaseall
    end

UnderpassRuins_AnorithCradily_TryActivateMegaGolurk:
    goto_if_ne VAR_TEMP_0, 1, UnderpassRuins_AnorithCradily_Return
    goto_if_set FLAG_TEMP_C, UnderpassRuins_AnorithCradily_Return
    goto_if_unset FLAG_TEMP_8, UnderpassRuins_AnorithCradily_Return
    goto_if_unset FLAG_TEMP_9, UnderpassRuins_AnorithCradily_Return
    goto_if_unset FLAG_TEMP_A, UnderpassRuins_AnorithCradily_Return
    setobjectmovementtype LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK, MOVEMENT_TYPE_WALK_IN_PLACE_DOWN
UnderpassRuins_AnorithCradily_Return:
    return

UnderpassRuins_AnorithCradily_EventScript_MegaGolurk::
    lockall
    goto_if_ne VAR_TEMP_0, 1, UnderpassRuins_AnorithCradily_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_8, UnderpassRuins_AnorithCradily_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_9, UnderpassRuins_AnorithCradily_MegaGolurkDormant
    goto_if_unset FLAG_TEMP_A, UnderpassRuins_AnorithCradily_MegaGolurkDormant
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
    call_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_RemoveMegaGolurk
    releaseall
    end

UnderpassRuins_AnorithCradily_MegaGolurkDormant:
    msgbox UnderpassRuins_AnorithCradily_Text_MegaGolurkDormant, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_MegaGolurkDormant:
    .string "Does not respond.$"

UnderpassRuins_AnorithCradily_EventScript_AnorithLeechLife::
    callnative GetItemBallIdAndAmountFromTemplate
    finditem VAR_RESULT VAR_0x8009
    goto_if_unset FLAG_TEMP_7, UnderpassRuins_AnorithCradily_ItemPickupEnd
    setflag FLAG_UNDERPASS_ANORITH_TM_LEECH_LIFE_COLLECTED
    end

UnderpassRuins_AnorithCradily_EventScript_CradilyBigNugget::
    callnative GetItemBallIdAndAmountFromTemplate
    finditem VAR_RESULT VAR_0x8009
    goto_if_unset FLAG_TEMP_B, UnderpassRuins_AnorithCradily_ItemPickupEnd
    setflag FLAG_UNDERPASS_CRADILY_BIG_NUGGET_COLLECTED
UnderpassRuins_AnorithCradily_ItemPickupEnd:
    end

UnderpassRuins_AnorithCradily_EventScript_CradilyFossil::
    lock
    giveitem ITEM_ROOT_FOSSIL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_UNDERPASS_LOWER_FOREST_EXPLORED
    removeobject LOCALID_UNDERPASS_CRADILY_FOSSIL
    closemessage
UnderpassRuins_AnorithCradily_FossilCollapse:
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

UnderpassRuins_AnorithCradily_EventScript_AnorithFlygonHelp::
    lockall
    setvar VAR_TEMP_1, 2
    call UnderpassRuins_AnorithCradily_AnorithHelpShake
    playmoncry SPECIES_FLYGON, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithFlygonHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithFlygonHelp:
    .string "HELP! This FLYGON won't let me\n"
    .string "get away!$"

UnderpassRuins_AnorithCradily_EventScript_AnorithKrookodileHelp::
    lockall
    setvar VAR_TEMP_2, 2
    call UnderpassRuins_AnorithCradily_AnorithHelpShake
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithKrookodileHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithKrookodileHelp:
    .string "Somebody, help me! This KROOKODILE\n"
    .string "has me cornered!$"

UnderpassRuins_AnorithCradily_EventScript_AnorithDrapionHelp::
    lockall
    setvar VAR_TEMP_4, 2
    call UnderpassRuins_AnorithCradily_AnorithHelpShake
    playmoncry SPECIES_DRAPION, CRY_MODE_NORMAL
    waitstate
    waitmoncry
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithDrapionHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithDrapionHelp:
    .string "Please, help! This DRAPION\n"
    .string "won't let me work!$"

UnderpassRuins_AnorithCradily_AnorithHelpShake:
    setvar VAR_0x8004, 2
    setvar VAR_0x8005, 2
    setvar VAR_0x8006, 8
    setvar VAR_0x8007, 5
    special ShakeCamera
    return

UnderpassRuins_AnorithCradily_RemoveAnorithFlygon:
    setvar VAR_TEMP_1, 3
    setflag FLAG_TEMP_D
    removeobject LOCALID_UNDERPASS_ANORITH_FLYGON
    return

UnderpassRuins_AnorithCradily_EventScript_AnorithFlygonBattle::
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
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_AnorithFlygonRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_AnorithFlygonRescued
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithFlygonRescued:
    call UnderpassRuins_AnorithCradily_RemoveAnorithFlygon
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithFlygonThanks, MSGBOX_DEFAULT
    closemessage
    call UnderpassRuins_AnorithCradily_AnorithFlygonManiacRun
    setflag FLAG_TEMP_F
    removeobject LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    releaseall
    end

UnderpassRuins_AnorithCradily_EventScript_AnorithFlygonManiac::
    lockall
    faceplayer
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithFlygonHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithFlygonThanks:
    .string "Thank you for saving me!\p"
    .string "I'm getting out of here!$"

UnderpassRuins_AnorithCradily_RemoveAnorithKrookodile:
    setvar VAR_TEMP_2, 3
    setflag FLAG_TEMP_3
    removeobject LOCALID_UNDERPASS_ANORITH_KROOKODILE
    return

UnderpassRuins_AnorithCradily_EventScript_AnorithKrookodileBattle::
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
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_AnorithKrookodileRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_AnorithKrookodileRescued
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithKrookodileRescued:
    call UnderpassRuins_AnorithCradily_RemoveAnorithKrookodile
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithKrookodileThanks, MSGBOX_DEFAULT
    closemessage
    call UnderpassRuins_AnorithCradily_AnorithKrookodileManiacRun
    setflag FLAG_TEMP_4
    removeobject LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    releaseall
    end

UnderpassRuins_AnorithCradily_EventScript_AnorithKrookodileManiac::
    lockall
    faceplayer
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithKrookodileHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithKrookodileThanks:
    .string "That was a close call! Thank you!\p"
    .string "I'm heading back outside.$"

UnderpassRuins_AnorithCradily_RemoveAnorithDrapion:
    setvar VAR_TEMP_4, 3
    setflag FLAG_TEMP_5
    removeobject LOCALID_UNDERPASS_ANORITH_DRAPION
    return

UnderpassRuins_AnorithCradily_EventScript_AnorithDrapionBattle::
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
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_AnorithDrapionRescued
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_AnorithDrapionRescued
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithDrapionRescued:
    call UnderpassRuins_AnorithCradily_RemoveAnorithDrapion
    applymovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC, Common_Movement_FacePlayer
    waitmovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithDrapionThanks, MSGBOX_DEFAULT
    closemessage
    goto UnderpassRuins_AnorithCradily_AnorithCheckRescues
    end

UnderpassRuins_AnorithCradily_EventScript_AnorithDrapionManiac::
    lockall
    faceplayer
    goto_if_eq VAR_TEMP_4, 3, UnderpassRuins_AnorithCradily_AnorithDrapionWaiting
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithDrapionHelp, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_Text_AnorithDrapionThanks:
    .string "Thank you!\p"
    .string "Please rescue the other two.\n"
    .string "I'll work on opening a passage.$"

UnderpassRuins_AnorithCradily_AnorithDrapionWaiting:
    goto_if_ne VAR_TEMP_1, 3, UnderpassRuins_AnorithCradily_AnorithStillWaiting
    goto_if_ne VAR_TEMP_2, 3, UnderpassRuins_AnorithCradily_AnorithStillWaiting
    goto UnderpassRuins_AnorithCradily_AnorithOpenPassage

UnderpassRuins_AnorithCradily_AnorithStillWaiting:
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithStillWaiting, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithCheckRescues:
    goto_if_ne VAR_TEMP_1, 3, UnderpassRuins_AnorithCradily_AnorithRescueEnd
    goto_if_ne VAR_TEMP_2, 3, UnderpassRuins_AnorithCradily_AnorithRescueEnd
    goto UnderpassRuins_AnorithCradily_AnorithOpenPassage

UnderpassRuins_AnorithCradily_AnorithRescueEnd:
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithOpenPassage:
    playse SE_PIN
    applymovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC, Common_Movement_ExclamationMark
    waitmovement LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    msgbox UnderpassRuins_AnorithCradily_Text_AnorithAllRescued, MSGBOX_DEFAULT
    closemessage
    fadescreenswapbuffers FADE_TO_BLACK
    setflag FLAG_TEMP_10
    setflag FLAG_TEMP_6
    removeobject LOCALID_UNDERPASS_ANORITH_DRAPION_MANIAC
    call UnderpassRuins_AnorithCradily_AnorithApplyPassageTiles
    special DrawWholeMapView
    fadescreenswapbuffers FADE_FROM_BLACK
    releaseall
    end

UnderpassRuins_AnorithCradily_OnLoad:
    call_if_set FLAG_TEMP_10, UnderpassRuins_AnorithCradily_AnorithApplyPassageTiles
    end

UnderpassRuins_AnorithCradily_AnorithApplyPassageTiles:
    setmetatile 66, 23, 0x20B, TRUE
    setmetatile 67, 23, 0x20C, TRUE
    setmetatile 68, 23, 0x20D, TRUE
    setmetatile 66, 24, 0x213, TRUE
    setmetatile 67, 24, 0x214, FALSE
    setmetatile 68, 24, 0x215, TRUE
    return

UnderpassRuins_AnorithCradily_Text_AnorithStillWaiting:
    .string "Please rescue the other two.\n"
    .string "I'll work on this passage.$"

UnderpassRuins_AnorithCradily_Text_AnorithAllRescued:
    .string "You've already rescued the others?\n"
    .string "Wait here a moment!$"

@ Fossil rival: VAR_TEMP_5 = 0 (not approached), 1 (at fossil), 2 (defeated).
UnderpassRuins_AnorithCradily_EventScript_AnorithFossil::
    lockall
    goto_if_eq VAR_TEMP_5, 2, UnderpassRuins_AnorithCradily_TakeAnorithFossil
    goto_if_eq VAR_TEMP_5, 1, UnderpassRuins_AnorithCradily_AnorithSilasBattle
    clearflag FLAG_TEMP_12
    addobject LOCALID_UNDERPASS_ANORITH_SILAS
    applymovement LOCALID_UNDERPASS_ANORITH_SILAS, UnderpassRuins_AnorithCradily_Movement_SilasApproach
    waitmovement LOCALID_UNDERPASS_ANORITH_SILAS
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
	applymovement LOCALID_UNDERPASS_ANORITH_SILAS, Common_Movement_FaceUp
    setvar VAR_TEMP_5, 1
    playse SE_PIN
    applymovement LOCALID_UNDERPASS_ANORITH_SILAS, Common_Movement_ExclamationMark
    waitmovement LOCALID_UNDERPASS_ANORITH_SILAS
    goto UnderpassRuins_AnorithCradily_AnorithSilasBattle
    end

UnderpassRuins_AnorithCradily_Movement_SilasApproach:
    walk_up
    walk_up
    walk_up
    walk_up
	walk_up
    step_end

UnderpassRuins_AnorithCradily_EventScript_AnorithSilas::
    lockall
    faceplayer
    goto_if_eq VAR_TEMP_5, 2, UnderpassRuins_AnorithCradily_AnorithSilasAfter
    goto UnderpassRuins_AnorithCradily_AnorithSilasBattle
    end

UnderpassRuins_AnorithCradily_AnorithSilasBattle:
    turnobject LOCALID_UNDERPASS_ANORITH_SILAS, DIR_NORTH
    msgbox UnderpassRuins_AnorithCradily_Text_SilasIntro, MSGBOX_DEFAULT
    closemessage
    setvar VAR_LAST_TALKED, LOCALID_UNDERPASS_ANORITH_SILAS
    cleartrainerflag TRAINER_RUIN_MANIAC_SILAS
    trainerbattle_no_intro TRAINER_RUIN_MANIAC_SILAS, UnderpassRuins_AnorithCradily_Text_SilasDefeat
	turnobject LOCALID_UNDERPASS_ANORITH_SILAS, DIR_NORTH
    goto UnderpassRuins_AnorithCradily_AnorithSilasDefeated
    end

UnderpassRuins_AnorithCradily_AnorithSilasDefeated:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_ne VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_AnorithRescueEnd
    setvar VAR_TEMP_5, 2
    cleartrainerflag TRAINER_RUIN_MANIAC_SILAS
    setobjectxyperm LOCALID_UNDERPASS_ANORITH_SILAS, 71, 6
    msgbox UnderpassRuins_AnorithCradily_Text_SilasAfter, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_AnorithSilasAfter:
    msgbox UnderpassRuins_AnorithCradily_Text_SilasAfter, MSGBOX_DEFAULT
    closemessage
    releaseall
    end

UnderpassRuins_AnorithCradily_TakeAnorithFossil:
    giveitem ITEM_CLAW_FOSSIL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_UNDERPASS_UPPER_FOREST_EXPLORED
    removeobject LOCALID_UNDERPASS_ANORITH_FOSSIL
    closemessage
    goto UnderpassRuins_AnorithCradily_FossilCollapse
    end

UnderpassRuins_AnorithCradily_Text_SilasIntro:
    .string "Hey! Looks like we both found\n"
    .string "this FOSSIL!\p"
    .string "But there's only one.\p"
    .string "How about we settle this with\n"
    .string "a POKéMON battle?\p"
    .string "Winner takes the FOSSIL!$"

UnderpassRuins_AnorithCradily_Text_SilasDefeat:
    .string "Well fought!\n"
    .string "I guess it's yours!$"

UnderpassRuins_AnorithCradily_Text_SilasAfter:
    .string "A deal's a deal! Go ahead and\n"
    .string "take the fossil. You earned it!$"

UnderpassRuins_AnorithCradily_AnorithFlygonManiacRun:
    getplayerxy VAR_0x8004, VAR_0x8005
    goto_if_eq VAR_0x8004, 12, UnderpassRuins_AnorithCradily_AnorithFlygonManiacRunAlternate
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, UnderpassRuins_AnorithCradily_Movement_FlygonManiacRun
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    return

UnderpassRuins_AnorithCradily_AnorithFlygonManiacRunAlternate:
    applymovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC, UnderpassRuins_AnorithCradily_Movement_FlygonManiacRunAlternate
    waitmovement LOCALID_UNDERPASS_ANORITH_FLYGON_MANIAC
    return

UnderpassRuins_AnorithCradily_Movement_FlygonManiacRun:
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

UnderpassRuins_AnorithCradily_Movement_FlygonManiacRunAlternate:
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

UnderpassRuins_AnorithCradily_AnorithKrookodileManiacRun:
    getplayerxy VAR_0x8004, VAR_0x8005
    goto_if_eq VAR_0x8004, 28, UnderpassRuins_AnorithCradily_AnorithKrookodileManiacRunAlternate
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, UnderpassRuins_AnorithCradily_Movement_KrookodileManiacRun
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    return

UnderpassRuins_AnorithCradily_AnorithKrookodileManiacRunAlternate:
    applymovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC, UnderpassRuins_AnorithCradily_Movement_KrookodileManiacRunAlternate
    waitmovement LOCALID_UNDERPASS_ANORITH_KROOKODILE_MANIAC
    return

UnderpassRuins_AnorithCradily_Movement_KrookodileManiacRun:
    .rept 6
    walk_down
    .endr
    walk_left
    .rept 7
    walk_down
    .endr
    step_end

UnderpassRuins_AnorithCradily_Movement_KrookodileManiacRunAlternate:
    walk_left
    .rept 13
    walk_down
    .endr
    step_end
