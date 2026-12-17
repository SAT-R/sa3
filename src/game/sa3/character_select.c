#include "global.h"
#include "core.h"
#include "flags.h"
#include "malloc_vram.h"
#include "game/sa3/character_select.h"
#include "game/main_menu.h"
#include "code_0_1.h"
#include "code_z_1.h" // CopyObjPaletteMasked
#include "lib/m4a/m4a.h"
#include "game/save.h"
#include "game/sa3/stage/stage.h"

#include "constants/animations.h"
#include "constants/songs.h"
#include "constants/tilemaps.h"

static void InitBackgrounds(CharacterSelect *cs);
void Task_CharacterSelectInit(void);
void TaskDestructor_CharacterSelect(struct Task *t);
void SetupPositions(CharacterSelect *cs);
static void InitSprites(CharacterSelect *cs);
void sub_80986AC(CharacterSelect *cs);
bool32 CharSelect_DestroyTransition_StorySingleplayer(CharacterSelect *cs);
bool32 CharSelect_DestroyTransition_StoryMultiplayer(CharacterSelect *cs);
bool32 CharSelect_DestroyTransition_TimeAttacks(CharacterSelect *cs);
bool32 CharSelect_DestroyTransition_Cancel(CharacterSelect *cs);
void sub_80990B0(CharacterSelect *cs);
void sub_80992A8(CharacterSelect *cs);
void sub_8099C34(CharacterSelect *cs);
void sub_809AD74(CharacterSelect *cs);
void sub_809ADF0(CharacterSelect *cs);
void sub_809AE50(CharacterSelect *cs);
void sub_809AFC0(CharacterSelect *cs);
bool32 sub_809B13C(CharacterSelect *cs);
bool32 sub_809B148(CharacterSelect *cs);
bool32 sub_809B184(CharacterSelect *cs);
bool32 sub_809B1E4(CharacterSelect *cs);
bool32 sub_809B234(CharacterSelect *cs);
bool32 sub_809B284(CharacterSelect *cs);
void sub_809B2AC(CharacterSelect *cs);
void sub_809B2E4(CharacterSelect *cs);
void sub_809B5D0(CharacterSelect *cs);
bool32 sub_809B638(CharacterSelect *cs);
bool32 sub_809B668(CharacterSelect *cs);
void sub_809B69C(CharacterSelect *cs);
void sub_809B6C0(CharacterSelect *cs);
static void Task_CharSelect_FadeIn(void);
void Task_CharSelect_Destroy(void);
void Task_8098DE4(void);
void Task_8098FF0(void);
void Task_8099200(void);
void Task_8099300(void);
void Task_SetupPartnerCharIndices(void);
void Task_8099680(void);
void Task_809A018(void);
bool32 sub_809AC44(CharacterSelect *cs, u8 param1);
void sub_809AF08(CharacterSelect *cs);
void sub_809B094(CharacterSelect *cs);
void sub_809B700(CharacterSelect *cs);
bool32 sub_809B704(CharacterSelect *cs, s16 param1);
bool32 sub_809B32C(CharacterSelect *cs, u8 param1);
bool32 sub_809B3C4(CharacterSelect *cs, u8 param1);
bool32 sub_809B424(CharacterSelect *cs, u8 param1);
bool32 sub_809B470(CharacterSelect *cs, u8 param1);
bool32 sub_809B4BC(CharacterSelect *cs, u8 param1);
bool32 sub_809B548(CharacterSelect *cs, u8 param1);

// returns VRAM tile pointer
void *CreateSomeTask_809BF3C(void *param0, void *param1, void *param2, void *param3, void *tiles);
s16 sub_8023E04(void);
s16 sub_8024074(u8);
s16 sub_80240B4(u8);
s16 sub_80240F4();
void sub_802613C(void);
void CreateNewGamesaveOpening(void);
bool32 sub_809B1B4(CharacterSelect *cs);
bool32 sub_809B25C(CharacterSelect *cs);
bool32 sub_809B41C(CharacterSelect *cs);
void Task_8099758(void);
void Task_80981A8(void);
static void Task_CharSelect_FadeOut(void);
void Task_809AABC(void);
void Task_8099C9C(void);
void Task_8099968(void);
void Task_8099B78(void);
void Task_8099EC8(void);
void Task_809A130(void);
void Task_809A1C4(void);
void Task_809A3BC(void);
void sub_809A50C(CharacterSelect *cs);
void sub_809A644(CharacterSelect *cs);
void Task_809A6C0(void);
void sub_809A808(CharacterSelect *cs);
void sub_809A9A0(CharacterSelect *cs);
void Task_809AA28(void);
bool32 sub_809AD08(CharacterSelect *cs);

extern bool32 sub_8023E80(void);
extern u16 sub_8023EFC(void);
extern void sub_8024068(void);
extern s16 sub_8024130(void);
extern bool32 sub_8024188(u8);
extern u16 sub_80241AC(u8);
extern s16 sub_8024208(void);
extern void sub_80258D4(void);
extern s16 sub_802610C();
extern void CreateTimeRecordScreen(u8 param0);

