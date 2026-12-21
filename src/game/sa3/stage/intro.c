#include "global.h"
#include "core.h"
#include "color.h"
#include "flags.h"
#include "malloc_ewram.h"
#include "malloc_vram.h"
#include "code_0_1.h"
#include "multi_sio_stuff.h"
#include "game/notification_text.h"
#include "game/screen_fade.h"
#include "game/shared/stage/player.h"
#include "game/save.h"
#include "game/sa3/stage/stage.h"
#include "constants/animations.h"
#include "constants/move_states.h"

#define ACT_EMBLEM_INIT_X (DISPLAY_WIDTH - 40)
#define ACT_EMBLEM_INIT_Y (DISPLAY_HEIGHT - 10)

extern ColorRaw Palette_unknown_354[]; // Pal of Tilemap 354

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ int_vcount unk1;
    /* 0x02 */ int_vcount unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u16 unk4;
    /* 0x08 */ Background bg;
    /* 0x48 */ Sprite s;
} StageIntro_70; /* 0x70 */

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ int_vcount unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 zone;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ Sprite s;
    /* 0x44 */ Background bg;
} StageIntro_84; /* 0x84 */

typedef struct {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ EAnimPatternSA3 pattPlayer;
    /* 0x004 */ EAnimPatternSA3 pattPartner;
    /* 0x005 */ int_vcount unk5;
    /* 0x006 */ u8 unk6;
    /* 0x007 */ u8 unk7[3];
    /* 0x00A */ u16 unkA;
    /* 0x00C */ u16 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ Sprite sprites20[3];
    /* 0x098 */ Sprite sprite98;
    /* 0x0C0 */ Sprite sprMedals[ANIM__PATTERN_COUNT(SA3, ACT_MEDALS)];
    /* 0x138 */ Sprite sprActEmblem;
    /* 0x160 */ SpriteTransform tf;
    /* 0x16C */ NotificationText *notifText;
} StageIntro_170;

void Task_170_80577D4(void);
void Task_70_8057054(void);
void Task_70_805722C(void);
void Task_70_80572CC(void);
void Task_170_80575F0(void);
void Task_StageIntroScreenFade(void);
void Task_170_80573AC(void);
void sub_8057848(void);
void Task_84_8057B70(void);
void Task_84_8057C84(void);
void Task_70_8057F7C(void);
void Task_170_8057FE8(void);
void Task_84_8057DEC(void);
void Task_805818C(void);
void Task_84_80580F0(void);
void Task_C_8057F0C(void);
void Task_170_8058038(void);
void Task_170_8058094(void);
void Task_170_805732C(void);
void TaskDestructor_84_80580EC(struct Task *t);
void TaskDestructor_StageIntro(struct Task *t);
void sub_80578EC(s32, s32);
u32 sub_80C4C0C(u16 color);

const s16 gUnknown_080D1D58[] = {
    180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,
};

// See @PATTERN_NOTE below to see why this is so weird.
// TODO: We can probably clean this up a bit...
#define DR_EGGMAN_TEMP NUM_CHARACTERS
const s8 gUnknown_080D1D7C[][2] = {
    [ANIM__PATTERN(SA3, CHARACTER_NAMES, SONIC)] = { 18, 18 },    [ANIM__PATTERN(SA3, CHARACTER_NAMES, TAILS)] = { 18, 17 },
    [ANIM__PATTERN(SA3, CHARACTER_NAMES, KNUCKLES)] = { 25, 25 }, [ANIM__PATTERN(SA3, CHARACTER_NAMES, CREAM)] = { 20, 19 },
    [ANIM__PATTERN(SA3, CHARACTER_NAMES, AMY)] = { 14, 14 },      [DR_EGGMAN_TEMP] = { 26, 26 },
};

static const TileInfo2 sTileInfoActNames[] = {
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, ROUTE_99), 18 },      { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, SUNSET_HILL), 26 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, OCEAN_BASE), 28 },    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, TOY_KINGDOM), 24 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, TWINKLE_SNOW), 28 },  { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, CYBER_TRACK), 28 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, CHAOS_ANGEL), 28 },   { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, ALTAR_EMERALD), 28 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_JP, NONAGGRESSION), 28 }, { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, ROUTE_99), 24 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, SUNSET_HILL), 28 },   { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, OCEAN_BASE), 28 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, TOY_KINGDOM), 28 },   { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, TWINKLE_SNOW), 28 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, CYBER_TRACK), 28 },   { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, CHAOS_ANGEL), 28 },
    { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, ALTAR_EMERALD), 28 }, { ANIM__ID_PATTERN(SA3, ZONE_NAMES_EN, NONAGGRESSION), 28 },
};

