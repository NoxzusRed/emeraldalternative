#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_OMEN) == EFFECT_SPEED_CRIT_UP);
}

SINGLE_BATTLE_TEST("Omen raises Speed and critical-hit ratio by one stage without raising Attack")
{
    GIVEN {
        WITH_CONFIG(GEN_CONFIG_CRIT_CHANCE, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_OMEN, player);
        MESSAGE("Wobbuffet's critical-hit ratio rose!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_PLAYER_LEFT], 1);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_OPPONENT_LEFT], 0);
    }
}

DOUBLE_BATTLE_TEST("Omen affects only its user in doubles")
{
    GIVEN {
        WITH_CONFIG(GEN_CONFIG_CRIT_CHANCE, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_OMEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_OMEN, playerLeft);
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(playerLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponentLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponentRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_PLAYER_LEFT], 1);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_PLAYER_RIGHT], 0);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_OPPONENT_LEFT], 0);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_OPPONENT_RIGHT], 0);
    }
}

SINGLE_BATTLE_TEST("Omen raises the critical-hit chance of a normal attack to one eighth")
{
    PASSES_RANDOMLY(1, 8, RNG_CRITICAL_HIT);
    GIVEN {
        WITH_CONFIG(GEN_CONFIG_CRIT_CHANCE, GEN_9);
        ASSUME(GetMoveCriticalHitStage(MOVE_SCRATCH) == 0);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMEN); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        MESSAGE("A critical hit!");
    }
}

SINGLE_BATTLE_TEST("Omen's boosts stack and Speed still rises after critical hits reach their cap")
{
    GIVEN {
        WITH_CONFIG(GEN_CONFIG_CRIT_CHANCE, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMEN); }
        TURN { MOVE(player, MOVE_OMEN); }
        TURN { MOVE(player, MOVE_OMEN); }
        TURN { MOVE(player, MOVE_OMEN); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 4);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_PLAYER_LEFT], 3);
    }
}

SINGLE_BATTLE_TEST("Omen raises critical-hit ratio even at maximum Speed")
{
    GIVEN {
        WITH_CONFIG(GEN_CONFIG_CRIT_CHANCE, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AGILITY); }
        TURN { MOVE(player, MOVE_AGILITY); }
        TURN { MOVE(player, MOVE_AGILITY); }
        TURN { MOVE(player, MOVE_OMEN); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], MAX_STAT_STAGE);
        EXPECT_EQ(gBattleStruct->bonusCritStages[B_POSITION_PLAYER_LEFT], 1);
    }
}
