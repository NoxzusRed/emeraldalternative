BattleFrontier_OutsideNorth_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_OutsideNorth_OnTransition
	.byte 0

BattleFrontier_OutsideNorth_OnTransition:
	@ Recalculate visibility on every entry, including existing saves.
	setflag FLAG_TEMP_1E
	call_if_set FLAG_PWT_CYNTHIA_SCENE_DONE, BattleFrontier_OutsideNorth_ShowCynthia
	end

BattleFrontier_OutsideNorth_ShowCynthia:
	clearflag FLAG_TEMP_1E
	return

BattleFrontier_OutsideNorth_EventScript_BlueRedTalk::
	lockall
	msgbox BattleFrontier_OutsideNorth_Text_Blue, MSGBOX_DEFAULT
	msgbox BattleFrontier_OutsideNorth_Text_Red, MSGBOX_DEFAULT
	msgbox BattleFrontier_OutsideNorth_Text_BlueReply, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_OutsideNorth_EventScript_LanceIrisTalk::
	lockall
	msgbox BattleFrontier_OutsideNorth_Text_Iris, MSGBOX_DEFAULT
	msgbox BattleFrontier_OutsideNorth_Text_Lance, MSGBOX_DEFAULT
	msgbox BattleFrontier_OutsideNorth_Text_IrisReply, MSGBOX_DEFAULT
	releaseall
	end

BattleFrontier_OutsideNorth_EventScript_Diantha::
	msgbox BattleFrontier_OutsideNorth_Text_Diantha, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Gardevoir::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GARDEVOIR, CRY_MODE_NORMAL
	msgbox BattleFrontier_OutsideNorth_Text_Gardevoir, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BattleFrontier_OutsideNorth_EventScript_Pikachu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox BattleFrontier_OutsideNorth_Text_Pikachu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BattleFrontier_OutsideNorth_EventScript_Alder::
	msgbox BattleFrontier_OutsideNorth_Text_Alder, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Triathlete::
	msgbox BattleFrontier_OutsideNorth_Text_Triathlete, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_Text_Blue:
	.string "Blue: Hey, Red! Pretty impressive\n"
	.string "turnout, huh? Champions from all over\l"
	.string "the world!\p"
	.string "But I don't care how many titles \n"
	.string "they've won. They're all going down!\p"
	.string "You'd better make it to the finals, too.\n"
	.string "I've still got a score to settle with\l"
	.string "you!$"

BattleFrontier_OutsideNorth_Text_Red:
	.string "Red: ... ... ...$"

BattleFrontier_OutsideNorth_Text_BlueReply:
	.string "Blue: Hah! Same as always. Just don't go\n"
	.string "losing before I get to beat you!$"

BattleFrontier_OutsideNorth_Text_Iris:
	.string "Iris: I can't wait! I want to see how\n"
	.string "strong everyone is!\p"
	.string "Right, Lance? Let's show them what our\n"
	.string "dragons can do!$"

BattleFrontier_OutsideNorth_Text_Lance:
	.string "Lance: A title isn't enough to win a\n"
	.string "battle, Iris.\p"
	.string "A true Champion never stops learning\n"
	.string "from others.$"

BattleFrontier_OutsideNorth_Text_IrisReply:
	.string "Iris: Then let's see what we can learn!\n"
	.string "This is going to be fun!$"

BattleFrontier_OutsideNorth_Text_Diantha:
	.string "A battle is rather like a film. No two\n"
	.string "performances are alike.\p"
	.string "Gardevoir and I have shared so many\n"
	.string "wonderful moments together.\p"
	.string "I'm looking forward to the next one,\n"
	.string "here at the tournament.$"

BattleFrontier_OutsideNorth_Text_Gardevoir:
	.string "Garde!$"

BattleFrontier_OutsideNorth_Text_Pikachu:
	.string "Pika-pika!$"

