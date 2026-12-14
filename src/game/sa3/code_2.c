#include "global.h"
#include "core.h"
#include "flags.h"
#include "color.h"
#include "code_0_1.h" // sub_800214C
#include "code_z_1.h"
#include "multi_sio_stuff.h"
#include "lib/m4a/m4a.h"
#include "game/game.h"
#include "game/sa3/code_3.h"
#include "game/sa3/character_select.h"
#include "game/save.h"
#include "game/special_stage.h"
#include "game/sa3/stage/stage.h"
#include "constants/songs.h"
#include "constants/tilemaps.h"

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x00 */ u8 unk4;
    /* 0x00 */ u16 unk6;
    /* 0x00 */ u8 *vram8;
    /* 0x00 */ s32 qUnkC;
    /* 0x00 */ s32 qUnk10;
    /* 0x14 */ Sprite spr14;
} Code_2_0__3C;

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x05 */ u16 unk6;
    /* 0x08 */ s32 qUnk8;
    /* 0x05 */ s32 qUnkC;
    /* 0x10 */ Sprite spr10;
    /* 0x38 */ Sprite spr38;
} Code_2_0__60; /* 0x60 */

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x05 */ u16 unk6;
    /* 0x00 */ u8 *vram8;
    /* 0x00 */ s32 qUnkC;
    /* 0x00 */ s32 qUnk10;
    /* 0x14 */ Sprite spr14;
    /* 0x14 */ Sprite spr3C;
} Code_2_0__64; /* 0x64 */

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x00 */ u8 unk4;
    /* 0x00 */ u8 unk5;
    /* 0x00 */ u16 unk6;
    /* 0x00 */ u8 *vram8;
    /* 0x00 */ Vec2_32 unkC[4];
    /* 0xCC */ Sprite spr2C[4];
    /* 0xCC */ Sprite sprCC;
} Code_2_0__F4;

typedef struct {
    /* 0x000 */ u8 *unk0;
    /* 0x004 */ u8 *unk4;
    /* 0x008 */ u8 unk8;
    /* 0x009 */ u8 unk9;
    /* 0x00C */ u8 *vramC;
    /* 0x010 */ s32 *unk10;
    /* 0x014 */ s32 *unk14;
    /* 0x018 */ Sprite spr18[10];
    /* 0x1A8 */ Sprite spr1A8[5];
} Code_2_0__270; /* 0x270 */

typedef struct {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u8 unk4;
    /* 0x04 */ u8 unk5;
    /* 0x04 */ u16 unk6;
    /* 0x04 */ u16 unk8;
    /* 0x04 */ s16 unkA;
    /* 0x0C */ u8 *vramC;
    /* 0x10 */ Vec2_32 unk10[4];
    /* 0x04 */ Sprite sprites30[4][8];
    /* 0x530 */ Background bg530;
} Code_2_0__570; /* 0x570 */

typedef struct {
    /* 0x00 */ u8 *unk0; // TODO: previously set as (Code_2_0__64 *), but changed for matching
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 *vramC;
    /* 0x0A */ s32 unk10;
    /* 0x0A */ s32 unk14;
    /* 0x0A */ s32 unk18;
    /* 0x0A */ s32 unk1C;
    /* 0x0A */ s32 unk20;
    /* 0x0A */ s32 unk24;
    /* 0x0A */ s32 unk28;
    /* 0x0A */ s32 unk2C;
    /* 0x0A */ s32 unk30;
    /* 0x34 */ Sprite spr34;
    /* 0x5C */ Sprite spr5C;
    /* 0x84 */ Sprite spr84;
    /* 0xAC */ Sprite sprAC;
} Code_2_1; /* 0xD4 */

typedef struct {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x003 */ u8 unk4;
    /* 0x005 */ u8 language;
    /* 0x006 */ u8 unlockedZones;
    /* 0x007 */ s8 unk7[7];
    /* 0x00E */ u16 unkE;
    /* 0x010 */ u16 unk10;
    /* 0x010 */ s16 unk12;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 unk34;
    /* 0x034 */ s32 qUnk38;
    /* 0x034 */ s32 qUnk3C;
    /* 0x034 */ s32 qUnk40;
    /* 0x034 */ s32 qUnk44;
    /* 0x048 */ Sprite spr48;
    /* 0x070 */ Sprite spr70;
    /* 0x098 */ Sprite spr98;
    /* 0x0C0 */ Sprite sprC0;
    /* 0x0E8 */ Sprite sprE8;
    /* 0x110 */ Sprite spr110;
    /* 0x138 */ Sprite spr138;
    /* 0x160 */ Background bg160;
    /* 0x1A0 */ Background bg1A0;
} Code_2_2; /* 0x1E0 */

void *CreateSomeTask_809BF3C(void *param0, void *param1, void *param2, void *param3, void *tiles);
void Task_270_809B8C8(void);
void sub_809B970(Code_2_0__270 *strc);
void Task_270_809BF9C(void);
void TaskDestructor_809BFE4(Task *t);
void sub_809C970(u8 *vram, u8 *someData);
void Task_60_809CB30(void);
bool32 sub_809CDC8(Code_2_0__F4 *strc);
void sub_809CE58(Code_2_0__F4 *strc);
void sub_809CF04(u8 *vram, u8 *someData);
void sub_809D27C(u8 *vram, void *someStruct);
void sub_809D5B8(u8 *someData, u8 *vram); // prev. void sub_809D5B8(Code_2_0__64 *someStruct, u8 *vram);
void sub_809D6A0(Code_2_1 *strc);
void Task_809E458(void);
void Task_D4_809D810(void);
void Task_D4_809D960(void);
void Task_D4_809DA18(void);
void Task_D4_809DB74(void);
void Task_D4_809DCA4(void);
void Task_D4_809E778(void);
void sub_809DE9C(Code_2_1 *unused);
void sub_809DFAC(Code_2_1 *strc);
void sub_809E018(Code_2_1 *strc);
void sub_809E078(Code_2_0__570 *strc);
void Task_809E0D4(Code_2_0__570 *strc570);
void sub_809E7DC(Code_2_1 *strc);
bool32 sub_809E7F8(Code_2_1 *strc);
void TaskDestructor_809E858(Task *t);
bool32 sub_809E828(Code_2_1 *strc);
void Task_570_809C620(void);
void Task_60_809CA64(void);
bool32 sub_809E354(Code_2_0__60 *strc);
void sub_809E5E4(Code_2_0__3C *strc);
bool32 sub_809E5AC(Code_2_0__3C *strc);
void sub_809CC80(u8 *vram, u8 *param1, u8 param2);
void sub_809CFA8(u8 *vram, u8 *someData);
void Task_3C_809D148(void);
void Task_64_809D498(void);
void Task_3C_809D04C(void);
void Task_809E574(void);
void sub_809E66C(Code_2_0__3C *strc);
void sub_809E740(Code_2_0__64 *strc);
bool32 sub_809E708(Code_2_0__64 *strc);
void Task_64_809D3C4(void);
void Task_60_809E1E8(void);
void Task_60_809E31C(void);
void Task_F4_809E3B8(void);
void Task_3C_809E4E0(void);
void Task_570_809E164(void);
void TaskDestructor_809E630(Task *t);
bool32 sub_809E634(Code_2_0__3C *strc);
void TaskDestructor_809E688(Task *t);
void Task_64_809E68C(void);
void TaskDestructor_809E774(Task *t);
void TaskDestructor_809E4DC(Task *t);
void Task_60_809E284(void);
void TaskDestructor_809E3B4(Task *t);

void sub_809E85C(u8 arg0);

void sub_809E978(Code_2_2 *strc);
void sub_809EB74(Code_2_2 *strc);
void Task_809EBF4(void);
void Task_809EC84(void);
void Task_809EDB0(void);
void Task_809EE50(void);
void Task_809EF68(void);
void Task_809F070(void);
void Task_809F170(void);
void Task_809F210(void);
s32 sub_809F310(Code_2_2 *strc);
s32 sub_809F460(Code_2_2 *strc);
void sub_809F550(Code_2_2 *strc);
void sub_809F5E4(Code_2_2 *strc);
void Task_809F638(void);
void Task_809F6D0(void);
void Task_809F718(void);
void Task_809F768(void);
void sub_809F7A4(Code_2_2 *strc);
void sub_809F7B8(Code_2_2 *strc);
s32 sub_809F7D8(Code_2_2 *strc);
bool32 sub_809F810(Code_2_2 *strc);
void TaskDestructor_809F84C(Task *t);

void LoadCharacterSelectSprites(Code_2_0__270 *strc);
bool32 sub_809BA58(Code_2_0__270 *strc);

void sub_809C274(Code_2_0__570 *strc);
void sub_809C354(Code_2_0__570 *strc);
void Task_570_809C44C(void);
void Task_570_809C534(void);
void Task_570_809C71C(void);
bool32 sub_809C810(Code_2_0__570 *strc);
void sub_809C8C4(Code_2_0__570 *strc);
void Task_570_809E0D4(void);
void TaskDestructor_809E280(Task *t);

extern void sub_80022E8(u16 level);
extern s16 sub_8025460(u8);
extern s16 sub_80254CC();
extern s16 sub_8025534();
extern s16 sub_80255B0();
extern s16 sub_8025614();
extern s16 sub_8025360();
extern s16 sub_80253CC();
extern s16 sub_8025A90();
extern s16 sub_8025AA8();
extern s16 sub_8025AFC();
extern void sub_80260F0();
extern s16 sub_802610C();
extern VsRecords *sub_8001C30(u32 param0, u16 *param1);
extern void sub_80AD9E4(void);
extern void CreateMultiPakConnectionCheck(u8 param0);
extern void sub_809E384(Code_2_0__60 *strc);
extern void sub_802613C(void);

extern const u8 gUnknown_030010AC[4];

extern u16 sub_80C4C0C(s32);

extern const TileInfo2 gUnknown_080D8AAC[2][2];
extern const TileInfo2 gUnknown_080D8ACC[2];
extern const TileInfo2 gUnknown_080D8AEC;
extern const TileInfo2 gUnknown_080D98D8[3];
extern const TileInfo2 sAnimsTimeAttackDigits;

extern const u8 gUnknown_080D9432[6];
extern const u8 gUnknown_080D9438[6];
extern const u8 gUnknown_080D943E[3];
extern const u8 gUnknown_080D9441[3];
extern const u8 gUnknown_080D9444[3];
extern const u8 gUnknown_080D9468[NUM_CHARACTERS];
extern ColorRaw gUnknown_080D9448[1 * PALETTE_LEN_4BPP];
extern const u8 gPlayerUnlockedMasks[NUM_CHARACTERS];
extern const TileInfo2 *gUnknown_080D9564[5];
extern const u8 gUnknown_080D9618[5];
extern const u8 gUnknown_080D961D[NUM_CHARACTERS];
extern TileInfo2 gUnknown_080D9624[2];
extern const u8 gUnknown_080D9634[12];
extern const TileInfo2 gUnknown_080D9640[5];
extern TileInfo2 gUnknown_080D9668[2];
extern TileInfo2 gUnknown_080D9678[24];
extern const ColorRaw gUnknown_080D97F8[10 * PALETTE_LEN_4BPP];
extern const ColorRaw gUnknown_080D9898[4 * PALETTE_LEN_4BPP];
extern const TileInfo2 gUnknown_080D9738[48];
extern const ColorRaw *gUnknown_08E2EF10[13];
extern const TileInfo2 *gUnknown_080D93D4[];
extern const TileInfo2 *gUnknown_080D93EC[];
extern const TileInfo2 *gUnknown_080D9404[];

void LoadCharacterSelectSprites(Code_2_0__270 *strc)
{
    const TileInfo2 *var_r0;
    s8 *var_r6;
    ECharacters character;
    u8 var_r4;
    u8 var_r7;
    const TileInfo2 *temp_r8;
    const TileInfo2 *temp_r2_2;
    const TileInfo2 *temp_r2_3;

    character = gCharSelect_DisplayOrder[*strc->unk0];
    if (*strc->unk4 > 0x15U) {
        var_r7 = gUnknown_080D9438[character];
        temp_r8 = gUnknown_080D93EC[character];
    } else {
        var_r7 = gUnknown_080D9432[character];
        temp_r8 = gUnknown_080D93D4[character];
    }
    var_r6 = strc->vramC;
    for (var_r4 = 0; var_r4 < var_r7; var_r4++) {
        Sprite *s = &strc->spr18[var_r4];
        s->tiles = (u8 *)var_r6;
        var_r6 += temp_r8[var_r4].numTiles * TILE_SIZE_4BPP;
        s->anim = temp_r8[var_r4].anim;
        s->variant = temp_r8[var_r4].variant;
        s->prevVariant = -1;
        s->x = I(*strc->unk10);
        s->y = I(*strc->unk14);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }
    if ((u32)*strc->unk4 > 0x15U) {
        var_r7 = gUnknown_080D9438[5];
        var_r0 = gUnknown_080D93EC[5];
    } else {
        var_r7 = gUnknown_080D9432[5];
        var_r0 = gUnknown_080D93D4[5];
    }

    for (var_r4 = 0; var_r4 < var_r7; var_r4++) {
        Sprite *s = &strc->spr1A8[var_r4];
        s->tiles = (u8 *)var_r6;
        temp_r2_3 = &var_r0[var_r4];
        var_r6 += temp_r2_3->numTiles * TILE_SIZE_4BPP;
        s->anim = temp_r2_3->anim;
        s->variant = temp_r2_3->variant;
        s->prevVariant = -1;
        s->x = I(*strc->unk10);
        s->y = I(*strc->unk14);
        s->oamFlags = SPRITE_OAM_ORDER(1);
        s->animCursor = 0;
        s->qAnimDelay = (s16)0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = (u32)0;
        UpdateSpriteAnimation(s);
    }
    strc->vramC += 0xD40;
}

