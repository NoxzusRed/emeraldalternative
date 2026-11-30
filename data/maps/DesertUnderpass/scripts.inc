DesertUnderpass_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DesertUnderpass_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DesertUnderpass_OnFrame
	.byte 0

DesertUnderpass_OnTransition:
	setflag FLAG_LANDMARK_DESERT_UNDERPASS
	setvar VAR_TEMP_0, 0
	specialvar VAR_RESULT, GetCurrentMapWarpId
	call_if_eq VAR_RESULT, 1, DesertUnderpass_PrepareRuinsReturn
	end

@ Position the scientist before the arrival scene becomes visible.
DesertUnderpass_PrepareRuinsReturn:
	setobjectxyperm LOCALID_DESERT_UNDERPASS_SCIENTIST, 131, 5
	setobjectmovementtype LOCALID_DESERT_UNDERPASS_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_TEMP_0, 1
	return

DesertUnderpass_OnFrame:
	map_script_2 VAR_TEMP_0, 1, DesertUnderpass_EventScript_RuinsReturn
	.2byte 0

@ Run once per arrival through warp 1, not on battle/menu resumes.
DesertUnderpass_EventScript_RuinsReturn:
	lockall
	setvar VAR_TEMP_0, 2
	applymovement LOCALID_PLAYER, DesertUnderpass_Movement_PlayerExit
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_DESERT_UNDERPASS_SCIENTIST, DesertUnderpass_Movement_ScientistReturn
	waitmovement LOCALID_DESERT_UNDERPASS_SCIENTIST
	setobjectxyperm LOCALID_DESERT_UNDERPASS_SCIENTIST, 132, 5
	setobjectmovementtype LOCALID_DESERT_UNDERPASS_SCIENTIST, MOVEMENT_TYPE_NONE
	releaseall
	end

DesertUnderpass_Movement_PlayerExit:
	walk_down
	step_end

DesertUnderpass_Movement_ScientistReturn:
	walk_right
	face_down
	step_end

DesertUnderpass_EventScript_Fossil::
	lock
	faceplayer
	goto_if_set FLAG_CHOSE_ROOT_FOSSIL, DesertUnderpass_EventScript_GiveClawFossil
	goto_if_set FLAG_CHOSE_CLAW_FOSSIL, DesertUnderpass_EventScript_GiveRootFossil
	release
	end

DesertUnderpass_EventScript_GiveClawFossil::
	giveitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeobject LOCALID_UNDERPASS_FOSSIL
	release
	end

DesertUnderpass_EventScript_GiveRootFossil::
	giveitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeobject LOCALID_UNDERPASS_FOSSIL
	release
	end

@ Unused
DesertUnderpass_Text_FoundRootFossil::
	.string "{PLAYER} found the ROOT FOSSIL.$"

@ Unused
DesertUnderpass_Text_FoundClawFossil::
	.string "{PLAYER} found the CLAW FOSSIL.$"

