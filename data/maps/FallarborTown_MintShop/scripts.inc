FallarborTown_MintShop_MapScripts::
	.byte 0

FallarborTown_MintShop_EventScript_MintGirl::
	msgbox FallarborTown_MintShop_Text_SuspiciousMint, MSGBOX_NPC
	end

FallarborTown_MintShop_EventScript_Granddaughter::
	msgbox FallarborTown_MintShop_Text_Grandma, MSGBOX_NPC
	end
FallarborTown_MintShop_EventScript_MintClerk::
	message gText_PlayerWhatCanIDoForYou
	waitmessage
	pokemart FallarborTown_MintShop_Pokemart_Mints
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
FallarborTown_MintShop_Pokemart_Mints:
	.2byte ITEM_LONELY_MINT
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_NAUGHTY_MINT
	.2byte ITEM_BRAVE_MINT
	.2byte ITEM_BOLD_MINT
	.2byte ITEM_IMPISH_MINT
	.2byte ITEM_LAX_MINT
	.2byte ITEM_RELAXED_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_MILD_MINT
	.2byte ITEM_RASH_MINT
	.2byte ITEM_QUIET_MINT
	.2byte ITEM_CALM_MINT
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_CAREFUL_MINT
	.2byte ITEM_SASSY_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_HASTY_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_NAIVE_MINT
	.2byte ITEM_SERIOUS_MINT
	pokemartlistend

FallarborTown_MintShop_Text_SuspiciousMint:
	.string "I know it looks suspicious in here, but\n"
	.string "it's really just mint.$"

FallarborTown_MintShop_Text_Grandma:
	.string "I grew up in Mauville but it was getting\n"
	.string "too crowded.\p"
	.string "So I decided to move to Fallarbor with\n"
	.string "my sister and work with grandma.$"

FallarborTown_MintShop_EventScript_AromaLady::
    lock
    faceplayer
    goto_if_set FLAG_RECEIVED_FALLARBOR_AROMA_LADY_SHINY_STONE, FallarborTown_MintShop_AromaLadyCompleted
    msgbox FallarborTown_MintShop_Text_AromaLadyRequest, MSGBOX_YESNO
    goto_if_ne VAR_RESULT, YES, FallarborTown_MintShop_AromaLadyDecline
    closemessage
    special ChoosePartyMon
    waitstate
    goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, FallarborTown_MintShop_AromaLadyDecline
    specialvar VAR_RESULT, ScriptGetPartyMonSpecies
    goto_if_eq VAR_RESULT, SPECIES_ROSELIA, FallarborTown_MintShop_AromaLadyRoselia
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_RED, FallarborTown_MintShop_AromaLadyFloette
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_YELLOW, FallarborTown_MintShop_AromaLadyFloette
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_ORANGE, FallarborTown_MintShop_AromaLadyFloette
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_BLUE, FallarborTown_MintShop_AromaLadyFloette
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_WHITE, FallarborTown_MintShop_AromaLadyFloette
    goto_if_eq VAR_RESULT, SPECIES_FLOETTE_ETERNAL, FallarborTown_MintShop_AromaLadyFloette
    msgbox FallarborTown_MintShop_Text_AromaLadyWrongMon, MSGBOX_DEFAULT
    release
    end

FallarborTown_MintShop_AromaLadyRoselia:
    bufferspeciesname STR_VAR_1, SPECIES_ROSELIA
    goto FallarborTown_MintShop_AromaLadyReward

FallarborTown_MintShop_AromaLadyFloette:
    bufferspeciesname STR_VAR_1, SPECIES_FLOETTE
    goto FallarborTown_MintShop_AromaLadyReward

FallarborTown_MintShop_AromaLadyReward:
    msgbox FallarborTown_MintShop_Text_AromaLadyThanks, MSGBOX_DEFAULT
    giveitem ITEM_SHINY_STONE
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_RECEIVED_FALLARBOR_AROMA_LADY_SHINY_STONE
    msgbox FallarborTown_MintShop_Text_AromaLadyGift, MSGBOX_DEFAULT
    release
    end

FallarborTown_MintShop_AromaLadyDecline:
    msgbox FallarborTown_MintShop_Text_AromaLadyComeBack, MSGBOX_DEFAULT
    release
    end

FallarborTown_MintShop_AromaLadyCompleted:
    msgbox FallarborTown_MintShop_Text_AromaLadyAfter, MSGBOX_DEFAULT
    release
    end

FallarborTown_MintShop_Text_AromaLadyRequest:
    .string "The volcanic ash around FALLARBOR\n"
    .string "makes it hard for flowers to grow.\p"
    .string "Flower POKéMON like FLOETTE and\n"
    .string "ROSELIA don't grow around here.\p"
    .string "I've always wanted to meet one\n"
    .string "and smell its lovely flowers!\p"
    .string "Would you show me a FLOETTE\n"
    .string "or a ROSELIA?$"

FallarborTown_MintShop_Text_AromaLadyWrongMon:
    .string "What a lovely POKéMON!\p"
    .string "But I'd love to see a FLOETTE\n"
    .string "or a ROSELIA.$"

FallarborTown_MintShop_Text_AromaLadyComeBack:
    .string "I hope you'll bring one to see me\n"
    .string "someday!$"

FallarborTown_MintShop_Text_AromaLadyThanks:
    .string "Oh, a {STR_VAR_1}!\n"
    .string "What beautiful flowers!\p"
    .string "And such a wonderful fragrance!\p"
    .string "Thank you for bringing it here.\n"
    .string "Please accept this as my thanks.$"

FallarborTown_MintShop_Text_AromaLadyGift:
    .string "A SHINY STONE can help certain\n"
    .string "flower POKéMON bloom even more\l"
    .string "beautifully!$"

FallarborTown_MintShop_Text_AromaLadyAfter:
    .string "I'll never forget those lovely\n"
    .string "flowers and their fragrance.\p"
    .string "Thank you for showing me a\n"
    .string "little of the world beyond here!$"