const u16 gCharSelect3_Tilemaps[CSTMI_COUNT] = { // (comment for clang-format)
    [CSTMI_BACKDROP] = TM_TXT_CHARSELECT_BACKDROP,
    [CSTMI_UNUSED_1] = 0,
    [CSTMI_UNUSED_2] = 0,
    [CSTMI_UNUSED_3] = 0,
    [CSTMI_UNUSED_4] = 0,
    [CSTMI_AFFINE_NAMES + SONIC] = TM_AFF_CHARSELECT_NAME_SONIC,
    [CSTMI_AFFINE_NAMES + CREAM] = TM_AFF_CHARSELECT_NAME_CREAM,
    [CSTMI_AFFINE_NAMES + TAILS] = TM_AFF_CHARSELECT_NAME_TAILS,
    [CSTMI_AFFINE_NAMES + KNUCKLES] = TM_AFF_CHARSELECT_NAME_KNUCKLES,
    [CSTMI_AFFINE_NAMES + AMY] = TM_AFF_CHARSELECT_NAME_AMY,
    [CSTMI_TXTMAP_NAMES + SONIC] = TM_TXT_CHARSELECT_NAME_SONIC,
    [CSTMI_TXTMAP_NAMES + CREAM] = TM_TXT_CHARSELECT_NAME_CREAM,
    [CSTMI_TXTMAP_NAMES + TAILS] = TM_TXT_CHARSELECT_NAME_TAILS,
    [CSTMI_TXTMAP_NAMES + KNUCKLES] = TM_TXT_CHARSELECT_NAME_KNUCKLES,
    [CSTMI_TXTMAP_NAMES + AMY] = TM_TXT_CHARSELECT_NAME_AMY,
    [CSTMI_AFFINE_OK] = TM_AFF_CHARSELECT_OK,
    [CSTMI_AFFINE_QMARKS] = TM_AFF_CHARSELECT_QMARKS,
    [CSTMI_UNUSED_17] = 0
};
const TileInfo2 gTileInfo_CharSelect3_HeaderBackdrop[1] = {
    { .anim = ANIM__ID(SA3, CHARSELECT_HEADER_BACKDROP), .variant = 0, .numTiles = MAX_TILES_VARIANT(ANIM_CHARSELECT_HEADER_BACKDROP, 0) }
};
const TileInfo2 gTileInfo_CharSelect3_TeamDescriptions[47] = {
    [(JAPANESE * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_JP), 0, 40 }, //
    [(JAPANESE * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_JP), 1, 40 }, //
    [(JAPANESE * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_JP), 0, 14 }, //
    [(JAPANESE * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_JP), 1, 16 }, //
    [(JAPANESE * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_JP), 2, 16 }, //
    [(JAPANESE * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_JP), 3, 16 }, //
    [(JAPANESE * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_JP), 4, 20 }, //
    [(JAPANESE * 8) + 7] = { 0, 0, 0 }, //
    [(ENGLISH * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_EN), 0, 48 }, //
    [(ENGLISH * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_EN), 1, 48 }, //
    [(ENGLISH * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 0, 6 }, //
    [(ENGLISH * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 1, 20 }, //
    [(ENGLISH * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 2, 24 }, //
    [(ENGLISH * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 3, 20 }, //
    [(ENGLISH * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 4, 24 }, //
    [(ENGLISH * 8) + 7] = { 0, 0, 0 }, //
    [(GERMAN * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_DE), 0, 50 }, //
    [(GERMAN * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_DE), 1, 50 }, //
    [(GERMAN * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 0, 6 }, //
    [(GERMAN * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_DE), 0, 24 }, //
    [(GERMAN * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_DE), 1, 36 }, //
    [(GERMAN * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_DE), 2, 20 }, //
    [(GERMAN * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_DE), 3, 22 }, //
    [(GERMAN * 8) + 7] = { 0, 0, 0 }, //
    [(FRENCH * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_FR), 0, 40 }, //
    [(FRENCH * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_FR), 1, 34 }, //
    [(FRENCH * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 0, 6 }, //
    [(FRENCH * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_FR), 0, 24 }, //
    [(FRENCH * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_FR), 1, 18 }, //
    [(FRENCH * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_FR), 2, 22 }, //
    [(FRENCH * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_FR), 3, 26 }, //
    [(FRENCH * 8) + 7] = { 0, 0, 0 }, //
    [(SPANISH * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_ES), 0, 36 }, //
    [(SPANISH * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_ES), 1, 38 }, //
    [(SPANISH * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 0, 6 }, //
    [(SPANISH * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_ES), 0, 28 }, //
    [(SPANISH * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_ES), 1, 18 }, //
    [(SPANISH * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_ES), 2, 24 }, //
    [(SPANISH * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_ES), 3, 32 }, //
    [(SPANISH * 8) + 7] = { 0, 0, 0 }, //
    [(ITALIAN * 8) + 0] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_IT), 0, 34 }, //
    [(ITALIAN * 8) + 1] = { ANIM__ID(SA3, CHARSELECT_SELECT_A_CHARACTER_IT), 1, 34 }, //
    [(ITALIAN * 8) + 2] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_EN), 0, 6 }, //
    [(ITALIAN * 8) + 3] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_IT), 0, 20 }, //
    [(ITALIAN * 8) + 4] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_IT), 1, 16 }, //
    [(ITALIAN * 8) + 5] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_IT), 2, 16 }, //
    [(ITALIAN * 8) + 6] = { ANIM__ID(SA3, CHARSELECT_TEAM_DESC_IT), 3, 24 }, //
};
const TileInfo2 gTileInfo_CharSelect3_NameTagNames[] = {
    //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 0, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 4, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 1, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 2, 12 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 3, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 5, 4 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP), 6, 10 }, //
    { 0, 0, 0 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 0, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 4, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 1, 10 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 2, 14 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 3, 8 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 5, 4 }, //
    { ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES), 6, 10 }, //
};
const TileInfo2 gUnknown_080D8EF8[1] = { { ANIM__ID(SA3, CHARSELECT_SINGLE_NAMETAG_BACKDROP), 0, 12 } };
const TileInfo2 gUnknown_080D8F00[1] = { { ANIM__ID(SA3, CHARSELECT_COMBINED_NAMETAG_BACKDROP), 0, 24 } };
const TileInfo2 gUnknown_080D8F08[1] = { { ANIM__ID(SA3, CHARSELECT_ARROW), 0, 16 } };
const TileInfo2 gUnknown_080D8F10[1] = { { ANIM__ID(SA3, CHARSELECT_CROSS), 0, 16 } };
const ECharacters gCharSelect_DisplayOrder[CSLI_COUNT] = {
    [CSLI_SONIC] = SONIC, [CSLI_TAILS] = TAILS, [CSLI_KNUCKLES] = KNUCKLES, [CSLI_CREAM] = CREAM, [CSLI_AMY] = AMY,
};
const u8 gUnknown_080D8F1D[NUM_CHARACTERS * 8][3] = {
    //
    // SONIC
    { 0x00, 0x00, 0x00 }, //
    { 0x57, 0x76, 0x95 }, //
    { 0x55, 0x74, 0x97 }, //
    { 0x58, 0x77, 0x96 }, //
    { 0x5C, 0x7B, 0x96 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // CREAM
    { 0x58, 0x78, 0x97 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x55, 0x75, 0x98 }, //
    { 0x58, 0x78, 0x97 }, //
    { 0x5C, 0x7C, 0x97 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // TAILS
    { 0x59, 0x7B, 0x9A }, //
    { 0x58, 0x7A, 0x97 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x59, 0x7B, 0x9A }, //
    { 0x5D, 0x7F, 0x9A }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // KNUCKLES
    { 0x58, 0x77, 0x96 }, //
    { 0x57, 0x76, 0x96 }, //
    { 0x55, 0x74, 0x97 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x5C, 0x7B, 0x96 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // AMY
    { 0x58, 0x73, 0x92 }, //
    { 0x57, 0x72, 0x92 }, //
    { 0x55, 0x70, 0x93 }, //
    { 0x59, 0x74, 0x93 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
};
const u8 gUnknown_080D8F95[NUM_CHARACTERS * 8][3] = {
    // SONIC
    { 0x00, 0x00, 0x00 }, //
    { 0x5C, 0x78, 0x95 }, //
    { 0x54, 0x6F, 0x94 }, //
    { 0x59, 0x75, 0x94 }, //
    { 0x5F, 0x7C, 0x94 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // CREAM
    { 0x5C, 0x77, 0x94 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x54, 0x6F, 0x94 }, //
    { 0x5A, 0x75, 0x94 }, //
    { 0x5F, 0x7A, 0x93 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // TAILS
    { 0x5B, 0x7F, 0x9C }, //
    { 0x5C, 0x80, 0x9D }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x5A, 0x7E, 0x9C }, //
    { 0x5F, 0x83, 0x9C }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // KNUCKLES
    { 0x5B, 0x79, 0x96 }, //
    { 0x5C, 0x7A, 0x97 }, //
    { 0x54, 0x72, 0x96 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x5F, 0x7D, 0x96 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    // AMY
    { 0x5B, 0x74, 0x91 }, //
    { 0x5B, 0x74, 0x91 }, //
    { 0x53, 0x6C, 0x91 }, //
    { 0x59, 0x72, 0x91 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
    { 0x00, 0x00, 0x00 }, //
};
const u16 gAnnouncerSelect1st[NUM_CHARACTERS] = {
    VOICE__ANNOUNCER__SONIC_LOW, VOICE__ANNOUNCER__TAILS_LOW, VOICE__ANNOUNCER__KNUCKLES_LOW,
    VOICE__ANNOUNCER__CREAM_LOW, VOICE__ANNOUNCER__AMY_LOW,
};
const u16 gAnnouncerSelect2nd[NUM_CHARACTERS] = {
    VOICE__ANNOUNCER__SONIC_HIGH, VOICE__ANNOUNCER__TAILS_HIGH, VOICE__ANNOUNCER__KNUCKLES_HIGH,
    VOICE__ANNOUNCER__CREAM_HIGH, VOICE__ANNOUNCER__AMY_HIGH,
};
const u16 gCharacterSelectedVoices[NUM_CHARACTERS] = {
    VOICE__SONIC__OKAY, VOICE__TAILS__OKAY, VOICE__KNUCKLES__LETS_GO, VOICE__CREAM__HERE_WE_GO, VOICE__AMY__WOOHOO,
};

extern const u8 gPlayerUnlockedMasks[NUM_CHARACTERS];

extern const u8 Tileset_DebugAscii[0x140];
extern const ColorRaw gUnknown_08E2EE50[10][16];
extern const ColorRaw gUnknown_08E2EEF0[16];

void CreateCharacterSelect(ECharSelectCreateIndex createIndex)
{
    struct Task *t;
    CharacterSelect *cs;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;
    t = TaskCreate(Task_CharacterSelectInit, sizeof(CharacterSelect), 0x100U, 0, TaskDestructor_CharacterSelect);

    DmaFill32(3, 0, BG_CHAR_ADDR_FROM_BGCNT(2), 0x40);

    gBgSprites_Unknown1[2] = 0;
    gBgSprites_Unknown2[2][0] = 0;
    gBgSprites_Unknown2[2][1] = 0;
    gBgSprites_Unknown2[2][2] = -1;
    gBgSprites_Unknown2[2][3] = 0x40;
    gBgSprites_Unknown1[1] = 0;
    gBgSprites_Unknown2[1][0] = 0;
    gBgSprites_Unknown2[1][1] = 0;
    gBgSprites_Unknown2[1][2] = -1;
    gBgSprites_Unknown2[1][3] = 0x40;
    gBgSprites_Unknown1[0] = 0;
    gBgSprites_Unknown2[0][0] = 0;
    gBgSprites_Unknown2[0][1] = 0;
    gBgSprites_Unknown2[0][2] = -1;
    gBgSprites_Unknown2[0][3] = 0x40;

    cs = TASK_DATA(t);
    if (createIndex == CSCI_SONIC_FACTORY) {
        cs->unk8 = 1;
        if (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER) {
            cs->createIndex = CSCI_STORY_SINGLE;
        } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
            cs->createIndex = CSCI_STORY_COOP;
        } else if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
            cs->createIndex = CSCI_TIME_ATTACK_RESULTS;
        }
    } else {
        cs->createIndex = createIndex;
        cs->unk8 = 0;
    }

    SetupPositions(cs);
    InitBackgrounds(cs);
    InitSprites(cs);

    m4aMPlayAllStop();
    m4aSongNumStart(MUS_CHARACTER_SELECT);
    gDispCnt |= DISPCNT_WIN0_ON;
    gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    gWinRegs[WINREG_WININ] |= 0x3F;
    gWinRegs[WINREG_WINOUT] |= 0x1F;
    gBldRegs.bldCnt = 0x3FFF;
    gBldRegs.bldY = 0x10;
}

void SetupPositions(CharacterSelect *cs)
{
    s32 playerIndex;
    s32 partnerIndex;
#ifndef NON_MATCHING
    register s32 mask asm("r1");
#else
    s32 mask;
#endif

    cs->language = LOADED_SAVE->language;
    cs->unk3 = 0;
    cs->unk4 = 0;
    cs->listIndex[CS_CHARID_PLAYER] = 0;
    cs->listIndex[CS_CHARID_PARTNER] = 2;
    cs->unkB = 0;
    cs->unkE = 0;
    cs->unk14 = 0;
    cs->qUnk16 = 0;
    cs->unk0 = 0;
    cs->unk9 = 0;
    cs->unkE = 1;
    cs->qFadeBrightness = 0;
    cs->unk12 = 0;
    cs->qBgCharNameScale = Q(16);
    cs->qTxtSelectAPlayerX = Q(DISPLAY_CENTER_X);
    cs->qTxtSelectAPlayerY = Q(17);
    cs->qUnk2C = Q(DISPLAY_CENTER_X);
    cs->qUnk30 = Q(17);
    cs->qUnk44 = Q(0);
    cs->qUnk48 = Q(0);
    cs->qUnk4C = Q(DISPLAY_CENTER_X);
    cs->qUnk50 = Q(DISPLAY_CENTER_Y + 5);
    cs->qUnk54 = Q(201);
    cs->qUnk58 = Q(22);
    cs->qUnk3C = Q(DISPLAY_CENTER_X);
    cs->qUnk40 = Q(DISPLAY_CENTER_Y);
    cs->qUnk34 = Q(DISPLAY_CENTER_X);
    cs->qUnk38 = Q(DISPLAY_CENTER_Y);
    cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(DISPLAY_CENTER_X);
    cs->qNameTagPos[CS_CHARID_PLAYER].y = Q(DISPLAY_HEIGHT - 15);
    cs->qNameTagPos[CS_CHARID_PARTNER].x = Q(DISPLAY_WIDTH + 60);
    cs->qNameTagPos[CS_CHARID_PARTNER].y = Q(DISPLAY_HEIGHT - 15);
    cs->qUnk5C = 0;
    cs->qUnk60 = 0;
    cs->tilesCharacters[CS_CHARID_CHOSEN] = NULL;
    cs->tilesCharacters[CS_CHARID_ACTIVE] = NULL;
    playerIndex = gStageData.playerIndex;
    partnerIndex = (gStageData.playerIndex + 1);
    mask = 1;
    partnerIndex &= mask;
    cs->unkC[PLAYER_1] = gPlayers[playerIndex].charFlags.character;
    cs->unkC[PLAYER_2] = gPlayers[partnerIndex].charFlags.character;
}

static void InitSprites(CharacterSelect *cs)
{
    u8 *vram = OBJ_VRAM0;

    {
        Sprite *s = &cs->sprC4;
        s->tiles = vram;
        vram += 45 * TILE_SIZE_4BPP;
        s->anim = gTileInfo_CharSelect3_HeaderBackdrop[0].anim;
        s->variant = gTileInfo_CharSelect3_HeaderBackdrop[0].variant;
        s->prevVariant = -1;
        s->x = I(cs->qUnk2C);
        s->y = I(cs->qUnk30);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->spr9C;
        s->tiles = vram;
        vram += 50 * TILE_SIZE_4BPP;
        s->anim = gTileInfo_CharSelect3_TeamDescriptions[cs->language * 8].anim;
        s->variant = gTileInfo_CharSelect3_TeamDescriptions[cs->language * 8].variant;
        s->prevVariant = -1;
        s->x = I(cs->qTxtSelectAPlayerX);
        s->y = I(cs->qTxtSelectAPlayerY);
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->spr18C;
        s->tiles = vram;
        vram += 4 * TILE_SIZE_4BPP;
        s->anim = ANIM__ID(SA3, CHARSELECT_NAMETAG_NAMES_JP);
        s->variant = 5;
        s->prevVariant = -1;
        s->x = DISPLAY_CENTER_X;
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->spr74;
        s->tiles = vram;
        vram += 16 * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D8F08[0].anim;
        s->variant = gUnknown_080D8F08[0].variant;
        s->prevVariant = -1;
        s->x = I(cs->qUnk5C);
        s->y = I(cs->qUnk60);
        s->oamFlags = -0x40;
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->sprEC;
        u16 language = (cs->language == 0) ? 0 : 1;
        s32 index = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        s->tiles = vram;
        vram += 14 * TILE_SIZE_4BPP;
        s->anim = gTileInfo_CharSelect3_NameTagNames[index + language * sizeof(TileInfo2)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[index + language * sizeof(TileInfo2)].variant;
        s->prevVariant = -1;
        s->x = I(cs->qNameTagPos[CS_CHARID_PLAYER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->spr13C;
        u16 language = (cs->language == 0) ? 0 : 1;
        s32 index = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        s->tiles = vram;
        vram += 14 * TILE_SIZE_4BPP;
        s->anim = gTileInfo_CharSelect3_NameTagNames[index + language * sizeof(TileInfo2)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[index + language * sizeof(TileInfo2)].variant;
        s->prevVariant = -1;
        s->x = I(cs->qNameTagPos[CS_CHARID_PARTNER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PARTNER].y);
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &cs->sprNameTagBack;
        s->tiles = vram;
        vram += 24 * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D8EF8[0].anim;
        s->variant = gUnknown_080D8EF8[0].variant;
        s->prevVariant = -1;
        s->x = I(cs->qNameTagPos[CS_CHARID_PLAYER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    cs->tilesCharacters[CS_CHARID_ACTIVE] = vram;
}

static void InitBackgrounds(CharacterSelect *cs)
{
    Background *bgA;
    Background *bgB;
    Background *bgC;

    // NOTE: gDispCnt set to DISPCNT_MODE_1

    gBgCntRegs[0] = BGCNT_SCREENBASE(14) | BGCNT_CHARBASE(1) | BGCNT_16COLOR | BGCNT_TXT512x256 | BGCNT_PRIORITY(3);
    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = 0;
    bgA = &cs->bg1B4;
    bgA->graphics.dest = BG_CHAR_ADDR(1);
    bgA->graphics.anim = 0;
    bgA->layoutVram = BG_SCREEN_ADDR(14);
    bgA->unk18 = 0;
    bgA->unk1A = 0;
    bgA->tilemapId = gCharSelect3_Tilemaps[CSTMI_BACKDROP];
    bgA->unk1E = 0;
    bgA->unk20 = 0;
    bgA->unk22 = 0;
    bgA->unk24 = 0;
    bgA->targetTilesX = 360 / TILE_WIDTH;
    bgA->targetTilesY = 160 / TILE_WIDTH;
    cs->bg1B4.paletteOffset = 0;
    bgA->flags = BACKGROUND_FLAGS_BG_ID(0);
    DrawBackground(bgA);

    gBgCntRegs[1] = BGCNT_SCREENBASE(3) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_TXT256x256 | BGCNT_PRIORITY(2);
    gBgScrollRegs[1][0] = 0;
    gBgScrollRegs[1][1] = 0;
    bgB = &cs->bg1F4;
    bgB->graphics.dest = BG_CHAR_ADDR(3);
    bgB->graphics.anim = 0;
    bgB->layoutVram = BG_SCREEN_ADDR(3);
    bgB->unk18 = 0;
    bgB->unk1A = 0;
    bgB->tilemapId = gCharSelect3_Tilemaps[CSTMI_TXTMAP_NAMES + CREAM];
    bgB->unk1E = 0;
    bgB->unk20 = 0;
    bgB->unk22 = 0;
    bgB->unk24 = 0;
    bgB->targetTilesX = 128 / TILE_WIDTH;
    bgB->targetTilesY = 128 / TILE_WIDTH;
    cs->bg1F4.paletteOffset = 0;
    bgB->flags = BACKGROUND_FLAGS_BG_ID(1);
    DrawBackground(bgB);

    gBgCntRegs[2] = BGCNT_SCREENBASE(27) | BGCNT_CHARBASE(2) | BGCNT_256COLOR | BGCNT_AFF128x128 | BGCNT_PRIORITY(1);
    gBgScrollRegs[2][0] = 0;
    gBgScrollRegs[2][1] = 0;
    bgC = &cs->bg234;
    bgC->graphics.dest = BG_CHAR_ADDR(2);
    bgC->graphics.anim = 0;
    bgC->layoutVram = BG_SCREEN_ADDR(27);
    bgC->unk18 = 0;
    bgC->unk1A = 0;
    bgC->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + cs->listIndex[CS_CHARID_PLAYER]];
    bgC->unk1E = 0;
    bgC->unk20 = 0;
    bgC->unk22 = 0;
    bgC->unk24 = 0;
    bgC->targetTilesX = 128 / TILE_WIDTH;
    bgC->targetTilesY = 128 / TILE_WIDTH;
    bgC->paletteOffset = 0;
    bgC->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bgC);
}

void Task_80981A8(void)
{
    s16 pid;
    s16 var_r0;
    struct Task *t;
    s16 playerIndex;

    CharacterSelect *cs = TASK_DATA(gCurTask);

    playerIndex = gStageData.playerIndex;
    if (playerIndex == 0) {
        var_r0 = sub_8024074(0);
    } else {
        var_r0 = sub_8023E04();
    }

    cs->unk9 |= (var_r0 & 0x10);
    if (var_r0 < 0) {
        sub_802613C();
        return;
    }

    if (cs->createIndex == CSCI_STORY_COOP) {
        gPlayers[PLAYER_1].charFlags.character = SONIC;
        gPlayers[PLAYER_1].charFlags.partnerIndex = PLAYER_2;
        gPlayers[PLAYER_2].charFlags.character = TAILS;
        gPlayers[PLAYER_2].charFlags.partnerIndex = PLAYER_1;

        for (pid = 0; pid < 2; pid++) {
            if (playerIndex == pid) {
                gPlayers[pid].charFlags.someIndex = 1;
            } else {
                gPlayers[pid].charFlags.someIndex = 3;
                gPlayers[pid].charFlags.playerIndex = pid;
            }
        }
    } else if (cs->createIndex == CSCI_2) {
        gPlayers[PLAYER_1].charFlags.character = SONIC;
        gPlayers[PLAYER_1].charFlags.partnerIndex = PLAYER_3;
        gPlayers[PLAYER_2].charFlags.character = SONIC;
        gPlayers[PLAYER_2].charFlags.partnerIndex = PLAYER_4;
        gPlayers[PLAYER_3].charFlags.character = TAILS;
        gPlayers[PLAYER_3].charFlags.partnerIndex = PLAYER_1;
        gPlayers[PLAYER_4].charFlags.character = TAILS;
        gPlayers[PLAYER_4].charFlags.partnerIndex = PLAYER_2;

        for (pid = 0; pid < NUM_MULTI_PLAYER_CHARS; pid++) {
            if (playerIndex == pid) {
                gPlayers[pid].charFlags.someIndex = 1;
            } else {
                gPlayers[pid].charFlags.someIndex = 3;
                gPlayers[pid].charFlags.playerIndex = pid;
            }
        }
    }
    gCurTask->main = Task_CharSelect_FadeIn;
}

static void Task_CharSelect_FadeIn(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 playerIndex = gStageData.playerIndex;
    s16 var_r0;

    if ((cs->createIndex != CSCI_STORY_SINGLE) && (cs->createIndex != CSCI_TIME_ATTACK_RESULTS)) {
        if (playerIndex == 0) {
            var_r0 = sub_8024074(0);
        } else {
            var_r0 = sub_8023E04();
        }

        cs->unk9 |= 0x10 & var_r0;
        if (var_r0 < 0) {
            sub_802613C();
            return;
        }
    }

    if (cs->unkE) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FFF;
        gBldRegs.bldY = 0x10;
        cs->qFadeBrightness = Q(16);
        cs->unkE = 0;
    }
    sub_809B13C(cs);

    if (cs->createIndex == CSCI_STORY_SINGLE || cs->createIndex == CSCI_TIME_ATTACK_RESULTS
        || (cs->createIndex == CSCI_STORY_COOP && playerIndex == PLAYER_1) || (cs->createIndex == CSCI_2 && playerIndex <= PLAYER_2)) {
        sub_809B284(cs);
        sub_809AD74(cs);
    }

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness -= Q(1.0);
    } else {
        cs->unkE = 1;
        gBldRegs.bldY = 0;
        gCurTask->main = Task_8098DE4;
    }
}

static void Task_CharSelect_FadeOut(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);

    if (cs->unkE != 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FFF;
        cs->unkE = 0;
        cs->qFadeBrightness = 0;
    }

    sub_809ADF0(cs);
    sub_809B6C0(cs);

    if (cs->unkB > 19) {
        sub_809AFC0(cs);
    } else {
        sub_809AE50(cs);
    }

    if (cs->unkB == 1) {
        sub_809AD74(cs);
    }

    if (cs->unkB == 5) {
        sub_809B234(cs);
        sub_809B1E4(cs);
    } else if (cs->unkB == 8) {
        sub_809B184(cs);
        sub_809B148(cs);
    }

    if (gBldRegs.bldY < 16) {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness += Q(1);
    } else {
        gBldRegs.bldY = 0x10;
        cs->qUnk3C = Q(310);
        cs->qUnk34 = Q(310);
        cs->unkB = 29;
        gCurTask->main = Task_CharSelect_Destroy;
    }
}

void Task_CharSelect_Destroy(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    s32 var_r0;

    switch (cs->unk2) {
        case 2:
            if (cs->unk8 != 0) {
                sub_80986AC(cs);
                return;
            }
            if (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER) {
                var_r0 = CharSelect_DestroyTransition_StorySingleplayer(cs);
            } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
                var_r0 = CharSelect_DestroyTransition_StoryMultiplayer(cs);
            } else if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
                var_r0 = CharSelect_DestroyTransition_TimeAttacks(cs);
            } else {
                case 3:
                    var_r0 = CharSelect_DestroyTransition_Cancel(cs);
            }

            if (var_r0 == 1) {
                return;
            }

            break;
        case 4:
            sub_802613C();
            break;

        default:
            MultiSioStop();
            MultiSioInit(0);
            gMultiSioEnabled = 0;
            CreateMainMenu(1, 0);
            break;
    }

    TaskDestroy(gCurTask);
}

void sub_80986AC(CharacterSelect *cs)
{
    SetDefaultDisplaySettings();

    if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        u8 charPlayer;
        u8 charPartner;
        s16 playerIndex = gStageData.playerIndex;
        s16 partnerIndex = (playerIndex + 1);
        partnerIndex &= 1;

        if (playerIndex == PLAYER_1) {
            charPlayer = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
            charPartner = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        } else {
            charPlayer = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
            charPartner = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        }

        gPlayers[playerIndex].callback = NULL;
        gPlayers[playerIndex].charFlags.partnerIndex = partnerIndex;
        gPlayers[playerIndex].charFlags.character = charPlayer;
        gPlayers[playerIndex].charFlags.someIndex = 1;
        gPlayers[partnerIndex].callback = NULL;
        gPlayers[partnerIndex].charFlags.someIndex = 3;
        gPlayers[partnerIndex].charFlags.playerIndex = partnerIndex;
        gPlayers[partnerIndex].charFlags.partnerIndex = playerIndex;
        gPlayers[partnerIndex].charFlags.character = charPartner;
        gPlayers[PLAYER_3].callback = NULL;
        gPlayers[PLAYER_3].charFlags.someIndex = 0;
        gPlayers[PLAYER_4].callback = NULL;
        gPlayers[PLAYER_4].charFlags.someIndex = 0;
    } else {
        gStageData.playerIndex = 0;
        gPlayers[PLAYER_1].callback = NULL;
        gPlayers[PLAYER_1].charFlags.partnerIndex = PLAYER_2;
        gPlayers[PLAYER_1].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        gPlayers[PLAYER_1].charFlags.someIndex = 1;
        gPlayers[PLAYER_2].callback = NULL;
        gPlayers[PLAYER_2].charFlags.partnerIndex = PLAYER_1;
        gPlayers[PLAYER_2].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        gPlayers[PLAYER_2].charFlags.someIndex = 2;
        gPlayers[PLAYER_3].callback = NULL;
        gPlayers[PLAYER_3].charFlags.someIndex = 0;
        gPlayers[PLAYER_4].callback = NULL;
        gPlayers[PLAYER_4].charFlags.someIndex = 0;
    }

    WarpToMap(COURSE_INDEX(ZONE_1, ACT_SONIC_FACTORY), 0);
}

bool32 CharSelect_DestroyTransition_StorySingleplayer(CharacterSelect *cs)
{
    gStageData.playerIndex = PLAYER_1;
    sub_800214C();
    gStageData.difficulty = LOADED_SAVE->difficulty;

    gPlayers[PLAYER_1].callback = NULL;
    gPlayers[PLAYER_1].charFlags.partnerIndex = PLAYER_2;
    gPlayers[PLAYER_1].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    gPlayers[PLAYER_1].charFlags.someIndex = 1;
    gPlayers[PLAYER_2].callback = NULL;
    gPlayers[PLAYER_2].charFlags.partnerIndex = PLAYER_1;
    gPlayers[PLAYER_2].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    gPlayers[PLAYER_2].charFlags.someIndex = 2;
    gPlayers[PLAYER_3].callback = NULL;
    gPlayers[PLAYER_3].charFlags.someIndex = 0;
    gPlayers[PLAYER_4].callback = NULL;
    gPlayers[PLAYER_4].charFlags.someIndex = 0;

    // TODO: This referencing Tileset_DebugAscii does not make much sense.
    //       Seems like there were multiple different pieces of removed debug data at that place?
    DmaCopy16(3, &Tileset_DebugAscii, OBJ_VRAM0 + 0x7EC0, sizeof(Tileset_DebugAscii));

    SetDefaultDisplaySettings();

    if (LOADED_SAVE->unk34 & 1) {
        WarpToMap(LEVEL_INDEX(LOADED_SAVE->continueZone, ACT_HUB), 0);
        return TRUE;
    } else {
        CreateNewGamesaveOpening();
        return FALSE;
    }
}

bool32 CharSelect_DestroyTransition_StoryMultiplayer(CharacterSelect *cs)
{
    Player *players;
    Player *player;
    Player *partner;
    s16 playerIndex;
    s16 partnerIndex;
    u8 charPlayer;
    u8 charPartner;

    playerIndex = gStageData.playerIndex;
    partnerIndex = (playerIndex + 1) & 1;
    if (playerIndex == 0) {
        charPlayer = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        charPartner = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    } else {
        charPlayer = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        charPartner = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    }
    sub_800214C();
    gStageData.difficulty = LOADED_SAVE->difficulty;

    players = &gPlayers[0];
    player = &players[playerIndex];
    player->callback = NULL;
    player->charFlags.partnerIndex = partnerIndex;
    player->charFlags.character = charPlayer;
    player->charFlags.someIndex = 1;

    partner = &gPlayers[partnerIndex];
    partner->callback = NULL;
    partner->charFlags.someIndex = 3;
    partner->charFlags.playerIndex = partnerIndex;
    partner->charFlags.partnerIndex = playerIndex;
    partner->charFlags.character = charPartner;

    gPlayers[PLAYER_3].callback = NULL;
    gPlayers[PLAYER_3].charFlags.someIndex = 0;
    gPlayers[PLAYER_4].callback = NULL;
    gPlayers[PLAYER_4].charFlags.someIndex = 0;
    SetDefaultDisplaySettings();
    WarpToMap(LEVEL_INDEX(ZONE_1, ACT_HUB), 0);

    return TRUE;
}

bool32 CharSelect_DestroyTransition_TimeAttacks(CharacterSelect *cs)
{
    gStageData.playerIndex = PLAYER_1;

    gPlayers[PLAYER_1].callback = NULL;
    gPlayers[PLAYER_1].charFlags.partnerIndex = 1;
    gPlayers[PLAYER_1].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    gPlayers[PLAYER_1].charFlags.someIndex = 1;
    gPlayers[PLAYER_2].callback = NULL;
    gPlayers[PLAYER_2].charFlags.partnerIndex = 0;
    gPlayers[PLAYER_2].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    gPlayers[PLAYER_2].charFlags.someIndex = 2;
    gPlayers[PLAYER_3].callback = NULL;
    gPlayers[PLAYER_3].charFlags.someIndex = 0;
    gPlayers[PLAYER_4].callback = NULL;
    gPlayers[PLAYER_4].charFlags.someIndex = 0;

    if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK) {
        sub_800214C();

        // TODO:
        // This looks like a macro, otherwise it wouldn't be identical to the above block...
        gPlayers[PLAYER_1].callback = NULL;
        gPlayers[PLAYER_1].charFlags.partnerIndex = 1;
        gPlayers[PLAYER_1].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        gPlayers[PLAYER_1].charFlags.someIndex = 1;
        gPlayers[PLAYER_2].callback = NULL;
        gPlayers[PLAYER_2].charFlags.partnerIndex = 0;
        gPlayers[PLAYER_2].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        gPlayers[PLAYER_2].charFlags.someIndex = 2;
        gPlayers[PLAYER_3].callback = NULL;
        gPlayers[PLAYER_3].charFlags.someIndex = 0;
        gPlayers[PLAYER_4].callback = NULL;
        gPlayers[PLAYER_4].charFlags.someIndex = 0;

        SetDefaultDisplaySettings();
        CreateTimeRecordScreen(1);
    } else if (CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        SetDefaultDisplaySettings();
        CreateTimeRecordScreen(2);
    }

    return FALSE;
}

bool32 CharSelect_DestroyTransition_Cancel(CharacterSelect *cs)
{
    s32 playerIndex = gStageData.playerIndex;
    s32 partnerIndex = (playerIndex + 1) % 2u;

    m4aSongNumStart(SE_ABORT);
    gPlayers[playerIndex].charFlags.character = cs->unkC[PLAYER_1];
    gPlayers[partnerIndex].charFlags.character = cs->unkC[PLAYER_2];

    if (cs->unk8 != 0) {
        SetDefaultDisplaySettings();
        WarpToMap(LEVEL_INDEX(ZONE_1, ACT_SONIC_FACTORY), 0);
        return TRUE;
    } else {
        MultiSioStop();
        MultiSioInit(0);
        gMultiSioEnabled = 0;

        if (cs->unk8 != 0) {
            SetDefaultDisplaySettings();
            WarpToMap(LEVEL_INDEX(ZONE_1, ACT_SONIC_FACTORY), 0);
            return TRUE;
        }
    }

    if (cs->createIndex == CSCI_STORY_SINGLE) {
        if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK) {
            CreateMainMenu(0, 5);
        } else if (CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
            CreateMainMenu(1, 5);
        } else {
            CreateMainMenu(0, 0);
        }
    } else if (cs->createIndex == CSCI_STORY_COOP) {
        CreateMainMenu(1, 4);
    } else if (cs->createIndex == CSCI_TIME_ATTACK_RESULTS) {
        CreateMainMenu(0, 5);
    }

    return FALSE;
}

void Task_8098DE4(void)
{
    s16 temp_r0_4;
    s16 temp_r2;
    s16 temp_r2_2;
    s16 var_r0;
    s32 var_r3;
#ifndef BUG_FIX
    s16 var_r6;
#else
    // TODO: Maybe a different init value?
    s16 var_r6 = 0;
#endif
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    s32 temp_r1;
    u8 temp_r3;
    s16 playerIndex;
    u8 var_r0_3;
    void (*var_r0_2)(u16);
    CharacterSelect *cs = TASK_DATA(gCurTask);

    playerIndex = gStageData.playerIndex;
    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (cs->createIndex == CSCI_STORY_SINGLE || cs->createIndex == CSCI_TIME_ATTACK_RESULTS
        || (cs->createIndex == CSCI_STORY_COOP && playerIndex == PLAYER_1)
        || (((cs->createIndex == CSCI_2) && (playerIndex == PLAYER_1 || playerIndex == PLAYER_2)))) {
        sub_809B284(cs);
        sub_809AD74(cs);
    }
    gDispCnt &= ~DISPCNT_BG1_ON;

    CS_SIO_CHECK_A(var_r6, playerIndex);

    if (((cs->createIndex == CSCI_STORY_SINGLE) || (cs->createIndex == CSCI_TIME_ATTACK_RESULTS))
        || ((cs->createIndex == CSCI_STORY_COOP) && (playerIndex == PLAYER_1))
        || ((cs->createIndex == CSCI_2) && (playerIndex == PLAYER_1 || playerIndex == PLAYER_2))) {
        if (((cs->createIndex == CSCI_STORY_SINGLE) || (cs->createIndex == CSCI_TIME_ATTACK_RESULTS)) && (B_BUTTON & gPressedKeys)) {
            m4aSongNumStart(SE_ABORT);
            cs->unk2 = 3;
            cs->unkB = 2;
            gCurTask->main = Task_CharSelect_FadeOut;
            return;
        } else {
            if (DPAD_SIDEWAYS & gRepeatedKeys) {
                m4aSongNumStart(SE_CHARSELECT_SLIDE);
                sub_80992A8(cs);
                gCurTask->main = Task_8098FF0;
            } else if (A_BUTTON & gPressedKeys) {
                ECharacters character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
                if (LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character]) {
                    m4aSongNumStart(gCharacterSelectedVoices[cs->listIndex[CS_CHARID_PLAYER]]);
                    sub_809B5D0(cs);
                    gCurTask->main = Task_8099300;
                }
            }
        }
    } else if (cs->createIndex == CSCI_STORY_COOP) {
        temp_r2 = (s16)var_r6;
        if ((temp_r2 & 0x10) || (0x10 & cs->unk9)) {
            sub_809B5D0(cs);
            gCurTask->main = Task_8099300;
            return;
        }
        temp_r1 = cs->unk3;
        if ((temp_r1 != temp_r2 - 1) && ((s32)temp_r2 > 0) && ((s32)temp_r2 <= 5)) {
            temp_r2_2 = temp_r2 - 1;
            if (temp_r1 < (s32)temp_r2_2) {
                if ((temp_r1 < 2) && ((s32)(temp_r1 + 2) < (s32)temp_r2_2)) {
                    var_r3 = 2;
                } else {
                    var_r3 = 1;
                }
            } else {
                if ((temp_r1 > 2) && ((s32)(temp_r1 - 2) > (s32)temp_r2_2)) {
                    var_r3 = 1;
                } else {
                    var_r3 = 2;
                }
            }
            if (var_r3 == 1) {
                cs->unk1 = 0;
            } else {
                cs->unk1 = 1;
            }
            cs->unk4 = var_r6 - 1;
            gCurTask->main = Task_8098FF0;
        }
    }
}

void Task_8098FF0()
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif
    u8 var_r5;
    s32 playerIndex;

    CharacterSelect *cs = TASK_DATA(gCurTask);

    var_r5 = 0;
    playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_A(var_r0, playerIndex);

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);
    sub_809B234(cs);
    sub_809B2E4(cs);

    if (cs->unk1 == 0) {
        var_r5 = sub_809B638(cs);
    }
    if (cs->unk1 == 1) {
        var_r5 = sub_809B668(cs);
    }
    if (var_r5 != 0) {
        sub_80990B0(cs);
        gCurTask->main = Task_8099200;
    }
}

