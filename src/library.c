// BestRomHackEver RUSTBORO_13: the RUSTBORO LIBRARY (Scenes rows 70-71, Library tab of the content sheet).
//  - Books: each shelf is one book (src/data/library_books.h, generated from the sheet). Reading one logs it in
//    gSaveBlock3Ptr->libraryBooksRead, so it shows on the NOTEBOOK's LIBRARY page and can be read again there.
//    A book with an unlock flag is "checked out" until that flag is set.
//  - Bulletin (RARE SIGHTINGS): once a day (real clock) it picks a rare POKéMON (one of the two 4% grass slots)
//    on each of the last 3 different route maps the player visited: 1 HEADLINE and 2 RUMORS. On that map, a
//    grass encounter turns into the picked POKéMON 20% (headline) or 10% (rumor) of the time, whenever it's in
//    the grass table the player is standing in.
#include "global.h"
#include "library.h"
#include "caps.h"
#include "event_data.h"
#include "field_message_box.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/map_types.h"

struct LibraryBook
{
    const u8 *listName; // short name for the NOTEBOOK list
    const u8 *title;
    const u8 *text;
    u16 unlockFlag;     // 0 = always on the shelf
};

#include "data/library_books.h"

#define NUM_SIGHTINGS        3
#define HEADLINE_BOOST       20 // % of grass encounters on the headline's route
#define RUMOR_BOOST          10
#define RARE_SLOT_FIRST      10 // the two 4% land slots
#define MAP_ID(group, num)   (((group) << 8) | (num))

STATIC_ASSERT(LIBRARY_BOOK_COUNT <= 32, LibraryBooksFitInU32);

bool32 Library_IsBookRead(u32 book)
{
    return book < LIBRARY_BOOK_COUNT && (gSaveBlock3Ptr->libraryBooksRead & (1u << book));
}

bool32 Library_IsBookCheckedOut(u32 book)
{
    return sLibraryBooks[book].unlockFlag != 0 && !FlagGet(sLibraryBooks[book].unlockFlag);
}

const u8 *Library_GetBookListName(u32 book)
{
    return sLibraryBooks[book].listName;
}

const u8 *Library_GetBookTitle(u32 book)
{
    return sLibraryBooks[book].title;
}

// Fills the placeholders a book uses ({STR_VAR_1} = current level cap) and returns its text.
const u8 *Library_PrepareBookText(u32 book)
{
    ConvertIntToDecimalStringN(gStringVar1, GetCurrentLevelCap(), STR_CONV_MODE_LEFT_ALIGN, 3);
    return sLibraryBooks[book].text;
}

// Special: read book VAR_0x8004. VAR_RESULT = FALSE if it's checked out (the script says so); otherwise the
// book is logged and its text box is opened (the script waits for it, like after a "message").
void Library_ReadBook(void)
{
    u32 book = gSpecialVar_0x8004;

    if (book >= LIBRARY_BOOK_COUNT || Library_IsBookCheckedOut(book))
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    gSaveBlock3Ptr->libraryBooksRead |= 1u << book;
    gSpecialVar_Result = TRUE;
    ShowFieldMessage(Library_PrepareBookText(book));
}

// ---------------------------------------------------------------------------------------------- bulletin

static const struct WildPokemonInfo *GetMapLandInfo(u32 mapId)
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (MAP_ID(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum) == mapId)
        {
            const struct WildPokemonInfo *info = gWildMonHeaders[i].encounterTypes[TIME_DAY].landMonsInfo;
            if (info == NULL)
                info = gWildMonHeaders[i].encounterTypes[TIME_MORNING].landMonsInfo;
            return info;
        }
    }
    return NULL;
}

