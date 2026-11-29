Route112_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route112_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route112_OnLoad
	.byte 0

Route112_OnTransition:
	call Route112_EventScript_UpdateRescuedHiker
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

Route112_EventScript_MagmaGrunts::
	lockall
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_LeaderGoingToAwakenThing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_YeahWeNeedMeteorite, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_OhThatsWhyCrewWentToFallarbor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_CantLetAnyonePassUntilTheyreBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route112_EventScript_MtChimneyCableCarSign::
	msgbox Route112_Text_MtChimneyCableCarSign, MSGBOX_SIGN
	end

Route112_EventScript_MtChimneySign::
	msgbox Route112_Text_MtChimneySign, MSGBOX_SIGN
	end

Route112_EventScript_RouteSignLavaridge::
	msgbox Route112_Text_RouteSignLavaridge, MSGBOX_SIGN
	end

Route112_EventScript_Hiker::
	goto_if_set FLAG_ROUTE112_SHORTCUT_OPEN, Route112_EventScript_HikerShortcutOpen
	msgbox Route112_Text_NotEasyToGetBackToLavaridge, MSGBOX_NPC
	end

Route112_EventScript_HikerShortcutOpen::
	msgbox Route112_Text_ShortcutToLavaridge, MSGBOX_NPC
	end

Route112_EventScript_Brice::
	trainerbattle_single TRAINER_BRICE, Route112_Text_BriceIntro, Route112_Text_BriceDefeat
	msgbox Route112_Text_BricePostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Trent::
	trainerbattle_single TRAINER_TRENT_1, Route112_Text_TrentIntro, Route112_Text_TrentDefeat, Route112_EventScript_RegisterTrent
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route112_EventScript_RematchTrent
	msgbox Route112_Text_TrentPostBattle, MSGBOX_DEFAULT
	release
	end

Route112_EventScript_RegisterTrent::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route112_Text_TrentRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_TRENT_1
	release
	end

Route112_EventScript_RematchTrent::
	trainerbattle_rematch TRAINER_TRENT_1, Route112_Text_TrentRematchIntro, Route112_Text_TrentRematchDefeat
	msgbox Route112_Text_TrentRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Larry::
	trainerbattle_single TRAINER_LARRY, Route112_Text_LarryIntro, Route112_Text_LarryDefeat
	msgbox Route112_Text_LarryPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Carol::
	trainerbattle_single TRAINER_CAROL, Route112_Text_CarolIntro, Route112_Text_CarolDefeat
	msgbox Route112_Text_CarolPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Bryant::
	trainerbattle_single TRAINER_BRYANT, Route112_Text_BryantIntro, Route112_Text_BryantDefeat
	msgbox Route112_Text_BryantPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Shayla::
	trainerbattle_single TRAINER_SHAYLA, Route112_Text_ShaylaIntro, Route112_Text_ShaylaDefeat
	msgbox Route112_Text_ShaylaPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_Text_LeaderGoingToAwakenThing:
	.string "Hey, man, is our leader really going\n"
	.string "to awaken that thing?$"

Route112_Text_YeahWeNeedMeteorite:
	.string "Sounds like it, yeah. But I heard\n"
	.string "we need a METEORITE to do it.$"

Route112_Text_OhThatsWhyCrewWentToFallarbor:
	.string "Oh, I get it now. That's why the rest\n"
	.string "of the crew went out to FALLARBOR.$"

Route112_Text_CantLetAnyonePassUntilTheyreBack:
	.string "You got it. And until they come back,\n"
	.string "we're not to let anyone pass, right.$"

Route112_Text_NotEasyToGetBackToLavaridge:
	.string "Eh, I'd like to get to MAUVILLE, but if\n"
	.string "I went down these ledges, it'd be no\l"
	.string "easy matter to get back to LAVARIDGE.$"

Route112_Text_ShortcutToLavaridge:
	.string "Hey! Someone opened a shortcut!\n"
	.string "Now I can get to MAUVILLE and\l"
	.string "return to LAVARIDGE easily!$"

Route112_Text_MtChimneyCableCarSign:
	.string "MT. CHIMNEY CABLE CAR\n"
	.string "“A short walk {UP_ARROW} way!”$"

Route112_Text_MtChimneySign:
	.string "MT. CHIMNEY\p"
	.string "“For LAVARIDGE TOWN or the summit,\n"
	.string "please take the CABLE CAR.”$"