void sub_80990B0(CharacterSelect *cs)
{
    Background *bg = &cs->bg234;
    u8 character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(27);
    bg->unk18 = 0;
    bg->unk1A = 0;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
        bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_QMARKS];
    } else {
        bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + character];
    }
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bg);

    cs->qUnk40 = Q(DISPLAY_CENTER_Y);
    cs->unkB = 4;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
        if (FLAGS_20000 & gFlags) {
            CopyObjPaletteMasked(&gUnknown_08E2EEF0[0], 0x60U, 16);
        } else {
            DmaCopy16(3, &gUnknown_08E2EEF0[0], &gObjPalette[3 * (16 * sizeof(u16))], 0x20U);
            gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
        }
    } else if (FLAGS_20000 & gFlags) {
        CopyObjPaletteMasked(&gUnknown_08E2EE50[character][0], 3 * (16 * sizeof(u16)), ARRAY_COUNT(gUnknown_08E2EE50[character]));
    } else {
        DmaCopy16(3, &gUnknown_08E2EE50[character][0], &gObjPalette[3 * (16 * sizeof(u16))], (16 * sizeof(u16)));
        gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
    }
    gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
}

void Task_8099200(void)
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif

    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;
    s32 playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_A(var_r0, playerIndex);

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);
    sub_809B2AC(cs);

    if ((sub_809B148(cs) == TRUE) && (sub_809B184(cs) == TRUE)) {
        cs->qUnk5C = 0;
        gCurTask->main = Task_8098DE4;
    }
}

