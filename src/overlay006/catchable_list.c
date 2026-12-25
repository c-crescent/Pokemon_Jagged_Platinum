#include "overlay006/catchable_list.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/backgrounds.h"
#include "constants/charcode.h"
#include "constants/field_base_tiles.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "generated/species.h"
#include "generated/text_banks.h"
#include "generated/time_of_day.h"

#include "field/field_system.h"
#include "overlay005/honey_tree.h"
#include "overlay006/swarm.h"
#include "overlay006/wild_encounters.h"

#include "bg_window.h"
#include "field_task.h"
#include "font.h"
#include "heap.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_header_util.h"
#include "map_object.h"
#include "message.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokedex.h"
#include "render_window.h"
#include "rtc.h"
#include "savedata.h"
#include "sound_playback.h"
#include "special_encounter.h"
#include "start_menu.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_flags.h"
#include "text.h"
#include "vars_flags.h"

#include "res/text/bank/start_menu.h"

#define TIME_NONE    0
#define TIME_MORNING (1 << 0)
#define TIME_DAY     (1 << 1)
#define TIME_NIGHT   (1 << 2)
#define TIME_ALL     (TIME_MORNING | TIME_DAY | TIME_NIGHT)

#define ROWS_PER_COLUMN  9
#define COLUMN_COUNT     2
#define MAX_PAGE_ENTRIES (ROWS_PER_COLUMN * COLUMN_COUNT)

#define LIST_WIDTH_TILES  28
#define LIST_HEIGHT_TILES 20
#define NONE_WIDTH_TILES  16
#define NONE_HEIGHT_TILES 2
#define LIST_WIDTH        (LIST_WIDTH_TILES * TILE_WIDTH_PIXELS)
#define COLUMN_WIDTH      (LIST_WIDTH / COLUMN_COUNT)
#define ROW_HEIGHT        16
#define NAME_X            14
#define TIMES_X           86
#define PAGE_NAME_CENTER  143

// The message window can't be open at the same time as the list, so its tiles are free to use.
#define BASE_TILE_LIST (BASE_TILE_MESSAGE_WINDOW + MESSAGE_WINDOW_TILE_COUNT - LIST_WIDTH_TILES * LIST_HEIGHT_TILES)

#define PALETTE_FRAME 11
#define PALETTE_TEXT  12

#define LIST_COLOR_BLACK TEXT_COLOR(1, 2, 15)
#define LIST_COLOR_RED   TEXT_COLOR(3, 4, 15)
#define LIST_COLOR_BLUE  TEXT_COLOR(5, 6, 15)
#define LIST_COLOR_GRAY  TEXT_COLOR(2, 15, 15)

enum CatchablePageType {
    PAGE_LAND = 0,
    PAGE_SURF,
    PAGE_OLD_ROD,
    PAGE_GOOD_ROD,
    PAGE_SUPER_ROD,
    PAGE_HONEY_TREE,
    PAGE_COUNT,
};

enum CatchableListState {
    STATE_OPEN = 0,
    STATE_INPUT,
};

typedef struct CatchableEntry {
    u16 species;
    u8 times;
} CatchableEntry;

typedef struct CatchablePage {
    u16 nameID;
    u16 count;
    CatchableEntry entries[MAX_PAGE_ENTRIES];
} CatchablePage;

typedef struct CatchableList {
    Window window;
    u8 state;
    u8 currentPage;
    u8 pageCount;
    CatchablePage pages[PAGE_COUNT];
} CatchableList;

static CatchablePage *AddPage(CatchableList *list, u16 nameID)
{
    CatchablePage *page = &list->pages[list->pageCount];

    page->nameID = nameID;
    page->count = 0;
    list->pageCount++;

    return page;
}

static void AddSpecies(CatchablePage *page, int species, u8 times)
{
    if (species == SPECIES_NONE) {
        return;
    }

    for (u32 i = 0; i < page->count; i++) {
        if (page->entries[i].species == species) {
            page->entries[i].times |= times;
            return;
        }
    }

    if (page->count == MAX_PAGE_ENTRIES) {
        GF_ASSERT(FALSE);
        return;
    }

    page->entries[page->count].species = species;
    page->entries[page->count].times = times;
    page->count++;
}