// (80.59%) https://decomp.me/scratch/7VgAJ
NONMATCH("asm/non_matching/game/sa3/c21__Task_270_809B8C8.inc", void Task_270_809B8C8(void))
{
    Code_2_0__270 *strc = TASK_DATA(gCurTask);
    u8 *out;

    if (sub_809BA58(strc) != 0) {
        u32 a, b;
        u32 *unk10;

        if (*strc->unk4 >= 22 && *strc->unk4 <= 28) {
            sub_809B970(strc);
        }

        a = (*strc->unk10 + 0x3C00);
        b = 0x16800U;
        out = strc->unk4;
        unk10 = strc->unk10;
        if (a > b) {
            switch (*out) {
                case 29:
                    *out = 36;
                    TaskDestroy(gCurTask);
                    return;

                case 36:
                    *out = 37;
                    TaskDestroy(gCurTask);
                    return;

                case 4:
                    gCurTask->main = Task_270_809BF9C;
                    return;
            }
        }
        {
            if ((*out == 0x1F)) {
                if ((u32)(*unk10 + 0x3C00) > 0x16800U) {
                    TaskDestroy(gCurTask);
                    return;
                }
                gCurTask->main = Task_270_809BF9C;
            }
        }
    }
}
END_NONMATCH

void sub_809B970(Code_2_0__270 *strc)
{
    u32 var_r5;
    u8 *var_r0_2;
    u8 var_r0;
    u8 var_r0_3;

    var_r5 = 0;
    var_r0 = 0;
    if (GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) {
        var_r5 = gPlayers[PLAYER_1].charFlags.character;
        var_r0 = gPlayers[PLAYER_2].charFlags.character;
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
        if ((gStageData.playerIndex == PLAYER_1) || (gStageData.playerIndex == PLAYER_3)) {
            var_r5 = (u32)gUnknown_03001060.unk4C[0];
            var_r0 = gUnknown_03001060.unk4C[2];
        } else {
            var_r5 = (u32)gUnknown_03001060.unk4C[1];
            var_r0 = gUnknown_03001060.unk4C[3];
        }
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        s16 playerIndex = gStageData.playerIndex;
        s16 partnerIndex = (gStageData.playerIndex + 1) & 1;
        var_r5 = gPlayers[playerIndex].charFlags.character;
        var_r0 = gPlayers[partnerIndex].charFlags.character;
    }

    if ((var_r5 == 0) || (var_r0 == 0)) {
        if ((var_r5 == 2) || (var_r0 == 2)) {
            var_r0_3 = 2;
        } else if ((var_r5 == 3) || (var_r0 == 3)) {
            var_r0_3 = 3;
        } else if ((var_r5 == 4) || (var_r0 == 4)) {
            var_r0_3 = 4;
        } else {
            var_r0_3 = 1;
        }
    } else if (((var_r5 == 4) && (var_r0 == 1)) || ((var_r5 == 1) && (var_r0 == 4))) {
        var_r0_3 = 5;
    } else {
        var_r0_3 = 1;
    }
    strc->unk9 = var_r0_3;
}

// (99.51%) https://decomp.me/scratch/WJqsx
NONMATCH("asm/non_matching/game/sa3/c21__sub_809BA58.inc", bool32 sub_809BA58(Code_2_0__270 *strc))
{
    Sprite *s;
    s16 var_r0_2;
    s16 var_r0_3;
    s32 var_r0;
    u8 *var_r7;
    u8 temp_r0_2;
    u8 temp_r1;
    u8 temp_r1_4;
    u8 temp_r2;
    u8 temp_r2_2;
    u8 var_r5;
    TileInfo2 *temp_r1_2;
    TileInfo2 *temp_r1_3;
    u8 var_r8 = gCharSelect_DisplayOrder[*strc->unk0];

    u32 sp0 = 0;
    u32 sp4 = 0;
    u32 sp8 = 0;
    s16 playerIndex = gStageData.playerIndex;
    const TileInfo2 *var_sl = 0;
    const TileInfo2 *spC = 0;
    if ((s32)playerIndex < 2) {
        if ((((u32)(u8)(*strc->unk4 - 0xC) < 8) && (I(*strc->unk10) > 0x78))
            || (((u32)*strc->unk4 > 0x13U) && (*strc->unk4 != 0x1C) && ((var_r8 != gPlayers[playerIndex].charFlags.character)))) {
            sp8 = 1;
        }
    } else {
        if ((((u32)(u8)(*strc->unk4 - 0xC) < 8) && (I(*strc->unk10) > 0x78))
            || (((u32)*strc->unk4 > 0x13U) && (*strc->unk4 != 0x1C) && (var_r8 != (gPlayers[1 & playerIndex].charFlags.character)))) {
            sp8 = 1;
        }
    }

    if ((*strc->unk4 == 0x16 || *strc->unk4 == 0x17 || *strc->unk4 == 0x18 || *strc->unk4 == 0x19 || *strc->unk4 == 0x1A
         || *strc->unk4 == 0x1B || *strc->unk4 == 0x1C)) {
        if (!(*strc->unk4 == 0x19 || *strc->unk4 == 0x1A || *strc->unk4 == 0x1B)) {
            if (strc->unk9 != 1) {
                s32 unk9 = *(vu8 *)&strc->unk9;
                switch (unk9) {
                    case 2: {
                        if (var_r8 == 0) {
                            sp0 = gUnknown_080D943E[0];
                            var_sl = gUnknown_080D9404[0];
                        } else {
                            sp0 = gUnknown_080D9441[0];
                            var_sl = gUnknown_080D9404[1];
                        }

                        *strc->unk10 = Q(DISPLAY_CENTER_X);
                        *strc->unk14 = Q(DISPLAY_CENTER_Y);
                    } break;

                    case 3: {
                        if (var_r8 == 0) {
                            sp0 = gUnknown_080D943E[1];
                            var_sl = gUnknown_080D9404[4];
                        } else {
                            sp0 = gUnknown_080D9441[1];
                            var_sl = gUnknown_080D9404[5];
                        }
                        *strc->unk10 = Q(DISPLAY_CENTER_X);
                        *strc->unk14 = Q(DISPLAY_CENTER_Y);
                    } break;

                    case 4: {
                        if (var_r8 == 0) {
                            sp0 = gUnknown_080D943E[2];
                            var_sl = gUnknown_080D9404[2];
                        } else {
                            sp0 = gUnknown_080D9441[2];
                            var_sl = gUnknown_080D9404[3];
                        }
                        *strc->unk10 = Q(DISPLAY_CENTER_X);
                        *strc->unk14 = Q(DISPLAY_CENTER_Y);
                    } break;

                    case 5: {
                        if (var_r8 == 1) {
                            sp0 = (u32)gUnknown_080D9444[0];
                            sp4 = (u32)gUnknown_080D9444[2];
                            var_sl = gUnknown_080D9404[7];
                            spC = gUnknown_080D9404[8];
                        } else {
                            sp0 = (u32)gUnknown_080D9444[1];
                            var_sl = gUnknown_080D9404[6];
                        }
                        *strc->unk10 = Q(DISPLAY_CENTER_X);
                        *strc->unk14 = Q(DISPLAY_CENTER_Y);
                    } break;
                }
            } else {
                goto block_46;
            }
        } else {
            goto block_41;
        }
    } else if (*strc->unk4 == 0x19 || *strc->unk4 == 0x1A || *strc->unk4 == 0x1B) {
    block_41:
        strc->unk9 = 0;
        sp8 = 0;
        {
            u32 unk4 = *strc->unk4;
            if (unk4 == 0x1B) {
                strc->unk9 = 1;
            }
        }
        goto block_46;
    } else {
        if (*strc->unk4 == 0x1C) {
            sp8 = 0;
            strc->unk9 = 1;
        }

    block_46:
        if (strc->unk9 == 1) {
            sp0 = gUnknown_080D9438[var_r8];
            sp4 = gUnknown_080D9438[5];
            var_sl = gUnknown_080D93EC[var_r8];
            spC = gUnknown_080D93EC[5];
        } else {
            sp0 = gUnknown_080D9432[var_r8];
            sp4 = gUnknown_080D9432[5];
            var_sl = gUnknown_080D93D4[var_r8];
            spC = gUnknown_080D93D4[5];
            strc->unk9 = 0;
        }
    }

    var_r7 = strc->spr18[0].tiles;
    for (var_r5 = 0; var_r5 < sp0; var_r5++) {
        {
            s = &strc->spr18[var_r5];
            s->tiles = var_r7;
            var_r7 += var_sl[var_r5].numTiles * TILE_SIZE_4BPP;
            s->anim = var_sl[var_r5].anim;
            s->variant = var_sl[var_r5].variant;
            s->prevVariant = -1;
            s->x = (s16)((s32)*strc->unk10 >> 8);
            s->y = (s16)((s32)*strc->unk14 >> 8);
            if (var_r8 != gPlayers[PLAYER_1].charFlags.character) {
                s->oamFlags = SPRITE_OAM_ORDER(2);
            } else {
                s->oamFlags = SPRITE_OAM_ORDER(1);
            }
            s->animCursor = 0;
            s->qAnimDelay = 0;
            s->animSpeed = 0x10;
            s->palId = 0;
            s->frameFlags = 0;
            if (sp8 != 0) {
                s->frameFlags = 0x400;
            } else {
                s->frameFlags = 0;
            }
            UpdateSpriteAnimation(s);
            DisplaySprite(s);
        }
    }
    if (var_r8 == 1) {
        for (var_r5 = 0; var_r5 < sp4; var_r5++) {
            u8 chara;
            s = &strc->spr1A8[var_r5];
            s->tiles = var_r7;
            var_r7 += spC[var_r5].numTiles * TILE_SIZE_4BPP;
            s->anim = spC[var_r5].anim;
            s->variant = spC[var_r5].variant;
            s->prevVariant = -1;
            s->x = I(*strc->unk10);
            s->y = I(*strc->unk14);
            chara = gPlayers[PLAYER_1].charFlags.character;
            if (var_r8 != chara) {
                s->oamFlags = SPRITE_OAM_ORDER(2);
            } else {
                s->oamFlags = SPRITE_OAM_ORDER(1);
            }
            s->animCursor = 0;
            s->qAnimDelay = 0;
            s->animSpeed = 0x10;
            s->palId = 0;
            s->frameFlags = 0;
            if (sp8 != 0) {
                s->frameFlags = 0x400;
            } else {
                s->frameFlags = 0;
            }
            UpdateSpriteAnimation(s);
            DisplaySprite(s);
        }
        if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
            if (!(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[var_r8]) && ((u32)(u8)(*strc->unk4 - 0x19) > 2U)) {
                if (FLAGS_20000 & gFlags) {
                    CopyObjPaletteMasked(gUnknown_080D9448, 0x50U, 0x10U);
                } else {
                    DmaCopy16(3, gUnknown_080D9448, &gObjPalette[0x50], 0x10 * sizeof(ColorRaw));
                    gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
                }
            }
        } else {
            goto ret_1;
        }
    }
    {
        u8 gameMode = CURRENT_GAME_MODE;
        if (((u32)gameMode <= 5U) && !(LOADED_SAVE->unlockedCharacters & gPlayerUnlockedMasks[var_r8])) {
            temp_r1_4 = *strc->unk4;
            if ((u32)(u8)(temp_r1_4 - 25) > 2U) {
                if (((u32)temp_r1_4 > 19) && (gameMode == 5)) {
                    sub_802613C();
                    return 0U;
                }
                if (FLAGS_20000 & gFlags) {
                    CopyObjPaletteMasked(gUnknown_080D9448, gUnknown_080D9468[var_r8] * 0x10, 0x10U);
                } else {
                    DmaCopy16(3, gUnknown_080D9448, &gObjPalette[gUnknown_080D9468[var_r8] * 0x10], 0x20);
                    gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
                }
            }
        }
    }
ret_1:

    return 1U;
}
END_NONMATCH