Route112_Text_RouteSignLavaridge:
	.string "ROUTE 112\n"
	.string "{LEFT_ARROW} LAVARIDGE TOWN$"

@ The rescued Hiker appears only after the Route 111 East rescue.
Route112_OnLoad:
    call Route112_EventScript_UpdateRescuedHiker
    call_if_set FLAG_ROUTE112_SHORTCUT_OPEN, Route112_EventScript_ApplyShortcutTiles
    end

Route112_EventScript_UpdateRescuedHiker::
    goto_if_ge VAR_ROUTE111_EAST_RESCUE_STATE, 2, Route112_EventScript_ShowRescuedHiker
    setflag FLAG_HIDE_ROUTE112_RESCUED_HIKER
    return

Route112_EventScript_ShowRescuedHiker::
    clearflag FLAG_HIDE_ROUTE112_RESCUED_HIKER
    return

Route112_EventScript_RescuedHiker::
    lock
    faceplayer
    goto_if_set FLAG_ROUTE112_SHORTCUT_OPEN, Route112_EventScript_RescuedHikerAfter
    msgbox Route112_Text_RescuedHikerThanks, MSGBOX_DEFAULT
    closemessage
    fadescreenswapbuffers FADE_TO_BLACK
    setflag FLAG_ROUTE112_SHORTCUT_OPEN
    call Route112_EventScript_ApplyShortcutTiles
    special DrawWholeMapView
    fadescreenswapbuffers FADE_FROM_BLACK
    release
    end

Route112_EventScript_RescuedHikerAfter::
    msgbox Route112_Text_RescuedHikerAfter, MSGBOX_DEFAULT
    release
    end

@ Permanent terrain changes, reapplied on each map load.
Route112_EventScript_ApplyShortcutTiles::
    setmetatile 17, 46, 0x2FA, TRUE
    setmetatile 13, 47, 0x2FA, TRUE
    setmetatile 15, 47, 0x2FA, TRUE
    setmetatile 17, 47, 0x001, FALSE
    setmetatile 13, 48, 0x001, FALSE
    setmetatile 15, 48, 0x001, FALSE
    setmetatile 17, 48, 0x001, FALSE
    setmetatile 10, 49, 0x2FA, TRUE
    setmetatile 13, 49, 0x118, FALSE
    setmetatile 14, 49, 0x11A, FALSE
    setmetatile 15, 49, 0x001, FALSE
    setmetatile 16, 49, 0x118, FALSE
    setmetatile 17, 49, 0x11A, FALSE
    setmetatile 10, 50, 0x001, FALSE
    setmetatile 11, 50, 0x118, FALSE
    setmetatile 12, 50, 0x119, FALSE
    setmetatile 13, 50, 0x121, FALSE
    setmetatile 14, 50, 0x12A, FALSE
    setmetatile 15, 50, 0x001, FALSE
    setmetatile 16, 50, 0x128, FALSE
    setmetatile 17, 50, 0x121, FALSE
    setmetatile 18, 50, 0x11A, FALSE
    setmetatile 8, 51, 0x118, FALSE
    setmetatile 9, 51, 0x11A, FALSE
    setmetatile 10, 51, 0x001, FALSE
    setmetatile 11, 51, 0x128, FALSE
    setmetatile 12, 51, 0x129, FALSE
    setmetatile 13, 51, 0x12A, FALSE
    setmetatile 15, 51, 0x001, FALSE
    setmetatile 17, 51, 0x128, FALSE
    setmetatile 18, 51, 0x12A, FALSE
    setmetatile 8, 52, 0x128, FALSE
    setmetatile 9, 52, 0x12A, FALSE
    setmetatile 10, 52, 0x00E, FALSE
    setmetatile 13, 52, 0x00E, FALSE
    setmetatile 15, 52, 0x00E, FALSE
    setmetatile 17, 52, 0x001, FALSE
    setmetatile 17, 53, 0x00E, FALSE
    return

Route112_Text_RescuedHikerThanks:
    .string "Hey! It's you! Thanks again for\n"
    .string "saving me in the desert!\p"
    .string "Let me open a shortcut to\n"
    .string "LAVARIDGE TOWN for you!$"

Route112_Text_RescuedHikerAfter:
    .string "The shortcut is ready!\n"
    .string "Thanks again for your help!$"
