#include "global.h"
#include "test/battle.h"
#include "config/caps.h"
#include "pokemon.h"

#if B_EXP_CATCH >= GEN_6

WILD_BATTLE_TEST("Pokemon gain exp after catching a Pokemon")
{
    u8 level = 0;

    PARAMETRIZE { level = 50; }
    PARAMETRIZE { level = MAX_LEVEL; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { HP(1); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_ULTRA_BALL); }
    } SCENE {
        MESSAGE("You used Ultra Ball!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
        if (level != MAX_LEVEL) {
            EXPERIENCE_BAR(player);
        }
    }
}

#endif // B_EXP_CATCH

WILD_BATTLE_TEST("Higher leveled Pokemon give more exp", s32 exp)
{
    u8 level = 0;

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
    }
}

WILD_BATTLE_TEST("Lucky Egg boosts gained exp points by 50%", s32 exp)
{
    u32 item = 0;

    PARAMETRIZE { item = ITEM_LUCKY_EGG; }
    PARAMETRIZE { item = ITEM_NONE; }

    GIVEN {
        gSaveBlock2Ptr->optionsExpShareOff = TRUE;
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].exp, Q_4_12(1.5), results[0].exp);
    }
}

#if (B_SCALED_EXP == GEN_5 || B_SCALED_EXP >= GEN_7)

WILD_BATTLE_TEST("Exp is scaled to player and opponent's levels", s32 exp)
{
    u8 level = 0;

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { Level(5); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[0].exp, results[1].exp);
    }
}

#endif

WILD_BATTLE_TEST("Large exp gains are supported", s32 exp) // #1455
{
    u8 level = 0;

    PARAMETRIZE { level = 10; }
    PARAMETRIZE { level = 50; }
    PARAMETRIZE { level = MAX_LEVEL; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(1); Item(ITEM_LUCKY_EGG); OTName("Test"); } // OT Name is different so it gets more exp as a traded mon
        OPPONENT(SPECIES_BLISSEY) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Blissey fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } THEN {
        EXPECT(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL) > 1);
        EXPECT(GetMonData(&gPlayerParty[0], MON_DATA_EXP) > 1);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
        EXPECT_GT(results[2].exp, results[1].exp);
    }
}

#if I_EXP_SHARE_ITEM < GEN_6

WILD_BATTLE_TEST("Exp Share(held) gives Experience to mons which did not participate in battle")
{
    u32 item = 0;

    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_EXP_SHARE; }

    GIVEN {
        gSaveBlock2Ptr->optionsExpShareOff = TRUE;
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Level(40); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        // This message should appear only for gen6> exp share.
        NOT MESSAGE("The rest of your team gained EXP. Points thanks to the Exp. Share!");
    } THEN {
        if (item == ITEM_EXP_SHARE)
            EXPECT_GT(GetMonData(&gPlayerParty[1], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40]);
        else
            EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40]);
    }
}

#endif // I_EXP_SHARE_ITEM

#if B_SCALED_EXP < GEN_5 && B_EXP_CAP_TYPE == EXP_CAP_NONE

WILD_BATTLE_TEST("Team Exp Share distributes experience and stacks Lucky Eggs")
{
    u32 shares = 0;
    u32 eggs = 0;

    PARAMETRIZE { shares = 0; eggs = 0; }
    PARAMETRIZE { shares = 1; eggs = 0; }
    PARAMETRIZE { shares = 0; eggs = 1; }
    PARAMETRIZE { shares = 0; eggs = 2; }
    PARAMETRIZE { shares = 1; eggs = 2; }
    PARAMETRIZE { shares = 2; eggs = 4; }
    PARAMETRIZE { shares = 0; eggs = 6; }

    GIVEN {
        gSaveBlock2Ptr->optionsExpShareOff = FALSE;
        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            u32 item = ITEM_NONE;
            // First Exp. Share is on a benched Pokemon, second on the lead.
            if ((shares >= 1 && slot == 1) || (shares >= 2 && slot == 0))
                item = ITEM_EXP_SHARE;
            else if (slot >= PARTY_SIZE - eggs)
                item = ITEM_LUCKY_EGG;
            PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(item); }
        }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 10 / 7;
        u32 startingExp = gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][20];

        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            u32 item = GetMonData(&gPlayerParty[slot], MON_DATA_HELD_ITEM);
            u32 percent = item == ITEM_EXP_SHARE ? 100 : (shares != 0 ? 20 : 55);
            u32 expected = max(1u, baseExp * (percent + 20 * eggs) / 100);

            if (IsTradedMon(&gPlayerParty[slot]))
                expected = expected * 150 / 100;
            EXPECT_EQ(GetMonData(&gPlayerParty[slot], MON_DATA_EXP), startingExp + expected);
        }
    }
}