void CreateStageIntroScreenFade(void)
{
    ScreenFade *fade = TASK_DATA(TaskCreate(Task_StageIntroScreenFade, sizeof(ScreenFade), 0x2100U, 0U, NULL));
    fade->window = 0;
    fade->flags = 2;
    fade->brightness = 0;
    fade->speed = 0x80;
    fade->bldCnt = 0xFF;
    fade->bldAlpha = 0;
    ScreenFadeUpdateValues(fade);
    gStageData.unk4 = 3;
}

void sub_8056AFC(u8 param0)
{
    struct Task *t = TaskCreate(Task_70_8057054, sizeof(StageIntro_70), 0x2100, 0, NULL);
    StageIntro_70 *strc70 = TASK_DATA(t);

    strc70->unk0 = param0;
    strc70->unk4 = 0;
    strc70->unk1 = 0;
    strc70->unk2 = DISPLAY_HEIGHT;
    strc70->unk3 = 16;

    gDispCnt |= DISPCNT_WIN1_ON;
    gDispCnt &= ~DISPCNT_WIN0_ON;

    gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    gWinRegs[WINREG_WININ] = 0x3F00;
    gWinRegs[WINREG_WINOUT] = 0;
    gBldRegs.bldCnt = 0xBF;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0x10;
}