void sub_80992A4(void) { }

void sub_80992A8(CharacterSelect *cs)
{
    cs->unk4 = cs->unk3;

    if (DPAD_RIGHT & gRepeatedKeys) {
        if (cs->unk4 > 3U) {
            cs->unk4 = 0;
        } else {
            cs->unk4++;
        }

        cs->unk1 = 0;
        cs->unkB = 6;
    }

    if (DPAD_LEFT & gRepeatedKeys) {
        if (cs->unk4 == 0) {
            cs->unk4 = 4;
        } else {
            cs->unk4--;
        }

        cs->unk1 = 1;
        cs->unkB = 7;
    }
}

void Task_8099300()
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif
    Player *temp_r1;
    Sprite *s;
    u8 temp_r0;
    u8 temp_r2;
    s32 playerIndex;
    CharacterSelect *cs = TASK_DATA(gCurTask);

    playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_B(var_r0, playerIndex);

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (cs->unkB < 13) {
        gDispCnt |= DISPCNT_BG1_ON;

        if (cs->unkB <= 12) {
            cs->unkB = 12;
            cs->qUnk34 = cs->qUnk3C;
            cs->qUnk38 = cs->qUnk40;
            cs->listIndex[CS_CHARID_PLAYER] = cs->unk3;
            CreateSomeTask_809BF3C(&cs->listIndex[CS_CHARID_PLAYER], &cs->unkB, &cs->qUnk34, &cs->qUnk38,
                                   cs->tilesCharacters[CS_CHARID_CHOSEN]);
            cs->qUnk4C = Q(300);
        }
    }
    s = &cs->spr9C;
    temp_r2 = cs->unkB - 11;
    s->anim = gTileInfo_CharSelect3_TeamDescriptions[temp_r2 + cs->language * 8].anim;
    s->variant = gTileInfo_CharSelect3_TeamDescriptions[temp_r2 + cs->language * 8].variant;
    UpdateSpriteAnimation(s);

    if (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER || CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK
        || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        gPlayers->charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        gCurTask->main = Task_SetupPartnerCharIndices;
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        gPlayers[gStageData.playerIndex].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        gCurTask->main = Task_SetupPartnerCharIndices;
    }
}

void Task_SetupPartnerCharIndices()
{
    Background *bg;
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif
    u8 character;
    u8 i;
    CharacterSelect *cs = TASK_DATA(gCurTask);

    s32 playerIndex = gStageData.playerIndex;
    CS_SIO_CHECK_B(var_r0, playerIndex);

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    cs->unk3 = 0;
    for (i = 0; i < 4; i++) {
        if (cs->unk3 != cs->listIndex[CS_CHARID_PLAYER]) {
            if (cs->unk3 < CSLI_COUNT) {
                break;
            }
        } else {
            cs->unk3++;
        }
    }

    cs->unk4 = cs->unk3;
    cs->listIndex[CS_CHARID_PARTNER] = cs->unk3;
    character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    cs->qUnk3C = Q(310);
    cs->qUnk40 = Q(80);
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
        if (FLAGS_20000 & gFlags) {
            CopyObjPaletteMasked(&gUnknown_08E2EEF0[0], 0x70U, 0x10U);
        } else {
            DmaCopy16(3, &gUnknown_08E2EEF0[0], &gObjPalette[0x70], 32);
            gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
        }
    } else if (FLAGS_20000 & gFlags) {
        CopyObjPaletteMasked(&gUnknown_08E2EE50[character][0], 0x70U, 0x10U);
    } else {
        DmaCopy16(3, &gUnknown_08E2EE50[character], &gObjPalette[0x70], 32);
        gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
    }
    gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
    cs->spr13C.prevVariant = -1;
    bg = &cs->bg234;
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(27);
    bg->unk18 = 0;
    bg->unk1A = 0;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
        bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_QMARKS];
    } else {
        bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + character];
    }
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bg);
    gCurTask->main = Task_8099680;
}

