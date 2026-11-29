BattleFrontier_PWTBattleRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_PWTBattleRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleFrontier_PWTBattleRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_PWTBattleRoom_OnFrame
	.byte 0

BattleFrontier_PWTBattleRoom_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER
	special PwtSetRoundGfx
	@ Place opponents without walking frames at their final tile before spawning.
	specialvar VAR_RESULT, PwtOpponentCanWalk
	call_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTBattleRoom_PositionStationaryOpponent
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, BattleFrontier_PWTBattleRoom_SetFemaleGfx
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	end

BattleFrontier_PWTBattleRoom_SetFemaleGfx:
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	end

BattleFrontier_PWTBattleRoom_PositionStationaryOpponent:
	setobjectxyperm LOCALID_PWT_OPPONENT, 10, 6
	return

BattleFrontier_PWTBattleRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, BattleFrontier_PWTBattleRoom_SetUpObjects
	.2byte 0

BattleFrontier_PWTBattleRoom_SetUpObjects:
	setvar VAR_TEMP_1, 1
	specialvar VAR_RESULT, PwtGetRound
	goto_if_eq VAR_RESULT, 0, BattleFrontier_PWTBattleRoom_SetUpEnd
	@ The real player is the fixed camera anchor, just as in the Battle Dome.
	hideobjectat LOCALID_PWT_PLAYER, MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM
	applymovement LOCALID_PLAYER, BattleFrontier_PWTBattleRoom_Movement_Invisible
BattleFrontier_PWTBattleRoom_SetUpEnd:
	end

BattleFrontier_PWTBattleRoom_OnFrame:
	map_script_2 VAR_TEMP_0, 0, BattleFrontier_PWTBattleRoom_EventScript_Round
	.2byte 0

BattleFrontier_PWTBattleRoom_EventScript_Round::
	setvar VAR_TEMP_0, 1
	lockall
	specialvar VAR_RESULT, PwtGetRound
	goto_if_eq VAR_RESULT, 0, BattleFrontier_PWTBattleRoom_EventScript_ReturnToLobby
	special PwtBufferRound
	msgbox BattleFrontier_PWTBattleRoom_Text_Announce, MSGBOX_DEFAULT
	closemessage
	showobjectat LOCALID_PWT_PLAYER, MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM
	applymovement LOCALID_PWT_PLAYER, BattleFrontier_PWTBattleRoom_Movement_PlayerEnter
	waitmovement 0
	playse SE_M_ENCORE2
	applymovement LOCALID_PWT_PLAYER, Common_Movement_WalkRight
	specialvar VAR_RESULT, PwtOpponentCanWalk
	call_if_eq VAR_RESULT, TRUE, BattleFrontier_PWTBattleRoom_MoveOpponent
	waitmovement LOCALID_PWT_PLAYER
	special PwtBufferIntro
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, PwtPrepareBattle
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTBattleRoom_EventScript_Abort
	setvar VAR_0x8004, SPECIAL_BATTLE_PWT
	special DoSpecialTrainerBattle
	waitstate
	specialvar VAR_RESULT, PwtAdvanceRound
	goto_if_eq VAR_RESULT, 2, BattleFrontier_PWTBattleRoom_EventScript_Champion
	goto_if_eq VAR_RESULT, 1, BattleFrontier_PWTBattleRoom_EventScript_Advance
	msgbox BattleFrontier_PWTBattleRoom_Text_Eliminated, MSGBOX_DEFAULT
	goto BattleFrontier_PWTBattleRoom_EventScript_ReturnToLobby

BattleFrontier_PWTBattleRoom_EventScript_Advance::
	playse SE_M_ENCORE2
	msgbox BattleFrontier_PWTBattleRoom_Text_Advance, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	showobjectat LOCALID_PLAYER, MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM
	warp MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM, 9, 5
	waitstate
	end

BattleFrontier_PWTBattleRoom_EventScript_Champion::
	playse SE_M_ENCORE2
	msgbox BattleFrontier_PWTBattleRoom_Text_Champion, MSGBOX_DEFAULT
	goto BattleFrontier_PWTBattleRoom_EventScript_ReturnToLobby

BattleFrontier_PWTBattleRoom_EventScript_Abort::
	special PwtAbort
	msgbox BattleFrontier_PWTBattleRoom_Text_Abort, MSGBOX_DEFAULT
BattleFrontier_PWTBattleRoom_EventScript_ReturnToLobby::
	closemessage
	fadescreen FADE_TO_BLACK
	showobjectat LOCALID_PLAYER, MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM
	specialvar VAR_RESULT, PwtGetMode
	goto_if_eq VAR_RESULT, FRONTIER_MODE_DOUBLES, BattleFrontier_PWTBattleRoom_EventScript_ReturnDoubles
	warp MAP_BATTLE_FRONTIER_PWTLOBBY, 5, 11
	waitstate
	end

BattleFrontier_PWTBattleRoom_EventScript_ReturnDoubles::
	warp MAP_BATTLE_FRONTIER_PWTLOBBY, 17, 11
	waitstate
	end

BattleFrontier_PWTBattleRoom_MoveOpponent:
	applymovement LOCALID_PWT_OPPONENT, Common_Movement_WalkLeft
	waitmovement LOCALID_PWT_OPPONENT
	return

BattleFrontier_PWTBattleRoom_Movement_Invisible:
	set_invisible
	step_end

BattleFrontier_PWTBattleRoom_Movement_PlayerEnter:
	set_visible
	delay_16
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

BattleFrontier_PWTBattleRoom_Text_Announce:
	.string "Announcer: Welcome to round\n"
	.string "{STR_VAR_2} of the World Tournament!\p"
	.string "{PLAYER} versus Champion {STR_VAR_1}!\n"
	.string "Let the battle begin!$"

BattleFrontier_PWTBattleRoom_Text_Advance:
	.string "Announcer: {PLAYER} wins!\p"
	.string "Your next opponent is waiting.\n"
	.string "Your team will be restored.$"

BattleFrontier_PWTBattleRoom_Text_Eliminated:
	.string "Announcer: The match is over!\n"
	.string "Thank you for that fine battle!$"

BattleFrontier_PWTBattleRoom_Text_Champion:
	.string "Announcer: We have a winner!\p"
	.string "{PLAYER} has defeated all three\n"
	.string "Champions! Congratulations!$"

BattleFrontier_PWTBattleRoom_Text_Abort:
	.string "The tournament could not continue.\n"
	.string "Please return to the lobby.$"
