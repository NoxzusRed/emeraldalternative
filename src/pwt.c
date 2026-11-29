#include "global.h"
#include "pwt.h"
#include "battle.h"
#include "battle_tower.h"
#include "event_data.h"
#include "fieldmap.h"
#include "overworld.h"
#include "save.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "tv.h"
#include "constants/battle_frontier.h"
#include "constants/event_objects.h"
#include "constants/frontier_util.h"
#include "constants/game_stat.h"
#include "constants/songs.h"
#include "random.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/species.h"

#include "data/battle_frontier/pwt_trainer_mons.h"

// One entry per Champion, with three independent editable team variants.
// The tournament uses these teams without allocating ordinary trainer flags.
const struct PwtTrainerParty gPwtTrainerParties[PWT_TRAINERS_COUNT][PWT_VARIANTS_PER_TRAINER] =
{
    [PWT_TRAINER_BLUE] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamBlue1, .partySize = ARRAY_COUNT(sPwtTeamBlue1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamBlue2, .partySize = ARRAY_COUNT(sPwtTeamBlue2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamBlue3, .partySize = ARRAY_COUNT(sPwtTeamBlue3) },
    },
    [PWT_TRAINER_RED] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamRed1, .partySize = ARRAY_COUNT(sPwtTeamRed1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamRed2, .partySize = ARRAY_COUNT(sPwtTeamRed2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamRed3, .partySize = ARRAY_COUNT(sPwtTeamRed3) },
    },
    [PWT_TRAINER_LANCE] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamLance1, .partySize = ARRAY_COUNT(sPwtTeamLance1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamLance2, .partySize = ARRAY_COUNT(sPwtTeamLance2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamLance3, .partySize = ARRAY_COUNT(sPwtTeamLance3) },
    },
    [PWT_TRAINER_STEVEN] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamSteven1, .partySize = ARRAY_COUNT(sPwtTeamSteven1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamSteven2, .partySize = ARRAY_COUNT(sPwtTeamSteven2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamSteven3, .partySize = ARRAY_COUNT(sPwtTeamSteven3) },
    },
    [PWT_TRAINER_WALLACE] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamWallace1, .partySize = ARRAY_COUNT(sPwtTeamWallace1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamWallace2, .partySize = ARRAY_COUNT(sPwtTeamWallace2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamWallace3, .partySize = ARRAY_COUNT(sPwtTeamWallace3) },
    },
    [PWT_TRAINER_CYNTHIA] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamCynthia1, .partySize = ARRAY_COUNT(sPwtTeamCynthia1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamCynthia2, .partySize = ARRAY_COUNT(sPwtTeamCynthia2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamCynthia3, .partySize = ARRAY_COUNT(sPwtTeamCynthia3) },
    },
    [PWT_TRAINER_ALDER] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamAlder1, .partySize = ARRAY_COUNT(sPwtTeamAlder1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamAlder2, .partySize = ARRAY_COUNT(sPwtTeamAlder2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamAlder3, .partySize = ARRAY_COUNT(sPwtTeamAlder3) },
    },
    [PWT_TRAINER_IRIS] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamIris1, .partySize = ARRAY_COUNT(sPwtTeamIris1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamIris2, .partySize = ARRAY_COUNT(sPwtTeamIris2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamIris3, .partySize = ARRAY_COUNT(sPwtTeamIris3) },
    },
    [PWT_TRAINER_DIANTHA] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamDiantha1, .partySize = ARRAY_COUNT(sPwtTeamDiantha1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamDiantha2, .partySize = ARRAY_COUNT(sPwtTeamDiantha2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamDiantha3, .partySize = ARRAY_COUNT(sPwtTeamDiantha3) },
    },
    [PWT_TRAINER_LEON] =
    {
        [PWT_VARIANT_1] = { .mons = sPwtTeamLeon1, .partySize = ARRAY_COUNT(sPwtTeamLeon1) },
        [PWT_VARIANT_2] = { .mons = sPwtTeamLeon2, .partySize = ARRAY_COUNT(sPwtTeamLeon2) },
        [PWT_VARIANT_3] = { .mons = sPwtTeamLeon3, .partySize = ARRAY_COUNT(sPwtTeamLeon3) },
    },
};