void Task_8099680(void)
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif

    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;
    u8 playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_C(var_r0, playerIndex);

    cs->unkB = 12;

    if (sub_809AC44(cs, 0) == 1) {
        var_r5++;
    }
    if (sub_809B32C(cs, 0) == 1) {
        var_r5++;
    }
    if (sub_809B3C4(cs, 0) == 1) {
        var_r5++;
    }

    sub_809B41C(cs);
    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (var_r5 == 3) {
        cs->unkB = 14;
        gCurTask->main = Task_8099758;
    }
}

void Task_8099758(void)
{
    s16 temp_r2;
    s16 temp_r2_2;
    s16 var_r0;
    s32 var_r3;
#ifndef BUG_FIX
    s16 var_r6;
#else
    // TODO: Maybe a different init value?
    s16 var_r6 = 0;
#endif
    s16 temp_r1;
    s16 playerIndex;
    CharacterSelect *cs = TASK_DATA(gCurTask);

    playerIndex = gStageData.playerIndex;
    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (cs->createIndex == CSCI_STORY_SINGLE || cs->createIndex == CSCI_TIME_ATTACK_RESULTS
        || (cs->createIndex == CSCI_STORY_COOP && playerIndex == PLAYER_2)
        || (((cs->createIndex == CSCI_2) && (playerIndex == PLAYER_3 || playerIndex == PLAYER_4)))) {
        sub_809B284(cs);
        sub_809AD74(cs);
    }

    CS_SIO_CHECK_C(var_r6, playerIndex);

    if (((cs->createIndex == CSCI_STORY_SINGLE) || (cs->createIndex == CSCI_TIME_ATTACK_RESULTS))
        || ((cs->createIndex == CSCI_STORY_COOP) && (playerIndex == PLAYER_2))
        || ((cs->createIndex == CSCI_2) && (playerIndex == PLAYER_3 || playerIndex == PLAYER_4))) {
        if (((cs->createIndex == CSCI_STORY_SINGLE) || (cs->createIndex == CSCI_TIME_ATTACK_RESULTS)) && (B_BUTTON & gPressedKeys)) {
            m4aSongNumStart(SE_ABORT);
            cs->unkB = 19;
            gCurTask->main = Task_809AABC;
            return;
        } else {
            if (DPAD_SIDEWAYS & gRepeatedKeys) {
                m4aSongNumStart(SE_CHARSELECT_SLIDE);
                sub_8099C34(cs);
                gCurTask->main = Task_8099968;
            } else if (A_BUTTON & gPressedKeys) {
                s32 unlockIndex = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
                if (LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[unlockIndex]) {
                    m4aSongNumStart(gCharacterSelectedVoices[cs->listIndex[CS_CHARID_PARTNER]]);
                    cs->unkB = 20;

                    if (gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]]
                        == gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]]) {
                        sub_802613C();
                        return;
                    }

                    gCurTask->main = Task_8099C9C;
                }
            }
        }
    } else if (cs->createIndex == CSCI_STORY_COOP) {
        temp_r2 = (s16)var_r6;
        if ((temp_r2 & 0x10)) {
            cs->unkB = 20;
            gCurTask->main = Task_8099C9C;
            return;
        }
        temp_r1 = cs->unk3;
        if ((cs->unk3 != temp_r2 - 1) && ((s32)temp_r2 > 0) && ((s32)temp_r2 <= 5)) {
            temp_r2_2 = temp_r2 - 1;
            if (temp_r1 < (s32)temp_r2_2) {
                if ((temp_r1 < 2) && ((s32)(temp_r1 + 2) < (s32)temp_r2_2)) {
                    var_r3 = 2;
                } else {
                    var_r3 = 1;
                }
            } else {
                if ((temp_r1 > 2) && ((s32)(temp_r1 - 2) > (s32)temp_r2_2)) {
                    var_r3 = 1;
                } else {
                    var_r3 = 2;
                }
            }
            if (var_r3 == 1) {
                cs->unk1 = 0;
            } else {
                cs->unk1 = 1;
            }
            cs->unk4 = var_r6 - 1;
            gCurTask->main = Task_8099968;
        }
    }
}

// NOTE: Similar to Task_SetupPartnerCharIndices
void Task_8099968(void)
{
    Background *bg;
    u16 *var_r0_2;
    s16 var_r0;
    u16 var_r0_3;
    u16 var_r2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 character;
    u8 var_r1;
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r6 = 0;

    s16 playerIndex = gStageData.playerIndex;
    CS_SIO_CHECK_C(var_r0, playerIndex);

    if (sub_809B32C(cs, 1) == 1) {
        var_r6++;
    }

    if (sub_809B25C(cs) == 1) {
        var_r6++;
    }
    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (var_r6 == 2) {
        cs->unk3 = cs->unk4;
        cs->qUnk3C = Q(330);
        cs->listIndex[CS_CHARID_PARTNER] = cs->unk3;
        cs->qUnk40 = Q(80);
        cs->unkB = 4;
        cs->qUnk4C = Q(320);
        character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];

        if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
            if (FLAGS_20000 & gFlags) {
                CopyObjPaletteMasked(&gUnknown_08E2EEF0[0], 0x70U, 0x10U);
            } else {
                DmaCopy16(3, &gUnknown_08E2EEF0[0], &gObjPalette[0x70], 32);
                gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
            }
        } else {
            if (FLAGS_20000 & gFlags) {
                CopyObjPaletteMasked(&gUnknown_08E2EE50[character][0], 0x70U, 0x10U);
            } else {
                DmaCopy16(3, &gUnknown_08E2EE50[character], &gObjPalette[0x70], 32);
                gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
            }
        }
        gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
        cs->unkB = 14;

        bg = &cs->bg234;
        bg->graphics.dest = BG_CHAR_ADDR(2);
        bg->graphics.anim = 0;
        bg->layoutVram = BG_SCREEN_ADDR(27);
        bg->unk18 = 0;
        bg->unk1A = 0;
        if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
            bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_QMARKS];
        } else {
            bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + character];
        }
        bg->unk1E = 0;
        bg->unk20 = 0;
        bg->unk22 = 0;
        bg->unk24 = 0;
        bg->targetTilesX = 128 / TILE_WIDTH;
        bg->targetTilesY = 128 / TILE_WIDTH;
        bg->paletteOffset = 0;
        bg->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
        DrawBackground(bg);

        gCurTask->main = Task_8099B78;
    }
}

void Task_8099B78(void)
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;
    s16 playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_C(var_r0, playerIndex);

    if (sub_809B32C(cs, 0) == 1) {
        var_r5++;
    }

    if (sub_809B1B4(cs) == 1) {
        var_r5++;
    }
    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);
    if (var_r5 == 2) {
        cs->qUnk5C = 0;
        cs->unkB = 14;
        gCurTask->main = Task_8099758;
    }
}

void sub_8099C34(CharacterSelect *cs)
{
    cs->unk4 = cs->unk3;

    if (DPAD_RIGHT & gRepeatedKeys) {
        do {
            if (cs->unk4 >= 4) {
                cs->unk4 = 0;
            } else {
                cs->unk4++;
            }
        } while (cs->unk4 == cs->listIndex[CS_CHARID_PLAYER]);

        cs->unk1 = 0;
        cs->unkB = 15;
    }

    if (DPAD_LEFT & gRepeatedKeys) {
        do {
            if (cs->unk4 == 0) {
                cs->unk4 = 4;
            } else {
                cs->unk4--;
            }
        } while (cs->unk4 == cs->listIndex[CS_CHARID_PLAYER]);

        cs->unk1 = 1;
        cs->unkB = 16;
    }
}

void Task_8099C9C()
{
    Background *bg;
    CharacterSelect *cs = TASK_DATA(gCurTask);
    s16 playerIndex = gStageData.playerIndex;
    s32 character;
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif

    CS_SIO_CHECK_D(var_r0, playerIndex);

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    gBgSprites_Unknown1[2] = 0;
    gBgSprites_Unknown2[2][0] = 0;
    gBgSprites_Unknown2[2][1] = 0;
    gBgSprites_Unknown2[2][2] = 0xFF;
    gBgSprites_Unknown2[2][3] = 0x40;
    cs->qUnk4C = Q(142);
    cs->qUnk50 = Q(22);
    gBgScrollRegs[2][0] = +142;
    gBgScrollRegs[2][1] = -22;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_0;
    gBgCntRegs[2] = BGCNT_SCREENBASE(27) | BGCNT_CHARBASE(2) | BGCNT_TXT256x256 | BGCNT_16COLOR | BGCNT_PRIORITY(1);
    bg = &cs->bg234;
    character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(27);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_TXTMAP_NAMES + character];
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    cs->bg234.paletteOffset = 0;
    bg->flags = BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bg);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER || CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK
        || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        gPlayers[PLAYER_2].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        gCurTask->main = Task_8099EC8;
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        s16 playerIndex = (gStageData.playerIndex + 1) % 2u;
        gPlayers[playerIndex].charFlags.character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        gCurTask->main = Task_8099EC8;
    }
}

void Task_8099E44()
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;

    if (sub_809B424(cs, 0) == 1) {
        var_r5 += 1;
    }
    if (sub_809B470(cs, 0) == 1) {
        var_r5 += 1;
    }
    if (sub_809B4BC(cs, 0) == 1) {
        var_r5 += 1;
    }
    if (sub_809B548(cs, 0) == 1) {
        var_r5 += 1;
    }

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B094(cs);

    if (var_r5 == 4) {
        gCurTask->main = Task_8099EC8;
    }
}

void Task_8099EC8(void)
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif

    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;
    s16 playerIndex = gStageData.playerIndex;

    if (cs->unkE) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[WINREG_WININ] |= 0x3F;
        gWinRegs[WINREG_WINOUT] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        cs->qFadeBrightness = Q(0);
        cs->unkE = 0;
    }

    CS_SIO_CHECK_D(var_r0, playerIndex);

    if (sub_809B424(cs, 0) == 1) {
        var_r5++;
    }
    if (sub_809B470(cs, 0) == 1) {
        var_r5++;
    }
    if (sub_809B4BC(cs, 0) == 1) {
        var_r5++;
    }
    if (sub_809B548(cs, 0) == 1) {
        var_r5++;
    }
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B094(cs);

    if (gBldRegs.bldY < 0x10) {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness += Q(1);
    } else if (var_r5 == 4) {
        gBldRegs.bldY = 0x10;
        cs->unkB = 22;
        sub_809A9A0(cs);
        sub_809A808(cs);
        cs->qUnk58 = 0xE00;
        gCurTask->main = Task_809A018;
    }
}

void Task_809A018()
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif
    CharacterSelect *cs = TASK_DATA(gCurTask);
    s16 playerIndex = gStageData.playerIndex;

    if (cs->unkE != 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[WINREG_WININ] |= 0x3F;
        gWinRegs[WINREG_WINOUT] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        gBldRegs.bldY = 0x10;
        cs->qFadeBrightness = Q(16);
        cs->unkE = 0;
    }

    CS_SIO_CHECK_D(var_r0, playerIndex);

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AFC0(cs);
    sub_809B6C0(cs);
    sub_809B69C(cs);

    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness -= Q(1);
    } else {
        cs->unkE = 1;
        gBldRegs.bldY = 0;
        if (cs->createIndex == CSCI_STORY_COOP) {
            gCurTask->main = Task_809A130;
        } else {
            gCurTask->main = Task_809A1C4;
        }
    }
}

void Task_809A130(void)
{
#ifndef BUG_FIX
    s16 var_r0;
#else
    // TODO: Maybe a different init value?
    s16 var_r0 = 0;
#endif

    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;
    s32 playerIndex = gStageData.playerIndex;

    CS_SIO_CHECK_D(var_r0, playerIndex);

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AFC0(cs);
    sub_809B6C0(cs);
    sub_809B69C(cs);

    if (var_r0 & 0x10) {
        gCurTask->main = Task_809A1C4;
    }
}