void CreateStageIntro(void)
{
    const u8 mapPatternFromCharIndex[NUM_CHARACTERS + 1]
        = { [SONIC] = ANIM__PATTERN(SA3, CHARACTER_NAMES, SONIC), [CREAM] = ANIM__PATTERN(SA3, CHARACTER_NAMES, CREAM),
            [TAILS] = ANIM__PATTERN(SA3, CHARACTER_NAMES, TAILS), [KNUCKLES] = ANIM__PATTERN(SA3, CHARACTER_NAMES, KNUCKLES),
            [AMY] = ANIM__PATTERN(SA3, CHARACTER_NAMES, AMY),     [DR_EGGMAN_TEMP] = ANIM__PATTERN(SA3, CHARACTER_NAMES, DR_EGGMAN) };
    Sprite *s;
    s32 var_r3;
    StageIntro_170 *strc;
    u8 *vram;
    EAnimPatternSA3 pattPlayer;
    EAnimPatternSA3 pattPartner;
    u8 act;
    u8 zone;
    SpriteTransform *tf;
    u8 medalId;
    u8 playerIndex = gStageData.playerIndex;

    if (gStageData.zone == ZONE_FINAL) {
        u8 gameMode = CURRENT_GAME_MODE;
        if (gameMode != GAME_MODE_SINGLE_PLAYER) {
            if (gameMode == GAME_MODE_MP_STORY_COOP) {
                pattPlayer = mapPatternFromCharIndex[gPlayers[PLAYER_1].charFlags.character];
                pattPartner = mapPatternFromCharIndex[gPlayers[PLAYER_2].charFlags.character];
            } else {
                pattPlayer = mapPatternFromCharIndex[gPlayers[playerIndex].charFlags.character];
                pattPartner = mapPatternFromCharIndex[gPlayers[gPlayers[playerIndex].charFlags.partnerIndex].charFlags.character];
            }
        } else {
            pattPlayer = mapPatternFromCharIndex[gPlayers[playerIndex].charFlags.character];
            pattPartner = mapPatternFromCharIndex[gPlayers[gPlayers[playerIndex].charFlags.partnerIndex].charFlags.character];
        }
        zone = ZONE_FINAL;
        act = ACT_BOSS; // NOTE: We're only *pretending* to be a "Boss" Act! Actual stage ID is not! (71)
    } else if (gStageData.zone == ZONE_EXTRA) {
        pattPlayer = ANIM__PATTERN(SA3, CHARACTER_NAMES, SONIC);
        pattPartner = ANIM__PATTERN(SA3, CHARACTER_NAMES, DR_EGGMAN);
        zone = ZONE_EXTRA;
        act = ACT_BOSS; // NOTE: We're only *pretending* to be a "Boss" Act! Actual stage ID is not! (72)

        if (gStageData.unkBA == 0) {
            gCamera.SA2_LABEL(unk50) |= 1;
        }
    } else {
        if (gStageData.act == 0 || gStageData.act == 1 || gStageData.act == 2 || gStageData.act >= 8) {
            return;
        }
        if (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER) {
            pattPlayer = mapPatternFromCharIndex[gPlayers[playerIndex].charFlags.character];
            pattPartner = mapPatternFromCharIndex[gPlayers[gPlayers[gStageData.playerIndex].charFlags.partnerIndex].charFlags.character];
        } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
            pattPlayer = mapPatternFromCharIndex[gPlayers[PLAYER_1].charFlags.character];
            pattPartner = mapPatternFromCharIndex[gPlayers[PLAYER_2].charFlags.character];
        } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
            if ((playerIndex == PLAYER_1) || (playerIndex == PLAYER_3)) {
                pattPlayer = mapPatternFromCharIndex[gUnknown_03001060.unk4C[0]];
                pattPartner = mapPatternFromCharIndex[gUnknown_03001060.unk4C[2]];
            } else {
                pattPlayer = mapPatternFromCharIndex[gUnknown_03001060.unk4C[1]];
                pattPartner = mapPatternFromCharIndex[gUnknown_03001060.unk4C[3]];
            }
        } else {
            pattPlayer = mapPatternFromCharIndex[gPlayers[gStageData.playerIndex].charFlags.character];
            pattPartner = mapPatternFromCharIndex[gPlayers[gPlayers[gStageData.playerIndex].charFlags.partnerIndex].charFlags.character];
        }
        zone = gStageData.zone;
        act = gStageData.act;
    }

    strc = TASK_DATA(TaskCreate(Task_170_8057FE8, sizeof(StageIntro_170), 0x2100U, 0U, TaskDestructor_StageIntro));
    strc->unk0 = 0;
    strc->unk1 = zone;
    strc->unk2 = (u8)(act - ACT_1);
    strc->unk5 = 80;
    strc->unk6 = 80;
    strc->unkA = 0;
    strc->unkC = 0x100;
    strc->unk10 = Q(340);
    strc->unk14 = Q(100);
    strc->unk18 = -Q(3);
    strc->unk1C = -Q(2);
    strc->pattPlayer = pattPlayer;
    strc->pattPartner = pattPartner;
    strc->notifText = 0;

    sub_80578EC(1, 1);

    switch (act) {
        case ACT_1:
        case ACT_2:
        case ACT_3:
            act = gStageData.act - ACT_1;
            break;
        case ACT_BOSS:
            act = ACT_1;
            break;
        default:
            act = 0;
            break;
    }

    {
        u8 medals = LOADED_SAVE->collectedMedals[zone][act];
        for (medalId = 0; medalId < ARRAY_COUNT(strc->unk7); medalId++) {
            strc->unk7[medalId] = GetBit(medals, 2 - medalId);
        }
    }

    if (CURRENT_GAME_MODE == GAME_MODE_DEMO) {
        strc->unk7[0] = 1;
        strc->unk7[1] = 1;
        strc->unk7[2] = 1;
    }
    gDispCnt |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
    gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    gBgPalette[0] = sub_80C4C0C(0x7FFF);
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    gWinRegs[WINREG_WININ] = 0x3F10;
    gWinRegs[WINREG_WINOUT] = 0x3F;
    gBldRegs.bldCnt = 0x3FEF;
    gBldRegs.bldY = 0x10;

    vram = VramMalloc(156);
    s = &strc->sprites20[0];

    if (LOADED_SAVE->language != JAPANESE) {
        var_r3 = 9;
    } else {
        var_r3 = 0;
    }

    s->tiles = vram;
    s = &strc->sprites20[0];
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->anim = sTileInfoActNames[strc->unk1 + var_r3].anim;
    s->variant = sTileInfoActNames[strc->unk1 + var_r3].variant;
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->x = 0;
    s->y = 0;
    s->frameFlags = 0x3000;
    UpdateSpriteAnimation(s);
    vram += 28 * TILE_SIZE_4BPP;

    for (medalId = 0; medalId < ARRAY_COUNT(strc->sprMedals); medalId++) {
        s = &strc->sprMedals[medalId];
        s->tiles = vram;
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->anim = ANIM__ID(SA3, ACT_MEDALS);
        s->variant = medalId;
        s->qAnimDelay = 0;
        s->prevVariant = -1;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->x = 0;
        s->y = 0;
        s->frameFlags = 0x3000;
        UpdateSpriteAnimation(s);
        vram += 16 * TILE_SIZE_4BPP;
    }
    vram += 16 * TILE_SIZE_4BPP;

    s = &strc->sprites20[1];
    strc->sprites20[1].tiles = vram;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->anim = ANIM__ID(SA3, CHARACTER_NAMES);
    s->variant = ANIM__PATTERN(SA3, CHARACTER_NAMES, SONIC) + strc->pattPlayer;
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->x = 0;
    s->y = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);
    vram += 0xE0;

    s = &strc->sprites20[2];
    strc->sprites20[2].tiles = vram;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->anim = ANIM__ID(SA3, CHARACTER_NAMES);
    s->variant = ANIM__PATTERN(SA3, CHARACTER_NAMES, SONIC) + strc->pattPartner;
    s->qAnimDelay = 0;
    s->prevVariant |= ~0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->x = 0;
    s->y = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);
    vram += 0xE0;

    s = &strc->sprite98;
    s->tiles = vram;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->anim = ANIM__ID(SA3, CHARACTER_NAMES);
    s->variant = ANIM__PATTERN(SA3, CHARACTER_NAMES, AND);
    s->qAnimDelay = 0;
    s->prevVariant |= ~0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->x = 0;
    s->y = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);
    vram += 0x40;

    s = &strc->sprActEmblem;
    s->tiles = vram;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->anim = ANIM__ID(SA3, ACT_EMBLEM);
    s->variant = strc->unk2;
    s->qAnimDelay = 0;
    s->prevVariant |= ~0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->x = ACT_EMBLEM_INIT_X;
    s->y = ACT_EMBLEM_INIT_Y;
    s->frameFlags = (gNextFreeAffineIndex++ | 0x60);
    UpdateSpriteAnimation(s);

    tf = &strc->tf;
    tf->x = s->x;
    tf->y = s->y;
    tf->rotation = 0;

    if (gStageData.zone == ZONE_EXTRA) {
        // @PATTERN_NOTE:
        // Patterns are:
        // 0-4 : Character names
        //   5 : &
        //   6 : Dr. Eggman
        //
        // So in the Extra Zone, starting from here,
        // strc->pattPartner does not *actually* store the pattern index of Eggman's name.
        //
        // Why they chose not to put the '&' at the very end or very beginning, only Dimps knows. (probably crunch)
        strc->pattPartner = DR_EGGMAN_TEMP;
    }