// Select the opponents for an entire tournament in one call.
// Selecting distinct trainer IDs (rather than variant IDs) ensures that
// no Champion appears twice with another team during the same run.
void ChoosePwtOpponents(struct PwtOpponent opponents[PWT_BATTLES_PER_TOURNAMENT])
{
    u8 available[PWT_TRAINERS_COUNT];
    u8 i;

    for (i = 0; i < PWT_TRAINERS_COUNT; i++)
        available[i] = i;

    // First three steps of Fisher-Yates: sample 3 unique Champions.
    for (i = 0; i < PWT_BATTLES_PER_TOURNAMENT; i++)
    {
        u8 pick = i + (Random() % (PWT_TRAINERS_COUNT - i));
        u8 trainerId = available[pick];

        available[pick] = available[i];
        available[i] = trainerId;

        opponents[i].trainerId = trainerId;
        opponents[i].variantId = Random() % PWT_VARIANTS_PER_TRAINER;
    }
}

const struct PwtTrainerParty *GetPwtOpponentParty(const struct PwtOpponent *opponent)
{
    const struct PwtTrainerParty *party;

    if (opponent == NULL
     || opponent->trainerId >= PWT_TRAINERS_COUNT
     || opponent->variantId >= PWT_VARIANTS_PER_TRAINER)
        return NULL;

    party = &gPwtTrainerParties[opponent->trainerId][opponent->variantId];

    // Reject incomplete or oversized parties: each PWT team must have 4 mons.
    if (party->partySize != PWT_MAX_PARTY_SIZE)
        return NULL;

    return party;
}

// PWT-only state stays in RAM. The game is saved in the lobby before a run;
 // the player's actual party is never replaced in a saved game.
struct PwtChampion
{
    u16 gfx;
    u16 song;
    u8 pic;
    u8 name[TRAINER_NAME_LENGTH + 1];
    u8 intro[64];
    u8 win[64];
    u8 lose[64];
};

static const struct PwtChampion sPwtChampions[PWT_TRAINERS_COUNT] =
{
    [PWT_TRAINER_BLUE] = { OBJ_EVENT_GFX_BLUE, MUS_RG_VS_CHAMPION, TRAINER_PIC_BLUE, _("BLUE"), _("Don't blink! I'm going to win!"), _("Ha! Never stood a chance!"), _("Hmph! I'll get you next time!") },
    [PWT_TRAINER_RED] = { OBJ_EVENT_GFX_RED, MUS_VS_RED, TRAINER_PIC_RED, _("RED"), _("... ... ..."), _("... ... ..."), _("... ... ...") },
    [PWT_TRAINER_LANCE] = { OBJ_EVENT_GFX_LANCE, MUS_VS_RED, TRAINER_PIC_LANCE, _("LANCE"), _("Show me the strength of your team!"), _("Our training has paid off."), _("An excellent battle!") },
    [PWT_TRAINER_STEVEN] = { OBJ_EVENT_GFX_STEVEN, MUS_VS_CHAMPION, TRAINER_PIC_STEVEN, _("STEVEN"), _("Let's see how you've grown!"), _("A fine battle, wouldn't you say?"), _("What a brilliant performance!") },
    [PWT_TRAINER_WALLACE] = { OBJ_EVENT_GFX_WALLACE, MUS_VS_CHAMPION, TRAINER_PIC_CHAMPION_WALLACE, _("WALLACE"), _("Let us create a magnificent battle!"), _("Simply marvelous!"), _("Your brilliance has outshone mine!") },
    [PWT_TRAINER_CYNTHIA] = { OBJ_EVENT_GFX_CYNTHIA, MUS_VS_CYNTHIA, TRAINER_PIC_CYNTHIA, _("CYNTHIA"), _("Let's give this battle our all."), _("What a wonderful battle."), _("You've grown remarkably strong.") },
    [PWT_TRAINER_ALDER] = { OBJ_EVENT_GFX_ALDER, MUS_VS_ALDER, TRAINER_PIC_ALDER, _("ALDER"), _("Let's enjoy this battle together!"), _("Ha ha! What an exciting match!"), _("Well done! Cherish your Pokemon!") },
    [PWT_TRAINER_IRIS] = { OBJ_EVENT_GFX_IRIS, MUS_VS_IRIS, TRAINER_PIC_IRIS, _("IRIS"), _("Come on! Show me your strength!"), _("That was so much fun!"), _("Wow! You're really strong!") },
    [PWT_TRAINER_DIANTHA] = { OBJ_EVENT_GFX_DIANTHA, MUS_VS_FRONTIER_BRAIN, TRAINER_PIC_DIANTHA, _("DIANTHA"), _("Let's give them a fine performance."), _("A wonderful performance!"), _("That was simply beautiful.") },
    [PWT_TRAINER_LEON] = { OBJ_EVENT_GFX_LEON, MUS_VS_FRONTIER_BRAIN, TRAINER_PIC_LEON, _("LEON"), _("Let's have a champion time!"), _("That was a champion time!"), _("You've put on a great show!") },
};