void Task_809A1C4(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    s16 playerIndex = gStageData.playerIndex;

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AFC0(cs);
    sub_809B6C0(cs);
    sub_809B69C(cs);

    if (cs->unk14 == 0) {
        m4aSongNumStart(gAnnouncerSelect1st[cs->listIndex[CS_CHARID_PLAYER]]);
    } else if (cs->unk14 == 60) {
        m4aSongNumStart(VOICE__ANNOUNCER__AND);
    } else if (cs->unk14 == 90) {
        m4aSongNumStart(gAnnouncerSelect2nd[cs->listIndex[CS_CHARID_PARTNER]]);
    }

    cs->unk14++;
    if (cs->createIndex == CSCI_STORY_COOP) {
        if (playerIndex == PLAYER_1) {
            if ((A_BUTTON & gPressedKeys) || (START_BUTTON & gPressedKeys)) {
                if (sub_802610C() >= 0) {
                    sub_8024130();
                    cs->unk2 = 2;
                    cs->unkB = 23;
                    gCurTask->main = Task_CharSelect_FadeOut;
                } else {
                    sub_802613C();
                }
            } else if (cs->unk14 >= 121) {
                if (sub_8024130() != 0) {
                    cs->unk2 = 2;
                    cs->unkB = 23;
                    gCurTask->main = Task_CharSelect_FadeOut;
                } else {
                    cs->unk14 = 121;
                }
            }
        } else {
            s16 temp_r0_2 = sub_8024208();
            if (temp_r0_2 < 0) {
                sub_802613C();
            } else if (temp_r0_2 == 0) {
                if (cs->unk14 >= 121) {
                    cs->unk14 = 121;
                }
            } else {
                cs->unk2 = 2;
                cs->unkB = 23;
                gCurTask->main = Task_CharSelect_FadeOut;
            }
        }
    } else if ((A_BUTTON & gPressedKeys) || (START_BUTTON & gPressedKeys) || (cs->unk14 > 120)) {
        cs->unk2 = 2;
        cs->unkB = 23;
        gCurTask->main = Task_CharSelect_FadeOut;
    }
}

void Task_809A2E8(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);

    if (cs->unkE) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[WINREG_WININ] |= 0x3F;
        gWinRegs[WINREG_WINOUT] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        cs->unkE = 0;
        cs->qFadeBrightness = Q(0);
    }

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AFC0(cs);
    sub_809B6C0(cs);
    sub_809B69C(cs);

    if (gBldRegs.bldY > 0xFU) {
        gBldRegs.bldY = 0x10;
        cs->unk14 = 0;
        cs->qUnk3C = Q(310);
        cs->qUnk34 = Q(310);
        cs->unkB = 29;
        sub_809A50C(cs);
        gCurTask->main = Task_809A3BC;
    } else {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness += Q(1);

        if ((cs->createIndex == CSCI_STORY_COOP) && !sub_809AD08(cs)) {
            sub_802613C();
        }
    }
}

void Task_809A3BC(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);

    CreateSomeTask_809BF3C(&cs->listIndex[CS_CHARID_PLAYER], &cs->unkB, &cs->qUnk34, &cs->qUnk38, cs->tilesCharacters[CS_CHARID_CHOSEN]);
    CreateSomeTask_809BF3C(&cs->unk3, &cs->unkB, &cs->qUnk3C, &cs->qUnk40, cs->tilesCharacters[CS_CHARID_ACTIVE]);
    cs->unkB = 0xE;
    sub_809A644(cs);
    cs->qUnk34 = Q(90);
    cs->qUnk3C = Q(150);
    cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(95);
    cs->qNameTagPos[CS_CHARID_PARTNER].x = Q(145);
    cs->qUnk54 = Q(201);
    cs->qUnk58 = Q(22);
    cs->qUnk4C = Q(120);

    {
        ECharacters character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        if (FLAGS_20000 & gFlags) {
            CopyObjPaletteMasked(gUnknown_08E2EE50[character], 6 * PALETTE_LEN_4BPP, 0x10U);
        } else {
            DmaCopy16(3, &gUnknown_08E2EE50[character][0], &gObjPalette[6 * PALETTE_LEN_4BPP], (16 * sizeof(u16)));
            gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
        }

        character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
        if (FLAGS_20000 & gFlags) {
            CopyObjPaletteMasked(gUnknown_08E2EE50[character], 7 * PALETTE_LEN_4BPP, 0x10U);
        } else {
            DmaCopy16(3, &gUnknown_08E2EE50[character][0], &gObjPalette[7 * PALETTE_LEN_4BPP], (16 * sizeof(u16)));
            gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
        }
    }
    gCurTask->main = Task_809A6C0;
}

void sub_809A50C(CharacterSelect *cs)
{
    Background *bg;
    Background *bg1F4;
    u16 var_r0;
    u8 charPlayer;
    s32 charPartner;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;

    gBgSprites_Unknown1[1] = 0;
    gBgSprites_Unknown2[1][0] = 0;
    gBgSprites_Unknown2[1][1] = 0;
    gBgSprites_Unknown2[1][2] = 0xFF;
    gBgSprites_Unknown2[1][3] = 0x40;
    gBgCntRegs[1] = BGCNT_SCREENBASE(3) | BGCNT_CHARBASE(3) | BGCNT_PRIORITY(2);
    gBgScrollRegs[1][0] = 0;
    gBgScrollRegs[1][1] = 0;
    bg1F4 = &cs->bg1F4;
    charPlayer = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    bg1F4->graphics.dest = BG_CHAR_ADDR(3);
    bg1F4->graphics.anim = 0;
    bg1F4->layoutVram = BG_SCREEN_ADDR(3);
    bg1F4->unk18 = 0;
    bg1F4->unk1A = 0;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[charPlayer])) {
        bg1F4->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_QMARKS];
    } else {
        bg1F4->tilemapId = gCharSelect3_Tilemaps[CSTMI_TXTMAP_NAMES + charPlayer];
    }
    bg1F4->unk1E = 0;
    bg1F4->unk20 = 0;
    bg1F4->unk22 = 0;
    bg1F4->unk24 = 0;
    bg1F4->targetTilesX = 128 / TILE_WIDTH;
    bg1F4->targetTilesY = 128 / TILE_WIDTH;
    bg1F4->paletteOffset = 0;
    bg1F4->flags = BACKGROUND_FLAGS_BG_ID(1);
    DrawBackground(bg1F4);

    gBgCntRegs[2] = BGCNT_SCREENBASE(27) | BGCNT_CHARBASE(2) | BGCNT_256COLOR | BGCNT_AFF128x128 | BGCNT_PRIORITY(1);
    gBgScrollRegs[2][0] = 0;
    gBgScrollRegs[2][1] = 0;

    bg = &cs->bg234;
    charPartner = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(27);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + charPartner];
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bg);
}

void sub_809A644(CharacterSelect *cs)
{
    Sprite *s;
    Sprite *s2;
    u8 temp_r2;

    s = &cs->sprNameTagBack;
    s->anim = gUnknown_080D8EF8[0].anim;
    s->variant = gUnknown_080D8EF8[0].variant;
    s->prevVariant = -1;
    s->x = I(cs->qNameTagPos[CS_CHARID_PLAYER].x);
    s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
    s->oamFlags = SPRITE_OAM_ORDER(1);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = SPRITE_FLAG_MASK_18;
    UpdateSpriteAnimation(s);

    s2 = &cs->spr9C;
    temp_r2 = cs->unkB - 13;
    s2->anim = gTileInfo_CharSelect3_TeamDescriptions[temp_r2 + (cs->language * 8)].anim;
    s2->variant = gTileInfo_CharSelect3_TeamDescriptions[temp_r2 + (cs->language * 8)].variant;
    UpdateSpriteAnimation(s2);
}

void Task_809A6C0(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 var_r5 = 0;

    u16 temp_r7;

    if (cs->unkE != 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[WINREG_WININ] |= 0x3F;
        gWinRegs[WINREG_WINOUT] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        gBldRegs.bldY = 0x10;
        cs->qFadeBrightness = 0x1000;
        cs->unkE = 0;
    }

    if ((cs->createIndex == CSCI_STORY_COOP) && !sub_809AD08(cs)) {
        sub_802613C();
        return;
    }

    sub_809B13C(cs);
    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (sub_809B424(cs, 1) == 1) {
        var_r5++;
    }
    if (sub_809B470(cs, 1) == 1) {
        var_r5++;
    }
    if (sub_809B4BC(cs, 1) == 1) {
        var_r5++;
    }
    if (sub_809B548(cs, 1) == 1) {
        var_r5++;
    }

    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = I(cs->qFadeBrightness);
        cs->qFadeBrightness -= Q(1);
    } else if (var_r5 == 4) {
        cs->unkB = 14;
        if (cs->createIndex == CSCI_STORY_COOP) {
            sub_809B700(cs);
        }
        if (sub_809B704(cs, 0xEU)) {
            cs->unkE = 1;
            gBldRegs.bldY = 0;
            gCurTask->main = Task_8099758;
        }
    }
}

void sub_809A808(CharacterSelect *cs)
{
    Sprite *temp_r0_2;
    Sprite *spr9C = &cs->spr9C;
    s32 var_r2;
    u8 temp_r2 = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    u8 temp_r0 = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];

    if ((temp_r2 == 0) || (temp_r0 == 0)) {
        if ((temp_r2 == 2) || (temp_r0 == 2)) {
            var_r2 = 4;
        } else if ((temp_r2 == 3) || (temp_r0 == 3)) {
            var_r2 = 6;
        } else if ((temp_r2 == 4) || (temp_r0 == 4)) {
            var_r2 = 3;
        } else {
            var_r2 = 2;
        }
    } else if (((temp_r2 == 4) && (temp_r0 == 1)) || ((temp_r2 == 1) && (temp_r0 == 4))) {
        var_r2 = 5;
    } else {
        var_r2 = 2;
    }
    spr9C->anim = gTileInfo_CharSelect3_TeamDescriptions[var_r2 + (cs->language * 8)].anim;
    spr9C->variant = gTileInfo_CharSelect3_TeamDescriptions[var_r2 + (cs->language * 8)].variant;
    UpdateSpriteAnimation(spr9C);

    {
        Sprite *s = &cs->sprNameTagBack;
        s->anim = gUnknown_080D8F00[0].anim;
        s->variant = gUnknown_080D8F00[0].variant;
        s->prevVariant = -1;
        s->x = I(cs->qNameTagPos[CS_CHARID_PLAYER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }
}

UNUSED
void sub_809A8D0(CharacterSelect *cs, u8 param1)
{
    Background *bg;

    gDispCnt |= DISPCNT_BG1_ON;

    gBgCntRegs[1] = BGCNT_SCREENBASE(3) | BGCNT_CHARBASE(3) | BGCNT_256COLOR | BGCNT_PRIORITY(0);
    gBgScrollRegs[1][0] = 0;
    gBgScrollRegs[1][1] = 0;
    bg = &cs->bg1F4;
    bg->graphics.dest = BG_CHAR_ADDR(3);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(3);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = gCharSelect3_Tilemaps[param1 - 2];
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = 5;
    DrawBackground(bg);

    if (param1 == 4 || param1 == 6 || param1 == 3) {
        if (gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]] == 0) {
            cs->qBgCharNameScale = +Q(16);
        } else {
            cs->qBgCharNameScale = -Q(16);
        }
    } else if (param1 == 5) {
        if (gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]] == 1) {
            cs->qBgCharNameScale = +Q(16);
        } else {
            cs->qBgCharNameScale = -Q(16);
        }
    }

    cs->unk12 = 0;
}

void sub_809A9A0(CharacterSelect *cs)
{
    Background *bg;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;

    gBgCntRegs[2] = BGCNT_SCREENBASE(27) | BGCNT_CHARBASE(2) | BGCNT_256COLOR | BGCNT_PRIORITY(1);
    gBgScrollRegs[2][0] = 0;
    gBgScrollRegs[2][1] = 0;
    cs->qUnk4C = Q(120);
    cs->qUnk50 = Q(85);
    bg = &cs->bg234;
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(27);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_OK];
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 128 / TILE_WIDTH;
    bg->targetTilesY = 128 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = BACKGROUND_FLAG_4 | BACKGROUND_FLAGS_BG_ID(2);
    DrawBackground(bg);
}

void Task_809AA28(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);

    if (cs->unkB > 11) {
        cs->unkB = 1;
        cs->qUnk3C = Q(DISPLAY_CENTER_X);
        cs->qUnk40 = Q(DISPLAY_CENTER_Y);
        cs->unk3 = cs->listIndex[CS_CHARID_PLAYER];
    }

    {
        Sprite *s = &cs->spr9C;
        s->anim = gTileInfo_CharSelect3_TeamDescriptions[cs->language * 8].anim;
        s->variant = gTileInfo_CharSelect3_TeamDescriptions[cs->language * 8].variant;
        UpdateSpriteAnimation(s);
    }

    cs->unkB = 4;
    cs->unk12 = 0;
    cs->qUnk4C = Q(120);
    cs->qUnk50 = Q(85);
    gCurTask->main = Task_8098DE4;
}