// returns VRAM tile pointer
void *CreateSomeTask_809BF3C(void *param0, void *param1, void *param2, void *param3, void *tiles)
{
    Code_2_0__270 *temp_r4;

    temp_r4 = TASK_DATA(TaskCreate(Task_270_809B8C8, sizeof(Code_2_0__270), 0xFFU, 0U, TaskDestructor_809BFE4));
    temp_r4->unk9 = 0;
    temp_r4->unk4 = param1;
    temp_r4->unk0 = param0;
    temp_r4->unk8 = 0;
    temp_r4->unk10 = param2;
    temp_r4->unk14 = param3;
    temp_r4->vramC = tiles;
    LoadCharacterSelectSprites(temp_r4);
    return temp_r4->vramC;
}

void Task_270_809BF9C(void)
{
    Code_2_0__270 *strc = TASK_DATA(gCurTask);

    if (*strc->unk4 == 4) {
        strc->unk8 = 0;
        *strc->unk4 = 8;
    } else {
        strc->unk8 = 1;
        *strc->unk4 = 14;
    }

    sub_809BA58(strc);
    gCurTask->main = Task_270_809B8C8;
}

void TaskDestructor_809BFE4(Task *t) { }

void sub_809BFE8(u8 arg0)
{
    Code_2_0__570 *strc;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;
    strc = TASK_DATA(TaskCreate(Task_570_809C44C, sizeof(Code_2_0__570), 0x2100U, 0U, TaskDestructor_809E280));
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
    strc->unk5 = arg0;

    sub_809E078(strc);
    sub_809C354(strc);
    sub_809C274(strc);

    if (0x10000 & gFlags) {
        CopyBgPaletteMasked(gUnknown_08E2EF10[gPlayers->charFlags.character], 0U, 0x10U);
    } else {
        DmaCopy16(3, gUnknown_08E2EF10[gPlayers[PLAYER_1].charFlags.character], &gBgPalette[0x00], 0x20);
        gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    }
    if (0x10000 & gFlags) {
        CopyBgPaletteMasked(gUnknown_08E2EF10[gPlayers[PLAYER_2].charFlags.character], 0x10U, 0x10U);
    } else {
        DmaCopy16(3, gUnknown_08E2EF10[gPlayers[PLAYER_2].charFlags.character], &gBgPalette[0x10], 0x20);
        gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    }
    if (0x10000 & gFlags) {
        CopyBgPaletteMasked(gUnknown_08E2EF10[gPlayers[PLAYER_3].charFlags.character], 0x20U, 0x10U);
    } else {
        DmaCopy16(3, gUnknown_08E2EF10[gPlayers[PLAYER_3].charFlags.character], &gBgPalette[0x20], 0x20);
        gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    }
    if (0x10000 & gFlags) {
        CopyBgPaletteMasked(gUnknown_08E2EF10[gPlayers[PLAYER_4].charFlags.character], 0x30U, 0x10U);
    } else {
        DmaCopy16(3, gUnknown_08E2EF10[gPlayers[PLAYER_4].charFlags.character], &gBgPalette[0x30], 0x20);
        gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
    }
    m4aMPlayAllStop();

    if (strc->unk5 == 0) {
        m4aSongNumStart(MUS_VS_MUSIC_2);
        return;
    }

    m4aSongNumStart(MUS_VS_MUSIC_3);
}

void sub_809C274(Code_2_0__570 *arg0)
{
    Background *bg;

    gBgCntRegs[0] = BGCNT_TXT256x512 | BGCNT_SCREENBASE(24) | BGCNT_CHARBASE(0) | BGCNT_PRIORITY(3);
    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = 0;
    bg = &arg0->bg530;
    bg->graphics.dest = BG_CHAR_ADDR(0);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(24);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = TM_MULTI_VS_BACKDROP;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 30;
    bg->targetTilesY = 40;
    bg->paletteOffset = 0;
    bg->flags = 0;
    DrawBackground(bg);

    gBgCntRegs[1] = BGCNT_TXT256x512 | BGCNT_SCREENBASE(24) | BGCNT_CHARBASE(0) | BGCNT_PRIORITY(0);
    gBgScrollRegs[1][0] = 0;
    gBgScrollRegs[1][1] = DISPLAY_HEIGHT;
    bg->graphics.dest = BG_CHAR_ADDR(0);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(24);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = TM_MULTI_VS_BACKDROP;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 30;
    bg->targetTilesY = 80;
    bg->paletteOffset = 0;
    bg->flags = 1;
    DrawBackground(bg);

    CpuFill16(0xD, (void *)(VRAM + 0xC7FC), 4);
}

void sub_809C354(Code_2_0__570 *strc)
{
    s32 sp0;
    u8 *sp4;
    Sprite *s;
    u8 *temp_r1;
    u8 *var_r3;
    u8 *vram;
    u8 var_r4;
    u8 var_r5;
    const TileInfo2 *temp_r1_2;

    vram = (u8 *)OBJ_VRAM0;
    for (var_r5 = 0; var_r5 < 4; var_r5++) {
        for (var_r4 = 0; var_r4 < gUnknown_080D9618[strc->unk0[var_r5]]; var_r4++) {
            s = &strc->sprites30[var_r5][var_r4];
            temp_r1_2 = gUnknown_080D9564[strc->unk0[var_r5]];
            s->tiles = vram;
            vram += temp_r1_2[var_r4].numTiles * TILE_SIZE_4BPP;
            s->anim = temp_r1_2[var_r4].anim;
            s->variant = temp_r1_2[var_r4].variant;
            s->prevVariant = -1;
            s->x = I(strc->unk10[var_r5].x);
            s->y = I(strc->unk10[var_r5].y);
            s->oamFlags = SPRITE_OAM_ORDER(10);
            s->animCursor = 0;
            s->qAnimDelay = 0;
            s->animSpeed = 0x10;
            s->palId = 0;
            s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
            if (1 & var_r5) {
                s->frameFlags = 0x400;
                SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
            }
            s->hitboxes[0].index = -1;
            UpdateSpriteAnimation(s);
        }
    }

    strc->vramC = vram;
}

void Task_570_809C44C(void)
{
    // NOTE: strc is unused in this function, but needs be to defined for the function to match!
    Code_2_0__570 *strc = TASK_DATA(gCurTask);
    s16 playerIndex = gStageData.playerIndex;
    u8 i;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    gPlayers[playerIndex].charFlags.someIndex = 1;

    for (i = 0; i < 4; i++) {
        if (playerIndex != i) {
            if (GetBit(gUnknown_03001060.unk7, i)) {
                gPlayers[i].charFlags.someIndex = 3;
            } else {
                gPlayers[i].charFlags.someIndex = 2;
            }
        }
    }

    gCurTask->main = Task_570_809C534;
}

void Task_570_809C534(void)
{
    Code_2_0__570 *strc = TASK_DATA(gCurTask);
    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    if (strc->unk6 == 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[0] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[2] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FFF;
        gBldRegs.bldY = 0x10;
        strc->unk8 = 0x1000;
        strc->unk6 = 1;
    }

    sub_809C810(strc);
    sub_809C8C4(strc);

    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = (strc->unk8 >> 8);
        strc->unk8 -= Q(1);
    } else {
        strc->unk6 = 0;
        gBldRegs.bldY = 0;
        gCurTask->main = Task_570_809E0D4;
    }
}

void Task_570_809C620(void)
{
    Code_2_0__570 *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    sub_809C8C4(strc);

    if ((strc->unk4 == 10) || (strc->unk4 == 9 && strc->unk5 != 0) || ((strc->unk4 == 11) && (strc->unk5 != 0))) {
        gCurTask->main = Task_570_809C71C;
    } else if (strc->unk4 == 0) {
        Task **matchingTaskRef;
        u8 var_r2;

        strc->unkA = 0;
        strc->unk6 = 0;
        strc->unk8 = 0;
        strc->unk4 = 0;

        var_r2 = 0;
        matchingTaskRef = &gCurTask;
        for (var_r2 = 0; var_r2 < 4; var_r2++) {
            s32 index = gUnknown_030010AC[var_r2];
            strc->unk0[var_r2] = gUnknown_080D961D[index];
        }
        strc->unk10[0].x = -0x8200;
        strc->unk10[0].y = 0x5000;
        strc->unk10[2].x = -0x8200;
        strc->unk10[2].y = 0xA000;
        strc->unk10[1].x = 0x17200;
        strc->unk10[1].y = 0x5000;
        strc->unk10[3].x = 0x17200;
        strc->unk10[3].y = 0xA000;
        (*matchingTaskRef)->main = Task_570_809E0D4;
    }
}

void Task_570_809C71C(void)
{
    Code_2_0__570 *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    if (strc->unk6 == 0) {
        gDispCnt |= DISPCNT_WIN0_ON;
        gWinRegs[0] = WIN_RANGE(0, DISPLAY_WIDTH);
        gWinRegs[2] = WIN_RANGE(0, DISPLAY_HEIGHT);
        gWinRegs[4] |= 0x3F;
        gWinRegs[5] |= 0x1F;
        gBldRegs.bldCnt = 0x3FFF;
        strc->unk8 = gBldRegs.bldY << 8;
        strc->unk6 = 1;
    }
    sub_809C8C4(strc);
    if (gBldRegs.bldY < 0x10) {
        gBldRegs.bldY = (strc->unk8 >> 8);
        if (strc->unk4 == 11) {
            strc->unk8 += 0x20;
        } else {
            strc->unk8 += 0x100;
        }
    } else {
        gBldRegs.bldY = 0x10;
        strc->unk4 = 0xA;
        gCurTask->main = Task_570_809E164;
    }
}

u32 sub_809C810(Code_2_0__570 *strc)
{
    u8 count = 0;

    if (strc->unk10[0].x < 0x7800) {
        strc->unk10[0].x += 0xC00;
        if (strc->unk10[0].x > 0x7800) {
            strc->unk10[0].x = 0x7800;
            count = 1;
        }
    } else {
        strc->unk10[0].x = 0x7800;
        count = 1;
    }

    if (strc->unk10[2].x < 0x7800) {
        strc->unk10[2].x += 0x780;
        if (strc->unk10[2].x > 0x7800) {
            strc->unk10[2].x = 0x7800;
            count += 1;
        }
    } else {
        strc->unk10[2].x = 0x7800;
        count += 1;
    }

    if (strc->unk10[1].x <= 0x7800) {
        strc->unk10[1].x = 0x7800;
        count += 1;
    } else {
        strc->unk10[1].x -= Q(9);
        if (strc->unk10[1].x < 0x7800) {
            strc->unk10[1].x = 0x7800;
            count += 1;
        }
    }

    if (strc->unk10[3].x <= 0x7800) {
        strc->unk10[3].x = 0x7800;
        count += 1;
    } else {
        strc->unk10[3].x -= Q(7);
        if (strc->unk10[3].x < 0x7800) {
            strc->unk10[3].x = 0x7800;
            count += 1;
        }
    }

    if (count == 4) {
        return 1U;
    }
    return 0U;
}

void sub_809C8C4(Code_2_0__570 *strc)
{
    Vec2_32 *sp0;
    Sprite *s;
    Vec2_32 *var_r3;
    u8 var_r4;
    u8 var_r5;

    for (var_r5 = 0; var_r5 < ARRAY_COUNT(strc->unk10); var_r5++) {
        for (var_r4 = 0; var_r4 < gUnknown_080D9618[strc->unk0[var_r5]]; var_r4++) {
            s = &strc->sprites30[var_r5][var_r4];
            s->x = I(strc->unk10[var_r5].x);
            s->y = I(strc->unk10[var_r5].y);
            if (!(1 & var_r5)) {
                s->x -= 120;
            } else {
                s->x += 120;
            }
            DisplaySprite(s);
        }
    }
}

void sub_809C970(u8 *vram, u8 *someData)
{
    Code_2_0__60 *strc = TASK_DATA(TaskCreate(Task_60_809E284, sizeof(Code_2_0__60), 0x2100U, 0U, TaskDestructor_809E3B4));
    strc->unk6 = 0;
    strc->unk4 = 0;
    strc->unk0 = someData;
    strc->qUnk8 = +Q(120);
    strc->qUnkC = -Q(60);

    {
        Sprite *s = &strc->spr38;
        s->tiles = vram;
        vram += (gUnknown_080D9624[0].numTiles * TILE_SIZE_4BPP);
        s->anim = gUnknown_080D9624[0].anim;
        s->variant = gUnknown_080D9624[0].variant;
        s->prevVariant = -1;
        s->x = I(strc->qUnk8);
        s->y = I(strc->qUnkC);
        s->oamFlags = SPRITE_OAM_ORDER(8);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        s->hitboxes[0].index = -1;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &strc->spr10;
        s->tiles = vram;
        s->anim = gUnknown_080D9624[1].anim;
        s->variant = gUnknown_080D9624[1].variant;
        s->prevVariant = -1;
        s->x = I(strc->qUnk8);
        s->y = I(strc->qUnkC);
        s->oamFlags = SPRITE_OAM_ORDER(8);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        s->hitboxes[0].index = -1;
        UpdateSpriteAnimation(s);
    }
}