#undef DR_EGGMAN_TEMP
}

void Task_70_8057054(void)
{
    StageIntro_70 *strc70 = TASK_DATA(gCurTask);
    s32 var_r1;
    s16 zone;
    Background *bg;
    Sprite *s;

    strc70->unk1 += 8;
    strc70->unk2 -= 8;
    if (strc70->unk1 < 68) {
        gWinRegs[WINREG_WIN1V] = WIN_RANGE(strc70->unk1, strc70->unk2);
        return;
    }
    strc70->unk1 = 68;
    strc70->unk2 = 92;
    gWinRegs[WINREG_WIN1V] = WIN_RANGE(strc70->unk1, strc70->unk2);
    zone = gStageData.zone;
    bg = &strc70->bg;
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(20);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = 354;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 32;
    bg->targetTilesY = 21;
    bg->paletteOffset = 0;
    bg->animFrameCounter = 0;
    bg->animDelayCounter = 0;
    bg->flags = 0x10;
    bg->scrollX = 0;
    bg->scrollY = 0;
    DrawBackground(bg);

    gDispCnt |= DISPCNT_BG0_ON;
    gBgCntRegs[0] = BGCNT_SCREENBASE(20) | BGCNT_CHARBASE(2) | BGCNT_PRIORITY(0);
    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = (zone * 24) - 68;
    DmaCopy16(3, &Palette_unknown_354[7 * PALETTE_LEN_4BPP], &gBgPalette[7 * PALETTE_LEN_4BPP],
              ((9 * PALETTE_LEN_4BPP) * sizeof(ColorRaw)));
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;

    var_r1 = (LOADED_SAVE->language != JAPANESE) ? 9 : 0;

    s = &strc70->s;
    s->tiles = VramMalloc(sTileInfoActNames[zone + var_r1].numTiles);
    s->anim = sTileInfoActNames[zone + var_r1].anim;
    s->variant = sTileInfoActNames[zone + var_r1].variant;
    s->oamFlags = SPRITE_OAM_ORDER(18);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    s->x = 168;
    s->y = DISPLAY_CENTER_Y;
    s->hitboxes[0].index = -1;
    UpdateSpriteAnimation(s);
    strc70->unk4 = 0x3C;
    gWinRegs[WINREG_WININ] = 0x3F00;
    gBldRegs.bldCnt = 0xAE;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0x10;
    gCurTask->main = Task_70_8057F7C;
}

void Task_70_805722C()
{
    StageIntro_70 *strc70 = TASK_DATA(gCurTask);

    strc70->unk1 += 4;
    strc70->unk2 -= 4;
    if (strc70->unk1 < strc70->unk2) {
        DisplaySprite(&strc70->s);
        gWinRegs[WINREG_WIN1V] = WIN_RANGE(strc70->unk1, strc70->unk2);
        return;
    }
    gDispCnt = (0xBEFF & gDispCnt) | 0x2000;
    gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN0V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    VramFree(strc70->s.tiles);
    gWinRegs[WINREG_WININ] = 0x3F;
    gWinRegs[WINREG_WINOUT] = 0;
    gBldRegs.bldCnt = 0xFF;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0x10;
    strc70->unk3 = 0x10;
    gCurTask->main = Task_70_80572CC;
}

void Task_70_80572CC()
{
    StageIntro_70 *strc70 = TASK_DATA(gCurTask);

    strc70->unk3 -= 1;
    gBldRegs.bldY = strc70->unk3;
    if (strc70->unk3 == 0) {
        if ((GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) && (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK)) {
            gStageData.unk4 = 2;
        } else {
            gStageData.unk4 = 3;
        }

        gDispCnt &= 0xDFFF;
        TaskDestroy(gCurTask);
    }
}