static u16 GetLandPageNameID(enum MapHeaderID mapHeaderID)
{
    // Forests and lakes count as caves by map type, but not by battle background.
    switch (MapHeader_GetBattleBG(mapHeaderID)) {
    case BACKGROUND_CAVE_1:
    case BACKGROUND_CAVE_2:
    case BACKGROUND_CAVE_3:
        return StartMenu_Text_CatchableCave;
    case BACKGROUND_INDOORS_1:
    case BACKGROUND_INDOORS_2:
    case BACKGROUND_INDOORS_3:
        return StartMenu_Text_CatchableIndoors;
    default:
        return StartMenu_Text_CatchableGrass;
    }
}

static BOOL IsSwarmActive(FieldSystem *fieldSystem)
{
    SpecialEncounter *specialEncounter = SaveData_GetSpecialEncounters(fieldSystem->saveData);

    return SpecialEncounter_IsSwarmEnabled(specialEncounter)
        && Swarm_GetMapId(SpecialEncounter_GetDailyMon(specialEncounter, DAILY_SWARM)) == fieldSystem->location->mapHeaderID;
}

// Mirrors how WildEncounters_TryWildEncounter fills its table: a swarm takes slots 0 and 1, and slots 2 and 3 depend on
// the time of day.
static void AddLandPage(CatchableList *list, FieldSystem *fieldSystem, const WildEncounters *encounters)
{
    if (encounters->grassEncounters.encounterRate == 0) {
        return;
    }

    CatchablePage *page = AddPage(list, GetLandPageNameID(fieldSystem->location->mapHeaderID));
    const GrassEncounter *slots = encounters->grassEncounters.encounters;
    BOOL swarmActive = IsSwarmActive(fieldSystem);

    for (u32 i = 0; i < MAX_SWARM_ENCOUNTERS; i++) {
        if (swarmActive) {
            AddSpecies(page, encounters->swarmEncounters[i], TIME_ALL);
        }

        AddSpecies(page, slots[i].species, swarmActive ? TIME_NONE : TIME_ALL);
    }

    for (u32 i = 0; i < MAX_TIMED_ENCOUNTERS; i++) {
        AddSpecies(page, slots[2 + i].species, TIME_MORNING);
        AddSpecies(page, encounters->dayEncounters[i], TIME_DAY);
        AddSpecies(page, encounters->nightEncounters[i], TIME_NIGHT);
    }

    for (u32 i = 4; i < MAX_GRASS_ENCOUNTERS; i++) {
        AddSpecies(page, slots[i].species, TIME_ALL);
    }
}

static void AddWaterPage(CatchableList *list, u16 nameID, const WaterEncounters *encounters)
{
    if (encounters->encounterRate == 0) {
        return;
    }

    CatchablePage *page = AddPage(list, nameID);

    for (u32 i = 0; i < MAX_WATER_ENCOUNTERS; i++) {
        AddSpecies(page, encounters->encounters[i].species, TIME_ALL);
    }
}

static void AddHoneyTreePage(CatchableList *list, enum MapHeaderID mapHeaderID)
{
    if (!HoneyTree_IsOnMap(mapHeaderID)) {
        return;
    }

    CatchablePage *page = AddPage(list, StartMenu_Text_CatchableHoneyTree);

    for (u32 group = 0; group < NUM_HONEY_TREE_GROUPS; group++) {
        int *species = HoneyTree_LoadGroupSpecies(group, HEAP_ID_FIELD2);

        for (u32 i = 0; i < NUM_HONEY_TREE_SLOTS; i++) {
            AddSpecies(page, species[i], TIME_ALL);
        }

        Heap_Free(species);
    }
}

static void BuildPages(CatchableList *list, FieldSystem *fieldSystem)
{
    const WildEncounters *encounters = MapHeaderData_GetWildEncounters(fieldSystem);

    AddLandPage(list, fieldSystem, encounters);
    AddWaterPage(list, StartMenu_Text_CatchableSurf, &encounters->surfEncounters);
    AddWaterPage(list, StartMenu_Text_CatchableOldRod, &encounters->oldRodEncounters);
    AddWaterPage(list, StartMenu_Text_CatchableGoodRod, &encounters->goodRodEncounters);
    AddWaterPage(list, StartMenu_Text_CatchableSuperRod, &encounters->superRodEncounters);
    AddHoneyTreePage(list, fieldSystem->location->mapHeaderID);
}