void Task_60_809CA64(void)
{
    s16 playerIndex = gStageData.playerIndex;
    Code_2_0__60 *strc = TASK_DATA(gCurTask);
    s16 var_r0;

    sub_809E384(strc);

    if (playerIndex == PLAYER_1) {
        var_r0 = sub_8025A90();
    } else {
        var_r0 = sub_80253CC();
    }

    if (var_r0 < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    if (strc->unk4 < 9) {
        strc->unk4++;
    } else {
        strc->unk4 = 9;
    }

    strc->qUnkC = Q(gUnknown_080D9634[strc->unk4]);

    if (strc->unk4 == 9) {
        if (playerIndex == PLAYER_1) {
            strc->unk6 = 0;
            gCurTask->main = Task_60_809CB30;
        } else {
            gCurTask->main = Task_60_809E1E8;
        }
    }
}

void Task_60_809CB30(void)
{
    s16 playerIndex = gStageData.playerIndex;
    Code_2_0__60 *strc = TASK_DATA(gCurTask);

#ifdef BUG_FIX
    // TODO: Should this be initted to 0 ?
    s16 var_r6 = -1;
#else
    s16 var_r6;
#endif

    sub_809E384(strc);

    if (playerIndex == PLAYER_1) {
        var_r6 = sub_8025A90();
    }

    if (var_r6 < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    if (playerIndex == PLAYER_1) {
        if (++strc->unk6 > 60 && (1 & gPressedKeys)) {
            m4aSongNumStart(SE_SELECT);
            gCurTask->main = Task_60_809E1E8;
        } else if (strc->unk6 > 120) {
            gCurTask->main = Task_60_809E1E8;
        }
    }
}

// Unused?
void Task_60_809CBE8(void)
{
    // TODO: type of strc only a guess
    Code_2_0__60 *strc = TASK_DATA(gCurTask);

    sub_80260F0();

    gDispCnt &= ~(DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
    gBldRegs.bldCnt = 0;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0;
    DmaFill32(3, 0, BG_CHAR_ADDR_FROM_BGCNT(2), 0x40);
    gBgSprites_Unknown1[2] = 0;
    gBgSprites_Unknown2[2][0] = 0;
    gBgSprites_Unknown2[2][1] = 0;
    gBgSprites_Unknown2[2][2] = 0xFF;
    gBgSprites_Unknown2[2][3] = 0x40;
    strc->unk6 = 300;

    gCurTask->main = Task_60_809E31C;
}

void sub_809CC80(u8 *vram, u8 *param1, u8 param2)
{
    u8 i;

    Code_2_0__F4 *strc = TASK_DATA(TaskCreate(Task_F4_809E3B8, sizeof(Code_2_0__F4), 0x2100U, 0U, TaskDestructor_809E4DC));

    strc->unk6 = 0;
    strc->unk0 = param1;
    strc->unk4 = param2;
    strc->unkC[0].x = -Q(0x28);
    strc->unkC[0].y = +Q(0);
    strc->unkC[2].x = -Q(0x28);
    strc->unkC[2].y = +Q(0xA0);
    strc->unkC[1].x = +Q(0x118);
    strc->unkC[1].y = +Q(0);
    strc->unkC[3].x = Q(0x118);
    strc->unkC[3].y = Q(0xA0);

    for (i = 0; i < 4; i++) {
        Sprite *s = &strc->spr2C[i];
        s->tiles = vram;
        vram += gUnknown_080D9640[i].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D9640[i].anim;
        s->variant = gUnknown_080D9640[i].variant;
        s->prevVariant = -1;
        s->x = I(strc->unkC[i].x);
        s->y = I(strc->unkC[i].y);
        s->oamFlags = SPRITE_OAM_ORDER(8);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->hitboxes[0].index = -1;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &strc->sprCC;
        s->tiles = vram;
        vram += (gUnknown_080D9640[4].numTiles * TILE_SIZE_4BPP);
        s->anim = gUnknown_080D9640[4].anim;
        s->variant = gUnknown_080D9640[4].variant;
        s->prevVariant = -1;
        s->x = I(strc->unkC[0].x);
        s->y = I(strc->unkC[0].y);
        s->oamFlags = SPRITE_OAM_ORDER(8);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->hitboxes[0].index = -1;
        UpdateSpriteAnimation(s);
    }
    strc->vram8 = vram;
}

bool32 sub_809CDC8(Code_2_0__F4 *strc)
{
    u8 count = 0;

    if (strc->unkC[0].x < 0) {
        strc->unkC[0].x += Q(8);
        if (strc->unkC[0].x >= 0) {
            strc->unkC[0].x = 0;
            count += 1;
        }
    } else {
        count += 1;
    }

    if (strc->unkC[2].x < 0) {
        strc->unkC[2].x += Q(8);
        if (strc->unkC[2].x > 0) {
            strc->unkC[2].x = 0;
            count += 1;
        }
    } else {
        count += 1;
    }

    if (strc->unkC[1].x > Q(DISPLAY_WIDTH)) {
        strc->unkC[1].x -= Q(8);
        if (strc->unkC[1].x < Q(DISPLAY_WIDTH)) {
            strc->unkC[1].x = Q(DISPLAY_WIDTH);
            count += 1;
        }
    } else {
        count += 1;
    }

    if (strc->unkC[3].x > Q(DISPLAY_WIDTH)) {
        strc->unkC[3].x -= Q(8);
        if (strc->unkC[3].x < Q(DISPLAY_WIDTH)) {
            strc->unkC[3].x = 0;
            count += 1;
        }
    } else {
        count += 1;
    }

    if (count == 4) {
        return 1U;
    }

    return 0U;
}

void sub_809CE58(Code_2_0__F4 *strc)
{
    Sprite *s = NULL;
    u8 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].charFlags.someIndex == 2) {
            s = &strc->sprCC;
            s->x = I(strc->unkC[i].x);
            s->y = I(strc->unkC[i].y);
            if (i == 1) {
                s->x -= 40;
            } else if (i == 2) {
                s->y -= 24;
            } else if (i == 3) {
                s->x -= 40;
                s->y -= 24;
            }
        } else if ((gPlayers[i].charFlags.someIndex == 1) || (gPlayers[i].charFlags.someIndex == 3)) {
            s = &strc->spr2C[i];
            s->x = I(strc->unkC[i].x);
            s->y = I(strc->unkC[i].y);
        }

        DisplaySprite((Sprite *)s);
    }
}

void sub_809CF04(u8 *vram, u8 *someData)
{
    Code_2_0__3C *strc = TASK_DATA(TaskCreate(Task_3C_809E4E0, sizeof(Code_2_0__3C), 0x2100U, 0U, TaskDestructor_809E630));
    Sprite *s;
    strc->unk6 = 0;
    strc->unk4 = 0;
    strc->unk0 = someData;
    strc->qUnkC = -0x7800;
    strc->qUnk10 = 0x5000;

    s = &strc->spr14;
    s->tiles = vram;
    vram += (gUnknown_080D9668[0].numTiles * TILE_SIZE_4BPP);

    s->anim = gUnknown_080D9668[0].anim;
    s->variant = gUnknown_080D9668[0].variant;
    s->prevVariant = -1;
    s->x = I(strc->qUnkC);
    s->y = I(strc->qUnk10);
    s->oamFlags = SPRITE_OAM_ORDER(8);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    UpdateSpriteAnimation(s);
    strc->vram8 = vram;
}

void sub_809CFA8(u8 *vram, u8 *someData)
{
    Code_2_0__3C *strc = TASK_DATA(TaskCreate(Task_3C_809D04C, sizeof(Code_2_0__3C), 0x2100U, 0U, TaskDestructor_809E688));
    Sprite *s;
    strc->unk6 = 0;
    strc->unk4 = 0;
    strc->unk0 = someData;
    strc->qUnkC = -0x7800;
    strc->qUnk10 = 0x5000;

    s = &strc->spr14;
    s->tiles = vram;
    vram += (gUnknown_080D9678[3].numTiles * TILE_SIZE_4BPP);

    s->anim = gUnknown_080D9678[3].anim;
    s->variant = gUnknown_080D9678[3].variant;
    s->prevVariant = -1;
    s->x = I(strc->qUnkC);
    s->y = I(strc->qUnk10);
    s->oamFlags = SPRITE_OAM_ORDER(7);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    UpdateSpriteAnimation(s);
    strc->vram8 = vram;
}

void Task_3C_809D04C(void)
{
    union MultiSioData *send = &gMultiSioSend;
    s16 playerIndex = gStageData.playerIndex;
    Code_2_0__3C *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    sub_809E66C(strc);

    if (sub_809E634(strc) == 1) {
        if (playerIndex == PLAYER_1) {
            if (1 & gPressedKeys) {
                send->pat0.unk0 = 0x6613;
                gCurTask->main = Task_3C_809D148;
            } else if (2 & gPressedKeys) {
                send->pat0.unk0 = 0x6614;
                gCurTask->main = Task_3C_809D148;
            }
        } else {
            union MultiSioData *recv = &gMultiSioRecv[0];
            send->pat0.unk0 = 0x6615;
            if (recv->pat0.unk0 == 0x6613) {
                send->pat0.unk0 = 0x6613;
                *strc->unk0 = 0xA;
                TaskDestroy(gCurTask);
                return;
            } else if (recv->pat0.unk0 == 0x6614) {
                send->pat0.unk0 = 0x6614;
                *strc->unk0 = 0;
                strc->unk4 = 0;
                TaskDestroy(gCurTask);
                return;
            }
        }
    }
}

void Task_3C_809D148(void)
{
    u8 *temp_r2;
    u8 temp_r0_2;
    u8 temp_r1;
    u8 var_r3;
    u8 sp0[3] = { 0 };
    u8 sp4[ARRAY_COUNT(sp0)] = { 0 };
    u8 var_r6 = 0;
    u8 var_r7 = 0;
    Code_2_0__3C *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    sub_809E66C(strc);

    for (var_r3 = 0; var_r3 < 3; var_r3++) {
        if (gPlayers[var_r3].charFlags.someIndex == 3) {
            sp0[var_r3] = 1;
            var_r7 += 1;
        }
        if (sp0[var_r3] == 1) {
            union MultiSioData *recv = &gMultiSioRecv[var_r3];
            if (recv->pat0.unk0 == 0x6613) {
                *strc->unk0 = 10;
            } else if (recv->pat0.unk0 == 0x6614) {
                *strc->unk0 = 0;
                strc->unk4 = 0;
            }
        }
        if (sp0[var_r3] != 0) {
            if ((sp4[var_r3] != 0) && (sp0[var_r3] == sp4[var_r3])) {
                var_r6 += 1;
            }
        }
    }

    if (var_r6 == var_r7) {
        TaskDestroy(gCurTask);
    }
}

void sub_809D27C(u8 *vram, void *someData)
{
    s32 sp4 = 0;
    s32 sp8;
    s32 var_r2;
    Code_2_0__64 *strc = TASK_DATA(TaskCreate(Task_64_809D3C4, sizeof(Code_2_0__64), 0x2100U, 0U, TaskDestructor_809E774));
    s32 language = LOADED_SAVE->language;
    s32 index;

    strc->unk6 = sp4;
    strc->unk4 = 0;
    strc->unk0 = someData;
    strc->qUnkC = -Q(120);
    strc->qUnk10 = +Q(80);

    switch (gStageData.unkB8) {
        case 0: {
            var_r2 = 0;
            sp4 = 1;
        } break;

        case 1: {
            var_r2 = 1;
            sp4 = 0;
        } break;

        default: {
            var_r2 = 2;
            sp4 = 2;
        } break;
    }

    {
        Sprite *s = &strc->spr14;
        s->tiles = vram;
        vram += (gUnknown_080D9678[var_r2 + (language * 4)].numTiles * TILE_SIZE_4BPP);
        s->anim = gUnknown_080D9678[var_r2 + language * 4].anim;
        s->variant = gUnknown_080D9678[var_r2 + language * 4].variant;
        s->prevVariant = -1;
        s->x = (s16)((s32)strc->qUnkC >> 8);
        s->y = (s16)((s32)strc->qUnk10 >> 8);
        s->oamFlags = SPRITE_OAM_ORDER(7);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        sp8 = 0;
        UpdateSpriteAnimation(s);
    }
    {
        Sprite *s = &strc->spr3C;
        s->tiles = vram;
        index = sp4 + language * 4;
        vram += (gUnknown_080D9678[index].numTiles * TILE_SIZE_4BPP);
        s->anim = gUnknown_080D9678[index].anim;
        s->variant = gUnknown_080D9678[index].variant;
        s->prevVariant = -1;
        s->x = I(strc->qUnkC);
        s->y = I(strc->qUnk10);
        s->oamFlags = SPRITE_OAM_ORDER(7);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        UpdateSpriteAnimation(s);
    }
    strc->vram8 = vram;
}