void Task_170_805732C()
{
    Sprite *s;
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);

    s = strc170->sprites20;
    strc170->unkA++;
    strc170->unk5 = ((strc170->unkA * 7) >> 1) + 80;
    if (strc170->unkA > 8U) {
        if (strc170->unkC != 0) {
            strc170->unkC -= 0x10;
        }

        sub_80578EC(1, 0);
    } else {
        sub_80578EC(1, 1);
    }
    if (strc170->unkA == 0x10) {
        strc170->unkA = 0;
        gCurTask->main = Task_170_80573AC;
    }
    sub_8057848();
    s->y = strc170->unk5;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_170_80573AC()
{
    Sprite *s;
    s16 var_r1;
    s16 var_r2;
    s16 var_r3;
    s16 var_r5;
    s16 var_r8;
    u8 i;
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);
    SpriteTransform *tf;

    if (strc170->unkC > 0) {
        strc170->unkC -= 0x10;
    }

    s = &strc170->sprites20[0];

    strc170->unkA++;
    if (strc170->unkA == 105) {
        strc170->unkA = 0;
        gCurTask->main = Task_170_80575F0;
        gCurTask->main();
        return;
    }

    if (strc170->unkA != 0) {
        s->x = 120 + (strc170->unkA * 10);
        if (s->x >= gUnknown_080D1D58[(strc170->unk0 * 9) + strc170->unk1]) {
            s->x = gUnknown_080D1D58[(strc170->unk0 * 9) + strc170->unk1];
        }
    }
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
    if (strc170->unkA <= 0x10U) {
        var_r1 = strc170->unkA;
    } else {
        var_r1 = 0x10;
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc170->unk7); i++) {
        if (strc170->unk7[i] != 0) {
            const s32 medalSpriteWidth = 32; // TODO: Use automated sprite info data
            s = &strc170->sprMedals[i];
            s->x = (var_r1 * 6) - ((2 - i) * medalSpriteWidth);
            s->y = strc170->unk5;
            UpdateSpriteAnimation(s);
            DisplaySprite(s);
        }
    }

    if (strc170->unkA > 16) {
        var_r3 = Q(0);
        if (strc170->unkA > 36) {
            var_r2 = 0;
        } else {
            var_r2 = 2 & strc170->unkA;
        }
    } else {
        var_r2 = 0;
        var_r3 = Q(1. / 16.) - strc170->unkA;
    }

    s = &strc170->sprActEmblem;
    tf = &strc170->tf;
    s->x = var_r2 + (ACT_EMBLEM_INIT_X - 1);
    s->frameFlags = (gNextFreeAffineIndex++ | 0x60);
    tf->qScaleX = ((var_r3 * Q(1. / 16.))) + Q(1);
    tf->qScaleY = ((var_r3 * Q(1. / 16.))) + Q(1);
    tf->x = s->x;
    UpdateSpriteAnimation(s);
    TransformSprite(s, tf);
    DisplaySprite(s);

    strc170->unk1C += 0x20;
    strc170->unk10 += strc170->unk18;
    strc170->unk14 += strc170->unk1C;
    var_r5 = I(strc170->unk10);
    var_r8 = I(strc170->unk14);

    if (var_r5 < DISPLAY_WIDTH - 20) {
        var_r5 = DISPLAY_WIDTH - 20;
    }
    if (var_r8 > DISPLAY_HEIGHT - 40) {
        var_r8 = DISPLAY_HEIGHT - 40;
    }

    var_r5 = var_r5 - gUnknown_080D1D7C[strc170->pattPartner][1];
    s = &strc170->sprites20[2];
    s->x = var_r5;
    s->y = var_r8;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    var_r5 = var_r5 - gUnknown_080D1D7C[strc170->pattPartner][0];
    var_r5 -= 5;
    s = &strc170->sprite98;
    s->x = var_r5;
    s->y = var_r8;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    var_r5 -= 5;
    var_r5 -= gUnknown_080D1D7C[strc170->pattPlayer][1];
    s = &strc170->sprites20[1];
    s->x = var_r5;
    s->y = var_r8;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    sub_8057848();
    sub_80578EC(1, 0);
}

