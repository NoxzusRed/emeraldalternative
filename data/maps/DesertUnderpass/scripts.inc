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

DesertUnderpass_EventScript_Scientist::
    lock
    faceplayer
    goto_if_set FLAG_UNDERPASS_SCIENTIST_INTRO, DesertUnderpass_ChooseRuins
    msgbox DesertUnderpass_Text_Intro, MSGBOX_DEFAULT
    closemessage
    setflag FLAG_UNDERPASS_SCIENTIST_INTRO
DesertUnderpass_ChooseRuins:
    specialvar VAR_RESULT, DesertUnderpass_HasRuinsMenu
    goto_if_eq VAR_RESULT, TRUE, DesertUnderpass_RuinsMenu
    msgbox DesertUnderpass_Text_Explore, MSGBOX_YESNO
    goto_if_ne VAR_RESULT, YES, DesertUnderpass_Decline
    closemessage
    setvar VAR_RESULT, 0
    goto DesertUnderpass_StartVisit
DesertUnderpass_RuinsMenu:
    msgbox DesertUnderpass_Text_Choose, MSGBOX_DEFAULT
    closemessage
    specialvar VAR_0x8004, DesertUnderpass_ShowRuinsMenu
    goto_if_eq VAR_0x8004, FALSE, DesertUnderpass_Decline
    waitstate
    goto_if_eq VAR_RESULT, MULTI_B_PRESSED, DesertUnderpass_Decline
DesertUnderpass_StartVisit:
    specialvar VAR_0x8004, DesertUnderpass_StartRuinsVisit
    goto_if_eq VAR_0x8004, FALSE, DesertUnderpass_Decline
    waitstate
    end
DesertUnderpass_Decline:
    closemessage
    release
    end

DesertUnderpass_Text_Intro:
    .string "Did you know there are ancient\n"
    .string "ruins beneath the desert?\p"
    .string "The shifting sands move the ruins\n"
    .string "from one place to another.\p"
    .string "New passages are always opening\n"
    .string "up, while others disappear.\p"
    .string "My job is to study these ruins\n"
    .string "and track their movements.\p"
    .string "I can guide you into the ruins\n"
    .string "I've located.$"
DesertUnderpass_Text_Explore:
    .string "Would you like to explore\n"
    .string "the ruins?$"
DesertUnderpass_Text_Choose:
    .string "Where would you like to explore?$"