void Task_809AABC(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    Background *temp_r3;
    u8 var_r0_2;
    u32 temp_r2;
    u8 character;

    sub_809ADF0(cs);
    sub_809AE50(cs);
    sub_809AF08(cs);
    sub_809B69C(cs);
    sub_809B6C0(cs);
    sub_809B32C(cs, 1);
    sub_809B13C(cs);
    sub_809B3C4(cs, 1);
    sub_809B41C(cs);

    if (sub_809AC44(cs, 1) == 1) {
        cs->qUnk34 = Q(320);
        cs->unk3 = cs->listIndex[CS_CHARID_PLAYER];
        cs->unkB = 31;
        cs->qUnk3C = Q(DISPLAY_CENTER_X);
        cs->qUnk40 = Q(DISPLAY_CENTER_Y);
        temp_r3 = &cs->bg234;
        character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
        temp_r3->graphics.dest = BG_CHAR_ADDR(2);
        temp_r3->graphics.anim = 0;
        temp_r3->layoutVram = BG_SCREEN_ADDR(27);
        temp_r3->unk18 = 0;
        temp_r3->unk1A = 0;
        if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
            temp_r3->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_QMARKS];
        } else {
            temp_r3->tilemapId = gCharSelect3_Tilemaps[CSTMI_AFFINE_NAMES + character];
        }
        temp_r3->unk1E = 0;
        temp_r3->unk20 = 0;
        temp_r3->unk22 = 0;
        temp_r3->unk24 = 0;
        temp_r3->targetTilesX = 128 / TILE_WIDTH;
        temp_r3->targetTilesY = 128 / TILE_WIDTH;
        temp_r3->paletteOffset = 0;
        temp_r3->flags = 6;
        DrawBackground(temp_r3);

        cs->qNameTagPos[CS_CHARID_PARTNER].y = Q(145);
        gCurTask->main = Task_809AA28;
    } else if ((cs->createIndex == CSCI_STORY_COOP) && (sub_809AD08(cs) == 0)) {
        sub_802613C();
    } else {
        u32 pressedA = gPressedKeys & A_BUTTON;
#ifndef NON_MATCHING
        register u32 r0 asm("r0");
#else
        u32 r0;
#endif
        temp_r2 = cs->createIndex;
        if (pressedA) {
            r0 = temp_r2;
            if ((r0 != 0) && (r0 != 3)) {
                var_r0_2 = (u32)(0 - (gMultiSioStatusFlags & 0x80)) >> 0x1F;
            } else {
                var_r0_2 = 1;
            }
            if (var_r0_2 != 0) {
                cs->unkB = 0xC;
#ifndef NON_MATCHING
                asm("lsl %0, %1, #24\n"
                    "lsr %0, %0, #24\n"
                    : "=r"(r0)
                    : "r"(temp_r2));
#else
                r0 = (u8)temp_r2;
#endif
                if (r0 == 1) {
                    sub_809B700(cs);
                }
                gCurTask->main = Task_8099680;
                return;
            }
        }
#ifndef NON_MATCHING
        asm("lsl %0, %1, #24\n"
            "lsr %0, %0, #24\n"
            : "=r"(r0)
            : "r"(temp_r2));
        asm("" ::"r"(r0));
#else
        r0 = (u8)temp_r2;
#endif
    }
}

bool32 sub_809AC44(CharacterSelect *cs, u8 param1)
{
    s32 qDelta;

    u8 count = 0;

    if (param1 != 0) {
        qDelta = -Q(7.875);

        if (cs->qUnk34 < Q(120)) {
            cs->qUnk34 += Q(6);
            cs->qUnk54 -= Q(6);
        } else {
            cs->qUnk34 = Q(120);
            cs->qUnk54 = Q(201);
            count += 1;
        }

        if (cs->qUnk44 > 0) {
            cs->qUnk44 += qDelta;
            if (cs->qUnk44 < 0) {
                cs->qUnk44 = 0;
            }
        } else {
            cs->qUnk44 = Q(0);
            count += 1;
        }
    } else {
        qDelta = +Q(7.875);

        if (I(cs->qUnk34) > 60) {
            cs->qUnk34 -= Q(6);
            cs->qUnk54 += Q(6);
        } else {
            cs->qUnk34 = Q(60);
            cs->qUnk54 = Q(261);
            count += 1;
        }

        if (cs->qUnk44 < Q(120)) {
            cs->qUnk44 += qDelta;
            if (cs->qUnk44 > Q(120)) {
                cs->qUnk44 = Q(120);
            }
        } else {
            cs->qUnk44 = Q(120);
            count += 1;
        }
    }
    if (count == 2) {
        return TRUE;
    } else {
        return FALSE;
    }
}

bool32 sub_809AD08(CharacterSelect *cs)
{
    s32 var_r0;
    s32 var_r2 = 0x20;

    if ((cs->createIndex == CSCI_STORY_COOP) && ((u32)gStageData.playerIndex > 1)) {
        var_r2 = 0x22;
    }

    if (0x80 & gMultiSioStatusFlags) {
        if (!(gMultiSioStatusFlags & 2)) {
            var_r2 = 0x21;
        }
    } else {
        if (!(gMultiSioStatusFlags & 1)) {
            var_r2 = 0x21;
        }
    }

    if (var_r2 == 0x21) {
        cs->qUnk16++;
    }

    if (cs->qUnk16 >= 120) {
        switch (var_r2) {
            case 32:
                return 1;
            case 33:
                return 0;
            case 34:
                return 0;
        }
        cs->qUnk16 = 0;
        return 1;
    }

    return 1;
}