BattleFrontier_OutsideNorth_Text_Alder:
	.string "Ha ha! Look at all these young trainers\n"
	.string "eager to prove themselves.\p"
	.string "Winning is a wonderful feeling, but it's\n"
	.string "not everything.\p"
	.string "Cherish your time with your Pokémon,\n"
	.string "wherever you may go.$"

BattleFrontier_OutsideNorth_Text_Triathlete:
	.string "I've trained for races all over Hoenn,\n"
	.string "but look at this place!\p"
	.string "Champions from every region, gathered\n"
	.string "in one spot!\p"
	.string "Now that's a finish line worth running\n"
	.string "toward!$"

BattleFrontier_OutsideNorth_EventScript_Woman5::
	msgbox BattleFrontier_OutsideNorth_Text_Woman5, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Man1::
	msgbox BattleFrontier_OutsideNorth_Text_Man1, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_SchoolKid::
	msgbox BattleFrontier_OutsideNorth_Text_SchoolKid, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_AromaLady::
	msgbox BattleFrontier_OutsideNorth_Text_AromaLady, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Lady::
	msgbox BattleFrontier_OutsideNorth_Text_Lady, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Pokemaniac::
	msgbox BattleFrontier_OutsideNorth_Text_Pokemaniac, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_PokefanF::
	msgbox BattleFrontier_OutsideNorth_Text_PokefanF, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Grovyle::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GROVYLE, CRY_MODE_NORMAL
	msgbox BattleFrontier_OutsideNorth_Text_Grovyle, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BattleFrontier_OutsideNorth_Text_Woman5:
	.string "I came here just to watch the\n"
	.string "tournament.\p"
	.string "Seeing Champions from so many regions\n"
	.string "in one place is amazing!$"

BattleFrontier_OutsideNorth_Text_Man1:
	.string "See how the Champions battle? Every\n"
	.string "move has a purpose.\p"
	.string "You can learn a lot just by watching a\n"
	.string "good match.$"

BattleFrontier_OutsideNorth_Text_SchoolKid:
	.string "I'm taking notes on every battle! My\n"
	.string "teacher will be so impressed!\p"
	.string "Someday, I'll be a Champion too!$"

BattleFrontier_OutsideNorth_Text_AromaLady:
	.string "The flowers here smell wonderful. Even\n"
	.string "my Pokemon seem relaxed.\p"
	.string "A little peace before a big battle can\n"
	.string "do wonders, you know.$"

BattleFrontier_OutsideNorth_Text_Lady:
	.string "Diantha is so elegant, isn't she? Even\n"
	.string "when she's battling!\p"
	.string "I'd love to see her Gardevoir in action\n"
	.string "at the tournament.$"

BattleFrontier_OutsideNorth_Text_Pokemaniac:
	.string "Oh! That was Red's Pikachu!\n"
	.string "And Diantha's Gardevoir!\p"
	.string "So many rare sights in one place!\n"
	.string "I don't know where to look next!$"

BattleFrontier_OutsideNorth_Text_PokefanF:
	.string "My Grovyle gets so excited when it sees\n"
	.string "other strong Pokemon.$"

BattleFrontier_OutsideNorth_Text_Grovyle:
	.string "Groo-vyle!$"

BattleFrontier_OutsideNorth_EventScript_Cynthia::
	msgbox BattleFrontier_OutsideNorth_Text_Cynthia, MSGBOX_NPC
	end

BattleFrontier_OutsideNorth_EventScript_Garchomp::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GARCHOMP, CRY_MODE_NORMAL
	msgbox BattleFrontier_OutsideNorth_Text_Garchomp, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BattleFrontier_OutsideNorth_Text_Cynthia:
	.string "Garchomp and I have been through quite\n"
	.string "a lot together.\p"
	.string "Even now, there is always more for us to\n"
	.string "discover.\p"
	.string "If we meet in the tournament, I hope\n"
	.string "you'll give it your all.\p"
	.string "We'll certainly do the same.$"

BattleFrontier_OutsideNorth_Text_Garchomp:
	.string "Gaaar!$"
