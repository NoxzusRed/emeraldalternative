BattleFrontier_PWTLobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_PWTLobby_OnFrame
	.byte 0

BattleFrontier_PWTLobby_OnFrame:
	map_script_2 VAR_TEMP_0, 0, BattleFrontier_PWTLobby_EventScript_Result
	.2byte 0

BattleFrontier_PWTLobby_EventScript_Result::
	setvar VAR_TEMP_0, 1
	specialvar VAR_RESULT, PwtCollectResult
	goto_if_eq VAR_RESULT, 2, BattleFrontier_PWTLobby_EventScript_Won
	goto_if_eq VAR_RESULT, 1, BattleFrontier_PWTLobby_EventScript_Lost
	end

BattleFrontier_PWTLobby_EventScript_Won::
	lockall
	msgbox BattleFrontier_PWTLobby_Text_Won, MSGBOX_DEFAULT
	msgbox BattleFrontier_PWTLobby_Text_BP, MSGBOX_GETPOINTS
	goto BattleFrontier_PWTLobby_EventScript_SaveResult

BattleFrontier_PWTLobby_EventScript_Lost::
	lockall
	msgbox BattleFrontier_PWTLobby_Text_Lost, MSGBOX_DEFAULT
BattleFrontier_PWTLobby_EventScript_SaveResult::
	message BattleFrontier_PWTLobby_Text_SaveResult
	waitmessage
	specialvar VAR_RESULT, PwtSaveResult
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_SaveFailed
	playse SE_SAVE
	waitse
	goto BattleFrontier_PWTLobby_EventScript_EndResult

BattleFrontier_PWTLobby_EventScript_SaveFailed::
	msgbox BattleFrontier_PWTLobby_Text_SaveFailed, MSGBOX_DEFAULT
BattleFrontier_PWTLobby_EventScript_EndResult::
	msgbox BattleFrontier_PWTLobby_Text_Goodbye, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_PWTLobby_EventScript_Singles::
	lock
	faceplayer
	msgbox BattleFrontier_PWTLobby_Text_Singles, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, BattleFrontier_PWTLobby_EventScript_Cancel
	setvar VAR_0x8004, FRONTIER_MODE_SINGLES
	goto BattleFrontier_PWTLobby_EventScript_Register

BattleFrontier_PWTLobby_EventScript_Doubles::
	lock
	faceplayer
	msgbox BattleFrontier_PWTLobby_Text_Doubles, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, BattleFrontier_PWTLobby_EventScript_Cancel
	setvar VAR_0x8004, FRONTIER_MODE_DOUBLES
BattleFrontier_PWTLobby_EventScript_Register::
	specialvar VAR_RESULT, PwtBeginRegistration
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_NotEligible
	msgbox BattleFrontier_PWTLobby_Text_Select, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	callnative RemoveFollowingPokemon
	special ChoosePartyForBattleFrontier
	waitstate
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_Cancel
	specialvar VAR_RESULT, PwtConfirmParty
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_NotEligible
	msgbox BattleFrontier_PWTLobby_Text_SaveBefore, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, BattleFrontier_PWTLobby_EventScript_Cancel
	closemessage
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_Cancel
	specialvar VAR_RESULT, PwtActivate
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_Cancel
	msgbox BattleFrontier_PWTLobby_Text_Enter, MSGBOX_DEFAULT
	closemessage
	warp MAP_BATTLE_FRONTIER_PWTBATTLE_ROOM, 9, 5
	waitstate
	end

BattleFrontier_PWTLobby_EventScript_NotEligible::
	msgbox BattleFrontier_PWTLobby_Text_NotEligible, MSGBOX_DEFAULT
	goto BattleFrontier_PWTLobby_EventScript_EndCancel

BattleFrontier_PWTLobby_EventScript_Cancel::
	msgbox BattleFrontier_PWTLobby_Text_Goodbye, MSGBOX_DEFAULT
BattleFrontier_PWTLobby_EventScript_EndCancel::
	special PwtCancelRegistration
	release
	end

