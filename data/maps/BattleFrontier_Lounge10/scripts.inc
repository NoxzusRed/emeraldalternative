BattleFrontier_Lounge10_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_Lounge10_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_Lounge10_OnFrame
	.byte 0

BattleFrontier_Lounge10_OnTransition:
	setvar VAR_TEMP_0, 0
	call_if_set FLAG_PWT_CYNTHIA_SCENE_DONE, BattleFrontier_Lounge10_DisableIntro
	end

BattleFrontier_Lounge10_DisableIntro:
	setvar VAR_TEMP_0, 1
	return

BattleFrontier_Lounge10_OnFrame:
	map_script_2 VAR_TEMP_0, 0, BattleFrontier_Lounge10_EventScript_CynthiaIntro
	.2byte 0

BattleFrontier_Lounge10_EventScript_CynthiaIntro::
	setvar VAR_TEMP_0, 1
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 4, BattleFrontier_Lounge10_EndIntro
	goto_if_lt VAR_TEMP_3, 8, BattleFrontier_Lounge10_EndIntro
	goto_if_gt VAR_TEMP_3, 9, BattleFrontier_Lounge10_EndIntro
	lockall
	playse SE_PIN
	applymovement LOCALID_BATTLE_FRONTIER_LOUNGE10_CYNTHIA, Common_Movement_ExclamationMark
	waitmovement 0
	waitfieldeffect FLDEFF_EXCLAMATION_MARK_ICON
	playbgm MUS_ENCOUNTER_CYNTHIA, FALSE
	turnobject LOCALID_PLAYER, DIR_NORTH
	applymovement LOCALID_BATTLE_FRONTIER_LOUNGE10_CYNTHIA, BattleFrontier_Lounge10_Movement_CynthiaApproach
	waitmovement 0
	msgbox BattleFrontier_Lounge10_CynthiaRecognizePlayer
	msgbox BattleFrontier_Lounge10_Text_CynthiaTournament, MSGBOX_DEFAULT
	closemessage
	@ Move the player off the exit column before Cynthia walks past.
	applymovement LOCALID_PLAYER, BattleFrontier_Lounge10_Movement_PlayerMakeWay
	waitmovement 0
	applymovement LOCALID_BATTLE_FRONTIER_LOUNGE10_CYNTHIA, Common_Movement_WalkDown
	waitmovement 0
	call_if_eq VAR_TEMP_3, 8, BattleFrontier_Lounge10_CynthiaExtraStep
	removeobject LOCALID_BATTLE_FRONTIER_LOUNGE10_CYNTHIA
	setflag FLAG_PWT_CYNTHIA_SCENE_DONE
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

BattleFrontier_Lounge10_CynthiaRecognizePlayer:
	msgbox BattleFrontier_Lounge10_Text_CynthiaRecognize, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge10_EventScript_Woman2::
	msgbox BattleFrontier_Lounge10_Text_Woman2, MSGBOX_NPC
	end

BattleFrontier_Lounge10_EventScript_Maniac::
	msgbox BattleFrontier_Lounge10_Text_Maniac, MSGBOX_NPC
	end

BattleFrontier_Lounge10_Movement_CynthiaApproach:
	walk_down
	walk_down
	step_end

BattleFrontier_Lounge10_Movement_PlayerMakeWay:
	walk_left
	face_right
	step_end

BattleFrontier_Lounge10_Text_CynthiaRecognize:
	.string "Oh? We meet again!\n"
	.string "I had a feeling our paths would cross\l"
	.string "here, of all places.$"

BattleFrontier_Lounge10_Text_CynthiaTournament:
	.string "I've come to take part in the Pokémon\n"
	.string "World Tournament.\p"
	.string "Trainers from all over the world have\n"
	.string "gathered here. Each has a different\l"
	.string "way of battling.\p"
	.string "I wonder what we might learn from one\n"
	.string "another...\p"
	.string "To see how far our bonds with our\n"
	.string "Pokemon can take us...\l"
	.string "That's what interests me most.\p"
	.string "Hehe. I should go and find Garchomp\n"
	.string "now.\p"
	.string "Perhaps I'll see you in battle. I'm\n"
	.string "looking forward to it.$"

BattleFrontier_Lounge10_Text_Woman2:
	.string "This is a lovely place to rest between\n"
	.string "matches, isn't it?\p"
	.string "Even the strongest Trainers need a\n"
	.string "moment to themselves.$"

BattleFrontier_Lounge10_Text_Maniac:
	.string "I've been studying the myths of Sinnoh\n"
	.string "for years.\p"
	.string "Did you know its Champion is interested\n"
	.string "in ancient ruins, too?\p"
	.string "I'd love to hear her theories!$"