void Task_64_809D3C4(void)
{
    union MultiSioData *send = &gMultiSioSend;
    s16 playerIndex = gStageData.playerIndex;
    Code_2_0__64 *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    sub_809E740(strc);

    if (sub_809E708(strc) == 1) {
        if (playerIndex == PLAYER_1) {
            if (++strc->unk6 >= 90) {
                strc->unk6 = 0;
                send->pat0.unk0 = 0x6611;
                gCurTask->main = Task_64_809D498;
            }
        } else {
            union MultiSioData *recv = gMultiSioRecv;
            send->pat0.unk0 = 0x6610;
            if (recv->pat0.unk0 == 0x6611) {
                send->pat0.unk0 = 0x6611;
                sub_809D5B8(strc->unk0, strc->vram8);
                gCurTask->main = Task_64_809E68C;
            }
        }
    }
}

void Task_64_809D498(void)
{
    u8 sp0[3] = { 0 };
    u8 sp4[ARRAY_COUNT(sp0)] = { 0 };
    u8 var_r6 = 0;
    u8 var_r7 = 0;
    Code_2_0__64 *strc = TASK_DATA(gCurTask);
    u8 var_r4;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    for (var_r4 = 0; var_r4 < ARRAY_COUNT(sp0); var_r4++) {
        s32 r3;
        if (gPlayers[var_r4].charFlags.someIndex == 3) {
            sp0[var_r4] = 1;
            var_r7 += 1;
        }

        if (sp0[var_r4] == 1) {
            union MultiSioData *recv = &gMultiSioRecv[var_r4];
            if (recv->pat0.unk0 == 0x6611) {
                sp4[var_r4] = 1;
            }
        }
        if (sp0[var_r4] != 0) {
            if ((sp4[var_r4] != 0) && (sp0[var_r4] == sp4[var_r4])) {
                var_r6 += 1;
            }
        }
    }

    if (var_r6 == var_r7) {
        sub_809D5B8(strc->unk0, strc->vram8);
        gCurTask->main = Task_64_809E68C;
    }
}

void sub_809D5B8(u8 *someData, u8 *vram)
{
    Code_2_1 *strc = TASK_DATA(TaskCreate(Task_D4_809D810, sizeof(Code_2_1), 0x2100U, 0U, TaskDestructor_809E858));
    strc->vramC = vram;
    strc->unk0 = someData;
    strc->unk5 = 0;
    strc->unk6 = 0;
    strc->unk8 = 0;
    strc->unkA = 0;
    strc->unk10 = Q(160);
    strc->unk18 = 0;
    strc->unk1C = +Q(120);
    strc->unk20 = -Q(50);
    strc->unk2C = -Q(120);
    strc->unk30 = +Q(80);
    strc->unk24 = -Q(50);
    strc->unk28 = +Q(80);
    sub_809D6A0(strc);

    gWinRegs[2] = (I(strc->unk18) * WIN_RANGE(1, 1)) + WIN_RANGE(0, I(strc->unk10));
    gDispCnt |= DISPCNT_BG1_ON;
    gBgPalette[0] = 0;
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;

    CpuFastSet(&gUnknown_080D97F8, &OBJ_PLTT[0 * PALETTE_LEN_4BPP], (20 * sizeof(ColorRaw)));
    CpuFastSet(&gUnknown_080D9898, &gObjPalette[7 * PALETTE_LEN_4BPP], (4 * sizeof(ColorRaw)));
    CpuFastSet(&gUnknown_080D97F8, &gObjPalette[0 * PALETTE_LEN_4BPP], (20 * sizeof(ColorRaw)));

    gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
}

void sub_809D6A0(Code_2_1 *strc)
{
    u8 lang = LOADED_SAVE->language;
    s32 lang4;

    {
        Sprite *s = &strc->spr34;
        s->tiles = strc->vramC;
        strc->vramC += gUnknown_080D9738[lang4 = lang * 4].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D9738[lang * 4].anim;
        s->variant = gUnknown_080D9738[lang * 4].variant;
        s->prevVariant = -1;
        s->x = I(strc->unk1C);
        s->y = I(strc->unk20);
        s->oamFlags = SPRITE_OAM_ORDER(6);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0x80;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &strc->spr5C;
        s->tiles = strc->vramC;
        strc->vramC += gUnknown_080D9738[lang4 + 1].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D9738[lang4 + 1].anim;
        s->variant = gUnknown_080D9738[lang4 + 1].variant;
        s->prevVariant = -1;
        s->x = I(strc->unk24);
        s->y = I(strc->unk28);
        s->oamFlags = SPRITE_OAM_ORDER(6);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &strc->spr84;
        s->tiles = strc->vramC;
        strc->vramC += gUnknown_080D9738[lang4 + 2].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D9738[lang4 + 2].anim;
        s->variant = gUnknown_080D9738[lang4 + 2].variant;
        s->prevVariant = -1;
        s->x = I(strc->unk24);
        s->y = I(strc->unk28);
        s->oamFlags = SPRITE_OAM_ORDER(6);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }

    {
        Sprite *s = &strc->sprAC;
        s->tiles = strc->vramC;
        strc->vramC += gUnknown_080D9738[3].numTiles * TILE_SIZE_4BPP;
        s->anim = gUnknown_080D9738[3].anim;
        s->variant = gUnknown_080D9738[3].variant;
        s->prevVariant = -1;
        s->x = I(strc->unk2C);
        s->y = I(strc->unk30);
        s->oamFlags = SPRITE_OAM_ORDER(6);
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->animSpeed = 0x10;
        s->palId = 0;
        s->frameFlags = 0;
        UpdateSpriteAnimation(s);
    }
}

void Task_D4_809D810(void)
{
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    u8 temp_r5;
    u8 var_r6;
    Code_2_1 *strc;
    union MultiSioData *send = &gMultiSioSend;

    temp_r5 = gStageData.playerIndex;
    var_r6 = 0;
    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    strc = TASK_DATA(gCurTask);

    if (temp_r5 != 0) {
        send->pat0.unk0 = 0x6611;
    }

    sub_809E7DC(strc);

    if (strc->unkA == 0) {
        gBldRegs.bldCnt = 0x3FFF;
        gDispCnt |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        gWinRegs[WINREG_WIN0H] = WIN_RANGE(0, WIN_GET_HIGHER(-1));
        gWinRegs[WINREG_WIN1H] = WIN_RANGE(0, WIN_GET_HIGHER(-1));
        gWinRegs[WINREG_WIN1V] = WIN_RANGE(0, WIN_GET_HIGHER(-1));
        gWinRegs[WINREG_WININ] = 0x3112;
        gWinRegs[WINREG_WINOUT] = 0;
        gBldRegs.bldAlpha = 0x1F;
        gBldRegs.bldY = 6;
        strc->unk8 = 0x600;
        strc->unkA = 1;
    }

    if (strc->unk18 <= Q(68)) {
        strc->unk18 += Q(4);
        if (strc->unk18 >= Q(68)) {
            strc->unk18 = Q(68);
            var_r6 += 1;
        }
    }

    if (strc->unk10 >= Q(24)) {
        strc->unk10 -= Q(8);
        if (strc->unk10 <= Q(24)) {
            strc->unk10 = Q(24);
            var_r6 += 1;
        }
    }

    gWinRegs[WINREG_WIN0V] = (I(strc->unk18) * WIN_RANGE(1, 1)) + WIN_RANGE(0, I(strc->unk10));

    if (var_r6 == 2) {
        gBldRegs.bldCnt = 0x3FFF;
        gWinRegs[WINREG_WININ] = 0x3112;
        gBldRegs.bldAlpha = 0x1F;
        gBldRegs.bldY = 6;
        strc->unkA = 0;
        gCurTask->main = Task_D4_809D960;
    }
}

void Task_D4_809D960(void)
{
    union MultiSioData *send = &gMultiSioSend;
    u8 playerIndex = gStageData.playerIndex;
    u8 var_r5 = 0;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    if (playerIndex != 0) {
        send->pat0.unk0 = 0x6611;
    }

    {
        Code_2_1 *strc = TASK_DATA(gCurTask);
        sub_809E7DC(strc);
        sub_809DFAC(strc);
        sub_809E018(strc);

        if (sub_809E7F8(strc) == 1) {
            var_r5 += 1;
        }
        if (sub_809E828(strc) == 1) {
            var_r5 += 1;
        }
        if (var_r5 == 2) {
            gCurTask->main = Task_D4_809DA18;
        }
    }
}

void Task_D4_809DA18(void)
{
    union MultiSioData *send = &gMultiSioSend;
    s16 playerIndex = gStageData.playerIndex;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    {
        Code_2_1 *strc = TASK_DATA(gCurTask);
        sub_809E7DC(strc);
        sub_809DFAC(strc);
        sub_809E018(strc);

        if (playerIndex != 0) {
            union MultiSioData *recv = gMultiSioRecv;
            if (recv->pat0.unk0 == 0x6612) {
                if (strc->unk5 == 1) {
                    m4aMPlayAllStop();
                    m4aSongNumStart(MUS_VS_BGM_5);
                }

                gCurTask->main = Task_D4_809DCA4;
            } else if (recv->pat0.unk0 != 0x6611) {
                if ((u8)recv->pat0.unk0 > 1U) {
                    strc->unk5 = 0;
                }
                strc->unk5 = (u8)recv->pat0.unk0;
                if (strc->unk5 > 1U) {
                    strc->unk5 = 0;
                }
                send->pat0.unk0 = (u16)strc->unk5;
            } else {
                send->pat0.unk0 = 0x6611;
            }
        } else {
            if (DPAD_LEFT & gRepeatedKeys) {
                m4aSongNumStart(SE_DPAD_SELECT);
                strc->unk5 = 0;
            }
            if (DPAD_RIGHT & gRepeatedKeys) {
                m4aSongNumStart(SE_DPAD_SELECT);
                strc->unk5 = 1;
            }
            send->pat0.unk0 = (u16)strc->unk5;
            if (!(B_BUTTON & gPressedKeys)) {
                if (!(A_BUTTON & gPressedKeys))
                    return;
            } else {
                strc->unk5 = 1;
            }

            if (strc->unk5 == 1) {
                m4aMPlayAllStop();
                m4aSongNumStart(MUS_VS_BGM_5);
            } else {
                m4aSongNumStart(SE_SELECT);
            }

            gCurTask->main = Task_D4_809DB74;
        }
    }
}

void Task_D4_809DB74(void)
{
    union MultiSioData *send = &gMultiSioSend;
    u8 sp0[3] = { 0 };
    u8 sp4[ARRAY_COUNT(sp0)] = { 0 };
    u8 var_r7 = 0;
    u8 var_r8 = 0;
    Code_2_1 *strc = TASK_DATA(gCurTask);
    u8 i;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    send->pat0.unk0 = strc->unk5;

    for (i = 0; i < ARRAY_COUNT(sp0); i++) {
        if (gPlayers[i].charFlags.someIndex == 3) {
            sp0[i] = 1;
            var_r8 += 1;
        }

        if (sp0[i] == 1) {
            union MultiSioData *recv = &gMultiSioRecv[i];
            if (recv->pat0.unk0 == strc->unk5) {
                sp4[i] = 1;
            }
        }

        if (sp0[i] != 0) {
            if ((sp4[i] != 0) && (sp0[i] == sp4[i])) {
                var_r7 += 1;
            }
        }
    }

    if (var_r7 == var_r8) {
        send->pat0.unk0 = 0x6612;
        gCurTask->main = Task_D4_809DCA4;
    }
}

void Task_D4_809DCA4(void)
{
    union MultiSioData *send = &gMultiSioSend;
    s16 temp_r4 = gStageData.playerIndex;
    u8 var_r7 = 0;
    u8 sp0[3] = { 0 };
    u8 sp4[ARRAY_COUNT(sp0)] = { 0 };
    u8 var_sb = 0;
    u8 var_r8 = 0;
    Code_2_1 *strc = TASK_DATA(gCurTask);
    union MultiSioData *recv;
    u8 i;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    if (temp_r4 == 0) {
        for (i = 0; i < ARRAY_COUNT(sp0); i++) {
            if (gPlayers[i].charFlags.someIndex == 3) {
                sp0[i] = 1;
                var_r8 += 1;
            }

            if (sp0[i] == 1) {
                recv = &gMultiSioRecv[i];
                if (recv->pat0.unk0 == 0x6612) {
                    sp4[i] = 1;
                }
            }

            if (sp0[i] != 0) {
                if ((sp4[i] != 0) && (sp0[i] == sp4[i])) {
                    var_sb += 1;
                }
            }
        }

        if (var_sb == var_r8) {
            var_r7 = 1;
        }
    } else {
        send->pat0.unk0 = 0x6612;
        recv = &gMultiSioRecv[0];
        if (recv->pat0.unk0 == 0x6612) {
            var_r7 = 1;
        }
    }

    if (var_r7 != 0) {
        if (strc->unk18 <= 0x5000) {
            if (strc->unk5 == 1) {
                strc->unk18 += Q(0.25);
            } else {
                strc->unk18 += Q(1.00);
            }
            if (strc->unk18 >= 0x5000) {
                strc->unk18 = 0x5000;
                var_r7 += 1;
            }
        }

        if (strc->unk10 >= 0) {
            if (strc->unk5 == 1) {
                strc->unk10 -= Q(0.5);
            } else {
                strc->unk10 -= Q(2);
            }
            if ((s32)strc->unk10 <= 0) {
                strc->unk10 = 0;
                var_r7 += 1;
            }
        }
        gWinRegs[2] = (I(strc->unk18) * WIN_RANGE(1, 1)) + WIN_RANGE(0, I(strc->unk10));
        if (var_r7 == 3) {
            if (strc->unk5 == 1) {
                *strc->unk0 = 0xB;
            } else {
                *strc->unk0 = 9;
            }
            gDispCnt &= ~0x200;
            gCurTask->main = Task_D4_809E778;
        }
    }
}