BattleFrontier_PWTLobby_EventScript_SinglesRecord::
	lockall
	setvar VAR_0x8004, FRONTIER_MODE_SINGLES
	special PwtBufferWins
	msgbox BattleFrontier_PWTLobby_Text_SinglesRecord, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_PWTLobby_EventScript_DoublesRecord::
	lockall
	setvar VAR_0x8004, FRONTIER_MODE_DOUBLES
	special PwtBufferWins
	msgbox BattleFrontier_PWTLobby_Text_DoublesRecord, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_PWTLobby_EventScript_LastRecord::
	lockall
	specialvar VAR_RESULT, PwtBufferLastOpponents
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_PWTLobby_EventScript_NoRecord
	msgbox BattleFrontier_PWTLobby_Text_LastOpponents, MSGBOX_DEFAULT
	special PwtBufferLastWins
	msgbox BattleFrontier_PWTLobby_Text_LastWins, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_PWTLobby_EventScript_NoRecord::
	msgbox BattleFrontier_PWTLobby_Text_NoRecord, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_PWTLobby_EventScript_Rules::
	msgbox BattleFrontier_PWTLobby_Text_Rules, MSGBOX_SIGN
	end

BattleFrontier_PWTLobby_Text_Singles:
	.string "Welcome to the Pokemon World\n"
	.string "Tournament!\p"
	.string "Would you like to enter the\n"
	.string "Singles Tournament?$"

BattleFrontier_PWTLobby_Text_Doubles:
	.string "Welcome to the Pokemon World\n"
	.string "Tournament!\p"
	.string "Would you like to enter the\n"
	.string "Doubles Tournament?$"

BattleFrontier_PWTLobby_Text_Select:
	.string "Please select four Pokemon.\p"
	.string "They will battle at level 50.\n"
	.string "Their original levels will return\l"
	.string "when the tournament is over.$"

BattleFrontier_PWTLobby_Text_SaveBefore:
	.string "We must save your game before\n"
	.string "the tournament begins. Is that OK?$"

BattleFrontier_PWTLobby_Text_Enter:
	.string "Your opponents have been chosen.\n"
	.string "Please proceed to the arena.\p"
	.string "Good luck, Trainer!$"

BattleFrontier_PWTLobby_Text_NotEligible:
	.string "You need four eligible Pokemon.\p"
	.string "They cannot share a species or\n"
	.string "held item. Eggs and banned Pokemon\l"
	.string "cannot enter.$"

BattleFrontier_PWTLobby_Text_Won:
	.string "Congratulations!\p"
	.string "You've won the Pokemon World\n"
	.string "Tournament!$"

BattleFrontier_PWTLobby_Text_BP:
	.string "You received {STR_VAR_1} BP!$"

BattleFrontier_PWTLobby_Text_Lost:
	.string "You put up a good fight!\n"
	.string "Your Pokemon have been restored.$"

BattleFrontier_PWTLobby_Text_SaveResult:
	.string "Saving your tournament results...\n"
	.string "Please do not turn off the power.$"

BattleFrontier_PWTLobby_Text_SaveFailed:
	.string "Your results could not be saved.\n"
	.string "Please save your game manually.$"

BattleFrontier_PWTLobby_Text_Goodbye:
	.string "We look forward to seeing you\n"
	.string "again!$"

BattleFrontier_PWTLobby_Text_SinglesRecord:
	.string "PWT Singles Tournament\n"
	.string "Titles won: {STR_VAR_1}$"

BattleFrontier_PWTLobby_Text_DoublesRecord:
	.string "PWT Doubles Tournament\n"
	.string "Titles won: {STR_VAR_1}$"

BattleFrontier_PWTLobby_Text_LastOpponents:
	.string "Last tournament opponents:\p"
	.string "Round 1: {STR_VAR_1}\n"
	.string "Round 2: {STR_VAR_2}\l"
	.string "Final: {STR_VAR_3}$"

BattleFrontier_PWTLobby_Text_LastWins:
	.string "Matches won: {STR_VAR_1} of 3.$"

BattleFrontier_PWTLobby_Text_NoRecord:
	.string "There are no tournament results\n"
	.string "yet.$"

BattleFrontier_PWTLobby_Text_Rules:
	.string "POKEMON WORLD TOURNAMENT\p"
	.string "Select four eligible Pokemon.\n"
	.string "All compete at level 50.\p"
	.string "Win three consecutive battles\n"
	.string "against different Champions.\p"
	.string "Your Pokemon and held items are\n"
	.string "restored between matches.\p"
	.string "A loss or forfeit ends the run.\n"
	.string "Singles wins award 8 BP.\p"
	.string "Doubles wins award 12 BP.\p"
	.string "No duplicate species or items.\n"
	.string "Standard Frontier bans apply.$"