WILD_BATTLE_TEST("Team Exp Share announces active holders before the team and reserve holders after it")
{
    u32 heldSlots = 0;
    bool32 luckyEgg = FALSE;
    bool32 switchOut = FALSE;

    PARAMETRIZE { heldSlots = 0; luckyEgg = FALSE; switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 1; luckyEgg = FALSE; switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 2; luckyEgg = FALSE; switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 2; luckyEgg = TRUE;  switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 3; luckyEgg = FALSE; switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 6; luckyEgg = FALSE; switchOut = FALSE; }
    PARAMETRIZE { heldSlots = 1; luckyEgg = FALSE; switchOut = TRUE; }

    GIVEN {
        gSaveBlock2Ptr->optionsExpShareOff = FALSE;
        memset(gSaveBlock2Ptr->playerTrainerId, 0, sizeof(gSaveBlock2Ptr->playerTrainerId));
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item((heldSlots & 1) ? ITEM_EXP_SHARE : (luckyEgg ? ITEM_LUCKY_EGG : ITEM_NONE)); }
        PLAYER(SPECIES_WYNAUT) { Level(20); Item((heldSlots & 2) ? ITEM_EXP_SHARE : ITEM_NONE); }
        PLAYER(SPECIES_PIKACHU) { Level(20); Item((heldSlots & 4) ? ITEM_EXP_SHARE : ITEM_NONE); }
        OPPONENT(SPECIES_CATERPIE) { Level(7); HP(1); }
    } WHEN {
        if (switchOut)
            TURN { SWITCH(player, 1); MOVE(opponent, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        if (gSpeciesInfo[SPECIES_CATERPIE].expYield == 39)
        {
            if (heldSlots == 0)
            {
                MESSAGE("Your team gained 21 Exp. Points!");
                NOT MESSAGE("Your team gained 21 Exp. Points!");
            }
            else if (luckyEgg)
            {
                NOT MESSAGE("Wynaut gained 46 Exp. Points!");
                MESSAGE("Your team gained 15 Exp. Points!");
                MESSAGE("Wynaut gained 46 Exp. Points!");
            }
            else
            {
                if ((heldSlots & 1) && !switchOut)
                {
                    NOT MESSAGE("Your team gained 7 Exp. Points!");
                    MESSAGE("Wobbuffet gained 39 Exp. Points!");
                }
                if (switchOut || (heldSlots & 6))
                {
                    NONE_OF {
                        if (switchOut)
                            MESSAGE("Wobbuffet gained 39 Exp. Points!");
                        if (heldSlots & 2)
                            MESSAGE("Wynaut gained 39 Exp. Points!");
                        if (heldSlots & 4)
                            MESSAGE("Pikachu gained 39 Exp. Points!");
                    }
                }
                MESSAGE("Your team gained 7 Exp. Points!");
                if (switchOut)
                    MESSAGE("Wobbuffet gained 39 Exp. Points!");
                if (heldSlots & 2)
                    MESSAGE("Wynaut gained 39 Exp. Points!");
                if (heldSlots & 4)
                    MESSAGE("Pikachu gained 39 Exp. Points!");
                NOT MESSAGE("Your team gained 7 Exp. Points!");
            }
        }
        else
        {
            if (heldSlots == 0)
                MESSAGE("Your team gained 29 Exp. Points!");
            else if (luckyEgg)
            {
                MESSAGE("Your team gained 21 Exp. Points!");
                MESSAGE("Wynaut gained 63 Exp. Points!");
            }
            else
            {
                if ((heldSlots & 1) && !switchOut)
                    MESSAGE("Wobbuffet gained 53 Exp. Points!");
                MESSAGE("Your team gained 10 Exp. Points!");
                if (switchOut)
                    MESSAGE("Wobbuffet gained 53 Exp. Points!");
                if (heldSlots & 2)
                    MESSAGE("Wynaut gained 53 Exp. Points!");
                if (heldSlots & 4)
                    MESSAGE("Pikachu gained 53 Exp. Points!");
            }
        }
    }
}

#endif