void sub_809DE9C(Code_2_1 *unused)
{
    s32 var_r4;
    s8 i;
    VsRecords *vsrec;
    s16 playerIndex = gStageData.playerIndex;

    switch (gStageData.unkB8) {
        case 0:
            var_r4 = playerIndex % 2u;
            break;
        case 1:
            var_r4 = gStageData.unkB8 & ~playerIndex;
            break;
        case 2:
            var_r4 = 2;
            break;
        default:
            return;
    }

    switch (var_r4) {
        case 0:
            if (LOADED_SAVE->vsWins < MAX_MULTIPLAYER_SCORE) {
                LOADED_SAVE->vsWins += 1;
            }
            break;
        case 1:
            if (LOADED_SAVE->vsLosses < MAX_MULTIPLAYER_SCORE) {
                LOADED_SAVE->vsLosses += 1;
            }
            break;
        case 2:
            if (LOADED_SAVE->vsDraws < MAX_MULTIPLAYER_SCORE) {
                LOADED_SAVE->vsDraws += 1;
            }
            break;
        default:
            return;
    }

    for (i = 3; i >= 0; i--) {
        if (GetBit(gUnknown_03001060.unk7, i) && ((playerIndex % 2u) != (i % 2u))) {
            vsrec = sub_8001C30(gUnknown_03001060.unkC[i], gUnknown_03001060.unk1C[i]);
            switch (var_r4) {
                case 0:
                    if (vsrec->losses < MAX_MULTIPLAYER_SCORE) {
                        vsrec->losses += 1;
                    }
                    break;
                case 1:
                    if (vsrec->wins < MAX_MULTIPLAYER_SCORE) {
                        vsrec->wins += 1;
                    }
                    break;
                case 2:
                    if (vsrec->draws < MAX_MULTIPLAYER_SCORE) {
                        vsrec->draws += 1;
                    }
                    break;
            }
        }
    }
}