struct PwtRun
{
    struct Pokemon originalParty[PARTY_SIZE];
    struct PwtOpponent opponents[PWT_BATTLES_PER_TOURNAMENT];
    u8 order[PWT_MAX_PARTY_SIZE];
    u16 previousFacility;
    u8 originalCount;
    u8 round;
    u8 mode;
    u8 result;
    bool8 selecting;
    bool8 registered;
    bool8 active;
    bool8 inRound;
    bool8 oldRecordDisabled;
};

static EWRAM_DATA struct PwtRun sPwt = {0};

bool8 PwtIsUnrestrictedSelection(void)
{
    return PWT_TEST_NO_RESTRICTIONS && sPwt.selecting;
}

static const struct PwtChampion *GetCurrentChampion(void)
{
    u8 round = sPwt.round;
    u8 trainerId;
    if (round >= PWT_BATTLES_PER_TOURNAMENT)
        round = PWT_BATTLES_PER_TOURNAMENT - 1;
    trainerId = sPwt.opponents[round].trainerId;
    if (trainerId >= PWT_TRAINERS_COUNT)
        trainerId = PWT_TRAINER_BLUE;
    return &sPwtChampions[trainerId];
}

u8 PwtGetTrainerPic(void)
{
    return GetCurrentChampion()->pic;
}

const u8 *PwtGetTrainerName(void)
{
    return GetCurrentChampion()->name;
}

u16 PwtGetBattleSong(void)
{
    return GetCurrentChampion()->song;
}

bool8 PwtIsDoubles(void)
{
    return sPwt.mode == FRONTIER_MODE_DOUBLES;
}

void PwtCopyTrainerSpeech(u8 whichText)
{
    const struct PwtChampion *champion = GetCurrentChampion();
    switch (whichText)
    {
    case FRONTIER_PLAYER_WON_TEXT:
        StringCopy(gStringVar4, champion->lose);
        break;
    case FRONTIER_PLAYER_LOST_TEXT:
        StringCopy(gStringVar4, champion->win);
        break;
    default:
        StringCopy(gStringVar4, champion->intro);
        break;
    }
}

static bool8 IsPwtEligible(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    return species != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && (PWT_TEST_NO_RESTRICTIONS || !gSpeciesInfo[species].isFrontierBanned);
}

static bool8 IsPwtSelectionValid(const u8 *order)
{
    u8 i, j;
    for (i = 0; i < PWT_MAX_PARTY_SIZE; i++)
    {
        struct Pokemon *mon;
        u16 species, item;
        if (order[i] == 0 || order[i] > PARTY_SIZE)
            return FALSE;
        mon = &gPlayerParty[order[i] - 1];
        if (!IsPwtEligible(mon))
            return FALSE;
        species = GetMonData(mon, MON_DATA_SPECIES);
        item = GetMonData(mon, MON_DATA_HELD_ITEM);
        for (j = 0; j < i; j++)
        {
            struct Pokemon *other = &gPlayerParty[order[j] - 1];
            if (order[i] == order[j]
             || (!PWT_TEST_NO_RESTRICTIONS
              && (species == GetMonData(other, MON_DATA_SPECIES)
               || (item != ITEM_NONE && item == GetMonData(other, MON_DATA_HELD_ITEM)))))
                return FALSE;
        }
    }
    return TRUE;
}

static bool8 HasPwtEligibleTeam(void)
{
    u8 order[PWT_MAX_PARTY_SIZE];
    for (order[0] = 1; order[0] <= PARTY_SIZE; order[0]++)
        for (order[1] = order[0] + 1; order[1] <= PARTY_SIZE; order[1]++)
            for (order[2] = order[1] + 1; order[2] <= PARTY_SIZE; order[2]++)
                for (order[3] = order[2] + 1; order[3] <= PARTY_SIZE; order[3]++)
                    if (IsPwtSelectionValid(order))
                        return TRUE;
    return FALSE;
}

