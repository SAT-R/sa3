#include "global.h"
#include "core.h"
#include "flags.h"
#include "lib/m4a/m4a.h"
#include "game/save.h"
#include "game/sa3/stage/stage.h"
#include "code_0_1.h" // sub_8001E58
#include "constants/songs.h"
#include "constants/tilemaps.h"

typedef struct {
    /* 0x000 */ u8 language;
    /* 0x001 */ u8 initArg0;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 unk5;
    /* 0x006 */ u8 unk6;
    /* 0x007 */ u8 unk7;
    /* 0x007 */ u8 unk8;
    /* 0x007 */ u8 unk9;
    /* 0x00A */ u16 unkA;
    /* 0x00C */ winreg_t unkC;
    /* 0x00E */ u16 unkE;
    /* 0x010 */ u16 unk10;
    /* 0x012 */ s16 unk12;
    /* 0x014 */ s16 unk14; // TODO: unsure about signedness
    /* 0x016 */ s16 unk16; // TODO: unsure about signedness
    /* 0x018 */ u8 filler18[0x4];
    /* 0x020 */ u16 unk1C;
    /* 0x020 */ u16 unk1E;
    /* 0x020 */ u16 unk20;
    /* 0x022 */ u16 unk22;
    /* 0x024 */ u16 unk24;
    /* 0x026 */ u16 unk26;
    /* 0x028 */ u8 *vram28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 qUnk34;
    /* 0x038 */ s32 qUnk38;
    /* 0x03C */ s32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ s32 qUnk44;
    /* 0x048 */ s32 qUnk48;
    /* 0x04C */ s32 qUnk4C;
    /* 0x050 */ s32 qUnk50;
    /* 0x054 */ s32 qUnk54;
    /* 0x058 */ s32 qUnk58;
    /* 0x05C */ s32 qUnk5C;
    /* 0x060 */ s32 qUnk60;
    /* 0x064 */ s32 qUnk64;
    /* 0x068 */ s32 qUnk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ Sprite spr74;
    /* 0x09C */ Sprite spr9C[2];
    /* 0x0EC */ Sprite sprEC;
    /* 0x114 */ Sprite spr114;
    /* 0x13C */ Sprite spr13C;
    /* 0x164 */ Sprite spr164;
    /* 0x18C */ Sprite spr18C;
    /* 0x1B4 */ Sprite spr1B4;
    /* 0x1DC */ Sprite spr1DC[6];
    /* 0x2CC */ Sprite spr2CC;
    /* 0x2F4 */ SpriteTransform tf2F4;
    /* 0x300 */ Background bg300;
    /* 0x340 */ Background bg340;
} NameEntryScreen; /* 0x380 */

void CreateNameEntryScreen(u8 arg0);
void Task_NameEntryScreen(void);
void sub_8091DD0(NameEntryScreen *nes);
void sub_8091E84(NameEntryScreen *nes);
void sub_8092274(NameEntryScreen *nes);
void sub_8092320(NameEntryScreen *nes);
void sub_8092CC8(NameEntryScreen *nes);
void sub_8092D94(NameEntryScreen *nes);
void sub_8092EBC(NameEntryScreen *nes);
bool32 sub_8092F60(NameEntryScreen *nes);
bool32 sub_80930B8(NameEntryScreen *nes);
void sub_80935A4(NameEntryScreen *nes);
void sub_80936A0(NameEntryScreen *nes);
void sub_8092D1C(NameEntryScreen *nes);
void sub_80933B0(NameEntryScreen *nes);
void sub_80934B0(NameEntryScreen *nes);
s32 sub_80934F0(NameEntryScreen *nes, u8 arg1);
void sub_80932E0(NameEntryScreen *nes, u8 arg1);
void sub_80935E4(NameEntryScreen *nes);
void sub_8093640(NameEntryScreen *nes);
bool32 sub_8093784(NameEntryScreen *nes);
void Task_8093710(void);
void sub_8092604(void);
void Task_8092690(void);
void Task_8092AC8(void);
void Task_8092A0C(void);

void sub_80937DC(NameEntryScreen *nes);
void sub_809380C(NameEntryScreen *nes);
void sub_809382C(NameEntryScreen *nes);
void sub_809384C(NameEntryScreen *nes);
void sub_809386C(NameEntryScreen *nes);
void sub_80938B4(NameEntryScreen *nes);
void sub_8093904(NameEntryScreen *nes);
void TaskDestructor_NameEntryScreen(struct Task *t);

extern void CreateMultiPakConnectionCheck(u8);
extern void sub_8000340(u16 arg0);
extern void LaunchOptionsMenu(u16 arg0);
extern void LaunchGameIntro(void);

extern TileInfo2 gUnknown_080D73C8;
extern TileInfo2 gUnknown_080D73D0[12];
extern TileInfo2 gUnknown_080D7430;
extern TileInfo2 gUnknown_080D7438;
extern TileInfo2 gUnknown_080D7440;
extern TileInfo2 gUnknown_080D7448;
extern TileInfo2 gUnknown_080D7450;
extern TileInfo2 gUnknown_080D7458;
extern TileInfo2 gUnknown_080D7460;
extern TileInfo2 gUnknown_080D7468;
extern const u16 gUnknown_080D74A8[8];
extern const u16 gUnknown_080D7470[14][2];
extern const u8 gUnknown_080D74B8[22];
extern u16 gUnknown_080D74CE[][2];
extern s32 gUnknown_080D6ED4[];

void CreateNameEntryScreen(u8 arg0)
{
    NameEntryScreen *nes;

    gDispCnt = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_0;

    nes = TASK_DATA(TaskCreate(Task_NameEntryScreen, sizeof(NameEntryScreen), 0x101U, 0U, TaskDestructor_NameEntryScreen));
    nes->initArg0 = arg0;

    sub_8091DD0(nes);

    DmaFill32(3, 0, BG_CHAR_ADDR_FROM_BGCNT(2), 0x40);

    gBgSprites_Unknown1[0] = 0;
    gBgSprites_Unknown2[0][0] = 0;
    gBgSprites_Unknown2[0][1] = 0;
    gBgSprites_Unknown2[0][2] = 0xFF;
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

    sub_8092320(nes);
    sub_8091E84(nes);
}

void sub_8091DD0(NameEntryScreen *nes)
{
    nes->language = LOADED_SAVE->language;
    nes->unkE = 0;
    nes->unkA = 0;
    nes->unk20 = 0;
    nes->unk22 = 0;
    nes->unk2 = 0;
    nes->unk3 = 0;
    nes->unkC = 0;
    nes->unk4 = 0;
    nes->unk5 = 0;
    nes->unk6 = 0;
    nes->unk14 = 0x100;
    nes->unk16 = 0x100;
    nes->unk24 = 0x800;
    nes->unk26 = 0x800;
    nes->unk7 = 0;
    nes->unk1C = 0;
    nes->unk1E = 0;
    nes->unk10 = 0;
    nes->unk2C = -0xE00;
    nes->unk30 = 0x6000;
    nes->qUnk5C = 0x9600;
    nes->qUnk60 = 0x1800;
    nes->unk3C = 0x1A;
    nes->unk40 = 0x34;
    nes->unk12 = 0x90;
    nes->qUnk44 = nes->qUnk5C + Q(10);
    nes->qUnk48 = nes->qUnk60 + Q(1);
    nes->qUnk4C = -0x8C00;
    nes->qUnk50 = 0x1000;
    nes->qUnk54 = 0xD900;
    nes->qUnk58 = 0x8C00;
    nes->qUnk34 = 0xD900;
    nes->qUnk38 = 0x8C00;
    nes->qUnk64 = 0xD900;
    nes->qUnk68 = 0x8C00;
    nes->unk6C = 0x500;
    nes->unk70 = 0x2A00;
    nes->vram28 = (u8 *)OBJ_VRAM0;
}