void sub_809AD74(CharacterSelect *cs)
{
    s16 var_r0;
    s32 var_r1;
    s32 xa, xb;
    u32 var_r0_2;
    u8 i;

    Sprite *s = &cs->spr74;
    u32 max = 2;
    if (cs->unkB > 13) {
        var_r1 = 180;
    } else {
        var_r1 = 120;
    }

    i = 0;
    xa = -40 + var_r1;
    xb = +40 + var_r1;

    for (; i < max; i++) {
        if (i != 0) {
            s->x = xa - I(cs->qUnk5C);
        } else {
            s->x = xb + I(cs->qUnk5C);
        }
        s->y = I(cs->qUnk60);

        if (i != 0) {
            SPRITE_FLAG_SET(s, X_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        }
        DisplaySprite(s);
    }
}

void sub_809ADF0(CharacterSelect *cs)
{
    Sprite *s;
    u32 var_r0;

    u8 i;
    for (i = 0; i < 2; i++) {
        s = &cs->sprC4;
        s->x = I(cs->qUnk2C);
        s->y = I(cs->qUnk30);

        if (i != 0) {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        } else {
            SPRITE_FLAG_SET(s, X_FLIP);
        }
        DisplaySprite(s);
    }

    s = &cs->spr9C;
    s->x = I(cs->qTxtSelectAPlayerX);
    s->y = I(cs->qTxtSelectAPlayerY);
    DisplaySprite(s);
}

void sub_809AE50(CharacterSelect *cs)
{
    Sprite *s;
    u32 temp_r3;
    u8 temp_r1;
    u8 temp_r2;
    u8 i;

    for (i = 0; i < 2; i++) {
        s = &cs->sprNameTagBack;
        s->x = I(cs->qNameTagPos[CS_CHARID_PLAYER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        s->palId = 0;
        if (i != 0) {
            SPRITE_FLAG_SET(s, X_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        }
        DisplaySprite(s);
    }

    temp_r1 = cs->language;
    temp_r3 = (u32)((0 - temp_r1) | temp_r1) >> 0x1F;
    temp_r2 = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];
    s = &cs->sprEC;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[temp_r2])) {
        s->anim = gTileInfo_CharSelect3_NameTagNames[6 + (temp_r3 * 8)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[6 + (temp_r3 * 8)].variant;
    } else {
        s->anim = gTileInfo_CharSelect3_NameTagNames[temp_r2 + (temp_r3 * 8)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[temp_r2 + (temp_r3 * 8)].variant;
    }
    s->x = (s16)((s32)cs->qNameTagPos[CS_CHARID_PLAYER].x >> 8);
    s->y = (s16)((s32)cs->qNameTagPos[CS_CHARID_PLAYER].y >> 8);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_809AF08(CharacterSelect *cs)
{
    Sprite *s;
    u32 temp_r3;
    u32 var_r0;
    u8 lang;
    ECharacters character;
    u8 i;

    for (i = 0; i < 2; i++) {
        s = &cs->sprNameTagBack;
        s->x = I(cs->qNameTagPos[CS_CHARID_PARTNER].x);
        s->y = I(cs->qNameTagPos[CS_CHARID_PARTNER].y);
        s->palId = 1;
        if (i != 0) {
            SPRITE_FLAG_SET(s, X_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        }
        DisplaySprite(s);
    }

    lang = cs->language;
    temp_r3 = (u32)((0 - lang) | lang) >> 0x1F;
    character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PARTNER]];

    s = &cs->spr13C;
    if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[character])) {
        s->anim = gTileInfo_CharSelect3_NameTagNames[6 + (temp_r3 * 8)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[6 + (temp_r3 * 8)].variant;
    } else {
        s->anim = gTileInfo_CharSelect3_NameTagNames[character + (temp_r3 * 8)].anim;
        s->variant = gTileInfo_CharSelect3_NameTagNames[character + (temp_r3 * 8)].variant;
    }
    s->x = I(cs->qNameTagPos[CS_CHARID_PARTNER].x);
    s->y = I(cs->qNameTagPos[CS_CHARID_PARTNER].y);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_809AFC0(CharacterSelect *cs)
{
    u8 *var_r0;
    Sprite *s;
    s32 var_r1;
    u32 var_r0_2;
    u8 temp_r1;
    u8 temp_r2;
    u8 i;
    const u8(*temp_r7)[3];

    temp_r1 = cs->listIndex[CS_CHARID_PLAYER];
    temp_r2 = cs->listIndex[CS_CHARID_PARTNER];

    if (cs->language != JAPANESE) {
        temp_r7 = &gUnknown_080D8F95[((temp_r1 * 8) + temp_r2)];
    } else {
        temp_r7 = &gUnknown_080D8F1D[((temp_r1 * 8) + temp_r2)];
    }

    for (i = 0; i < 2; i++) {
        s = &cs->sprNameTagBack;
        s->x = DISPLAY_CENTER_X;
        s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
        if (i != 0) {
            SPRITE_FLAG_SET(s, X_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        }
        DisplaySprite(s);
    }

    s = &cs->sprEC;
    s->x = (*temp_r7)[0];
    s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    s = &cs->spr18C;
    s->x = (*temp_r7)[1];
    s->y = I(cs->qNameTagPos[CS_CHARID_PLAYER].y);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    s = &cs->spr13C;
    s->x = (*temp_r7)[2];
    s->y = I(cs->qNameTagPos[CS_CHARID_PARTNER].y);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_809B094(CharacterSelect *cs)
{
    gBgScrollRegs[0][0] = +I(cs->qUnk44);
    gBgScrollRegs[0][1] = +I(cs->qUnk48);
    gBgScrollRegs[1][0] = +I(cs->qUnk54);
    gBgScrollRegs[1][1] = -I(cs->qUnk58);
    gBgScrollRegs[2][0] = +I(cs->qUnk4C);
    gBgScrollRegs[2][1] = -I(cs->qUnk50);
}

void Task_CharacterSelectInit(void)
{
    CharacterSelect *cs = TASK_DATA(gCurTask);
    u8 temp_r0;
    void (*var_r0)();

    cs->tilesCharacters[CS_CHARID_CHOSEN] = CreateSomeTask_809BF3C(&cs->unk3, &cs->unkB, &cs->qUnk3C, &cs->qUnk40, cs->tilesCharacters[0]);

    if (cs->createIndex == CSCI_STORY_COOP) {
        sub_8024068();
        gCurTask->main = Task_80981A8;
    } else if (cs->createIndex == CSCI_2) {
        sub_80258D4();
        gCurTask->main = Task_80981A8;
    } else {
        gCurTask->main = Task_CharSelect_FadeIn;
    }
}

bool32 sub_809B13C(CharacterSelect *cs)
{
    cs->unk12 += 0xC0;
    return TRUE;
}

bool32 sub_809B148(CharacterSelect *cs)
{
    s32 centerX = DISPLAY_CENTER_X;

    if (cs->unk1 == 0) {
        cs->qUnk3C -= Q(14);
        if (cs->qUnk3C <= Q(centerX)) {
            cs->qUnk3C = Q(centerX);
            return 1;
        }
    } else {
        cs->qUnk3C += Q(14);
        if (cs->qUnk3C >= Q(centerX)) {
            cs->qUnk3C = Q(centerX);
            return 1;
        }
    }

    return 0;
}

u32 sub_809B184(CharacterSelect *cs)
{
    if (cs->qNameTagPos[CS_CHARID_PLAYER].y <= Q(145)) {
        cs->qNameTagPos[CS_CHARID_PLAYER].y = Q(145);
        return 1;
    }

    cs->qNameTagPos[CS_CHARID_PLAYER].y -= Q(6);
    if (cs->qNameTagPos[CS_CHARID_PLAYER].y < Q(145)) {
        cs->qNameTagPos[CS_CHARID_PLAYER].y = Q(145);
    }

    return 0;
}

u32 sub_809B1B4(CharacterSelect *cs)
{
    s32 temp_r1;
    s32 temp_r1_2;

    temp_r1 = cs->qNameTagPos[CS_CHARID_PARTNER].y;
    if (temp_r1 <= Q(145)) {
        cs->qNameTagPos[CS_CHARID_PARTNER].y = Q(145);
        return 1;
    }
    temp_r1_2 = temp_r1 + 0xFFFFFA00;
    cs->qNameTagPos[CS_CHARID_PARTNER].y = temp_r1_2;
    if (temp_r1_2 <= 0x90FF) {
        cs->qNameTagPos[CS_CHARID_PARTNER].y = Q(145);
    }
    return 0;
}

bool32 sub_809B1E4(CharacterSelect *cs)
{
    if (cs->unk1 == 0) {
        cs->qUnk3C -= Q(14);
        if (cs->qUnk3C <= -Q(90)) {
            cs->qUnk3C = +Q(300);
            return TRUE;
        }
    } else {
        cs->qUnk3C += Q(14);
        if (cs->qUnk3C >= Q(330)) {
            cs->qUnk3C = -Q(60);
            return TRUE;
        }
    }

    return FALSE;
}

bool32 sub_809B234(CharacterSelect *cs)
{
    if (cs->qNameTagPos[CS_CHARID_PLAYER].y < Q(180)) {
        cs->qNameTagPos[CS_CHARID_PLAYER].y += Q(6);
        return FALSE;
    } else {
        cs->qNameTagPos[CS_CHARID_PLAYER].y = Q(180);
        return TRUE;
    }
}

bool32 sub_809B25C(CharacterSelect *cs)
{
    if (cs->qNameTagPos[CS_CHARID_PARTNER].y < Q(180)) {
        cs->qNameTagPos[CS_CHARID_PARTNER].y += Q(6);
        return FALSE;
    } else {
        cs->qNameTagPos[CS_CHARID_PARTNER].y = Q(180);
        return TRUE;
    }
}

bool32 sub_809B284(CharacterSelect *cs)
{
    if (cs->qUnk5C < Q(5)) {
        cs->qUnk5C += Q(0.25);
    } else {
        cs->qUnk5C = 0;
    }
    cs->qUnk60 = Q(90);

    return TRUE;
}

void sub_809B2AC(CharacterSelect *cs)
{
    s32 center = DISPLAY_CENTER_X;

    if (cs->unk1 == 0) {
        cs->qUnk4C -= Q(14);
        if (cs->qUnk4C <= Q(center)) {
            cs->qUnk4C = Q(center);
        }
    } else {
        cs->qUnk4C += Q(14);
        if (cs->qUnk4C >= Q(center)) {
            cs->qUnk4C = Q(center);
        }
    }
}

void sub_809B2E4(CharacterSelect *cs)
{
    if (cs->unk1 == 0) {
        cs->qUnk4C -= Q(14);
        if (cs->qUnk4C <= -Q(90)) {
            cs->qUnk4C = Q(300);
        }
    } else {
        cs->qUnk4C += Q(14);
        if (cs->qUnk4C >= Q(330)) {
            cs->qUnk4C = -Q(60);
        }
    }
}

bool32 sub_809B32C(CharacterSelect *cs, u8 param1)
{
    s32 r0 = Q(5);
    s32 r4 = Q(3.75);
    s32 r3 = r0 + r4;
    s32 r5 = Q(3.25);
    r4 = r0 + r5;

    if (param1 != 0) {
        if (cs->qUnk3C >= Q(300)) {
            cs->qUnk3C = Q(300);
            return TRUE;
        }

        cs->qUnk3C += r3;
        if (cs->qUnk3C > Q(300)) {
            cs->qUnk3C = Q(300);
        }
        cs->qUnk4C += Q(8.25);
        if (cs->qUnk4C > Q(300)) {
            cs->qUnk4C = Q(300);
        }
    } else {
        if (cs->qUnk3C <= Q(180)) {
            cs->qUnk3C = Q(180);
            return TRUE;
        }

        cs->qUnk3C -= Q(8.75);
        if (cs->qUnk3C < Q(180)) {
            cs->qUnk3C = Q(180);
        }

        cs->qUnk4C -= Q(8.25);
        if (cs->qUnk4C < Q(110)) {
            cs->qUnk4C = Q(110);
        }
    }

    return FALSE;
}

u32 sub_809B3C4(CharacterSelect *cs, u8 param1)
{
    s32 var_r3 = 0;

    if (param1 != 0) {
        if (cs->qNameTagPos[CS_CHARID_PLAYER].x < Q(120)) {
            cs->qNameTagPos[CS_CHARID_PLAYER].x += Q(6.0625);
        } else {
            cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(120);
            var_r3 = 1;
        }
    } else if (cs->qNameTagPos[CS_CHARID_PLAYER].x > Q(60)) {
        cs->qNameTagPos[CS_CHARID_PLAYER].x -= Q(6.0625);
    } else {
        cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(60);
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        return 0;
    }
    return 1;
}

bool32 sub_809B41C(CharacterSelect *cs)
{
    cs->qNameTagPos[CS_CHARID_PARTNER].x = cs->qUnk3C;
    return TRUE;
}

u32 sub_809B424(CharacterSelect *cs, u8 param1)
{
    if (param1 == 0) {
        if (cs->qUnk34 < Q(90)) {
            s32 r0 = 3;
#ifndef NON_MATCHING
            asm("" ::"r"(r0));
#endif
            r0 = Q(r0);
            cs->qUnk34 += Q(3);
        } else {
            cs->qUnk34 = Q(90);
            return 1;
        }
    } else {
        if (cs->qUnk34 <= Q(60)) {
            cs->qUnk34 = Q(60);
            return 1;
        } else {
            cs->qUnk34 -= Q(3);
        }
    }

    return 0;
}

bool32 sub_809B470(CharacterSelect *cs, u8 param1)
{
    s32 temp_r0;
    s32 temp_r1;
    s32 var_r0;

    if (param1 == 0) {
        temp_r0 = cs->qUnk3C;
        if (cs->qUnk3C > Q(150)) {
            cs->qUnk3C -= Q(3);
        } else {
            cs->qUnk3C = Q(150);
            return 1;
        }
    } else {
        s32 r0;
        if (cs->qUnk3C >= Q(180)) {
            cs->qUnk3C = Q(180);
            return 1;
        }
        r0 = 3;
#ifndef NON_MATCHING
        asm("" ::"r"(r0));
#endif
        r0 = Q(r0);
        cs->qUnk3C += r0;
    }

    return 0;
}

u32 sub_809B4BC(CharacterSelect *cs, u8 param1)
{
    u8 var_r3 = 0;
    s32 r4 = 3;

    if (param1 == 0) {
        if (cs->qNameTagPos[CS_CHARID_PLAYER].x < Q(95)) {
            cs->qNameTagPos[CS_CHARID_PLAYER].x += Q(r4);
        } else {
            cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(95);
            var_r3 = 1;
        }

        if (cs->qUnk54 > Q(201)) {
            cs->qUnk54 -= Q(r4);
        } else {
            cs->qUnk54 = Q(201);
            var_r3 += 1;
        }
    } else {
        if (cs->qNameTagPos[CS_CHARID_PLAYER].x > Q(60)) {
            cs->qNameTagPos[CS_CHARID_PLAYER].x -= Q(3);
        } else {
            cs->qNameTagPos[CS_CHARID_PLAYER].x = Q(60);
            var_r3 = 1;
        }

        if (cs->qUnk54 < Q(261)) {
            cs->qUnk54 += Q(r4);
        } else {
            cs->qUnk54 = Q(261);
            var_r3 += 1;
        }
    }

    if (var_r3 == 2) {
        return 1;
    } else {
        return 0;
    }
}

u32 sub_809B548(CharacterSelect *cs, u8 param1)
{
    u8 var_r3 = 0;
    s32 r4 = 3;

    if (param1 == 0) {
        if (cs->qNameTagPos[CS_CHARID_PARTNER].x > Q(145)) {
            cs->qNameTagPos[CS_CHARID_PARTNER].x -= Q(3);
        } else {
            cs->qNameTagPos[CS_CHARID_PARTNER].x = Q(145);
            var_r3 += 1;
        }
        if (cs->qUnk4C >= Q(201)) {
#ifndef NON_MATCHING
            register s32 v asm("r0");
            asm("mov %0, #0xC9\n"
                "lsl %0, #8"
                : "=r"(v));
#else
            s32 v = Q(201);
#endif

            cs->qUnk4C = v;
            var_r3 += 1;
        } else {
            cs->qUnk4C += Q(r4);
        }
    } else {
        if (cs->qNameTagPos[CS_CHARID_PARTNER].x < Q(180)) {
            cs->qNameTagPos[CS_CHARID_PARTNER].x = cs->qNameTagPos[CS_CHARID_PARTNER].x + Q(r4);
        } else {
            cs->qNameTagPos[CS_CHARID_PARTNER].x = Q(180);
            var_r3 += 1;
        }

        if (cs->qUnk4C < Q(180)) {
            cs->qUnk4C += Q(r4);
        } else {
            cs->qUnk4C = Q(180);
            var_r3 += 1;
        }
    }

    if (var_r3 == 2) {
        return 1;
    } else {
        return 0;
    }
}

void sub_809B5D0(CharacterSelect *cs)
{
    Background *bg = &cs->bg1F4;
    s16 character = gCharSelect_DisplayOrder[cs->listIndex[CS_CHARID_PLAYER]];

    gDispCnt |= DISPCNT_BG1_ON;

    bg->graphics.dest = BG_CHAR_ADDR(3);
    bg->layoutVram = BG_SCREEN_ADDR(3);
    bg->tilemapId = gCharSelect3_Tilemaps[CSTMI_TXTMAP_NAMES + character];
    bg->flags = 1;
    DrawBackground(bg);
    cs->unkB = 3;
    if (cs->createIndex == CSCI_STORY_COOP) {
        sub_809B700(cs);
    }
}

u32 sub_809B638(CharacterSelect *cs)
{
    u32 result = 0;
    if (cs->qUnk3C == Q(330)) {
        result = 1;
    } else {
        if (sub_809B1E4(cs) == 1) {
            cs->unk3 = cs->unk4;
            result = 1;
            cs->qUnk3C = Q(330);
            cs->listIndex[CS_CHARID_PLAYER] = cs->unk3;
        }
    }

    return result;
}

bool32 sub_809B668(CharacterSelect *cs)
{
    bool32 result = FALSE;

    if (cs->qUnk3C == -Q(90)) {
        result = TRUE;
    } else {
        if (sub_809B1E4(cs) == 1) {
            cs->unk3 = cs->unk4;
            result = TRUE;
            cs->qUnk3C = -Q(90);
            cs->listIndex[CS_CHARID_PLAYER] = cs->unk4;
        }
    }
    return result;
}

void sub_809B69C(CharacterSelect *cs)
{
    gBgScrollRegs[0][0] = +I(cs->qUnk44);
    gBgScrollRegs[0][1] = +I(cs->qUnk48);
    gBgScrollRegs[1][0] = +I(cs->qUnk54);
    gBgScrollRegs[1][1] = -I(cs->qUnk58);
}

void sub_809B6C0(CharacterSelect *cs)
{
    SA2_LABEL(sub_8003EE4)
    ((u16)cs->unk12 >> 6, (s32)((u16)cs->qBgCharNameScale << 0x10) >> 0x14, 0x100, 0x40, 0x40, (s32)(cs->qUnk4C << 8) >> 0x10,
     (s32)(cs->qUnk50 << 8) >> 0x10, gBgAffineRegs);
}

void sub_809B700(CharacterSelect *cs) { }

bool32 sub_809B704(CharacterSelect *cs, s16 param1)
{
    s32 zero = 0;

    if ((cs->createIndex == CSCI_STORY_SINGLE) || (cs->createIndex == CSCI_TIME_ATTACK_RESULTS)) {
        return 1;
    }
    if ((zero == param1) && (zero == cs->unkB)) {
        return 1;
    }
    return 0;
}

u32 sub_809B730(CharacterSelect *cs)
{
    if ((cs->createIndex != CSCI_STORY_SINGLE) && (cs->createIndex != CSCI_TIME_ATTACK_RESULTS)) {
        return (u32)(-(gMultiSioStatusFlags & 0x80)) >> 0x1F;
    }
    return 1;
}

void TaskDestructor_CharacterSelect(Task *t)
{
    CharacterSelect *cs = TASK_DATA(t);
    VramFree(cs->sprC4.tiles);
}