u16 PwtBeginRegistration(void)
{
    if (sPwt.active || sPwt.selecting || !HasPwtEligibleTeam()
     || gSpecialVar_0x8004 > FRONTIER_MODE_DOUBLES)
        return FALSE;

    sPwt.mode = gSpecialVar_0x8004;
    sPwt.previousFacility = VarGet(VAR_FRONTIER_FACILITY);
    sPwt.registered = FALSE;
    sPwt.selecting = TRUE;
    // Reuse the stock four-entry menu, without changing any Frontier records.
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_DOME);
    gSpecialVar_0x8004 = FRONTIER_LVL_OPEN;
    gSpecialVar_0x8005 = PWT_MAX_PARTY_SIZE;
    return TRUE;
}

void PwtCancelRegistration(void)
{
    if (sPwt.selecting)
        VarSet(VAR_FRONTIER_FACILITY, sPwt.previousFacility);
    sPwt.selecting = FALSE;
    sPwt.registered = FALSE;
}

u16 PwtConfirmParty(void)
{
    if (!sPwt.selecting)
        return FALSE;
    VarSet(VAR_FRONTIER_FACILITY, sPwt.previousFacility);
    sPwt.selecting = FALSE;
    if (!IsPwtSelectionValid(gSelectedOrderFromParty))
        return FALSE;
    memcpy(sPwt.order, gSelectedOrderFromParty, sizeof(sPwt.order));
    sPwt.registered = TRUE;
    return TRUE;
}

u16 PwtActivate(void)
{
    u8 i;
    if (!sPwt.registered || !IsPwtSelectionValid(sPwt.order))
        return FALSE;
    ChoosePwtOpponents(sPwt.opponents);
    for (i = 0; i < PWT_BATTLES_PER_TOURNAMENT; i++)
        if (GetPwtOpponentParty(&sPwt.opponents[i]) == NULL)
            return FALSE;
    memcpy(sPwt.originalParty, gPlayerParty, sizeof(sPwt.originalParty));
    sPwt.originalCount = gPlayerPartyCount;
    sPwt.oldRecordDisabled = gSaveBlock2Ptr->frontier.disableRecordBattle;
    sPwt.round = 0;
    sPwt.result = 0;
    sPwt.inRound = FALSE;
    sPwt.registered = FALSE;
    sPwt.active = TRUE;
    return TRUE;
}

u16 PwtGetRound(void)
{
    if (!sPwt.active || sPwt.round >= PWT_BATTLES_PER_TOURNAMENT)
        return 0;
    return sPwt.round + 1;
}

u16 PwtGetMode(void)
{
    return sPwt.mode;
}

// These overworld sprites only have the three original facing frames.
u16 PwtOpponentCanWalk(void)
{
    switch (GetCurrentChampion()->gfx)
    {
    case OBJ_EVENT_GFX_LANCE:
    case OBJ_EVENT_GFX_ALDER:
    case OBJ_EVENT_GFX_IRIS:
    case OBJ_EVENT_GFX_DIANTHA:
    case OBJ_EVENT_GFX_LEON:
        return FALSE;
    default:
        return TRUE;
    }
}

void PwtSetRoundGfx(void)
{
    VarSet(VAR_OBJ_GFX_ID_0, GetCurrentChampion()->gfx);
}

void PwtBufferRound(void)
{
    StringCopy(gStringVar1, PwtGetTrainerName());
    ConvertIntToDecimalStringN(gStringVar2, sPwt.round + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
}

void PwtBufferIntro(void)
{
    PwtCopyTrainerSpeech(FRONTIER_BEFORE_TEXT);
}

u16 PwtPrepareBattle(void)
{
    const struct PwtTrainerParty *party;
    u8 i;
    u32 otId;
    if (!sPwt.active || sPwt.inRound || sPwt.round >= PWT_BATTLES_PER_TOURNAMENT)
        return FALSE;
    party = GetPwtOpponentParty(&sPwt.opponents[sPwt.round]);
    if (party == NULL)
        return FALSE;

    // Use fresh copies each round: full HP/PP, original moves and items,
    // and temporary level 50 scaling, including mons originally below 50.
    ZeroPlayerPartyMons();
    for (i = 0; i < PWT_MAX_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        u16 species;
        u32 exp;
        *mon = sPwt.originalParty[sPwt.order[i] - 1];
        species = GetMonData(mon, MON_DATA_SPECIES);
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][50];
        SetMonData(mon, MON_DATA_EXP, &exp);
        CalculateMonStats(mon);
        HealPokemon(mon);
    }
    CalculatePlayerPartyCount();

    ZeroEnemyPartyMons();
    otId = Random32();
    for (i = 0; i < party->partySize; i++)
        CreateFacilityMon(&party->mons[i], 50, 31, otId, 0, &gEnemyParty[i]);
    sPwt.inRound = TRUE;
    return TRUE;
}

