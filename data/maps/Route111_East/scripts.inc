Route111_East_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route111_East_OnResume
	.byte 0

Route111_East_OnResume:
    call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route111_East_EventScript_TryRemoveKrookodile
    end

@ Remove the defeated or caught Pokemon before the field becomes visible.
Route111_East_EventScript_TryRemoveKrookodile::
    goto_if_ne VAR_LAST_TALKED, LOCALID_ROUTE111_EAST_KROOKODILE, Common_EventScript_NopReturn
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route111_East_EventScript_RemoveKrookodileOnResume
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route111_East_EventScript_RemoveKrookodileOnResume
    return

Route111_East_EventScript_RemoveKrookodileOnResume::
    setflag FLAG_HIDE_ROUTE111_EAST_KROOKODILE
    removeobject LOCALID_ROUTE111_EAST_KROOKODILE
    return

Route111_East_EventScript_HexManiac::
    trainerbattle_single TRAINER_HEX_MANIAC_ROUTE111_EAST, Route111_East_Text_HexManiacIntro, Route111_East_Text_HexManiacDefeat
    msgbox Route111_East_Text_HexManiacDefeat, MSGBOX_AUTOCLOSE
    end

Route111_East_Text_HexManiacIntro:
    .string "Can you hear the voices of the\n"
    .string "desert?$"

Route111_East_Text_HexManiacDefeat:
    .string "The spirits have abandoned me...$"

Route111_East_EventScript_RescueScene::
    lockall
    setvar VAR_ROUTE111_EAST_RESCUE_STATE, 1
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitmoncry
    special SpawnCameraObject
    applymovement LOCALID_CAMERA, Route111_East_Movement_CameraToHiker
    waitmovement LOCALID_CAMERA
    playse SE_PIN
    applymovement LOCALID_ROUTE111_EAST_HIKER, Common_Movement_ExclamationMark
    waitmovement LOCALID_ROUTE111_EAST_HIKER
    delay 16
    msgbox Route111_East_Text_HikerCallForHelp, MSGBOX_DEFAULT
    closemessage
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitmoncry
    applymovement LOCALID_CAMERA, Route111_East_Movement_CameraReturn
    waitmovement LOCALID_CAMERA
    special RemoveCameraObject
    releaseall
    end

Route111_East_Movement_CameraToHiker:
    walk_down
    walk_down
    step_end

Route111_East_Movement_CameraReturn:
    walk_up
    walk_up
    step_end

Route111_East_EventScript_Hiker::
    lock
    faceplayer
    goto_if_eq VAR_ROUTE111_EAST_RESCUE_STATE, 2, Route111_East_EventScript_HikerRescued
    msgbox Route111_East_Text_HikerNeedsHelp, MSGBOX_DEFAULT
    closemessage
    applymovement LOCALID_ROUTE111_EAST_HIKER, Common_Movement_FaceUp
    waitmovement LOCALID_ROUTE111_EAST_HIKER
    release
    end

Route111_East_EventScript_HikerRescued::
    lockall
    playse SE_PIN
    applymovement LOCALID_ROUTE111_EAST_HIKER, Common_Movement_ExclamationMark
    waitmovement LOCALID_ROUTE111_EAST_HIKER
    applymovement LOCALID_ROUTE111_EAST_HIKER, Common_Movement_FacePlayer
    waitmovement LOCALID_ROUTE111_EAST_HIKER
    msgbox Route111_East_Text_HikerThanks, MSGBOX_DEFAULT
    closemessage
    fadescreenswapbuffers FADE_TO_BLACK
    setflag FLAG_HIDE_ROUTE111_EAST_RESCUED_HIKER
    removeobject LOCALID_ROUTE111_EAST_HIKER
    fadescreenswapbuffers FADE_FROM_BLACK
    releaseall
    end

Route111_East_EventScript_Krookodile::
    lockall
    faceplayer
    playmoncry SPECIES_KROOKODILE, CRY_MODE_NORMAL
    waitmoncry
    setwildbattle SPECIES_KROOKODILE, 40
    setflag FLAG_BATTLE_NO_RUNNING
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    dowildbattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    clearflag FLAG_BATTLE_NO_RUNNING
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route111_East_EventScript_KrookodileDefeated
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route111_East_EventScript_KrookodileDefeated
    applymovement LOCALID_ROUTE111_EAST_KROOKODILE, Common_Movement_FaceDown
    waitmovement LOCALID_ROUTE111_EAST_KROOKODILE
    releaseall
    end

Route111_East_EventScript_KrookodileDefeated::
    setvar VAR_ROUTE111_EAST_RESCUE_STATE, 2
    setflag FLAG_HIDE_ROUTE111_EAST_KROOKODILE
    removeobject LOCALID_ROUTE111_EAST_KROOKODILE
    goto Route111_East_EventScript_HikerRescued
    end

Route111_East_Text_HikerCallForHelp:
    .string "HELP! Somebody, help me!\n"
    .string "This KROOKODILE has me cornered!$"

Route111_East_Text_HikerNeedsHelp:
    .string "Please, help me!\n"
    .string "That KROOKODILE won't let me pass!$"

Route111_East_Text_HikerThanks:
    .string "Thank you for saving me!\n"
    .string "I thought I was done for!\p"
    .string "Come see me in LAVARIDGE TOWN.\n"
    .string "I'd like to reward you!$"