// Called on every map load: remember the last 3 different route maps that have grass POKéMON.
void Library_RecordMapVisit(void)
{
    u16 *recent = gSaveBlock3Ptr->recentRoutes;
    u32 id = MAP_ID(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    u32 i;

    if (gMapHeader.mapType != MAP_TYPE_ROUTE || recent[0] == id || GetMapLandInfo(id) == NULL)
        return;
    for (i = 1; i < NUM_SIGHTINGS - 1 && recent[i] != id; i++)
        ;
    // i = where the map was (or the last slot): shift the newer ones down over it
    for (; i > 0; i--)
        recent[i] = recent[i - 1];
    recent[0] = id;
}

static u16 GetBulletinDayStamp(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days + 1; // 0 = never picked
}

// Picks today's sightings the first time they're needed each day (bulletin or encounter).
static void UpdateBulletin(void)
{
    u16 today = GetBulletinDayStamp();
    u32 i, count = 0;
    u16 maps[NUM_SIGHTINGS];

    if (gSaveBlock3Ptr->bulletinDay == today)
        return;
    for (i = 0; i < NUM_SIGHTINGS; i++)
    {
        gSaveBlock3Ptr->bulletinMap[i] = 0;
        gSaveBlock3Ptr->bulletinSpecies[i] = SPECIES_NONE;
        if (gSaveBlock3Ptr->recentRoutes[i] != 0 && GetMapLandInfo(gSaveBlock3Ptr->recentRoutes[i]) != NULL)
            maps[count++] = gSaveBlock3Ptr->recentRoutes[i];
    }
    if (count == 0)
        return; // nothing visited yet: try again later today
    // shuffle, so any of the routes can make the headline
    for (i = count - 1; i > 0; i--)
    {
        u32 j = Random() % (i + 1);
        u16 t = maps[i];
        maps[i] = maps[j];
        maps[j] = t;
    }
    for (i = 0; i < count; i++)
    {
        const struct WildPokemonInfo *info = GetMapLandInfo(maps[i]);
        gSaveBlock3Ptr->bulletinMap[i] = maps[i];
        gSaveBlock3Ptr->bulletinSpecies[i] = info->wildPokemon[RARE_SLOT_FIRST + (Random() & 1)].species;
    }
    gSaveBlock3Ptr->bulletinDay = today;
}

// Wild grass encounter hook (TryGenerateWildMon): today's sighting on this map may take over the slot.
u32 Library_BoostLandSlot(const struct WildPokemonInfo *info, u32 index)
{
    u32 id = MAP_ID(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    u32 i, slot;

    UpdateBulletin();
    for (i = 0; i < NUM_SIGHTINGS; i++)
    {
        if (gSaveBlock3Ptr->bulletinMap[i] != id || gSaveBlock3Ptr->bulletinSpecies[i] == SPECIES_NONE)
            continue;
        if (Random() % 100 >= (i == 0 ? HEADLINE_BOOST : RUMOR_BOOST))
            continue;
        for (slot = 0; slot < NUM_LAND_MONS_ENCOUNTER_SLOTS; slot++)
        {
            if (info->wildPokemon[slot].species == gSaveBlock3Ptr->bulletinSpecies[i])
                return slot;
        }
    }
    return index;
}

static const u8 *const sDayNames[] =
{
    [WEEKDAY_SUN] = COMPOUND_STRING("SUNDAY"),
    [WEEKDAY_MON] = COMPOUND_STRING("MONDAY"),
    [WEEKDAY_TUE] = COMPOUND_STRING("TUESDAY"),
    [WEEKDAY_WED] = COMPOUND_STRING("WEDNESDAY"),
    [WEEKDAY_THU] = COMPOUND_STRING("THURSDAY"),
    [WEEKDAY_FRI] = COMPOUND_STRING("FRIDAY"),
    [WEEKDAY_SAT] = COMPOUND_STRING("SATURDAY"),
};

static u8 *AppendSighting(u8 *str, u32 i)
{
    u8 route[32];
    u16 mapId = gSaveBlock3Ptr->bulletinMap[i];
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(mapId >> 8, mapId & 0xFF);
    const u8 *species = GetSpeciesName(gSaveBlock3Ptr->bulletinSpecies[i]);

    GetMapName(route, header->regionMapSectionId, 0);
    str = StringAppend(str, COMPOUND_STRING("\p"));
    if (i == 0)
    {
        str = StringAppend(str, COMPOUND_STRING("HEADLINE: A "));
        str = StringAppend(str, species);
        str = StringAppend(str, COMPOUND_STRING(" was spotted\non "));
        str = StringAppend(str, route);
        str = StringAppend(str, COMPOUND_STRING("! It's showing up\lfar more often today."));
    }
    else if (i == 1)
    {
        str = StringAppend(str, COMPOUND_STRING("RUMOR: Someone saw a "));
        str = StringAppend(str, species);
        str = StringAppend(str, COMPOUND_STRING("\non "));
        str = StringAppend(str, route);
        str = StringAppend(str, COMPOUND_STRING("."));
    }
    else
    {
        str = StringAppend(str, COMPOUND_STRING("RUMOR: A "));
        str = StringAppend(str, species);
        str = StringAppend(str, COMPOUND_STRING(" might be\nhiding on "));
        str = StringAppend(str, route);
        str = StringAppend(str, COMPOUND_STRING("."));
    }
    return str;
}

// Special: the bulletin board by the library entrance (LIB_BULLETIN). The script waits for the text box.
void Library_ShowBulletin(void)
{
    u8 *str;
    u32 i;
    enum Weekday day = GetDayOfWeek();

    UpdateBulletin();
    str = StringCopy(gStringVar4, COMPOUND_STRING("RARE SIGHTINGS: "));
    str = StringAppend(str, sDayNames[day < ARRAY_COUNT(sDayNames) ? day : WEEKDAY_SUN]);
    if (gSaveBlock3Ptr->bulletinSpecies[0] == SPECIES_NONE)
    {
        // Claude draft (no route visited yet today)
        StringAppend(str, COMPOUND_STRING("\pNo sightings reported yet.\nCheck back later!"));
    }
    else
    {
        for (i = 0; i < NUM_SIGHTINGS && gSaveBlock3Ptr->bulletinSpecies[i] != SPECIES_NONE; i++)
            str = AppendSighting(str, i);
        StringAppend(str, COMPOUND_STRING("\pSightings change every day."));
    }
    ShowFieldMessageFromBuffer();
}