// (90.57%) https://decomp.me/scratch/559LU
NONMATCH("asm/non_matching/game/sa3/options/nes__sub_8091E84.inc", void sub_8091E84(NameEntryScreen *nes))
{
    s32 var_r1 = 0;
    u8 lang = nes->language;
    Sprite *s;
    SpriteTransform *tf;
    u8 i, i2;

    if (nes->initArg0 == 1) {
        var_r1 = 1;
    }

    {
        s = &nes->spr114;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D73D0[var_r1 + (lang * 2)].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D73D0[var_r1 + (lang * 2)].anim;
        s->variant = gUnknown_080D73D0[var_r1 + (lang * 2)].variant;
        s->prevVariant = -1;
        s->x = I(nes->qUnk4C);
        s->y = I(nes->qUnk50);
        s->oamFlags = SPRITE_OAM_ORDER(3);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->spr18C;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7430.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7430.anim;
        s->variant = gUnknown_080D7430.variant;
        s->prevVariant = -1;
        s->x = I(nes->qUnk64);
        s->y = I(nes->qUnk68);
        s->oamFlags = SPRITE_OAM_ORDER(3);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->spr13C;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7438.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7438.anim;
        s->variant = gUnknown_080D7438.variant;
        s->prevVariant = -1;
        s->x = (s16)((s32)nes->qUnk54 >> 8);
        s->y = (s16)((s32)nes->qUnk58 >> 8);
        s->oamFlags = SPRITE_OAM_ORDER(3);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->spr74;
        s->tiles = nes->vram28;
        nes->vram28 += (gUnknown_080D7440.numTiles * TILE_SIZE_4BPP);
        s->anim = gUnknown_080D7440.anim;
        s->variant = gUnknown_080D7440.variant;
        s->prevVariant = -1;
        s->x = (s16)((s32)nes->qUnk34 >> 8);
        s->y = (s16)((s32)nes->qUnk38 >> 8);
        s->oamFlags = SPRITE_OAM_ORDER(2);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->spr164;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D73C8.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D73C8.anim;
        s->variant = gUnknown_080D73C8.variant;
        s->prevVariant = -1;
        s->x = I(nes->qUnk5C);
        s->y = I(nes->qUnk60);
        s->oamFlags = SPRITE_OAM_ORDER(3);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    tf = &nes->tf2F4;
    for (i = 0; i < 2; i++) {
        s = &nes->spr9C[i];
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7448.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7448.anim;
        s->variant = gUnknown_080D7448.variant;
        s->prevVariant = -1;
        s->x = I(nes->unk3C);
        s->y = I(nes->unk40);
        s->oamFlags = SPRITE_OAM_ORDER(2);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;

        if (i != 0) {
            s->frameFlags = 0xE1;
            tf->rotation = 0;
            tf->qScaleX = nes->unk14;
            tf->qScaleY = nes->unk16;
            tf->x = s->x;
            tf->y = s->y;
            TransformSprite(s, tf);
        } else {
            s->frameFlags = 0;
        }
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->sprEC;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7450.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7450.anim;
        s->variant = gUnknown_080D7450.variant;
        s->prevVariant = -1;
        s->x = (s16)((s32)nes->qUnk44 >> 8);
        s->y = (s16)((s32)nes->qUnk48 >> 8);
        s->oamFlags = SPRITE_OAM_ORDER(2);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        s = &nes->spr1B4;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7458.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7458.anim;
        s->variant = nes->unk2 + gUnknown_080D7458.variant;
        s->prevVariant = -1;
        s->x = (s16)((s32)nes->unk3C >> 8);
        s->y = (s16)((s32)nes->unk40 >> 8);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    for (i2 = 0; i2 < 6; i2++) {
        s = &nes->spr1DC[i2];
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7458.numTiles * TILE_SIZE_4BPP;

        if (LOADED_SAVE->playerName[i2] != 0xFFFF) {
            s->variant = LOADED_SAVE->playerName[i2];
            if (LOADED_SAVE->playerName[i2] > 0xFFU) {
                s->anim = gUnknown_080D7460.anim;
            } else {
                s->anim = gUnknown_080D7458.anim;
            }
            nes->unk5 += 1;
        } else {
            s->anim = gUnknown_080D7458.anim;
            s->variant = 0;
        }
        s->prevVariant = -1;
        s->x = I(nes->qUnk44);
        s->y = I(nes->qUnk48);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    nes->unk6 = nes->unk5;

    {
        s = &nes->spr2CC;
        s->tiles = nes->vram28;
        nes->vram28 += gUnknown_080D7468.numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D7468.anim;
        s->variant = gUnknown_080D7468.variant;
        s->prevVariant = -1;
        s->x = I(nes->unk6C);
        s->y = I(nes->unk70);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }
}
END_NONMATCH

// TODO: Very fake-matchy
void sub_8092274(NameEntryScreen *nes)
{
    u16 temp_r2;
    u16 temp_r2_2;
    u16 var_r0;
    u16 var_r0_2;
    u8 var_r4;
    u16 temp;

    var_r4 = 0;
    temp = nes->unk14;
    if ((u16)(temp - 1) < 0x0190) {
        nes->unk14 = temp + 8;
    } else if ((s16)temp > 0x0190) {
        nes->unk14 = temp + 0x10;
    }
    if ((s16)nes->unk14 >= 0x200) {
        nes->unk14 = 0x100;
        var_r4 += 0x01;
    }

    temp = nes->unk16;
    if ((u16)(temp - 1) << 16 <= (0x018FU << 16)) {
        nes->unk16 = temp + 8;
    } else if (nes->unk16 > 0x0190) {
        nes->unk16 = temp + 0x10;
    }

    if (nes->unk16 >= 0x200) {
        nes->unk16 = 0x100;
        var_r4 += 1;
    }
    if (var_r4 == 0) {
        gBldRegs.bldAlpha = gUnknown_080D74A8[(nes->unk16 >> 5) - 8];
    }
}

void sub_8092320(NameEntryScreen *nes)
{
    Background *bg0, *bg1;
    gBgCntRegs[0] = BGCNT_SCREENBASE(6) | BGCNT_TXT256x256 | BGCNT_16COLOR | BGCNT_CHARBASE(0) | BGCNT_PRIORITY(2);

    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = 0;

    bg0 = &nes->bg300;
    bg0->graphics.dest = BG_CHAR_ADDR(0);
    bg0->graphics.anim = 0;
    bg0->layoutVram = BG_SCREEN_ADDR(6);
    bg0->unk18 = 0;
    bg0->unk1A = 0;
    bg0->tilemapId = TM_UNKNOWN_351;
    bg0->unk1E = 0;
    bg0->unk20 = 0;
    bg0->unk22 = 0;
    bg0->unk24 = 0;
    bg0->targetTilesX = 256 / 8;
    bg0->targetTilesY = 256 / 8;
    bg0->paletteOffset = 0;
    bg0->flags = 0;
    DrawBackground(bg0);

    gBgCntRegs[1] = BGCNT_SCREENBASE(16) | BGCNT_TXT256x512 | BGCNT_16COLOR | BGCNT_CHARBASE(1) | BGCNT_PRIORITY(3);

    gBgScrollRegs[1][0] = 22;
    gBgScrollRegs[1][1] = 36;

    bg1 = &nes->bg340;
    bg1->graphics.dest = BG_CHAR_ADDR(1);
    bg1->graphics.anim = 0;
    bg1->layoutVram = BG_SCREEN_ADDR(16);
    bg1->unk18 = 0;
    bg1->unk1A = 0;
    bg1->tilemapId = TM_UNKNOWN_352;
    bg1->unk1E = 0;
    bg1->unk20 = 0;
    bg1->unk22 = 0;
    bg1->unk24 = 0;
    bg1->targetTilesX = 256 / 8;
    bg1->targetTilesY = 512 / 8;
    bg1->paletteOffset = 0;
    bg1->flags = 1;
    DrawBackground(bg1);

    gWinRegs[WINREG_WIN0V] = WIN_RANGE(42, 42) + WIN_RANGE(0, (nes->unkC >> 8));
}

void Task_NameEntryScreen(void)
{
    NameEntryScreen *nes = TASK_DATA(gCurTask);

    if (nes->unk22 == 0) {
        gBldRegs.bldCnt = 0x3FFF;
        gDispCnt |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, WIN_GET_HIGHER(-1)); // TODO: Do this more elegantly...
        gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, WIN_GET_HIGHER(-1)); // TODO: Do this more elegantly...
        gWinRegs[WINREG_WININ] = (WININ_WIN1_ALL & ~WININ_WIN1_BG1) | WININ_WIN0_CLR | WININ_WIN0_OBJ | WININ_WIN0_BG1;
        gWinRegs[WINREG_WINOUT] = 0;
        gBldRegs.bldY = 0x10;
        nes->unk20 = 0x1000;
        nes->unk22 = 1;
    }

    sub_80933B0(nes);
    sub_80934B0(nes);
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_8093640(nes);
    sub_80938B4(nes);
    sub_8093904(nes);

    gWinRegs[WINREG_WIN0V] = WIN_RANGE(42, 42) + nes->unkC;
    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = (u16)((u16)nes->unk20 >> 8);
        nes->unk20 -= Q(1);
        return;
    }
    gBldRegs.bldY = gBldRegs.bldY;
    gCurTask->main = sub_8092604;
}

