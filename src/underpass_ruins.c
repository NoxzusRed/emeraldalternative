#include "global.h"
#include "malloc.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "overworld.h"
#include "random.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/flags.h"
#include "constants/maps.h"

// Add one entry and a unique persistent flag for each additional ruin.
#define REVISIT_THRESHOLD 3
#define EXPLORE_RANDOM 0

struct RuinsDestination
{
    const u8 *name;
    u16 exploredFlag;
    u16 map;
    u8 warpId;
};

static const u8 sText_ExploreRuins[] = _("EXPLORE RUINS");
static const u8 sText_LowerForest[] = _("Lower Forest");
static const u8 sText_UpperForest[] = _("Upper Forest");

static const struct RuinsDestination sRuinsDestinations[] =
{
    {sText_LowerForest, FLAG_UNDERPASS_LOWER_FOREST_EXPLORED, MAP_UNDERPASS_RUINS_ANORITH_CRADILY, 0},
    {sText_UpperForest, FLAG_UNDERPASS_UPPER_FOREST_EXPLORED, MAP_UNDERPASS_RUINS_ANORITH_CRADILY, 1},
};

STATIC_ASSERT(ARRAY_COUNT(sRuinsDestinations) < MULTI_B_PRESSED, RuinsMenuIdsFit);

static u32 CountExplored(void)
{
    u32 i, count = 0;
    for (i = 0; i < ARRAY_COUNT(sRuinsDestinations); i++)
        if (FlagGet(sRuinsDestinations[i].exploredFlag))
            count++;
    return count;
}

u16 DesertUnderpass_HasRuinsMenu(void)
{
    u32 explored = CountExplored();
    return explored >= REVISIT_THRESHOLD || explored == ARRAY_COUNT(sRuinsDestinations);
}

static bool32 AddMenuItem(struct ListMenuItem *items, u32 index, const u8 *name, s32 id)
{
    u8 *copy = Alloc(StringLength(name) + 1);
    if (copy == NULL)
        return FALSE;
    StringCopy(copy, name);
    items[index].name = copy;
    items[index].id = id;
    return TRUE;
}

u16 DesertUnderpass_ShowRuinsMenu(void)
{
    u32 i, count = 0;
    u32 explored = CountExplored();
    bool32 hasUnexplored = explored < ARRAY_COUNT(sRuinsDestinations);
    struct ListMenuItem *items;

    if (!DesertUnderpass_HasRuinsMenu())
        return FALSE;

    items = AllocZeroed(sizeof(*items) * (explored + hasUnexplored + 1));
    if (items == NULL)
        return FALSE;

    if (hasUnexplored)
    {
        if (!AddMenuItem(items, count, sText_ExploreRuins, EXPLORE_RANDOM))
            goto fail;
        count++;
    }
    for (i = 0; i < ARRAY_COUNT(sRuinsDestinations); i++)
    {
        if (FlagGet(sRuinsDestinations[i].exploredFlag))
        {
            if (!AddMenuItem(items, count, sRuinsDestinations[i].name, i + 1))
                goto fail;
            count++;
        }
    }
    if (!AddMenuItem(items, count, gText_Exit, MULTI_B_PRESSED))
        goto fail;
    count++;

    // ScriptMenu_MultichoiceDynamic owns and frees items and their names.
    return ScriptMenu_MultichoiceDynamic(0, 0, count, items, FALSE,
                                        count < 5 ? count : 5, 0, DYN_MULTICHOICE_CB_NONE);
fail:
    for (i = 0; i < count; i++)
        Free((void *)items[i].name);
    Free(items);
    return FALSE;
}

u16 DesertUnderpass_StartRuinsVisit(void)
{
    u32 i, choice = gSpecialVar_Result;
    const struct RuinsDestination *destination;

    if (choice == EXPLORE_RANDOM)
    {
        u32 remaining = ARRAY_COUNT(sRuinsDestinations) - CountExplored();
        u32 randomIndex;
        if (remaining == 0)
            return FALSE;
        randomIndex = RandomUniform(RNG_NONE, 0, remaining - 1);
        for (i = 0; i < ARRAY_COUNT(sRuinsDestinations); i++)
        {
            if (FlagGet(sRuinsDestinations[i].exploredFlag))
                continue;
            if (randomIndex == 0)
                break;
            randomIndex--;
        }
    }
    else
    {
        i = choice - 1;
        if (i >= ARRAY_COUNT(sRuinsDestinations)
         || !DesertUnderpass_HasRuinsMenu()
         || !FlagGet(sRuinsDestinations[i].exploredFlag))
            return FALSE;
    }
    if (i >= ARRAY_COUNT(sRuinsDestinations))
        return FALSE;

    destination = &sRuinsDestinations[i];
    FlagSet(destination->exploredFlag);
    SetWarpDestinationToMapWarp(MAP_GROUP(destination->map), MAP_NUM(destination->map), destination->warpId);
    DoWarp();
    ResetInitialPlayerAvatarState();
    return TRUE;
}