static u8 GetCurrentTime(void)
{
    switch (GetTimeOfDay()) {
    case TIMEOFDAY_DAY:
    case TIMEOFDAY_TWILIGHT:
        return TIME_DAY;
    case TIMEOFDAY_NIGHT:
    case TIMEOFDAY_LATE_NIGHT:
        return TIME_NIGHT;
    default:
        return TIME_MORNING;
    }
}

static void PrintText(Window *window, const String *string, u32 x, u32 y, TextColor color)
{
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, x, y, TEXT_SPEED_NO_TRANSFER, color, NULL);
}

static void PrintChar(Window *window, String *buffer, charcode_t c, u32 x, u32 y, TextColor color)
{
    String_Clear(buffer);
    String_AppendChar(buffer, c);
    PrintText(window, buffer, x, y, color);
}

static void PrintHeader(CatchableList *list, FieldSystem *fieldSystem, MessageLoader *loader, String *buffer)
{
    Window *window = &list->window;
    CatchablePage *page = &list->pages[list->currentPage];
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    u32 caught = 0;

    for (u32 i = 0; i < page->count; i++) {
        if (Pokedex_HasCaughtSpecies(pokedex, page->entries[i].species)) {
            caught++;
        }
    }

    MapHeader_LoadName(fieldSystem->location->mapHeaderID, HEAP_ID_FIELD2, buffer);
    PrintText(window, buffer, 2, 0, LIST_COLOR_BLACK);

    MessageLoader_GetString(loader, page->nameID, buffer);
    u32 width = Font_CalcStringWidth(FONT_SYSTEM, buffer, 0);
    u32 x = PAGE_NAME_CENTER - width / 2;
    PrintText(window, buffer, x, 0, LIST_COLOR_BLUE);

    if (list->pageCount > 1) {
        PrintChar(window, buffer, CHAR_ARROW_LEFT, x - 11, 0, LIST_COLOR_BLUE);
        PrintChar(window, buffer, CHAR_ARROW_RIGHT, x + width + 4, 0, LIST_COLOR_BLUE);
    }

    StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD2);
    String *format = MessageLoader_GetNewString(loader, StartMenu_Text_CatchableCount);

    StringTemplate_SetNumber(template, 0, caught, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(template, 1, page->count, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(template, buffer, format);
    PrintText(window, buffer, LIST_WIDTH - 2 - Font_CalcStringWidth(FONT_SYSTEM, buffer, 0), 0, LIST_COLOR_BLACK);

    String_Free(format);
    StringTemplate_Free(template);

    Window_FillRectWithColor(window, 2, 0, ROW_HEIGHT - 1, LIST_WIDTH, 1);
}

static void PrintTimes(Window *window, String *buffer, u8 times, u32 x, u32 y)
{
    String_Clear(buffer);

    if (times & TIME_MORNING) {
        String_AppendChar(buffer, CHAR_M);
    }

    if (times & TIME_DAY) {
        String_AppendChar(buffer, CHAR_D);
    }

    if (times & TIME_NIGHT) {
        String_AppendChar(buffer, CHAR_N);
    }

    PrintText(window, buffer, x, y, LIST_COLOR_BLUE);
}

static void PrintPage(CatchableList *list, FieldSystem *fieldSystem)
{
    Window *window = &list->window;
    CatchablePage *page = &list->pages[list->currentPage];
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_START_MENU, HEAP_ID_FIELD2);
    MessageLoader *speciesLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_SPECIES_NAME, HEAP_ID_FIELD2);
    String *buffer = String_Init(32, HEAP_ID_FIELD2);
    u8 currentTime = GetCurrentTime();
    u32 row = 0;

    Window_FillTilemap(window, 15);
    PrintHeader(list, fieldSystem, loader, buffer);

    // What can be found now comes first.
    for (int pass = 0; pass < 2; pass++) {
        for (u32 i = 0; i < page->count; i++) {
            const CatchableEntry *entry = &page->entries[i];
            BOOL availableNow = (entry->times & currentTime) != 0;

            if (availableNow != (pass == 0)) {
                continue;
            }

            u32 x = (row / ROWS_PER_COLUMN) * COLUMN_WIDTH;
            u32 y = ROW_HEIGHT + (row % ROWS_PER_COLUMN) * ROW_HEIGHT;

            if (Pokedex_HasCaughtSpecies(pokedex, entry->species)) {
                PrintChar(window, buffer, CHAR_POCKET_ICON_POKEBALLS, x + 2, y, LIST_COLOR_RED);
            }

            MessageLoader_GetString(speciesLoader, entry->species, buffer);
            PrintText(window, buffer, x + NAME_X, y, availableNow ? LIST_COLOR_BLACK : LIST_COLOR_GRAY);

            if (!availableNow) {
                PrintTimes(window, buffer, entry->times, x + TIMES_X, y);
            }

            row++;
        }
    }

    String_Free(buffer);
    MessageLoader_Free(speciesLoader);
    MessageLoader_Free(loader);
    Window_ScheduleCopyToVRAM(window);
}