void Task_80924DC(void)
{
    NameEntryScreen *nes = TASK_DATA(gCurTask);
    s32 temp_r0;

    if (nes->unk22 != 0) {
        gBldRegs.bldCnt = 0x3FFF;
        gDispCnt |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, WIN_GET_HIGHER(-1)); // TODO: Do this more elegantly...
        gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, WIN_GET_HIGHER(-1)); // TODO: Do this more elegantly...
        gWinRegs[WINREG_WININ] = (WININ_WIN1_ALL & ~WININ_WIN1_BG1) | WININ_WIN0_CLR | WININ_WIN0_OBJ | WININ_WIN0_BG1;
        gWinRegs[5] = 0;
        nes->unk20 = 0;
        nes->unk22 = 0;
    }
    sub_80934B0(nes);
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_80938B4(nes);
    sub_8093904(nes);
    if ((u32)gBldRegs.bldY < 0x10) {
        sub_80933B0(nes);
        gBldRegs.bldY = (u16)((u16)nes->unk20 >> 8);
        nes->unk20 += 0x100;
        return;
    }
    gBldRegs.bldY = 0x10;
    if (LOADED_SAVE->playerId == 0) {
        temp_r0 = (gPseudoRandom * 0x196225) + 0x3C6EF35F;
        gPseudoRandom = temp_r0;
        LOADED_SAVE->playerId = (u32)temp_r0;
    }
    sub_8001E58();

    if (nes->initArg0 == 2) {
        CURRENT_GAME_MODE = GAME_MODE_MP_MULTI_PACK;
        SetDefaultDisplaySettings();
        CreateMultiPakConnectionCheck(0);
    } else if (nes->initArg0 == 3) {
        CURRENT_GAME_MODE = GAME_MODE_MP_SINGLE_PACK;
        SetDefaultDisplaySettings();
        sub_8000340(0);
    } else if (nes->initArg0 == 1) {
        LaunchOptionsMenu(8);
    } else {
        LaunchGameIntro();
    }
    TaskDestroy(gCurTask);
}

void sub_8092604(void)
{
    u8 var_r5 = 0;
    NameEntryScreen *nes = TASK_DATA(gCurTask);

    sub_80933B0(nes);
    sub_80934B0(nes);

    if (sub_8093784(nes) == 1) {
        var_r5 += 1;
    }
    if (sub_80934F0(nes, 0) == 1) {
        var_r5 += 1;
    }
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_8093640(nes);
    sub_80938B4(nes);
    sub_8093904(nes);

    gWinRegs[2] = nes->unk30 + (nes->unk30 >> 8) + ((u16)nes->unkC >> 8);
    if (var_r5 == 2) {
        gCurTask->main = Task_8092AC8;
    }
}