void PwtRestorePartyAfterBattle(void)
{
    if (!sPwt.active)
        return;
    memcpy(gPlayerParty, sPwt.originalParty, sizeof(sPwt.originalParty));
    gPlayerPartyCount = sPwt.originalCount;
    ZeroEnemyPartyMons();
    gSaveBlock2Ptr->frontier.disableRecordBattle = sPwt.oldRecordDisabled;
}

static void FinishPwtRun(bool8 won)
{
    u8 i;
    u16 record = (u16)sPwt.round << 12;
    PwtRestorePartyAfterBattle();
    for (i = 0; i < PWT_BATTLES_PER_TOURNAMENT; i++)
        record |= (u16)(sPwt.opponents[i].trainerId + 1) << (i * 4);
    VarSet(VAR_PWT_LAST_RECORD, record);
    sPwt.inRound = FALSE;
    sPwt.active = FALSE;
    sPwt.result = won ? 2 : 1;
}

void PwtAbort(void)
{
    if (sPwt.active)
        FinishPwtRun(FALSE);
}

// 0: eliminated, 1: next round, 2: tournament won.
u16 PwtAdvanceRound(void)
{
    if (!sPwt.active || !sPwt.inRound)
        return 0;
    sPwt.inRound = FALSE;
    if (gBattleOutcome != B_OUTCOME_WON)
    {
        FinishPwtRun(FALSE);
        return 0;
    }
    if (++sPwt.round == PWT_BATTLES_PER_TOURNAMENT)
    {
        FinishPwtRun(TRUE);
        return 2;
    }
    return 1;
}

// Return to the lobby before paying BP. Consume the pending result exactly once.
u16 PwtCollectResult(void)
{
    u16 result = sPwt.result;
    sPwt.result = 0;
    if (result == 2)
    {
        u16 var = PwtIsDoubles() ? VAR_PWT_DOUBLES_WINS : VAR_PWT_SINGLES_WINS;
        u16 wins = VarGet(var);
        u16 oldPoints = gSaveBlock2Ptr->frontier.battlePoints;
        u16 reward = PwtIsDoubles() ? 12 : 8;
        u16 points = oldPoints >= MAX_BATTLE_FRONTIER_POINTS ? 0 : min(reward, MAX_BATTLE_FRONTIER_POINTS - oldPoints);
        VarSet(var, min(wins + 1, MAX_STREAK));
        gSaveBlock2Ptr->frontier.battlePoints += points;
        gSaveBlock2Ptr->frontier.cardBattlePoints = min((u32)gSaveBlock2Ptr->frontier.cardBattlePoints + points, 0xFFFF);
        IncrementDailyBattlePoints(points);
        ConvertIntToDecimalStringN(gStringVar1, points, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
    return result;
}

// The original party has already been restored, and the result and BP
// have been recorded in the lobby. Never save a temporary battle party.
u16 PwtSaveResult(void)
{
    if (sPwt.active || sPwt.inRound)
        return FALSE;

    SaveMapView();
    IncrementGameStat(GAME_STAT_SAVED_GAME);
    return TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK;
}

void PwtBufferWins(void)
{
    u16 var = gSpecialVar_0x8004 == FRONTIER_MODE_DOUBLES ? VAR_PWT_DOUBLES_WINS : VAR_PWT_SINGLES_WINS;
    ConvertIntToDecimalStringN(gStringVar1, VarGet(var), STR_CONV_MODE_LEFT_ALIGN, 4);
}

u16 PwtBufferLastOpponents(void)
{
    u16 record = VarGet(VAR_PWT_LAST_RECORD);
    u8 i;
    u8 *strings[] = {gStringVar1, gStringVar2, gStringVar3};
    if (record == 0 || (record >> 12) > PWT_BATTLES_PER_TOURNAMENT)
        return FALSE;
    for (i = 0; i < PWT_BATTLES_PER_TOURNAMENT; i++)
    {
        u8 id = (record >> (i * 4)) & 0xF;
        if (id == 0 || id > PWT_TRAINERS_COUNT)
            return FALSE;
        StringCopy(strings[i], sPwtChampions[id - 1].name);
    }
    return TRUE;
}

void PwtBufferLastWins(void)
{
    ConvertIntToDecimalStringN(gStringVar1, VarGet(VAR_PWT_LAST_RECORD) >> 12, STR_CONV_MODE_LEFT_ALIGN, 1);
}