void Task_170_80575F0()
{
    Sprite *s;
    s16 offsetX;
    s16 screenX;

    StageIntro_170 *strc170 = TASK_DATA(gCurTask);
    strc170->unkA++;
    offsetX = (strc170->unkA * 20);
    if (strc170->unkA == 0xC) {
        if ((gStageData.zone == ZONE_EXTRA) && (gStageData.unkBA == 0) && (CURRENT_GAME_MODE != GAME_MODE_MP_STORY_COOP)) {
            strc170->notifText = (NotificationText *)EwramMalloc(sizeof(NotificationText));
            sub_80236C8(NULL, 0x2DU, strc170->notifText);
            strc170->notifText->unk1F = 1;
            gStageData.unk85 = 1;
            gStageData.unkBA = 1;
            gCurTask->main = Task_170_80577D4;
        } else {
            if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE) && (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK)) {
                gStageData.unk4 = 2;
            } else {
                gStageData.unk4 = 3;
            }
            TaskDestroy(gCurTask);
            return;
        }
    } else {
        u8 i;
        s = &strc170->sprites20[0];
        UpdateSpriteAnimation(s);
        DisplaySprite(s);

        for (i = 0; i < ARRAY_COUNT(strc170->unk7); i++) {
            if (strc170->unk7[i] != 0) {
                s = &strc170->sprMedals[i];
                s->y = (s16)strc170->unk5;
                UpdateSpriteAnimation(s);
                DisplaySprite(s);
            }
        }

        s = &strc170->sprActEmblem;
        s->x = ACT_EMBLEM_INIT_X - offsetX;
        s->y = ACT_EMBLEM_INIT_Y;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
        screenX = (DISPLAY_WIDTH - 20);
        screenX -= offsetX;
        screenX -= gUnknown_080D1D7C[strc170->pattPartner][1];
        s = &strc170->sprites20[2];
        s->x = screenX;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);

        screenX -= gUnknown_080D1D7C[strc170->pattPartner][0];
        screenX -= 5;
        s = &strc170->sprite98;
        s->x = (s16)screenX;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);

        screenX -= 5;
        screenX -= gUnknown_080D1D7C[strc170->pattPlayer][1];

        s = &strc170->sprites20[1];
        s->x = screenX;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
        strc170->unk6 = 0xB - (u8)strc170->unkA;
        sub_8057848();
    }
}

void Task_170_80577D4()
{
    NotificationText *textData;
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);

    textData = strc170->notifText;
    if (sub_8023734(textData) != 0) {
        gCamera.SA2_LABEL(unk50) &= ~1;
        gStageData.unk85 = 0;

        if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE) && (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK)) {
            gStageData.unk4 = 2;
        } else {
            gStageData.unk4 = 3;
        }

        TaskDestroy(gCurTask);
        return;
    }

    sub_80239A8(textData);
}

// TODO: Match is weird...
void sub_8057848(void)
{
    s32 xForMatching;
    s16 x;
    s16 y;
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);

    gDispCnt |= 0x6000;
    xForMatching = (strc170->unk5 - strc170->unk6) << 16;
    y = strc170->unk5 + strc170->unk6;
    x = xForMatching >> 16;
    if (xForMatching < 0) {
        x = 0;
    }
    if (y > DISPLAY_HEIGHT) {
        y = DISPLAY_HEIGHT;
    }
    gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN0V] = WIN_RANGE(x, y);
    gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, DISPLAY_WIDTH);
    gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, DISPLAY_HEIGHT);
    gWinRegs[WINREG_WININ] = 0x3F10;
    gWinRegs[WINREG_WINOUT] = 0x3F;
    gBgPalette[0] = sub_80C4C0C(0x7FFF);
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    gBldRegs.bldCnt = 0x3FEF;
    gBldRegs.bldY = (strc170->unkC >> 4);
    gBldRegs.bldAlpha = 0x10 - (strc170->unkC >> 4);
}

void sub_80578EC(s32 arg0, s32 arg1)
{
    Player *p;
    PlayerSpriteInfo *psi;
    u8 i;
    Cheese *cheese;

    gStageData.unkBC = 0;
    if (arg0 != 0) {
        for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
            p = &gPlayers[i];
            if (p->charFlags.someIndex != 0) {
                psi = p->spriteInfoBody;
                psi->s.frameFlags |= 0x80;
                psi = p->spriteInfoLimbs;
                if (psi != NULL) {
                    psi->s.frameFlags |= 0x80;
                }
            }
        }

        if (gStageData.taskCheese != NULL) {
            Cheese *cheese = TASK_DATA(gStageData.taskCheese);
            cheese->s.frameFlags |= 0x80;
        }
        gStageData.unkBC |= 1;
    } else {
        for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
            p = &gPlayers[i];
            if (p->charFlags.someIndex != 0) {
                psi = p->spriteInfoBody;
                psi->s.frameFlags &= ~0x80;
                psi = p->spriteInfoLimbs;
                if (psi != NULL) {
                    psi->s.frameFlags &= ~0x80;
                }
            }
        }

        if (gStageData.taskCheese != NULL) {
            Cheese *cheese = TASK_DATA(gStageData.taskCheese);
            cheese->s.frameFlags &= ~0x80;
        }
    }
    if (arg1 != 0) {
        for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
            p = &gPlayers[i];
            if (p->charFlags.someIndex != 0) {
                p->moveState |= MOVESTATE_4000000;
            }
        }

        if (gStageData.taskCheese != NULL) {
            Cheese *cheese = TASK_DATA(gStageData.taskCheese);
            cheese->moveState |= CMS_INVISIBLE;
        }
        gStageData.unkBC |= 2;
    } else {
        for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
            p = &gPlayers[i];
            if (p->charFlags.someIndex != 0) {
                p->moveState &= ~MOVESTATE_4000000;
            }
        }

        if (gStageData.taskCheese != NULL) {
            Cheese *cheese = TASK_DATA(gStageData.taskCheese);
            cheese->moveState &= ~CMS_INVISIBLE;
        }
    }
}

