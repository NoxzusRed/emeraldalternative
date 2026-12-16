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

#if B_EXP_CAP_TYPE == EXP_CAP_NONE

WILD_BATTLE_TEST("Team Exp Share applies its rates to each Pokemon's full individual EXP", u32 leadExp, u32 reserveExp)
{
    u32 mode = 0;

    PARAMETRIZE { mode = 0; } // Full solo EXP, level 20
    PARAMETRIZE { mode = 1; } // Full solo EXP, level 10
    PARAMETRIZE { mode = 2; } // Team EXP, no held items
    PARAMETRIZE { mode = 3; } // Reserve Exp. Share
    PARAMETRIZE { mode = 4; } // Reserve Exp. Share and lead Lucky Egg
    PARAMETRIZE { mode = 5; } // Solo Exp. Share has no effect

    GIVEN {
        gSaveBlock2Ptr->optionsExpShareOff = mode < 2;
        PLAYER(SPECIES_WOBBUFFET) {
            Level(mode == 1 ? 10 : 20);
            Item(mode == 4 ? ITEM_LUCKY_EGG : mode == 5 ? ITEM_EXP_SHARE : ITEM_NONE);
        }
        if (mode >= 2 && mode != 5)
            PLAYER(SPECIES_WOBBUFFET) { Level(10); Item(mode == 3 || mode == 4 ? ITEM_EXP_SHARE : ITEM_NONE); }
        OPPONENT(SPECIES_CATERPIE) { Level(20); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 growthRate = gSpeciesInfo[SPECIES_WOBBUFFET].growthRate;
        results[i].leadExp = GetMonData(&gPlayerParty[0], MON_DATA_EXP) - gExperienceTables[growthRate][mode == 1 ? 10 : 20];
        if (mode >= 2 && mode != 5)
            results[i].reserveExp = GetMonData(&gPlayerParty[1], MON_DATA_EXP) - gExperienceTables[growthRate][10];
    } FINALLY {
        if (B_SCALED_EXP >= GEN_5 && B_SCALED_EXP != GEN_6)
            EXPECT_GT(results[1].leadExp, results[0].leadExp);

        EXPECT_EQ(results[2].leadExp, max(1u, results[0].leadExp * 50 / 100));
        EXPECT_EQ(results[2].reserveExp, max(1u, results[1].leadExp * 50 / 100));
        EXPECT_EQ(results[3].leadExp, max(1u, results[0].leadExp * 25 / 100));
        EXPECT_EQ(results[3].reserveExp, results[1].leadExp);
        EXPECT_EQ(results[4].leadExp, max(1u, results[0].leadExp * 35 / 100));
        EXPECT_EQ(results[4].reserveExp, max(1u, results[1].leadExp * 120 / 100));
        EXPECT_EQ(results[5].leadExp, results[2].leadExp);
    }
}

WILD_BATTLE_TEST("Team Exp Share only announces active Pokemon and Exp Share holders")
{
    u32 mode = 0;
    PARAMETRIZE { mode = 0; } // Active lead only
    PARAMETRIZE { mode = 1; } // Active lead and reserve holder
    PARAMETRIZE { mode = 2; } // Switched-out lead without a held item is silent
    PARAMETRIZE { mode = 3; } // Switched-out lead with Exp. Share is announced

    GIVEN {
        ASSUME(B_SCALED_EXP >= GEN_5 && B_SCALED_EXP != GEN_6);
        ASSUME(gSpeciesInfo[SPECIES_CATERPIE].expYield == 39 || gSpeciesInfo[SPECIES_CATERPIE].expYield == 53);
        gSaveBlock2Ptr->optionsExpShareOff = FALSE;
        memset(gSaveBlock2Ptr->playerTrainerId, 0, sizeof(gSaveBlock2Ptr->playerTrainerId));
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(mode == 3 ? ITEM_EXP_SHARE : ITEM_NONE); }
        PLAYER(SPECIES_PIKACHU) { Level(20); Item(mode == 1 ? ITEM_EXP_SHARE : ITEM_NONE); }
        PLAYER(SPECIES_GEODUDE) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(20); HP(1); }
    } WHEN {
        if (mode >= 2)
            TURN { SWITCH(player, 1); MOVE(opponent, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        if (gSpeciesInfo[SPECIES_CATERPIE].expYield == 39)
        {
            NOT MESSAGE("Your team gained 78 Exp. Points!");
            NOT MESSAGE("Your team gained 39 Exp. Points!");
            if (mode == 0)
            {
                MESSAGE("Wobbuffet gained 78 Exp. Points!");
                NOT MESSAGE("Pikachu gained 78 Exp. Points!");
                NOT MESSAGE("Geodude gained 78 Exp. Points!");
            }
            else if (mode == 1)
            {
                MESSAGE("Wobbuffet gained 39 Exp. Points!");
                MESSAGE("Pikachu gained 157 Exp. Points!");
                NOT MESSAGE("Geodude gained 39 Exp. Points!");
            }
            else if (mode == 2)
            {
                NOT MESSAGE("Wobbuffet gained 78 Exp. Points!");
                MESSAGE("Pikachu gained 78 Exp. Points!");
                NOT MESSAGE("Geodude gained 78 Exp. Points!");
            }
            else
            {
                MESSAGE("Pikachu gained 39 Exp. Points!");
                MESSAGE("Wobbuffet gained 157 Exp. Points!");
                NOT MESSAGE("Geodude gained 39 Exp. Points!");
            }
        }
        else
        {
            NOT MESSAGE("Your team gained 106 Exp. Points!");
            NOT MESSAGE("Your team gained 53 Exp. Points!");
            if (mode == 0)
            {
                MESSAGE("Wobbuffet gained 106 Exp. Points!");
                NOT MESSAGE("Pikachu gained 106 Exp. Points!");
                NOT MESSAGE("Geodude gained 106 Exp. Points!");
            }
            else if (mode == 1)
            {
                MESSAGE("Wobbuffet gained 53 Exp. Points!");
                MESSAGE("Pikachu gained 213 Exp. Points!");
                NOT MESSAGE("Geodude gained 53 Exp. Points!");
            }
            else if (mode == 2)
            {
                NOT MESSAGE("Wobbuffet gained 106 Exp. Points!");
                MESSAGE("Pikachu gained 106 Exp. Points!");
                NOT MESSAGE("Geodude gained 106 Exp. Points!");
            }
            else
            {
                MESSAGE("Pikachu gained 53 Exp. Points!");
                MESSAGE("Wobbuffet gained 213 Exp. Points!");
                NOT MESSAGE("Geodude gained 53 Exp. Points!");
            }
        }
    }
}

#endif
