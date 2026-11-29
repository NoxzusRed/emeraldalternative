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
	goto_if_set FLAG_PWT_CYNTHIA_SCENE_DONE, BattleFrontier_Lounge10_EndIntro
	@ The entrance warp is (4,9). Also allow the tile just inside it.
	@ If an older save loads elsewhere, defer until the next entry.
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
	call_if_eq VAR_TEMP_3, 9, BattleFrontier_Lounge10_CynthiaExtraStep
	call_if_set FLAG_EVER_GRANDE_CYNTHIA_SCENE_DONE, BattleFrontier_Lounge10_CynthiaRecognizePlayer
	call_if_unset FLAG_EVER_GRANDE_CYNTHIA_SCENE_DONE, BattleFrontier_Lounge10_CynthiaIntroduceHerself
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

BattleFrontier_Lounge10_EndIntro:
	end

BattleFrontier_Lounge10_CynthiaExtraStep:
	applymovement LOCALID_BATTLE_FRONTIER_LOUNGE10_CYNTHIA, Common_Movement_WalkDown
	waitmovement 0
	return

BattleFrontier_Lounge10_CynthiaRecognizePlayer:
	msgbox BattleFrontier_Lounge10_Text_CynthiaRecognize, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge10_CynthiaIntroduceHerself:
	msgbox BattleFrontier_Lounge10_Text_CynthiaIntroduce, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge10_EventScript_Cynthia::
	msgbox BattleFrontier_Lounge10_Text_CynthiaWaiting, MSGBOX_NPC
	end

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
	.string "Oh? We meet again!\p"
	.string "I had a feeling our paths would\n"
	.string "cross here, of all places.$"

BattleFrontier_Lounge10_Text_CynthiaIntroduce:
	.string "Oh? A Trainer...\p"
	.string "Hello. My name is Cynthia.\n"
	.string "I've come here from Sinnoh.$"

BattleFrontier_Lounge10_Text_CynthiaTournament:
	.string "I've come to take part in the\n"
	.string "Pokemon World Tournament.\p"
	.string "Trainers from all over the world\n"
	.string "have gathered here. Each has a\l"
	.string "different way of battling.\p"
	.string "I wonder what we might learn\n"
	.string "from one another...\p"
	.string "To see how far our bonds with\n"
	.string "our Pokemon can take us...\l"
	.string "That's what interests me most.\p"
	.string "Hehe. I should go and find\n"
	.string "Garchomp now.\p"
	.string "Perhaps I'll see you in battle.\n"
	.string "I'm looking forward to it.$"

BattleFrontier_Lounge10_Text_CynthiaWaiting:
	.string "The tournament is a wonderful\n"
	.string "chance to learn from each other.$"

BattleFrontier_Lounge10_Text_Woman2:
	.string "This is a lovely place to rest\n"
	.string "between matches, isn't it?\p"
	.string "Even the strongest Trainers\n"
	.string "need a moment to themselves.$"

BattleFrontier_Lounge10_Text_Maniac:
	.string "I've been studying the myths\n"
	.string "of Sinnoh for years.\p"
	.string "Did you know its Champion is\n"
	.string "interested in ancient ruins, too?\p"
	.string "I'd love to hear her theories!$"
