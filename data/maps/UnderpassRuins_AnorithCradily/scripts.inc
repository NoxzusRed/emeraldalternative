UnderpassRuins_AnorithCradily_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnderpassRuins_AnorithCradily_OnTransition
    map_script MAP_SCRIPT_ON_RESUME, UnderpassRuins_AnorithCradily_OnResume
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
    end

UnderpassRuins_AnorithCradily_ShowAnorithLeechLife:
    clearflag FLAG_TEMP_7
    return

UnderpassRuins_AnorithCradily_ShowCradilyBigNugget:
    clearflag FLAG_TEMP_B
    return

@ Remove successful encounters before the field fades back in.
UnderpassRuins_AnorithCradily_OnResume:
    call_if_set FLAG_SYS_CTRL_OBJ_DELETE, UnderpassRuins_AnorithCradily_TryRemoveDefeatedGolurk
    end

UnderpassRuins_AnorithCradily_TryRemoveDefeatedGolurk:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnderpassRuins_AnorithCradily_RemoveDefeatedGolurk
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnderpassRuins_AnorithCradily_RemoveDefeatedGolurk
    return

UnderpassRuins_AnorithCradily_RemoveDefeatedGolurk:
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
    call UnderpassRuins_AnorithCradily_RemoveDefeatedGolurk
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
    removeobject LOCALID_UNDERPASS_CRADILY_FOSSIL
    closemessage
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

@ Anorith rescue scenes: 0 = inactive, 1 = armed, 2 = triggered.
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
    .string "won't let me pass!$"

UnderpassRuins_AnorithCradily_AnorithHelpShake:
    setvar VAR_0x8004, 2
    setvar VAR_0x8005, 2
    setvar VAR_0x8006, 8
    setvar VAR_0x8007, 5
    special ShakeCamera
    return