void StageIntro_ShowZoneName(u16 arg0, u16 arg1, u8 arg2)
{
    s32 sp4;
    StageIntro_84 *strc84;

    gDispCnt = 0x1040;
    strc84 = TASK_DATA(TaskCreate(Task_84_8057B70, sizeof(StageIntro_84), 0x2100U, 0U, TaskDestructor_84_80580EC));
    strc84->unk0 = arg2;
    strc84->unk1 = 0;
    strc84->unk2 = 0;
    strc84->unk4 = 0;
    strc84->unk6 = arg1;
    strc84->zone = arg0;
    strc84->unkA = 0;
    strc84->unkC = 0;
    strc84->unk10 = 0xA0;
    strc84->unk14 = Q(168);
    strc84->unk18 = Q(80);

    DmaFill32(3, 0, BG_CHAR_ADDR_FROM_BGCNT(2), 0x40);

    gBgSprites_Unknown1[0] = 0;
    gBgSprites_Unknown2[0][0] = 0;
    gBgSprites_Unknown2[0][1] = 0;
    gBgSprites_Unknown2[0][2] = -1;
    gBgSprites_Unknown2[0][3] = 0x40;
    gBgSprites_Unknown1[1] = 0;
    gBgSprites_Unknown2[1][0] = 0;
    gBgSprites_Unknown2[1][1] = 0;
    gBgSprites_Unknown2[1][2] = -1;
    gBgSprites_Unknown2[1][3] = 0x40;
    gBgSprites_Unknown1[2] = 0;
    gBgSprites_Unknown2[2][0] = 0;
    gBgSprites_Unknown2[2][1] = 0;
    gBgSprites_Unknown2[2][2] = -1;
    gBgSprites_Unknown2[2][3] = 0x40;
}

void Task_84_8057B70()
{
    s16 temp_r6;
    s32 temp_r4;
    s32 var_r1;
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);
    Sprite *s;
    Background *bg;
    void *tiles;

    if (LOADED_SAVE->language != 0) {
        var_r1 = 9;
    } else {
        var_r1 = 0;
    }

    temp_r6 = strc84->zone;
    tiles = VramMalloc(sTileInfoActNames[temp_r6 + var_r1].numTiles);
    s = &strc84->s;
    s->tiles = tiles;
    s->anim = sTileInfoActNames[temp_r6 + var_r1].anim;
    s->variant = sTileInfoActNames[temp_r6 + var_r1].variant;
    s->prevVariant = -1;
    s->x = I(strc84->unk14);
    s->y = I(strc84->unk18);
    s->oamFlags = SPRITE_OAM_ORDER(3);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    gBgCntRegs[0] = 0x140B;
    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = (temp_r6 * 24) - 68;
    bg = &strc84->bg;
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(20);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = 354;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 256 / TILE_WIDTH;
    bg->targetTilesY = 168 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = 0x10;
    DrawBackground(bg);
    gCurTask->main = Task_84_8057C84;
}

void Task_84_8057C84()
{
    s16 colorW = 0xFFFF;
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);

    if ((u16)strc84->unk4 == 0) {
        gDispCnt |= 0x2000;
        gWinRegs[0] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[2] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        gBldRegs.bldY = 0x10;
        strc84->unk2 = 0x1000;
        strc84->unk4 = 1;

        DmaCopy16(3, &colorW, &gBgPalette[0], 2);
        gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    }
    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = (u16)((u16)strc84->unk2 >> 8);
        strc84->unk2 -= Q(1);
        return;
    }
    gWinRegs[4] = 0x1F;
    gWinRegs[5] = 0x3F;
    gBldRegs.bldCnt = 0xFF;
    gBldRegs.bldAlpha = gBldRegs.bldY;
    gBldRegs.bldY = 0x10;
    gCurTask->main = Task_84_8057DEC;
}

void Task_84_8057D64()
{
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);
    if (strc84->unk4 != 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[0] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[2] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FBF;
        strc84->unk2 = 0;
        strc84->unk4 = 0;
    }
    if (gBldRegs.bldY < 16) {
        u8 blend = (strc84->unk2 >> 8);
        ;
        gBldRegs.bldY = blend;
        strc84->unk2 += Q(1);
        return;
    }
    gCurTask->main = Task_805818C;
}