static void OpenWindow(CatchableList *list, FieldSystem *fieldSystem)
{
    BgConfig *bgConfig = fieldSystem->bgConfig;

    if (list->pageCount != 0) {
        Window_Add(bgConfig, &list->window, BG_LAYER_MAIN_3, 2, 2, LIST_WIDTH_TILES, LIST_HEIGHT_TILES, PALETTE_TEXT, BASE_TILE_LIST);
    } else {
        Window_Add(bgConfig, &list->window, BG_LAYER_MAIN_3, 2, 2, NONE_WIDTH_TILES, NONE_HEIGHT_TILES, PALETTE_TEXT, BASE_TILE_LIST);
    }

    LoadStandardWindowGraphics(bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, PALETTE_FRAME, STANDARD_WINDOW_FIELD, HEAP_ID_FIELD2);
    Window_DrawStandardFrame(&list->window, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, PALETTE_FRAME);

    if (list->pageCount != 0) {
        PrintPage(list, fieldSystem);
        return;
    }

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_START_MENU, HEAP_ID_FIELD2);
    String *string = MessageLoader_GetNewString(loader, StartMenu_Text_CatchableNone);

    Window_FillTilemap(&list->window, 15);
    PrintText(&list->window, string, 2, 0, LIST_COLOR_BLACK);
    Window_ScheduleCopyToVRAM(&list->window);

    String_Free(string);
    MessageLoader_Free(loader);
}

static BOOL FieldTask_CatchableList(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    CatchableList *list = FieldTask_GetEnv(task);

    if (list->state == STATE_OPEN) {
        MapObjectMan_PauseAllMovement(fieldSystem->mapObjMan);
        BuildPages(list, fieldSystem);
        OpenWindow(list, fieldSystem);
        list->state = STATE_INPUT;
        return FALSE;
    }

    if (JOY_NEW(PAD_BUTTON_B | PAD_BUTTON_SELECT) || (list->pageCount == 0 && JOY_NEW(PAD_BUTTON_A))) {
        Sound_PlayEffect(SEQ_SE_DP_SELECT78_sseq);
        Window_EraseStandardFrame(&list->window, TRUE);
        Window_Remove(&list->window);
        Bg_ScheduleTilemapTransfer(fieldSystem->bgConfig, BG_LAYER_MAIN_3);
        Heap_Free(list);
        MapObjectMan_UnpauseAllMovement(fieldSystem->mapObjMan);
        return TRUE;
    }

    if (list->pageCount > 1 && JOY_NEW(PAD_KEY_LEFT | PAD_KEY_RIGHT)) {
        u32 step = JOY_NEW(PAD_KEY_RIGHT) ? 1 : list->pageCount - 1;

        Sound_PlayEffect(SEQ_SE_DP_SELECT78_sseq);
        list->currentPage = (list->currentPage + step) % list->pageCount;
        PrintPage(list, fieldSystem);
    }

    return FALSE;
}

BOOL CatchableList_TryOpen(FieldSystem *fieldSystem)
{
    if (!Pokedex_IsObtained(SaveData_GetPokedex(fieldSystem->saveData))
        || !FieldSystem_IsInValidLocation(fieldSystem)
        || SystemFlag_CheckInPalPark(SaveData_GetVarsFlags(fieldSystem->saveData))) {
        return FALSE;
    }

    if (PlayerAvatar_CheckForceStopMovement(fieldSystem->playerAvatar) == TRUE) {
        PlayerAvatar_ForceStopMovement(fieldSystem->playerAvatar, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar));
    }

    CatchableList *list = Heap_Alloc(HEAP_ID_FIELD2, sizeof(CatchableList));

    memset(list, 0, sizeof(CatchableList));
    Sound_PlayEffect(SEQ_SE_DP_WIN_OPEN_sseq);
    FieldSystem_CreateTask(fieldSystem, FieldTask_CatchableList, list);

    return TRUE;
}
