UnderpassRuins_AnorithCradily_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnderpassRuins_AnorithCradily_OnTransition
    map_script MAP_SCRIPT_ON_RESUME, UnderpassRuins_AnorithCradily_OnResume
    .byte 0

@ VAR_TEMP_0: 0 = uninitialized, 1 = Cradily (warp 0), 2 = Anorith (warp 1).

UnderpassRuins_AnorithCradily_OnTransition:
    goto_if_ne VAR_TEMP_0, 0, UnderpassRuins_AnorithCradily_OnTransitionEnd
    call UnderpassRuins_AnorithCradily_HideSectionObjects
    specialvar VAR_RESULT, GetCurrentMapWarpId
    goto_if_eq VAR_RESULT, 0, UnderpassRuins_AnorithCradily_EnterCradily
    goto_if_eq VAR_RESULT, 1, UnderpassRuins_AnorithCradily_EnterAnorith
    end

UnderpassRuins_AnorithCradily_EnterAnorith:
    setvar VAR_TEMP_0, 2
    clearflag FLAG_TEMP_3 @ (28, 27)
    clearflag FLAG_TEMP_4 @ (28, 25)
    clearflag FLAG_TEMP_5 @ (67, 27)
    clearflag FLAG_TEMP_6 @ (67, 25)
    clearflag FLAG_TEMP_7 @ (60, 35)
    end

UnderpassRuins_AnorithCradily_EnterCradily:
    setvar VAR_TEMP_0, 1
    call_if_unset FLAG_CRADILY_GOLURK_WEST_DEFEATED, UnderpassRuins_AnorithCradily_ShowGolurkWest
    call_if_unset FLAG_CRADILY_GOLURK_CENTER_DEFEATED, UnderpassRuins_AnorithCradily_ShowGolurkCenter
    call_if_unset FLAG_CRADILY_GOLURK_EAST_DEFEATED, UnderpassRuins_AnorithCradily_ShowGolurkEast
    call UnderpassRuins_AnorithCradily_TryActivateMegaGolurk
    clearflag FLAG_TEMP_B @ (61, 58)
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

UnderpassRuins_AnorithCradily_OnTransitionEnd:
    end

@ Keep the section visibility flags separate from the saved battle progress.
UnderpassRuins_AnorithCradily_ShowGolurkWest:
    clearflag FLAG_TEMP_8
    return

UnderpassRuins_AnorithCradily_ShowGolurkCenter:
    clearflag FLAG_TEMP_9
    return

UnderpassRuins_AnorithCradily_ShowGolurkEast:
    clearflag FLAG_TEMP_A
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
    setflag FLAG_CRADILY_GOLURK_WEST_DEFEATED
    setflag FLAG_TEMP_8
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_WEST
    return

UnderpassRuins_AnorithCradily_RemoveGolurkCenter:
    setflag FLAG_CRADILY_GOLURK_CENTER_DEFEATED
    setflag FLAG_TEMP_9
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_CENTER
    return

UnderpassRuins_AnorithCradily_RemoveGolurkEast:
    setflag FLAG_CRADILY_GOLURK_EAST_DEFEATED
    setflag FLAG_TEMP_A
    removeobject LOCALID_UNDERPASS_CRADILY_GOLURK_EAST
    return

UnderpassRuins_AnorithCradily_RemoveMegaGolurk:
    setflag FLAG_HIDE_CRADILY_MEGA_GOLURK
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
    goto_if_unset FLAG_CRADILY_GOLURK_WEST_DEFEATED, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
    goto_if_unset FLAG_CRADILY_GOLURK_CENTER_DEFEATED, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
    goto_if_unset FLAG_CRADILY_GOLURK_EAST_DEFEATED, UnderpassRuins_AnorithCradily_ShakeAfterGolurk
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

@ The boss is outside the object spawn range of all three guardians.
@ Updating its template here also preserves the movement on subsequent visits.
UnderpassRuins_AnorithCradily_TryActivateMegaGolurk:
    goto_if_unset FLAG_CRADILY_GOLURK_WEST_DEFEATED, UnderpassRuins_AnorithCradily_Return
    goto_if_unset FLAG_CRADILY_GOLURK_CENTER_DEFEATED, UnderpassRuins_AnorithCradily_Return
    goto_if_unset FLAG_CRADILY_GOLURK_EAST_DEFEATED, UnderpassRuins_AnorithCradily_Return
    setobjectmovementtype LOCALID_UNDERPASS_CRADILY_MEGA_GOLURK, MOVEMENT_TYPE_WALK_IN_PLACE_DOWN
UnderpassRuins_AnorithCradily_Return:
    return

UnderpassRuins_AnorithCradily_EventScript_MegaGolurk::
    lockall
    goto_if_unset FLAG_CRADILY_GOLURK_WEST_DEFEATED, UnderpassRuins_AnorithCradily_MegaGolurkDormant
    goto_if_unset FLAG_CRADILY_GOLURK_CENTER_DEFEATED, UnderpassRuins_AnorithCradily_MegaGolurkDormant
    goto_if_unset FLAG_CRADILY_GOLURK_EAST_DEFEATED, UnderpassRuins_AnorithCradily_MegaGolurkDormant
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