void sub_809DFAC(Code_2_1 *strc)
{
    Sprite *s = &strc->sprAC;
    s->x = 100;
    s->y = 80;
    SPRITE_FLAG_CLEAR(s, X_FLIP);
    if (strc->unk5 == 0) {
        s->palId = 4;
    } else {
        s->palId = 0;
    }
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    s->x = 140;
    s->y = 80;
    SPRITE_FLAG_SET(s, X_FLIP);
    if (strc->unk5 == 0) {
        s->palId = 0;
    } else {
        s->palId = 4;
    }
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_809E018(Code_2_1 *strc)
{
    {
        Sprite *s = &strc->spr5C;

        s->x = I(strc->unk24);
        s->y = I(strc->unk28);
        if (strc->unk5 == 0) {
            s->palId = 0;
        } else {
            s->palId = 2;
        }
        s->frameFlags = 0;
        DisplaySprite(s);
    }

    {
        Sprite *s = &strc->spr84;
        s->x = DISPLAY_WIDTH - I(strc->unk24);
        s->y = I(strc->unk28);
        if (strc->unk5 == 0) {
            s->palId = 2;
        } else {
            s->palId = 0;
        }
        s->frameFlags = 0;
        DisplaySprite(s);
    }
}

void sub_809E078(Code_2_0__570 *strc)
{
    u8 var_r2;

    strc->unkA = 0;
    strc->unk6 = 0;
    strc->unk8 = 0;
    strc->unk4 = 0;

    for (var_r2 = 0; var_r2 < ARRAY_COUNT(strc->unk0); var_r2++) {
        s32 index = gUnknown_030010AC[var_r2];
        strc->unk0[var_r2] = gUnknown_080D961D[index];
    }

    strc->unk10[0].x = -Q(130);
    strc->unk10[0].y = +Q(80);
    strc->unk10[2].x = -Q(130);
    strc->unk10[2].y = +Q(160);
    strc->unk10[1].x = +Q(370); // TODO: Q(DISPLAY_WIDTH + 130) ?
    strc->unk10[1].y = +Q(80);
    strc->unk10[3].x = +Q(370);
    strc->unk10[3].y = +Q(160); // TODO: Q(DISPLAY_HEIGHT) ?
}

void Task_570_809E0D4(void)
{
    s8 temp_r0;
    u16 temp_r4;
    Code_2_0__570 *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    sub_809C8C4(strc);

    if (sub_809C810(strc) == 1) {
        strc->unk4 = 1;
        sub_809CC80(strc->vramC, &strc->unk4, strc->unk5);
        gCurTask->main = Task_570_809C620;
    }
}

void Task_570_809E164(void)
{
    Code_2_0__570 *strc = TASK_DATA(gCurTask);
    if ((s32)(sub_802610C() << 0x10) < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    if (strc->unk4 == 10) {
        if (strc->unk5 != 0) {
            TaskDestroy(gCurTask);
            return;
        }

        sub_809E85C(0);
        TaskDestroy(gCurTask);
    }
}

void Task_60_809E1E8(void)
{
    s16 temp_r0;
    u16 var_r0;
    s16 temp_r4 = gStageData.playerIndex;
    Code_2_0__60 *strc = TASK_DATA(gCurTask);
    sub_809E384(strc);
    if (temp_r4 == 0) {
        var_r0 = sub_8025360();
    } else {
        var_r0 = sub_8025AA8();
    }
    temp_r0 = (s16)var_r0;
    if ((s32)temp_r0 < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    if (temp_r0 == 1) {
        *strc->unk0 = 0xA;
        TaskDestroy(gCurTask);
    }
}

void TaskDestructor_809E280(Task *t) { }

void Task_60_809E284(void)
{
    u16 var_r0;
    s16 temp_r4 = gStageData.playerIndex;
    Code_2_0__60 *strc = TASK_DATA(gCurTask);

    sub_809E384(strc);
    if (temp_r4 == 0) {
        var_r0 = sub_8025A90();
    } else {
        var_r0 = sub_80253CC();
    }
    if ((s32)(var_r0 << 0x10) < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    if (sub_809E354(strc) == 1) {
        gCurTask->main = Task_60_809CA64;
    }
}

void Task_60_809E31C(void)
{
    // TODO: type of strc only a guess
    Code_2_0__60 *temp_r1 = TASK_DATA(gCurTask);
    if (--temp_r1->unk6 == 0) {
        *temp_r1->unk0 = 0xA;
        sub_808ADF0(1U);
        TaskDestroy(gCurTask);
    }
}

bool32 sub_809E354(Code_2_0__60 *strc)
{
    if (strc->qUnkC >= Q(80) || (strc->qUnkC += Q(16)) >= Q(80)) {
        strc->qUnkC = Q(80);
        return 1;
    }

    return 0;
}

void sub_809E384(Code_2_0__60 *strc)
{
    {
        Sprite *s = &strc->spr10;
        s->x = I(strc->qUnk8);
        s->y = I(strc->qUnkC);
        DisplaySprite(s);
    }
    {
        Sprite *s = &strc->spr38;
        s->x = I(strc->qUnk8);
        s->y = I(strc->qUnkC);
        DisplaySprite(s);
    }
}

void TaskDestructor_809E3B4(Task *t) { }

void Task_F4_809E3B8(void)
{
    u8 temp_r0;
    Code_2_0__F4 *strc = TASK_DATA(gCurTask);

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    sub_809CE58(strc);

    if (sub_809CDC8(strc) == 1) {
        if (strc->unk4 == 0) {
            sub_809C970(strc->vram8, strc->unk0);
        } else if (strc->unk4 == 1) {
            sub_809CF04(strc->vram8, strc->unk0);
        }
        gCurTask->main = Task_809E458;
    }
}

void Task_809E458(void)
{
    Code_2_0__F4 *strc = TASK_DATA(gCurTask);
    u8 temp_r0;

    if (sub_802610C() < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    sub_809CE58(strc);

    if (*strc->unk0 == 10) {
        TaskDestroy(gCurTask);
        return;
    } else if (*strc->unk0 == 0) {
        TaskDestroy(gCurTask);
        return;
    }
}

void TaskDestructor_809E4DC(Task *t) { }

void Task_3C_809E4E0(void)
{
    Code_2_0__3C *strc = TASK_DATA(gCurTask);
    if ((s32)(sub_802610C() << 0x10) < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }
    sub_809E5E4(strc);
    if (sub_809E5AC(strc) == 1) {
        if (strc->unk4 == 1) {
            sub_809CFA8(strc->vram8, strc->unk0);
            gCurTask->main = Task_809E574;
        } else {
            sub_809D27C(strc->vram8, strc->unk0);
            gCurTask->main = Task_809E574;
        }
    }
}

void Task_809E574(void)
{
    Code_2_0__3C *strc = TASK_DATA(gCurTask);
    sub_809E5E4(strc);

    if (*strc->unk0 == 10) {
        TaskDestroy(gCurTask);
        return;
    } else if (*strc->unk0 == 0) {
        TaskDestroy(gCurTask);
        return;
    }
}

bool32 sub_809E5AC(Code_2_0__3C *strc)
{
    if (strc->qUnkC < Q(120)) {
        strc->qUnkC += Q(16);
        if (strc->qUnkC > Q(120)) {
            strc->qUnkC = Q(120);
            return TRUE;
        }
    } else {
        strc->qUnkC = Q(120);
        return TRUE;
    }

    return FALSE;
}

void sub_809E5E4(Code_2_0__3C *strc)
{
    Sprite *s = &strc->spr14;
    s->x = I(strc->qUnkC);
    s->y = I(strc->qUnk10);
    s->frameFlags &= ~0x400;
    DisplaySprite(s);

    s->x = DISPLAY_WIDTH - I(strc->qUnkC);
    s->y = I(strc->qUnk10);
    s->frameFlags |= 0x400;
    DisplaySprite(s);
}

void TaskDestructor_809E630(Task *t) { }

bool32 sub_809E634(Code_2_0__3C *strc)
{
    if (strc->qUnkC < Q(120)) {
        strc->qUnkC += Q(8);
        if (strc->qUnkC > Q(120)) {
            strc->qUnkC = Q(120);
            return 1;
        }
    } else {
        strc->qUnkC = Q(120);
        return 1;
    }

    return 0;
}

void sub_809E66C(Code_2_0__3C *strc)
{
    Sprite *s = &strc->spr14;
    s->x = I(strc->qUnkC);
    s->y = I(strc->qUnk10);
    DisplaySprite(s);
}

void TaskDestructor_809E688(Task *t) { }

void Task_64_809E68C(void)
{
    Code_2_0__64 *temp_r4 = TASK_DATA(gCurTask);
    if ((s32)(sub_802610C() << 0x10) < 0) {
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        sub_80A1A4C(C3EC_3);
        return;
    }

    if (*temp_r4->unk0 == 10) {
        TaskDestroy(gCurTask);
        return;
    } else if (*temp_r4->unk0 == 0) {
        TaskDestroy(gCurTask);
        return;
    }
}

bool32 sub_809E708(Code_2_0__64 *strc)
{
    if (strc->qUnkC < 0x2800) {
        strc->qUnkC += Q(8);
        if (strc->qUnkC > 0x2800) {
            strc->qUnkC = 0x2800;
            return 1;
        }
    } else {
        strc->qUnkC = 0x2800;
        return 1;
    }

    return 0;
}

void sub_809E740(Code_2_0__64 *strc)
{
    {
        Sprite *s = &strc->spr14;
        s->x = I(strc->qUnkC);
        s->y = I(strc->qUnk10);
        DisplaySprite(s);
    }
    {
        Sprite *s = &strc->spr3C;
        ;
        s->x = DISPLAY_WIDTH - I(strc->qUnkC);
        s->y = I(strc->qUnk10);
        DisplaySprite(s);
    }
}

void TaskDestructor_809E774(Task *t) { }

void Task_D4_809E778(void)
{
    Code_2_1 *strc = TASK_DATA(gCurTask);
    if (*strc->unk0 == 0xA) {
        if (strc->unk5 != 0) {
            gDispCnt &= 0x9FFF;
            sub_80AD9E4();
            TaskDestroy(gCurTask);
            return;
        }
        sub_809DE9C(strc);
        CURRENT_GAME_MODE = GAME_MODE_MP_MULTI_PACK;
        CreateMultiPakConnectionCheck(0xFF);
        TaskDestroy(gCurTask);
    }
}

void sub_809E7DC(Code_2_1 *strc)
{
    Sprite *s = &strc->spr34;
    s->x = I(strc->unk1C);
    s->y = I(strc->unk20);
    DisplaySprite(s);
}

bool32 sub_809E7F8(Code_2_1 *strc)
{
    s32 temp_r0;
    s32 temp_r0_2;

    temp_r0 = strc->unk20;
    if ((strc->unk20 >= Q(50)) || ((strc->unk20 += Q(16)) >= Q(50))) {
        strc->unk20 = Q(50);
        return 1;
    }
    return 0;
}

bool32 sub_809E828(Code_2_1 *strc)
{
    if ((strc->unk24 >= Q(60)) || (strc->unk24 += Q(16)) >= Q(60)) {
        strc->unk24 = Q(60);
        return 1;
    }

    return 0;
}

void TaskDestructor_809E858(Task *t) { }

void sub_809E85C(u8 arg0)
{
    u8 i;
    Code_2_2 *strc;
    struct Task *t;

    gDispCnt = DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;
    t = TaskCreate(Task_809EBF4, sizeof(Code_2_2), 0x2100U, 0U, TaskDestructor_809F84C);
    strc = TASK_DATA(t);
    strc->unk2 = arg0;
    strc->language = LOADED_SAVE->language;
    strc->unk3 = 0;
    strc->unk4 = 0;
    strc->unk12 = 0;
    strc->unk14 = 0;
    strc->unk18 = 0;
    strc->unk1C = 0;
    strc->unkE = 0;
    strc->unk10 = 0;
    strc->unk20 = 0;
    strc->unk24 = 0;
    strc->unk28 = 0;
    strc->unk2C = 0;
    strc->unk30 = 0;
    strc->unk34 = 0;
    strc->unk1 = (u8)gUnknown_03001060.unk50;
    strc->qUnk38 = Q(132);
    strc->qUnk3C = Q(132);
    strc->qUnk40 = Q(124);
    strc->qUnk44 = Q(132);

    if ((arg0 == 0) || (LOADED_SAVE->unlockedZones > ZONE_FINAL)) {
        strc->unlockedZones = ZONE_FINAL;
    } else {
        strc->unlockedZones = LOADED_SAVE->unlockedZones;
    }

    for (i = 0; i < ARRAY_COUNT(strc->unk7); i++) {
        if (strc->unk2 == 0) {
            strc->unk7[i] = 3;
        } else {
            if (LOADED_SAVE->unlockedStages[i] != 0) {
                strc->unk7[i] = (LOADED_SAVE->unlockedStages[i] >> 1) + 1;
                if (strc->unk7[i] > 3) {
                    strc->unk7[i] = 3;
                }
            } else {
                strc->unk7[i] = 0;
            }
        }
    }

    sub_809E978(strc);
    sub_809EB74(strc);
    gBgPalette[0] = sub_80C4C0C(0xFFFF);
    gFlags |= FLAGS_UPDATE_BACKGROUND_PALETTES;
}

// TODO: asm-fakematch
void sub_809E978(Code_2_2 *strc)
{
#ifndef NON_MATCHING
    register Sprite *s asm("r0");
#else
    Sprite *s;
#endif
    s32 temp_r2;
    s32 temp_r5_2;
    u32 temp_r5;
    u8 *vram;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 temp_r0;
    void *temp_r2_2;
    void *temp_r8;
    const TileInfo2 *tileInfo;

    vram = (u8 *)OBJ_VRAM0;
    temp_r0 = strc->language;
    temp_r5 = (u32)((0 - temp_r0) | temp_r0) >> 0x1F;
    s = &strc->spr110;
    s->tiles = vram;
    vram += gUnknown_080D98D8[temp_r5].numTiles * TILE_SIZE_4BPP;
    s->anim = gUnknown_080D98D8[temp_r5].anim;
    s->variant = gUnknown_080D98D8[temp_r5].variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->sprE8;
    s->tiles = vram;
    vram += (gUnknown_080D98D8[2].numTiles << 5);
    s->anim = gUnknown_080D98D8[2].anim;
    s->variant = gUnknown_080D98D8[2].variant;
    s->prevVariant = -1;
    s->x = I(strc->unk28);
    s->y = I(strc->unk2C);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->spr48;
    strc->spr48.tiles = vram;
    vram += gUnknown_080D8AAC[temp_r5][0].numTiles * TILE_SIZE_4BPP;
    s->anim = gUnknown_080D8AAC[temp_r5][0].anim;
    s->variant = gUnknown_080D8AAC[temp_r5][0].variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->spr70;
    strc->spr70.tiles = vram;
    vram += (gUnknown_080D8ACC[temp_r5].numTiles << 5);
    s->anim = gUnknown_080D8ACC[temp_r5].anim;
    s->variant = gUnknown_080D8ACC[temp_r5].variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->spr98;
    s->tiles = vram;
    vram += 0x80;
    tileInfo = &sAnimsTimeAttackDigits;
    s->anim = tileInfo->anim;
    s->variant = tileInfo->variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->sprC0;
    s->tiles = vram;
    vram += 0x80;
    s->anim = tileInfo->anim;
    s->variant = tileInfo->variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);

    s = &strc->spr138;
    s->tiles = vram;
    s->anim = gUnknown_080D8AEC.anim;
    s->variant = gUnknown_080D8AEC.variant;
    s->prevVariant = -1;
    s->x = I(strc->unk20);
    s->y = I(strc->unk24);
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->animSpeed = 0x10;
    s->palId = 0;
    s->frameFlags = 0;
    UpdateSpriteAnimation(s);
}

void sub_809EB74(Code_2_2 *strc)
{
    Background *bg;
    gDispCnt |= DISPCNT_BG1_ON;
    gBgCntRegs[1] = BGCNT_TXT256x256 | BGCNT_SCREENBASE(24) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_PRIORITY(0);
    gBgScrollRegs[1][0] = 0;
    gBgScrollRegs[1][1] = -0x78;
    bg = &strc->bg1A0;
    bg->graphics.dest = BG_CHAR_ADDR(2);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(24);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = TM_UNKNOWN_354;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 240 / TILE_WIDTH;
    bg->targetTilesY = 320 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = 1;
    DrawBackground(bg);
}

void Task_809EBF4()
{
    Background *bg;
    Code_2_2 *strc;

    strc = TASK_DATA(gCurTask);
    gDispCnt |= DISPCNT_BG0_ON;
    gBgCntRegs[0] = BGCNT_TXT256x256 | BGCNT_SCREENBASE(14) | BGCNT_CHARBASE(0) | BGCNT_256COLOR | BGCNT_PRIORITY(3);
    gBgScrollRegs[0][0] = 0;
    gBgScrollRegs[0][1] = 0;
    bg = &strc->bg160;
    bg->graphics.dest = BG_CHAR_ADDR(0);
    bg->graphics.anim = 0;
    bg->layoutVram = BG_SCREEN_ADDR(14);
    bg->unk18 = 0;
    bg->unk1A = 0;
    bg->tilemapId = TM_UNKNOWN_374;
    bg->unk1E = 0;
    bg->unk20 = 0;
    bg->unk22 = 0;
    bg->unk24 = 0;
    bg->targetTilesX = 240 / TILE_WIDTH;
    bg->targetTilesY = 160 / TILE_WIDTH;
    bg->paletteOffset = 0;
    bg->flags = 4;
    DrawBackground(bg);
    gCurTask->main = Task_809EC84;
}

void Task_809EC84()
{
    s16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r3;
    Code_2_2 *strc;
    u16 var_r0;
    u8 var_r5;
    s32 min;
    StageData *stageData = &gStageData;

    var_r5 = 0;
    strc = TASK_DATA(gCurTask);
    if (stageData->playerIndex == 0) {
        var_r0 = sub_80254CC();
    } else {
        var_r0 = sub_8025AFC();
    }
    temp_r0 = (s16)var_r0;
    if ((s32)temp_r0 < 0) {
        gCurTask->main = Task_809F638;
    } else if (temp_r0 != 0) {
        if (strc->unk10 == 0) {
            gBldRegs.bldCnt = 0x3FFF;
            gDispCnt |= 0x6000;
            gWinRegs[0] = 0xFF;
            gWinRegs[1] = 0xFF;
            gWinRegs[3] = 0xFF;
            gWinRegs[4] = 0x3132;
            gWinRegs[5] = 0;
            gBldRegs.bldY = 0x10;
            strc->unkE = 0x1000U;
            strc->unk10 = 1U;
        }
        if (gBldRegs.bldY != 0) {
            gBldRegs.bldY = I(strc->unkE);
            strc->unkE -= Q(2);
            if (strc->unkE > 0x0FFF) {
                strc->unkE = 0U;
            }
        } else {
            var_r5++;
        }
        if (sub_809F7D8(strc) == 1) {
            var_r5++;
        }
        if (sub_809F810(strc) == 1) {
            var_r5++;
        }
        min = WIN_RANGE(120, 0);
        strc->unk1C = Q(120);
        strc->unk14 = Q(24);
        gWinRegs[WINREG_WIN0V] = min + (120 + 24);

        sub_809F550(strc);
        sub_809F7B8(strc);

        if (var_r5 == 3) {
            strc->unk10 = 0U;
            gCurTask->main = Task_809EDB0;
        }
    }
}

void Task_809EDB0(void)
{
    s16 playerIndex = gStageData.playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);
    s16 var_r0;

    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = LEVEL_INDEX(strc->unk3, strc->unk4) + 2;
    }
    if (playerIndex == 0) {
        var_r0 = sub_8025460(strc->unk0);
    } else {
        var_r0 = sub_8025AA8();
    }
    if (var_r0 < 0) {
        gCurTask->main = Task_809F638;
    } else {
        if (playerIndex != 0) {
            sub_809F7A4(strc);
        }
        sub_809F550(strc);
        sub_809F7B8(strc);
        sub_809F5E4(strc);
        gCurTask->main = Task_809EE50;
    }
}

void Task_809EE50(void)
{
    s16 temp_r5_2;
    s16 vram;
    u16 var_r0;
    void (*var_r0_2)(Code_2_2 *);
    s16 playerIndex = gStageData.playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);

    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);
    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = LEVEL_INDEX(strc->unk3, strc->unk4) + 2;
    }
    if (playerIndex == 0) {
        var_r0 = sub_8025460(strc->unk0);
    } else {
        var_r0 = sub_80255B0();
    }
    vram = (s16)var_r0;
    if ((s32)vram < 0) {
        gCurTask->main = Task_809F638;
        return;
    }
    if (playerIndex != 0) {
        sub_809F7A4(strc);
    }
    if (vram == 1) {
        gCurTask->main = Task_809F170;
        return;
    }
    if ((playerIndex == 0) && (1 & gPressedKeys)) {
        m4aSongNumStart(SE_SELECT);
        if (strc->unk0 != gUnknown_03001060.unk50) {
            strc->unk0 = (u8)((strc->unk3 * 0xA) + strc->unk4 + 2);
        }
        gCurTask->main = Task_809F718;
        return;
    }
    if ((sub_809F310(strc) == 1) || (sub_809F460(strc) == 1)) {
        gCurTask->main = Task_809EF68;
    }
}

void Task_809EF68(void)
{
    s32 temp_r0;
    u16 temp_r1;
    u16 temp_r2;
    s16 var_r0;
    void (*var_r0_2)(Code_2_2 *);
    s16 playerIndex = gStageData.playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);
    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);

    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = (u8)((strc->unk3 * 0xA) + strc->unk4 + 2);
    }
    if (playerIndex == 0) {
        var_r0 = sub_8025460(strc->unk0);
    } else {
        var_r0 = sub_8025614();
    }
    if (var_r0 < 0) {
        gCurTask->main = Task_809F638;
        return;
    }
    if (playerIndex != 0) {
        sub_809F7A4(strc);
    }

    if (strc->unk10 == 0) {
        gBldRegs.bldCnt = 0x3F8F;
        gWinRegs[4] = 0x1132;
        gBldRegs.bldY = 0;
        strc->unkE = 0;
        strc->unk10 = 1;
    }
    if ((u32)gBldRegs.bldY <= 0xFU) {
        gBldRegs.bldY = (u16)((u16)strc->unkE >> 8);
        strc->unkE = (u16)(strc->unkE + 0x200);
        return;
    }
    gBldRegs.bldY = 0x10;
    gBgScrollRegs[1][1] = -120;
    gBgScrollRegs[1][1] += (strc->unk3 << 3) + (strc->unk3 << 4);
    strc->unk10 = 0U;
    gCurTask->main = Task_809F070;
}