void Task_84_8057DEC()
{
    u16 colorW = 0xFFFF;
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);

    strc84->unkC += 8;
    strc84->unk10 -= 8;
    if (strc84->unkC < 68) {
        gWinRegs[2] = WIN_RANGE(strc84->unkC, strc84->unk10);
        return;
    }
    strc84->unkC = 68;
    strc84->unk10 = 92;
    gWinRegs[2] = WIN_RANGE(strc84->unkC, strc84->unk10);

    // TODO: These are probably macros, because of gFlags getting set
    //       to the same value twice.
    DmaCopy16(3, &Palette_unknown_354[7 * PALETTE_LEN_4BPP], &gBgPalette[7 * PALETTE_LEN_4BPP],
              ((9 * PALETTE_LEN_4BPP) * sizeof(ColorRaw)));
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;

    DmaCopy16(3, &colorW, &gBgPalette[0], 2);
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;

    gDispCnt |= 0x100;
    gWinRegs[4] = 0x1F;
    gWinRegs[5] = 0x3F;
    gBldRegs.bldCnt = 0xFF;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0x10;
    gCurTask->main = Task_84_80580F0;
}

void sub_8057ECC(void)
{
    ScreenFade *fade = TASK_DATA(TaskCreate(Task_C_8057F0C, sizeof(ScreenFade), 0x2100U, 0U, NULL));
    fade->window = 0;
    fade->flags = 2;
    fade->brightness = 0;
    fade->speed = 0x100;
    fade->bldCnt = 0xBF;
    fade->bldAlpha = 0;
    ScreenFadeUpdateValues(fade);
}

void Task_C_8057F0C(void)
{
    ScreenFade *fade = TASK_DATA(gCurTask);

    if ((UpdateScreenFade(fade) << 0x18) != 0) {
        if ((GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) && (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK)) {
            gStageData.unk4 = 2;
        } else {
            gStageData.unk4 = 3;
        }

        TaskDestroy(gCurTask);
    }
}

void Task_StageIntroScreenFade(void)
{
    ScreenFade *fade = TASK_DATA(gCurTask);
    if (UpdateScreenFade(fade)) {
        TaskDestroy(gCurTask);
    }
}

void Task_70_8057F7C(void)
{
    StageIntro_70 *strc70;
    Sprite *s;

    strc70 = TASK_DATA(gCurTask);
    s = &strc70->s;
    DisplaySprite(s);
    strc70->unk4--;
    if (strc70->unk4 == 0) {
        strc70->unk4 = 0; // just in case it wasn't 0 enough, lol
        gCurTask->main = Task_70_805722C;
    }
}

void TaskDestructor_StageIntro(Task *t)
{
    StageIntro_170 *strc170 = TASK_DATA(t);
    VramFree(strc170->sprites20[0].tiles);

    if (strc170->notifText != NULL) {
        EwramFree(strc170->notifText);
    }

    sub_80578EC(0, 0);
}

void Task_170_8057FE8()
{
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);
    u16 temp_r2;

    strc170->unkA++;
    strc170->unk6 = 80 - (strc170->unkA * 9);

    if (strc170->unkA == 8) {
        strc170->unk6 = 0xC;
        strc170->unkA = 0x10;
        gCurTask->main = Task_170_8058038;
    }

    sub_8057848();
    sub_80578EC(1, 1);
}

void Task_170_8058038()
{
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);
    Sprite *s = &strc170->sprites20[0];

    if (--strc170->unkA == 0) {
        gCurTask->main = Task_170_8058094;
    }

    sub_8057848();
    sub_80578EC(1, 1);
    s->x = 120 - (strc170->unkA * 10);
    s->y = (s16)strc170->unk5;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_170_8058094()
{
    StageIntro_170 *strc170 = TASK_DATA(gCurTask);
    Sprite *s;

    s = &strc170->sprites20[0];
    if (++strc170->unkA == 64) {
        strc170->unkA = 0;
        gCurTask->main = Task_170_805732C;
    }
    sub_8057848();
    sub_80578EC(1, 1);
    s->x = 120;
    s->y = (s16)strc170->unk5;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void TaskDestructor_84_80580EC(Task *t) { }

void Task_84_80580F0()
{
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);

    DisplaySprite(&strc84->s);

    if (++strc84->unkA > 60) {
        gCurTask->main = (void (*)())Task_84_8057D64;
    }
}

void Task_84_805812C()
{
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);

    DisplaySprite(&strc84->s);
    strc84->unkC += 8;
    strc84->unk10 -= 8;
    if (strc84->unkC < 80) {
        gWinRegs[3] = WIN_RANGE(strc84->unkC, strc84->unk10);
        return;
    }
    strc84->unkC = 80;
    strc84->unk10 = 80;
    gWinRegs[3] = WIN_RANGE(strc84->unkC, strc84->unk10);
    gCurTask->main = (void (*)())Task_84_8057D64;
}

void Task_805818C()
{
    StageIntro_84 *strc84 = TASK_DATA(gCurTask);
    s16 zone;
    s16 levelId;

    zone = strc84->zone;
    if (zone != 7) {
        levelId = (u32)LEVEL_INDEX(zone, ACT_HUB);
    } else {
        levelId = (u32)LEVEL_INDEX(ZONE_FINAL, ACT_ALTAR_EMERALD);
    }

    WarpToMap(levelId, 0);
}