// (74.72%) https://decomp.me/scratch/n4vSg
NONMATCH("asm/non_matching/game/sa3/options/nes__Task_8092690.inc", void Task_8092690(void))
{
    NameEntryScreen *nes = TASK_DATA(gCurTask);
    s32 sp0;
    s32 sp4;
    Sprite *temp_r1;
    s16 temp_r0;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r5;
    s32 var_r1;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r3;
    u16 var_r0_2;
    u16 var_r0_3;
    u16 var_r0_4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u8 temp_r6;
    u8 var_r0;
    u8 var_r1_2;
    u8 var_r2;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 var_r3_4;

    /* Flowgraph is not reducible, falling back to gotos-only mode. */
    temp_r5 = (0x196225 * gPseudoRandom) + 0x3C6EF35F;
    gPseudoRandom = temp_r5;
    sp0 = temp_r5;
    var_r3 = (sp0 & 0xF) << 0x10;
    if (var_r3 == 0) {
        goto block_4;
    }
    var_r1 = temp_r5;
loop_2:
    var_r1 = (0x196225 * var_r1) + 0x3C6EF35F;
    sp0 = var_r1;
    var_r3 += 0xFFFF0000;
    if ((var_r3 >> 0x10) != 0) {
        goto loop_2;
    }
    gPseudoRandom = var_r1;
block_4:
    gPseudoRandom = sp0;
    sub_80933B0(nes);
    sub_80934B0(nes);
    if (!(2 & gPressedKeys)) {
        goto block_6;
    }
    m4aSongNumStart(SE_ABORT);
    sub_8092D1C(nes);
block_6:
    if (!(0x200 & gPressedKeys)) {
        goto block_8;
    }
    nes->unk3 = 1;
    nes->unkE = 1;
    sub_80937DC(nes);
block_8:
    if (!(0x100 & gPressedKeys)) {
        goto block_10;
    }
    nes->unk3 = 2;
    nes->unkE = 2;
    sub_80937DC(nes);
block_10:
    sub_80935E4(nes);
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_8093640(nes);
    sub_80938B4(nes);
    sub_8093904(nes);
    if (!(1 & gPressedKeys)) {
        goto block_32;
    }
    m4aSongNumStart(SE_SELECT);
    temp_r0 = (s16)nes->unkE;
    if (temp_r0 == 1) {
        goto block_26;
    }
    if ((s32)temp_r0 > 1) {
        goto block_15;
    }
    if (temp_r0 == 0) {
        goto block_17;
    }
    goto block_32;
block_15:
    if (temp_r0 == 2) {
        goto block_28;
    }
    goto block_32;
block_17:
    var_r3_2 = 0;
    var_r2 = 0;
    temp_r0_2 = nes->unk5;
    if ((u32)temp_r0_2 <= 0U) {
        goto block_23;
    }
loop_19:
    temp_r1 = &nes->spr1DC[var_r2];
    if (temp_r1->variant != 0x4D) {
        goto block_22;
    }
    if (temp_r1->anim != 0x404) {
        goto block_22;
    }
    var_r3_2 += 1;
block_22:
    var_r2 += 1;
    if ((u32)var_r2 < (u32)temp_r0_2) {
        goto loop_19;
    }
block_23:
    if (temp_r0_2 == 0) {
        goto block_32;
    }
    if ((u32)var_r3_2 >= (u32)temp_r0_2) {
        goto block_32;
    }
    gCurTask->main = Task_8092A0C;
    return;
block_26:
    temp_r0_3 = nes->unk6;
    var_r1_2 = temp_r0_3;
    if (var_r1_2 == 0) {
        goto block_29;
    }
    var_r0 = temp_r0_3 - 1;
    goto block_31;
block_28:
    temp_r0_4 = nes->unk6;
    var_r1_2 = nes->unk5;
    if (temp_r0_4 != var_r1_2) {
        goto block_30;
    }
block_29:
    nes->unk6 = var_r1_2;
    goto block_32;
block_30:
    var_r0 = temp_r0_4 + 1;
block_31:
    nes->unk6 = var_r0;
block_32:
    if (0xF0 & gRepeatedKeys) {
        goto block_34;
    }
    return;
block_34:
    m4aSongNumStart(SE_DPAD_SELECT);
    if (!(0x40 & gRepeatedKeys)) {
        goto block_39;
    }
    if ((s16)nes->unkE != 2) {
        goto block_37;
    }
    var_r0_2 = 0;
    goto block_38;
block_37:
    var_r0_2 = nes->unkE + 1;
block_38:
    nes->unkE = var_r0_2;
block_39:
    if (!(0x80 & gRepeatedKeys)) {
        goto block_44;
    }
    if ((s16)nes->unkE != 0) {
        goto block_42;
    }
    var_r0_3 = 2;
    goto block_43;
block_42:
    var_r0_3 = nes->unkE - 1;
block_43:
    nes->unkE = var_r0_3;
block_44:
    if (!(0x20 & gRepeatedKeys)) {
        goto block_63;
    }
    nes->unk3C = 0xBA;
    if (nes->unk8 != 0) {
        goto block_51;
    }
    temp_r0_5 = nes->unk40;
    if (temp_r0_5 != 0x34) {
        goto block_50;
    }
    if ((s16)nes->unk12 != 0) {
        goto block_49;
    }
    nes->unk40 = 0x84;
    nes->unk12 = 0x100;
    goto block_51;
block_49:
    nes->unk12 -= 0x10;
    goto block_51;
block_50:
    nes->unk40 = temp_r0_5 - 0x10;
block_51:
    if (0 == 0) {
        goto block_53;
    }
    goto block_81;
block_53:
    temp_r6 = ((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4);
loop_54:
    temp_r1_2 = nes->unk3C;
    temp_r5_2 = (u8)((s32)(temp_r1_2 - 0x1A) >> 4);
    var_r3_3 = 0;
    if (gUnknown_080D7470[var_r3_3][0] != temp_r5_2) {
        goto loop_56;
    }
    if (gUnknown_080D7470[var_r3_3][1] == temp_r6) {
        goto block_59;
    }
loop_56:
    var_r3_3 += 1;
    if ((u32)var_r3_3 > 0xDU) {
        goto block_59;
    }
    temp_r2 = var_r3_3 * 4;
    if (gUnknown_080D7470[var_r3_3][0] != temp_r5_2) {
        goto loop_56;
    }
    if (gUnknown_080D7470[var_r3_3][1] != temp_r6) {
        goto loop_56;
    }
block_59:
    var_r2_2 = 1;
    if (var_r3_3 == 0xE) {
        goto block_61;
    }
    var_r2_2 = 0;
    nes->unk3C = temp_r1_2 - 0x10;
block_61:
    if (var_r2_2 == 0) {
        goto loop_54;
    }
    goto block_81;
block_63:
    if (!(0x10 & gRepeatedKeys)) {
        goto block_82;
    }
    nes->unk3C = 0x1A;
    if (nes->unk8 != 1) {
        goto block_70;
    }
    temp_r0_6 = nes->unk40;
    if (temp_r0_6 != 0x84) {
        goto block_69;
    }
    if ((s16)nes->unk12 != 0x100) {
        goto block_68;
    }
    nes->unk40 = 0x34;
    nes->unk12 = 0;
    goto block_70;
block_68:
    nes->unk12 += 0x10;
    goto block_70;
block_69:
    nes->unk40 = temp_r0_6 + 0x10;
block_70:
    if (0 != 0) {
        goto block_81;
    }
    sp4 = (s32)(u8)(((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4));
loop_72:
    temp_r1_3 = nes->unk3C;
    temp_r5_3 = (u8)((s32)(temp_r1_3 - 0x1A) >> 4);
    var_r3_4 = 0;
    if (gUnknown_080D7470[var_r3_4][0] != temp_r5_3) {
        goto loop_74;
    }
    var_r0_4 = gUnknown_080D7470[var_r3_4][1];
    goto block_77;
loop_74:
    var_r3_4 += 1;
    if ((u32)var_r3_4 > 0xDU) {
        goto block_78;
    }
    temp_r2_2 = var_r3_4 * 4;
    if (gUnknown_080D7470[var_r3_4][0] != temp_r5_3) {
        goto loop_74;
    }
    var_r0_4 = gUnknown_080D7470[var_r3_4][1];
block_77:
    if (var_r0_4 != sp4) {
        goto loop_74;
    }
block_78:
    var_r2_3 = 1;
    if (var_r3_4 == 0xE) {
        goto block_80;
    }
    var_r2_3 = 0;
    nes->unk3C = temp_r1_3 + 0x10;
block_80:
    if (var_r2_3 == 0) {
        goto loop_72;
    }
block_81:
    nes->unk7 = 0;
    gCurTask->main = Task_8092AC8;
    return;
block_82:
    nes->unk3 = (u8)nes->unkE;
    return;
}
END_NONMATCH

// (85.55%) https://decomp.me/scratch/P1NFT
NONMATCH("asm/non_matching/game/sa3/options/nes__Task_8092A0C.inc", void Task_8092A0C(void))
{
    NameEntryScreen *nes = TASK_DATA(gCurTask);
    u8 var_r3;
    u8 var_r3_2;

    sub_80933B0(nes);
    sub_80934B0(nes);
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_80938B4(nes);
    sub_8093904(nes);

    for (var_r3 = 0; var_r3 < nes->unk5; var_r3++) {
        AnimId arrAnim = gUnknown_080D7458.anim;
        Sprite *s = &nes->spr1DC[var_r3];
        LOADED_SAVE->playerName[var_r3] = s->variant;
        if (s->anim != arrAnim) {
            LOADED_SAVE->playerName[var_r3] += 0x100;
        }
    }
    for (var_r3_2 = nes->unk5; var_r3_2 < 6; var_r3_2++) {
        LOADED_SAVE->playerName[var_r3_2] |= 0xFFFF;
    }
    gCurTask->main = Task_8093710;
}
END_NONMATCH

// (82.03%) https://decomp.me/scratch/bOETy
NONMATCH("asm/non_matching/game/sa3/options/nes__Task_8092AC8.inc", void Task_8092AC8(void))
{
    NameEntryScreen *nes = TASK_DATA(gCurTask);
    s32 sp0;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r1;
    s32 var_r3;
    s32 var_r3_2;
    u8 temp_r0;

    sp0 = var_r3 = PseudoRandom32();
    var_r1 = (sp0 & 0xF) << 0x10;
    if (var_r1 != 0) {
        do {
            sp0 = PseudoRandom32();
            var_r1 -= Q(256);
        } while ((var_r1 >> 0x10) != 0);
    }
    gPseudoRandom = sp0;
    if (2 & gPressedKeys) {
        m4aSongNumStart(SE_ABORT);
        sub_8092D1C(nes);
    }
    sub_80933B0(nes);
    sub_80934B0(nes);
    sub_809380C(nes);
    sub_809382C(nes);
    sub_809384C(nes);
    sub_8093640(nes);
    sub_80938B4(nes);
    sub_8093904(nes);
    sub_80936A0(nes);

    var_r3_2 = 0;
    if ((0x300 & gInput) == 0x300) {
        var_r3_2 = 1;
    }
    if (0xF0 & gRepeatedKeys) {
        if (var_r3_2 != 0) {
            var_r0 = sub_80930B8(nes);
        } else {
            m4aSongNumStart(SE_DPAD_SELECT);
            var_r0 = sub_8092F60(nes);
        }
    }

    if (var_r0 != 1) {
        nes->unk2 = ((s32)(nes->unk3C - 0x1A) >> 4) + gUnknown_080D74B8[((nes->unk12 >> 4) + ((nes->unk40 - 0x34) >> 4))];
        if (0x200 & gPressedKeys) {
            nes->unk3 = 1;
            sub_80937DC(nes);
        }
        if (0x100 & gPressedKeys) {
            nes->unk3 = 2;
            sub_80937DC(nes);
        }
        sub_809386C(nes);
        sub_80935A4(nes);
        sub_8092274(nes);

        if ((1 & gPressedKeys) && ((u32)nes->unk6 <= 6U)) {
            m4aSongNumStart(SE_SELECT);
            temp_r0 = nes->unk2;
            if (temp_r0 == 0xA) {
                sub_8092D94(nes);
            } else if (temp_r0 == 0x15) {
                sub_8092EBC(nes);
            } else if ((u32)nes->unk6 <= 5U) {
                sub_8092CC8(nes);
            }
        }
        temp_r2 = 0x300 & gInput;
        if ((temp_r2 != 0x300) && (temp_r2 != 0)) {
            sub_80935E4(nes);
        }
        if (8 & gPressedKeys) {
            m4aSongNumStart(SE_SELECT);
            nes->unk3 = 0;
            nes->unkE = 0;
            gCurTask->main = Task_8092690;
        }
    }
}
END_NONMATCH

void sub_8092CC8(NameEntryScreen *nes)
{
    u8 temp_r0;
    u8 temp_r1_3;
    Sprite *s;

    s = &nes->spr1DC[nes->unk6];
    nes->unk6 += 1;
    if (nes->unk6 > 6U) {
        nes->unk6 = 6;
    }

    if ((u32)nes->unk6 > (u32)nes->unk5) {
        nes->unk5 += 1;
        if (nes->unk5 > 6U) {
            nes->unk5 = 6;
        }
    }
    s->anim = gUnknown_080D7458.anim;
    s->variant = gUnknown_080D7458.variant + nes->unk2;
}

void sub_8092D1C(NameEntryScreen *nes)
{
    Sprite *s;
    u8 var_r4;
    Sprite *s2;

    nes->unkA = 0;

    if (nes->unk6 != nes->unk5) {
        for (var_r4 = nes->unk6; var_r4 < nes->unk5; var_r4++) {
            s = &nes->spr1DC[var_r4];
            s2 = &nes->spr1DC[var_r4 + 1];
            s->anim = s2->anim;
            s->variant = s2->variant;
            UpdateSpriteAnimation(s);
        }
    }

    if (nes->unk6 == nes->unk5) {
        if (--nes->unk6 > 6U) {
            nes->unk6 = 0;
        }
    }

    if (--nes->unk5 > 6U) {
        nes->unk5 = 0;
    }
}

void sub_8092D94(NameEntryScreen *nes)
{
    s32 var_r5 = 0;
    u16 temp_r4 = nes->spr1DC[nes->unk6 - 1].variant - gUnknown_080D7458.variant;

    if (nes->unk6 != 0) {
        if (((u32)(u16)(temp_r4 - 0xA) <= 5U) && (nes->spr1DC[nes->unk6 - 1].anim == gUnknown_080D7458.anim)) {
            nes->unk2 = temp_r4 - 0x19;
            var_r5 = 1;
        } else if ((u32)(u16)(temp_r4 - 0x16) <= 4U) {
            nes->unk2 = temp_r4 - 0x1F;
            var_r5 = 1;
        } else if ((u32)(u16)(temp_r4 - 0x21) <= 3U) {
            nes->unk2 = temp_r4 - 0x25;
            var_r5 = 1;
        } else {
            if (temp_r4 == 0x25) {
                nes->unk2 = 0;
                var_r5 = 2;
            } else if ((u32)(u16)(temp_r4 - 0x37) <= 4U) {
                nes->unk2 = temp_r4 - 0x36;
                var_r5 = 2;
            } else if (((u32)(u16)(temp_r4 - 6) <= 4U) && (nes->spr1DC[nes->unk6 - 1].anim == gUnknown_080D7460.anim)) {
                nes->unk2 = temp_r4 - 5;
                var_r5 = 2;
            } else if (temp_r4 == 2) {
                nes->unk2 = 0xB;
                var_r5 = 2;
            }
        }
        if (var_r5 == 1) {
            nes->spr1DC[nes->unk6 - 1].variant = nes->unk2;
        } else if (var_r5 == 2) {
            nes->spr1DC[nes->unk6 - 1].anim = gUnknown_080D7460.anim;
            nes->spr1DC[nes->unk6 - 1].variant = gUnknown_080D7460.variant + nes->unk2;
        }
    }
}

// TODO: Fake-match
void sub_8092EBC(NameEntryScreen *nes)
{
    s8 var_r5 = 0;
    u16 delta = nes->spr1DC[nes->unk6 - 1].variant - gUnknown_080D7458.variant;

    if (nes->unk6 != 0) {
        if ((u32)(u16)(delta - 0x37) <= 4U) {
            nes->unk2 = delta - 0x31;
            goto lbl; // Remove goto!
        } else if (((u32)(u16)(delta - 1) <= 4U) && (nes->spr1DC[nes->unk6 - 1].anim == gUnknown_080D7460.anim)) {
            nes->unk2 = delta + 5;
            var_r5 = 1;
        }
        if (var_r5) {
        lbl:
            nes->spr1DC[nes->unk6 - 1].anim = gUnknown_080D7460.anim;
            nes->spr1DC[nes->unk6 - 1].variant = gUnknown_080D7460.variant + nes->unk2;
        }
    }
}

// (91.52%) https://decomp.me/scratch/PTz8y
NONMATCH("asm/non_matching/game/sa3/options/nes__sub_8092F60.inc", u32 sub_8092F60(NameEntryScreen *nes))
{
    s32 temp_r1;
    s32 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    u8 temp_r1_2;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 var_r3;
    u8 var_r3_2;

    if (0x40 & gRepeatedKeys) {
        sub_80932E0(nes, 0);
        goto block_32;
    }
    if (0x80 & gRepeatedKeys) {
        sub_80932E0(nes, 1);
        goto block_32;
    }
    if (0x20 & gRepeatedKeys) {
    loop_5:
        temp_r1 = nes->unk3C;
        if (nes->unk3C == 0x1A) {
            temp_r1_2 = nes->unk7;
            if (temp_r1_2 == 0) {
                nes->unk7 = 1;
                nes->unk8 = temp_r1_2;
                goto block_22;
            }
            goto block_9;
        }
        nes->unk7 = 0;
        nes->unk3C -= 0x10;
    block_9:
        temp_r5 = ((s32)(nes->unk40 - 0x34) >> 4) + ((s32)(nes->unk12 << 0x10) >> 0x14);
        temp_r4 = (u8)((s32)(nes->unk3C - 0x1A) >> 4);
        var_r3 = 0;
        if ((gUnknown_080D7470[0][0] != temp_r4) || (gUnknown_080D7470[0][1] != temp_r5)) {
        loop_11:
            var_r3 += 1;
            if ((u32)var_r3 <= 0xDU) {
                if ((gUnknown_080D7470[var_r3][0] != temp_r4) || (gUnknown_080D7470[var_r3][1] != temp_r5)) {
                    goto loop_11;
                }
            }
        }
        var_r0 = 0;
        if (var_r3 == 0xE) {
            var_r0 = 1;
        }
        if (var_r0 != 0) {
            goto block_32;
        }
        goto loop_5;
    }
    if (0x10 & gRepeatedKeys) {
    loop_19:
        temp_r1_3 = nes->unk3C;
        if (temp_r1_3 == 0xBA) {
            if (nes->unk7 == 0) {
                nes->unk7 = 1;
                nes->unk8 = 1;
            block_22:
                gCurTask->main = Task_8092690;
                return 1U;
            }
            goto block_24;
        }
        nes->unk7 = 0;
        nes->unk3C = temp_r1_3 + 0x10;
    block_24:
        temp_r5_2 = ((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4);
        temp_r4_2 = (u8)((s32)(nes->unk3C - 0x1A) >> 4);
        var_r3_2 = 0;
        if ((gUnknown_080D7470[0][0] != temp_r4_2) || (gUnknown_080D7470[0][1] != temp_r5_2)) {
        loop_26:
            var_r3_2 += 1;
            if ((u32)var_r3_2 <= 0xDU) {
                if ((*gUnknown_080D7470[var_r3_2] != temp_r4_2) || (*((var_r3_2 * 4) + &gUnknown_080D7470[0][1]) != temp_r5_2)) {
                    goto loop_26;
                }
            }
        }
        var_r0_2 = 0;
        if (var_r3_2 == 0xE) {
            var_r0_2 = 1;
        }
        if (var_r0_2 != 0) {
            goto block_32;
        }
        goto loop_19;
    }
block_32:
    return 0U;
}
END_NONMATCH

// (75.74%) https://decomp.me/scratch/GdA5O
NONMATCH("asm/non_matching/game/sa3/options/nes__sub_80930B8.inc", u32 sub_80930B8(NameEntryScreen *nes))
{
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r7;
    u16 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r2;
    u8 temp_r2_2;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 var_r3;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 var_r3_4;

    var_r7 = 0;
    if (0x40 & gRepeatedKeys) {
        nes->unk12 -= 0x60;
        if (nes->unk12 <= 0) {
            nes->unk40 = 0x34;
            nes->unk12 = 0;
        }
        temp_r2 = ((s32)(nes->unk40 - 0x34) >> 4) + (nes->unk12 >> 4);
        temp_r4 = (u8)((s32)(nes->unk3C - 0x1A) >> 4);
        var_r3 = 0;
        if ((gUnknown_080D7470[0][0] != temp_r4) || (gUnknown_080D7470[0][1] != temp_r2)) {
        loop_5:
            var_r3 += 1;
            if ((u32)var_r3 <= 0xDU) {
                if ((*gUnknown_080D7470[var_r3] != temp_r4) || (*((var_r3 * 4) + &gUnknown_080D7470[0][1]) != temp_r2)) {
                    goto loop_5;
                }
            }
        }
        if (var_r3 == 0xE) {

        } else {
            sub_80932E0(nes, 1);
        }
    } else if (0x80 & gRepeatedKeys) {
        nes->unk12 += 0x60;
        if (nes->unk12 >= 0x100) {
            nes->unk40 = 0x84;
            nes->unk12 = 0x100;
        }
        temp_r2_2 = ((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4);
        temp_r4_2 = (u8)((s32)(nes->unk3C - 0x1A) >> 4);
        var_r3_2 = 0;
        if ((gUnknown_080D7470[0][0] != temp_r4_2) || (gUnknown_080D7470[0][1] != temp_r2_2)) {
        loop_16:
            var_r3_2 += 1;
            if ((u32)var_r3_2 <= 0xDU) {
                if ((*gUnknown_080D7470[var_r3_2] != temp_r4_2) || (*((var_r3_2 * 4) + &gUnknown_080D7470[0][1]) != temp_r2_2)) {
                    goto loop_16;
                }
            }
        }
        if (var_r3_2 == 0xE) {

        } else {
            sub_80932E0(nes, 0);
        }
    } else if (0x20 & gRepeatedKeys) {
        nes->unk3C = 0x1A;
        temp_r0_2 = ((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4);
        do {
            temp_r1 = nes->unk3C;
            temp_r4_3 = (u8)((s32)(temp_r1 - 0x1A) >> 4);
            var_r3_3 = 0;
            if ((gUnknown_080D7470[0][0] != temp_r4_3) || (gUnknown_080D7470[0][1] != temp_r0_2)) {
            loop_26:
                var_r3_3 += 1;
                if ((u32)var_r3_3 <= 0xDU) {
                    if ((*gUnknown_080D7470[var_r3_3] != temp_r4_3) || (*((var_r3_3 * 4) + &gUnknown_080D7470[0][1]) != temp_r0_2)) {
                        goto loop_26;
                    }
                }
            }
            if (var_r3_3 != 0xE) {
                nes->unk3C = temp_r1 + 0x10;
            } else {
                var_r7 = 1;
            }
        } while (var_r7 == 0);
    } else if (0x10 & gRepeatedKeys) {
        nes->unk3C = 0xBA;
        temp_r0_3 = ((s32)(nes->unk12 << 0x10) >> 0x14) + ((s32)(nes->unk40 - 0x34) >> 4);
        do {
            temp_r1_2 = nes->unk3C;
            temp_r4_4 = (u8)((s32)(temp_r1_2 - 0x1A) >> 4);
            var_r3_4 = 0;
            if ((gUnknown_080D7470[0][0] != temp_r4_4) || (gUnknown_080D7470[0][1] != temp_r0_3)) {
            loop_38:
                var_r3_4 += 1;
                if ((u32)var_r3_4 <= 0xDU) {
                    if ((*gUnknown_080D7470[var_r3_4] != temp_r4_4) || (*((var_r3_4 * 4) + &gUnknown_080D7470[0][1]) != temp_r0_3)) {
                        goto loop_38;
                    }
                }
            }
            if (var_r3_4 != 0xE) {
                nes->unk3C = temp_r1_2 - 0x10;
            } else {
                var_r7 = 1;
            }
        } while (var_r7 == 0);
    }
    return 0U;
}
END_NONMATCH

// (96.55%) https://decomp.me/scratch/6xBnx
NONMATCH("asm/non_matching/game/sa3/options/nes__sub_80932E0.inc", void sub_80932E0(NameEntryScreen *nes, u8 arg1))
{
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r0 = 0;
    s32 var_r0_2;
    u8 temp_r4;
    u8 temp_r5;
    u8 var_r3;

    while (var_r0 == 0) {
        if (arg1 == 0) {
            if (nes->unk40 == 0x34) {
                if (nes->unk12 == 0) {
                    nes->unk40 = 0x84;
                    nes->unk12 = 0x100;
                } else {
                    nes->unk12 -= 0x10;
                }
            } else {
                nes->unk40 -= 0x10;
            }
        } else {
            if (nes->unk40 == 0x84) {
                s32 unk12 = nes->unk12;
                if (unk12 == 0x100) {
                    nes->unk40 = 0x34;
                    nes->unk12 = 0;
                } else {
                    nes->unk12 += 0x10;
                }
            } else {
                nes->unk40 += 0x10;
            }
        }
        temp_r5 = ((s32)(nes->unk40 - 0x34) >> 4) + (nes->unk12 >> 4);
        temp_r4 = (u8)((s32)(nes->unk3C - 0x1A) >> 4);
        var_r3 = 0;
        if ((gUnknown_080D7470[0][0] != temp_r4) || (gUnknown_080D7470[0][1] != temp_r5)) {
        loop_15:
            var_r3 += 1;
            if ((u32)var_r3 <= 0xDU) {
                if ((*gUnknown_080D7470[var_r3] != temp_r4) || (gUnknown_080D7470[var_r3][1] != temp_r5)) {
                    goto loop_15;
                }
            }
        }
        var_r0 = 0;
        if (var_r3 == 0xE) {
            var_r0 = 1;
        }
    }
}
END_NONMATCH

// (84.82%) https://decomp.me/scratch/mbEYt
NONMATCH("asm/non_matching/game/sa3/options/nes__sub_80933B0.inc", void sub_80933B0(NameEntryScreen *nes))
{
    u32 sp0;
    u32 sp4;
    s32 temp_r1_2;
    s32 temp_r1_3;
    u16 var_r3;
    u32 temp_r2_2;
    u16 var_r0;
    u8 i;
    u8 temp_r1;
    u8 temp_r2;
    u8 temp_r5;
    winreg_t *ptr;

    gFlags |= FLAGS_EXECUTE_HBLANK_COPY;

    temp_r5 = (u8)((s32)nes->unk30 >> 8);
    temp_r2 = temp_r5 + ((u16)nes->unkC >> 8);
    sp0 = (temp_r2 + 0xE8);
    temp_r2_2 = (u32)(nes->unk2C << 8) >> 0x10;
    gHBlankCopyTarget = (void *)&REG_WIN0H;
    gHBlankCopySize = sizeof(winreg_t);
    ptr = gBgOffsetsHBlankPrimary;
    for (i = 0; i < DISPLAY_HEIGHT; i++) {
        if ((i >= (u32)temp_r5) && ((s32)i < (s32)(temp_r5 + 0xC))) {
            var_r3 = temp_r2_2 + gUnknown_080D74CE[i - temp_r5][0];
            var_r0 = temp_r2_2 + gUnknown_080D74CE[i - temp_r5][1];
        } else if (((s32)i >= (s32)(temp_r2 - 12)) && (i < (u32)temp_r2)) {
            var_r3 = temp_r2_2 + gUnknown_080D74CE[i - sp0][0];
            var_r0 = temp_r2_2 + gUnknown_080D74CE[i - sp0][1];
        } else {
            var_r3 = (temp_r2_2 + 30);
            var_r0 = (temp_r2_2 + 0xD3);
        }
        *ptr = (s16)(var_r0 + (var_r3 << 8));
        ptr += 1;
    }
}
END_NONMATCH

void sub_80934B0(NameEntryScreen *nes)
{
    nes->unk1C -= Q(1);
    nes->unk1E += Q(1);
    gBgScrollRegs[0][0] = -I(nes->unk1C);
    gBgScrollRegs[0][1] = -I(nes->unk1E);
    gBgScrollRegs[1][0] = nes->unk10 + 0x16;
    gBgScrollRegs[1][1] = nes->unk12 + 0x24;
}

s32 sub_80934F0(NameEntryScreen *nes, u8 arg1)
{
    u8 var_r3 = 0;
    s32 shift = 11;

    if (arg1 == 0) {
        if (nes->unkC < 0x6C00) {
            nes->unkC += Q(16);
            if (nes->unkC >= 0x6C00) {
                nes->unkC = 0x6C00;
            }
        } else {
            var_r3 = 1;
        }

        if (nes->unk30 > 0x2A00) {
            nes->unk30 -= (1 << shift);
            if (nes->unk30 < 0x2A00) {
                nes->unk30 = 0x2A00;
            }
        } else {
            var_r3 += 1;
        }
    } else {
        if (nes->unkC != 0) {
            nes->unkC -= Q(16);
            if (nes->unkC >= 0x6C00) {
                nes->unkC = 0;
            }
        } else {
            var_r3 = 1;
        }

        if (nes->unk30 < 0x6000) {
            nes->unk30 += (1 << shift);
            if (nes->unk30 > 0x6000) {
                nes->unk30 = 0x6000;
            }
        } else {
            var_r3 += 1;
        }
    }
    if (var_r3 != 2) {
        return 0;
    }
    return 1;
}

void sub_80935A4(NameEntryScreen *nes)
{
    SpriteTransform *tf = &nes->tf2F4;
    Sprite *s = &nes->spr9C[1];

    s->x = (s16)nes->unk3C;
    s->y = (s16)nes->unk40;
    s->frameFlags = 0xE1;
    tf->rotation = 0;
    tf->qScaleX = nes->unk14;
    tf->qScaleY = nes->unk16;
    tf->x = s->x;
    tf->y = s->y;
    TransformSprite(s, tf);
    DisplaySprite(s);
}

void sub_80935E4(NameEntryScreen *nes)
{
    u8 sp00[2];
    Sprite *s = NULL;
    s32 var_r0;
    u8 unk3 = nes->unk3;

    sp00[0] = 0;
    sp00[1] = (u8)(sp00[1] + 0xF);

    s = &nes->spr74;
    s->x = I(nes->qUnk34) - 1;
    switch (unk3) { /* irregular */
        case 0:
            var_r0 = (s32)nes->qUnk38 >> 8;
            s->y = (s16)var_r0;
            break;
        case 1:
            var_r0 = ((s32)nes->qUnk38 >> 8) - 0xF;
            s->y = (s16)var_r0;
            break;
        case 2:
            var_r0 = ((s32)nes->qUnk38 >> 8) - 0x1E;
            s->y = (s16)var_r0;
            break;
    }
    DisplaySprite(s);
}

void sub_8093640(NameEntryScreen *nes)
{
    Sprite *s;
    u16 temp_r0_2;
    u8 i;

    for (i = 0; i < 6; i++) {
        s = &nes->sprEC;
        s->x = I(nes->qUnk44) + (i * 8) + (i * 4);
        s->y = I(nes->qUnk48);

        if (i == nes->unk6) {
            if ((u32)nes->unkA < 40) {
                DisplaySprite(s);
            }
        } else if (i > (u32)nes->unk6) {
            DisplaySprite(s);
        }
    }

    if (++nes->unkA >= 60) {
        nes->unkA = 0;
    }
}

void sub_80936A0(NameEntryScreen *nes)
{
    Sprite *s;
    s32 var_r2;

    var_r2 = 0;
    s = &nes->spr2CC;
    if ((s32)(s16)nes->unk12 <= 0xF0) {
        s->x = (s16)((s32)nes->unk6C >> 8);
        s->y = ((s32)nes->unk70 >> 8) + 0x6C;
        SPRITE_FLAG_SET(s, Y_FLIP);
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
        var_r2 = 1;
    }
    if ((s32)(s16)nes->unk12 > 0) {
        s->x = (s16)((s32)nes->unk6C >> 8);
        s->y = (s16)((s32)nes->unk70 >> 8);
        s->frameFlags &= 0xFFFFF7FF;
        if (var_r2 == 0) {
            UpdateSpriteAnimation(s);
        }
        DisplaySprite(s);
    }
}

void Task_8093710(void)
{
    u8 var_r5 = 0;
    NameEntryScreen *arg0 = TASK_DATA(gCurTask);
    sub_80933B0(arg0);
    sub_80934B0(arg0);

    if (sub_80934F0(arg0, 1) == 1) {
        var_r5 = 1;
    }

    sub_809380C(arg0);
    sub_809382C(arg0);
    sub_809384C(arg0);
    sub_80938B4(arg0);
    sub_8093904(arg0);

    gWinRegs[2] = arg0->unk30 + (arg0->unk30 >> 8) + ((u16)arg0->unkC >> 8);

    if (var_r5 != 0) {
        gCurTask->main = Task_80924DC;
    }
}

u32 sub_8093784(NameEntryScreen *nes)
{
    s32 r3 = nes->unk4;

    nes->qUnk4C += gUnknown_080D6ED4[nes->unk4];

    if ((r3 == 0) && (nes->qUnk4C >= Q(10))) {
        nes->unk4 += 1;
    } else if ((r3 == 1) && ((s32)nes->qUnk4C <= -Q(10))) {
        nes->unk4 += 1;
    } else if ((r3 == 2) && ((s32)nes->qUnk4C > 0)) {
        nes->qUnk4C = 0;
        return 1U;
    }
    return 0U;
}

void sub_80937DC(NameEntryScreen *nes)
{
    if (nes->unk3 == 1) {
        if (nes->unk6 == 0) {
            nes->unk6 = 0;
        } else {
            nes->unk6 -= 1;
        }
    } else if (nes->unk3 == 2) {
        if (nes->unk6 == nes->unk5) {
            nes->unk6 = nes->unk5;
        } else {
            nes->unk6 += 1;
        }
    }
}

void sub_809380C(NameEntryScreen *nes)
{
    Sprite *s = &nes->spr114;
    s->x = (s16)((s32)nes->qUnk4C >> 8);
    s->y = (s16)((s32)nes->qUnk50 >> 8);
    DisplaySprite(s);
}

void sub_809382C(NameEntryScreen *nes)
{
    Sprite *s = &nes->spr164;
    s->x = (s16)((s32)nes->qUnk5C >> 8);
    s->y = (s16)((s32)nes->qUnk60 >> 8);
    DisplaySprite(s);
}

void sub_809384C(NameEntryScreen *nes)
{
    Sprite *s = &nes->spr13C;
    s->x = (s16)((s32)nes->qUnk54 >> 8);
    s->y = (s16)((s32)nes->qUnk58 >> 8);
    DisplaySprite(s);
}

void sub_809386C(NameEntryScreen *nes)
{
    Sprite *s;

    s = &nes->spr9C[0];
    s->x = nes->unk3C;
    s->y = nes->unk40;
    DisplaySprite(s);
    s = &nes->spr1B4;
    s->x = nes->unk3C;
    s->y = nes->unk40;
    s->variant = gUnknown_080D7458.variant + nes->unk2;
    s->prevVariant = -1;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_80938B4(NameEntryScreen *nes)
{
    Sprite *s = &nes->spr18C;
    s->x = I(nes->qUnk64);
    s->y = I(nes->qUnk68) - 15;
    s->frameFlags |= 0x400;
    DisplaySprite(s);
    s->x = I(nes->qUnk64);
    s->y = I(nes->qUnk68) - 30;
    s->frameFlags &= ~0x400;
    DisplaySprite(s);
}

void sub_8093904(NameEntryScreen *nes)
{
    Sprite *s;
    u8 i;

    for (i = 0; i < nes->unk5; i++) {
        s = &nes->spr1DC[i];
        s->x = I(nes->qUnk44) + (i * 8) + (i * 4);
        s->y = I(nes->qUnk48) - 1;
        s->prevVariant = -1;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void TaskDestructor_NameEntryScreen(Task *t) { }