void Task_809F070(void)
{
    s16 temp_r0_2;
    s32 temp_r0;
    u16 temp_r1;
    s16 var_r0;
    void (*var_r0_2)(Code_2_2 *);
    StageData *stageData = &gStageData;
    s16 temp_r5 = stageData->playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);

    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);
    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = (u8)((strc->unk3 * 0xA) + strc->unk4 + 2);
    }
    if (temp_r5 == 0) {
        var_r0 = sub_8025460(strc->unk0);
    } else {
        var_r0 = sub_80255B0();
    }
    temp_r0_2 = (s16)var_r0;
    if ((s32)temp_r0_2 < 0) {
        gCurTask->main = Task_809F638;
        return;
    }
    if (temp_r0_2 == 1) {
        gCurTask->main = Task_809F170;
        return;
    }
    if (temp_r5 != 0) {
        sub_809F7A4(strc);
    }
    if ((sub_809F310(strc) == 1) || (sub_809F460(strc) == 1)) {
        gCurTask->main = Task_809EF68;
        return;
    }
    if (gBldRegs.bldY != 0) {
        gBldRegs.bldY = (u16)((u16)strc->unkE >> 8);
        strc->unkE -= Q(2);
        return;
    }
    gBldRegs.bldY = gBldRegs.bldY;
    gCurTask->main = Task_809EE50;
}

void Task_809F170(void)
{
    s16 temp_r5_2;
    s32 temp_r0;
    s16 var_r0;
    s16 temp_r5 = gStageData.playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);

    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);
    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = (u8)((strc->unk3 * 0xA) + strc->unk4 + 2);
    }
    if (temp_r5 == 0) {
        var_r0 = sub_8025534();
    } else {
        var_r0 = sub_8025614();
    }
    if (var_r0 < 0) {
        gCurTask->main = Task_809F638;
        return;
    }
    if (temp_r5 != 0) {
        sub_809F7A4(strc);
    }
    if (var_r0 == 1) {
        gCurTask->main = Task_809F210;
    }
}

void Task_809F210(void)
{
    s16 unk;
    s32 temp_r0;
    u16 temp_r1;
    u16 temp_r3;
    u16 var_r0;
    s16 playerIndex = gStageData.playerIndex;
    Code_2_2 *strc = TASK_DATA(gCurTask);
    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);
    if (strc->unk0 != (gUnknown_03001060.unk50 + 2)) {
        strc->unk0 = LEVEL_INDEX(strc->unk3, strc->unk4) + 2;
    }
    if (playerIndex == PLAYER_1) {
        var_r0 = sub_8025534();
    } else {
        var_r0 = sub_8025614();
    }
    unk = (s16)var_r0;
    if ((s32)unk < 0) {
        gCurTask->main = Task_809F638;
        return;
    }
    if (playerIndex != 0) {
        sub_809F7A4(strc);
    }
    temp_r3 = strc->unk10;
    if (temp_r3 == 0) {
        gDispCnt |= 0x2000;
        gWinRegs[5] |= 0x1F;
        gWinRegs[4] = 0x3132;
        gBldRegs.bldCnt = 0x3FFF;
        gBldRegs.bldY = temp_r3;
        strc->unkE = temp_r3;
        strc->unk10 = 1U;
    }
    if ((u32)gBldRegs.bldY <= 0xFU) {
        gBldRegs.bldY = (u16)((u16)strc->unkE >> 8);
        strc->unkE = (u16)(strc->unkE + 0x100);
        return;
    }
    if (unk == 1) {
        gCurTask->main = Task_809F768;
    }
}

s32 sub_809F310(Code_2_2 *strc)
{
    s32 temp_r0;
    s32 temp_r0_2;
    u8 *temp_r2;
    u8 temp_r1;
    u8 temp_r1_2;
    u8 temp_r3;
    u8 vram;
    u16 temp_r7;
    s32 a;
    s32 div10;
    s32 unk4;
    s16 playerIndex = gStageData.playerIndex;

    strc->qUnk38 -= 0x20;
    if (strc->qUnk38 < 0x8000) {
        strc->qUnk38 = 0x8400;
    }
    strc->qUnk40 += 0x20;
    if (strc->qUnk40 > 0x8000) {
        strc->qUnk40 = 0x7C00;
    }
    if (playerIndex == 0) {
        if (!(0x30 & gRepeatedKeys)) {
            goto block_23;
        }
        m4aSongNumStart(SE_DPAD_SELECT);
        if (DPAD_LEFT & gRepeatedKeys) {
            strc->unk4 -= 1;
            if (strc->unk4 > (strc->unk7[strc->unk3] - 1)) {
                strc->unk4 = strc->unk7[strc->unk3] - 1;
                strc->unk3 = strc->unk3 - 1;
                if ((s32)strc->unk3 > (s32)((s8)strc->unlockedZones - 1)) {
                    strc->unk3 = strc->unlockedZones - 1;
                }
                return 1;
            }
        }
        temp_r1 = strc->unk3;
        if (DPAD_RIGHT & gRepeatedKeys) {
            strc->unk4 += 1;
            if (strc->unk4 > (strc->unk7[strc->unk3] - 1)) {
                strc->unk4 = 0;
                strc->unk3 += 1;
                if ((s32)strc->unk3 > (s32)((s8)strc->unlockedZones - 1)) {
                    strc->unk3 = 0;
                }
                return 1;
            }
        }
        strc->unk0 = (strc->unk3 * 0xA) + strc->unk4 + 2;
        gUnknown_03001060.unk50 = (u16)strc->unk0;
        goto block_23;
    }

    if (strc->unk1 == gUnknown_03001060.unk50) {
        return 0;
    }

    vram = strc->unk4;
    temp_r7 = strc->unk3;
    a = gUnknown_03001060.unk50;
    div10 = a / 10u;
    strc->unk3 = gUnknown_03001060.unk50 / 10;
    strc->unk4 = (gUnknown_03001060.unk50 - (strc->unk3 * 10)) - 2;
    strc->unk1 = (u8)gUnknown_03001060.unk50;
    if (((vram == 2) && (strc->unk4 == 0)) || ((vram == 0) && (strc->unk4 == 2))) {
        return 1;
    }

    if ((u8)div10 != temp_r7) {
        return 1;
    }
block_23:
    return 0;
}

s32 sub_809F460(Code_2_2 *strc)
{
    s16 playerIndex = gStageData.playerIndex;
    strc->qUnk38 -= 0x20;
    if (strc->qUnk38 <= 0x7FFF) {
        strc->qUnk38 = 0x8400;
    }
    strc->qUnk40 += 0x20;
    if (strc->qUnk40 > 0x8000) {
        strc->qUnk40 = 0x7C00;
    }
    if (playerIndex == 0) {
        if (0xC0 & gRepeatedKeys) {
            u8 temp_r3 = strc->unk3;
            if (0x80 & gRepeatedKeys) {
                strc->unk3 = temp_r3 - 1;
                if ((s32)strc->unk3 > (s32)((s8)strc->unlockedZones - 1)) {
                    strc->unk3 = strc->unlockedZones - 1;
                }
            }
            if (0x40 & gRepeatedKeys) {
                strc->unk3 += 1;
                if ((s32)strc->unk3 > (s32)((s8)strc->unlockedZones - 1)) {
                    strc->unk3 = 0;
                }
            }
            strc->unk0 = LEVEL_INDEX(strc->unk3, strc->unk4) + ACT_HUB;
            gUnknown_03001060.unk50 = (u16)strc->unk0;
            if (temp_r3 != strc->unk3) {
                m4aSongNumStart(SE_DPAD_SELECT);
            }
            goto block_17;
        }
        goto block_19;
    }
    if (strc->unk1 != gUnknown_03001060.unk50) {
        u8 temp_r1 = (u8)((u16)gUnknown_03001060.unk50 / 10U);
        if (strc->unk3 != temp_r1) {
            strc->unk3 = temp_r1;
        block_17:
            return 1;
        }
        strc->unk1 = (u8)gUnknown_03001060.unk50;
        goto block_19;
    }
block_19:
    return 0;
}

void sub_809F550(Code_2_2 *strc)
{
    {
        Sprite *s = &strc->spr48;
        s->x = I(strc->unk20);
        s->y = I(strc->unk24);
        DisplaySprite(s);
    }

    {
        Sprite *s = &strc->spr98;
        const TileInfo2 *tileInfo = &sAnimsTimeAttackDigits;
        s->anim = tileInfo->anim;
        s->variant = tileInfo->variant + strc->unk3;
        s->prevVariant = -1;
        s->x = I(strc->unk20) + 25;
        s->y = I(strc->unk24);
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }

    {
        Sprite *s = &strc->spr70;
        s->x = I(strc->unk20) + 42;
        s->y = I(strc->unk24);
        DisplaySprite(s);
    }

    {
        Sprite *s = &strc->sprC0;
        const TileInfo2 *tileInfo = &sAnimsTimeAttackDigits;
        s->anim = tileInfo->anim;
        s->variant = tileInfo->variant + strc->unk4;
        s->prevVariant = -1;
        s->x = I(strc->unk20) + 87;
        s->y = I(strc->unk24);
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void sub_809F5E4(Code_2_2 *strc)
{
    Sprite *s = &strc->spr138;
    s->x = I(strc->qUnk38) - 32;
    s->y = I(strc->qUnk3C);
    s->frameFlags &= ~0x400;
    DisplaySprite(s);

    s->x = I(strc->qUnk40) + 0x69;
    s->y = I(strc->qUnk44);
    s->frameFlags |= 0x400;
    DisplaySprite(s);
    UpdateSpriteAnimation(s);
}

void Task_809F638(void)
{
    Code_2_2 *strc = TASK_DATA(gCurTask);

    sub_80260F0();
    gDispCnt &= ~0x6000;
    gBldRegs.bldCnt = 0;
    gBldRegs.bldAlpha = 0;
    gBldRegs.bldY = 0;
    DmaFill32(3, 0, BG_CHAR_ADDR_FROM_BGCNT(2), 0x40);
    gBgSprites_Unknown1[2] = 0;
    gBgSprites_Unknown2[2][0] = 0;
    gBgSprites_Unknown2[2][1] = 0;
    gBgSprites_Unknown2[2][2] = 0xFF;
    gBgSprites_Unknown2[2][3] = 0x40;
    strc->unk12 = 0x12C;
    gCurTask->main = (void (*)())Task_809F6D0;
}

void Task_809F6D0(void)
{
#ifndef NON_MATCHING
    u8 unused[0x20];
#endif
    Code_2_2 *strc = TASK_DATA(gCurTask);

    TasksDestroyAll();
    PAUSE_BACKGROUNDS_QUEUE();
    gBgSpritesCount = 0;
    PAUSE_GRAPHICS_QUEUE();
    sub_80A1A4C(C3EC_3);
}

void Task_809F718(void)
{
    Code_2_2 *strc = TASK_DATA(gCurTask);
    s16 temp_r0;

    sub_809F550(strc);
    sub_809F7B8(strc);
    sub_809F5E4(strc);

    temp_r0 = (s16)sub_8025534();
    if (temp_r0 < 0) {
        gCurTask->main = Task_809F638;
    } else if (temp_r0 == 1) {
        gCurTask->main = Task_809F210;
    }
}

void Task_809F768(void)
{
    Code_2_2 *strc = TASK_DATA(gCurTask);

    sub_800214C();
    gUnknown_03001060.unk50 = LEVEL_INDEX(strc->unk3, strc->unk4) + ACT_1;
    sub_80022E8(gUnknown_03001060.unk50);
}

void sub_809F7A4(Code_2_2 *strc)
{
    Sprite *s = &strc->sprE8;
    s->x = 0x78;
    s->y = 0x46;
    DisplaySprite(s);
}

void sub_809F7B8(Code_2_2 *strc)
{
    Sprite *s = &strc->spr110;
    s->x = I(strc->unk30);
    s->y = I(strc->unk34);
    DisplaySprite(s);
}

s32 sub_809F7D8(Code_2_2 *strc)
{
    strc->unk34 = Q(20);
    if (strc->unk30 > Q(118)) {
        strc->unk30 -= Q(16);

        if (strc->unk30 < Q(118)) {
            strc->unk30 = Q(118);
            return 1;
        }
    } else {
        strc->unk30 = Q(118);
        return 1;
    }
    return 0;
}

bool32 sub_809F810(Code_2_2 *strc)
{
    strc->unk24 = Q(132);

    if (strc->unk20 < Q(125)) {
        strc->unk20 += Q(16);
        if (strc->unk20 > Q(125)) {
            strc->unk20 = Q(125);
            return TRUE;
        }
    } else {
        strc->unk20 = Q(125);
        return TRUE;
    }

    return FALSE;
}

void TaskDestructor_809F84C(Task *t) { }
