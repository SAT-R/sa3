#include "global.h"
#include "core.h"
#include "flags.h"
#include "trig.h"
#include "multi_sio_stuff.h"
#include "code_z_1.h"
#include "game/main_menu.h"
#include "malloc_ewram.h"
#include "malloc_vram.h"
#include "lib/m4a/m4a.h"
#include "game/code_1_3.h"
#include "game/game_over.h"
#include "game/sa3/character_select.h"
#include "game/interactables/ice_launcher.h"
#include "game/interactables/ramp.h"
#include "game/parameters/player.h"
#include "game/shared/stage/camera.h"
#include "game/shared/stage/music_manager.h"
#include "game/shared/stage/player.h"
#include "game/shared/stage/player_callbacks.h"
#include "game/shared/stage/terrain_collision.h"
#include "game/save.h"
#include "game/sa3/stage/stage.h"
#include "constants/animations.h"
#include "constants/anim_commands.h" // for ANIM_CMD__PALETTE
#include "constants/move_states.h"
#include "constants/songs.h"
#include "constants/vram_hardcoded.h"
#include "constants/zones.h"

// Names of the three character Type classifications (use in function names!)
// These all have the same length, so it is "clean" in that way.
// Speed
// Flyer
// Power
// e.g. Player_Flyer_SoundStop()

#define COPY_PARTNER_MOVESTATES(_player_, _moveStates_)                                                                                    \
    (_player_)->moveState &= ~(_moveStates_);                                                                                              \
    (_player_)->moveState |= gPlayers[p->charFlags.partnerIndex].moveState & (_moveStates_)

typedef enum ERingSpeedFactor {
    RSF_0,
    RSF_1,
    RSF_2,
    RSF_3,
    RSF_4,

    RSF_COUNT
} ERingSpeedFactor;

void sub_8003D2C(void);
void Task_80045EC(void); // -> PlayerUnkC4
void sub_8004B14();
void sub_8004BD0(Player *p, s32 arg1, s32 arg2);
void Task_8005068(void); // -> PlayerUnkC4
void Task_80050E0(void); // -> PlayerUnkC4
void sub_8005130(Player *p, s32 arg1, s32 arg2);
void sub_80051CC(Player *p, s32 arg1, s32 arg2);
void sub_80059A0(Player *, u16);
s8 sub_8005A24(Player *p, s32 unused);
u8 sub_8005B04(Player *p);
s8 sub_8005B78(Player *p);
void sub_80063B4(Player *p, s32 param1);
void sub_801300C(s16 playerId);
void sub_801310C(s16 playerId);
void sub_8013F4C(Player *p);
void EnablePartnerDependedActions(Player *p, u8 charIndexPlayer, u8 charIndexPartner);
bool16 sub_8016D88(Player *p);
void sub_80B7914(Struc_3001150 *strc);
void sub_80B794C(Struc_3001150 *strc);
bool32 sub_80B7AA4(Struc_3001150 *strc);
void sub_80B8E24(Struc_3001150_1C *strc, Player *p, s32 param2, s32 param3);
void sub_8001D58(VoidFn voidFn, u16 color);
void sub_8002414();
extern void sub_8002388(void);
void TaskDestructor_8004D2C(struct Task *t);

void Task_SuperSonic_TagActionAnimUpdate(void);
void TaskDestructor_8010F34(struct Task *t);
void Task_8018238_30(void);
void Task_80186A0_CC(void);
void sub_8018984(void);
void Task_8018AF8(void);
void Task_801952C_2C(void);
void Task_80184F8(void);
void sub_8018C6C(void);
void sub_8018814(void);
void Task_Amy_8018DDC(void);
void Task_80190C8(void);
void sub_8019150(void);
void Task_80191C8(void);
void Task_TagActionInit(void);
void Task_8019628(void);
void Task_AfterImages();
void sub_8019A7C();
void RetrieveInitialAnimationPalette(u16 animId, u16 insertOffset);
void Player_InitializeAfterImagesTask(Player *p);
void TaskDestructor_AfterImages(Task *t);
void TaskDestructor_80194B4(Task *t);
void sub_80194DC(Task *t);
void sub_801957C(void);

void TaskDestructor_8019318(struct Task *t);
void TaskDestructor_801932C(struct Task *t);
void TaskDestructor_8019340(struct Task *t);
void TaskDestructor_8019354(struct Task *t);
void TaskDestructor_8019368(struct Task *t);
void TaskDestructor_8019390(struct Task *t);
void TaskDestructor_TagAction(struct Task *t);
void TaskDestructor_80193EC(struct Task *t);
void TaskDestructor_8019400(Task *t);
void TaskDestructor_8019428(struct Task *t);
void TaskDestructor_801948C(struct Task *t);
void TaskDestructor_80194B4(struct Task *t);
void TaskDestructor_80194C8(struct Task *t);
void TaskDestructor_8019504(struct Task *t);

void sub_801320C(Player *p, PlayerSpriteInfo *spriteInfoBody);
void Player_AnimateAndDisplay(s16 playerID);
void Player_RollingAnimateAndDisplayLimbs(s16 playerID);
bool16 sub_8014A60(Player *p);
bool16 sub_8014D70(Player *p);
s16 sub_8015064(Player *p);
bool32 sub_8015568(Player *p);
bool16 sub_8016EDC(Player *p);
bool32 sub_8017058(Player *p);
extern void Task_8019240(void);
void Task_80182D4(void);
void Task_801839C_E0(void);
void Task_8018550(void);
void sub_801862C(void);
void TaskDestructor_80194A0(struct Task *t);
void Task_8019698(void);
void sub_8019CF0(Player *p);
void Player_Speed_SideTrickUpdate(Player *p);
void sub_801D5CC(Player *p);
void sub_801DAD8(Player *p);
void CreateChaoMap();
void sub_8026254(Player *p);
void sub_80268B8(s16);
void sub_8027878(u8);
void sub_80278DC(void);

void sub_80B7968(Struc_3001150 *, Player *, Player *);
u16 sub_80B7A94(Struc_3001150 *);

extern void sub_8002508(void);
extern void sub_802785C(void);
extern void sub_8056120(s16 param0);
extern void sub_8056168(void);

bool32 sub_8010184(Sprite *s, s32 offsetX, s32 offsetY, s16 hbIndex, Player *p);

typedef struct {
    AnimId anim;
    u16 variant;
} TileInfoShield;

typedef struct Strc_800FF68 {
    /* 0x00 */ s32 qWorldX;
    /* 0x04 */ s32 qWorldY;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 fillerC[0x4];
    /* 0x10 */ Player *p;
    /* 0x14 */ Sprite s;
} Strc_800FF68; /* size: 0x3C */

typedef struct Strc_PlayerStrc2C {
    /* 0x00 */ Sprite s;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
} Strc_PlayerStrc2C; /* 0x2C */

typedef struct Strc_PlayerStrc2C_2 {
    /* 0x00 */ Sprite s;
    /* 0x28 */ Player *p;
} Strc_PlayerStrc2C_2; /* 0x2C */

// NOTE/TODO: It's possible every single Strc_PlayerStrc30 task creates its own version
//            of the struct, with different layouts.
typedef struct Strc_PlayerStrc30 {
    /* 0x00 */ Sprite s;
    /* 0x28 */ Player *p;
    /* 0x2C */ s16 someY;
} Strc_PlayerStrc30; /* 0x30 */

typedef struct Strc_PlayerStrc30_2 {
    /* 0x00 */ Sprite s;
    /* 0x2C */ s16 someY;
    /* 0x28 */ Player *p;
} Strc_PlayerStrc30_2; /* 0x30 */

typedef struct Strc_PlayerStrc50 {
    /* 0x00 */ Sprite s;
    /* 0x28 */ Player *p;
    /* 0x2C */ s8 unk2C;
    /* 0x2D */ s8 unk2D;
    /* 0x2E */ s16 unk2E[8][2];
} Strc_PlayerStrc50;

typedef struct PlayerStrcCC_Sprite {
    Sprite s;
    u8 unk28;
    u8 filler29[0x1];
    s16 worldX;
    s16 worldY;
    u8 filler2E[0x2];
} PlayerStrcCC_Sprite;

typedef struct Strc_PlayerStrcCC {
    /* 0x00 */ u8 *vram;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ Player *p;
    /* 0x0C */ PlayerStrcCC_Sprite sprites[4];
    /* 0xA8 */
} Strc_PlayerStrcCC;

typedef struct Strc_PlayerUnkE0 {
    /* 0x00 */ void *vram;
    /* 0x04 */ Sprite s;
    /* 0x2C */ Sprite s2;
    /* 0x54 */ Vec2_16 unk54[10];
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x84 */ s16 unk80[12][2];
    /* 0xB4 */ s16 unkB0[12][2];
} Strc_PlayerUnkE0;

typedef struct SomeSubStruct_3001BF0 {
    /* 0x00 */ s32 qWorldX;
    /* 0x04 */ s32 qWorldY;
    /* 0x08 */ u32 frameFlags;
    /* 0x0C */ u32 moveState;
    /* 0x10 */ s16 anim2;
    /* 0x12 */ s16 rotation;
    /* 0x14 */ s8 state1;
    /* 0x15 */ s8 animSpeed;
} SomeSubStruct_3001BF0; /* size: 0x18 */
typedef struct Strc_03001BF0 {
    SomeSubStruct_3001BF0 unk0[8];
    Player *unkC0;
    u8 index;
} Strc_03001BF0;

extern Strc_03001BF0 gUnknown_03001BF0;

extern u16 gMedalTimes[][2];
extern u8 gUnknown_080CF468[];
extern s16 gQSpringDirectionNormals[][2];
const s16 gUnknown_080CE5B8[9] = {
    Q(6.00), Q(6.375), Q(6.75), Q(7.125), Q(7.50), Q(7.875), Q(8.25), Q(8.625), Q(9.00),
}; // Spindash accel related

extern const s16 gUnknown_080CECB2[RSF_COUNT][2];
extern const s16 gUnknown_080CECC6[RSF_COUNT];
extern s16 gUnknown_080CECD0[NUM_CHARACTERS][2];
extern s16 gUnknown_080CECE4[NUM_CHARACTERS][2];
extern u16 gCameraMaxCoords[][2];
extern Vec2_16 *gRespawnPositions[];

extern PlayerSpriteInfo gUnknown_030010D0; // Tails
extern PlayerSpriteInfo gUnknown_0300110C; // Cream
extern PlayerSpriteInfo gUnknown_03001B00[4];

extern TileInfoShield sTileInfoShields[];
extern u16 gUnknown_08E2EAD0[][3];
extern u16 gUnknown_08E2EB04[NUM_CHARACTERS][2];
extern u16 gCheeseTileInfo[][2];
Struc_3001150 gUnknown_03001150;

static inline void SongStopCheck_inline(Player *p, u16 song)
{
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (p->moveState & MOVESTATE_1000) {
            Player_StopSong(p, song);
        }
    }
}

static inline void BoostEngage_inline(Player *p)
{
    if (p->unk148.ptr->a.unkC != 0) {
        p->unk148.ptr->a.unkC -= 1;
    } else {
        Player_BoostModeEngage(p);
    }
}

static inline void sub_8015568__shared_inline(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);
    sub_80193A4(p);
    Player_StopSong(p, SE_TAG_ACTION_CHARGING);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGING) {
        p->timeSinceTagActionCharge = 0;
        p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGING;
    }

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGED;
        partner->qWorldX = p->qWorldX;
        partner->qWorldY = p->qWorldY;
        partner->moveState &= ~MOVESTATE_1000000;
    }
}

static inline void AdvanceVariant(Player *p)
{
    if (p->taskTagAction != NULL) {
        Strc_PlayerStrc30 *strcTag = TASK_DATA(p->taskTagAction);
        strcTag->s.variant = 1;
        p->taskTagAction->main = sub_8019150;
    }
}

void InitializePlayer(s16 playerId)
{
    Player *player = &gPlayers[playerId];
    Player *partner = &gPlayers[player->charFlags.partnerIndex];

    player->unkC4[0] = TaskCreate(Task_80045EC, sizeof(PlayerUnkC4), playerId + 0x3000, 0U, TaskDestructor_8004D2C);

    {
        PlayerUnkC4 *unkC4 = TASK_DATA(player->unkC4[0]);
        unkC4->playerId = playerId;
        unkC4->unk0 = 0;

        player->unkC4[1] = TaskCreate(Task_8005068, sizeof(PlayerUnkC4), playerId + 0x3010, 0U, NULL);
        unkC4 = TASK_DATA(player->unkC4[1]);
        unkC4->playerId = playerId;
        unkC4->unk0 = 0;

        player->unkC4[2] = TaskCreate(Task_80050E0, sizeof(PlayerUnkC4), playerId + 0x3020, 0U, NULL);
        unkC4 = TASK_DATA(player->unkC4[2]);
        unkC4->playerId = playerId;
        unkC4->unk0 = 0;
    }

    sub_8013F4C(player);
    EnablePartnerDependedActions(player, player->charFlags.character, partner->charFlags.character);

    if ((gStageData.zone != ZONE_EXTRA) && (player->callback != Player_800522C)) {
        SetPlayerCallback(player, Player_8005380);
    }

    sub_801300C(playerId);
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        sub_801310C(playerId);
        if (playerId == gStageData.playerIndex) {
            if (CURRENT_LEVEL != LEVEL_INDEX(ZONE_FINAL, ACT_NONAGGRESSION)) {
                Player_InitializeAfterImagesTask(player);
            } else {
                Player_InitializeAfterImagesTask(&gPlayers[PLAYER_1]);
            }
        }

        CreateCheeseIfPlayerIsCream(player);
        sub_80B7914(&gUnknown_03001150);

        if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
            Player_InitializeShieldSprite(player);
        }
    }
}

void sub_80042F4(Player *p, s32 spriteOffsetY)
{
    s32 var_r0;
    u8 var_r2;

    if (p->spriteOffsetY != spriteOffsetY) {
        var_r2 = p->unk26;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2 += 0x40;
            var_r2 = -var_r2;
            var_r2 = var_r2 - 0x40;
        }

        var_r0 = var_r2 + 0x20;
        if (var_r0 > 0) {
            if (var_r2 != 0) {
                var_r0 -= 1;
                var_r2 = (u8)var_r0;
            } else {
                var_r2 = 0x20;
            }
        } else if (var_r2 != 0) {
            var_r2 = var_r0;
        } else {
            var_r2 = 0x1F;
        }

        switch (var_r2 >> 6) {
            case 0:
                p->qWorldY -= Q(spriteOffsetY - p->spriteOffsetY);
                return;
            case 2:
                p->qWorldY += Q(spriteOffsetY - p->spriteOffsetY);
                return;
            case 1:
                p->qWorldX += Q(spriteOffsetY - p->spriteOffsetY);
                break;
            case 3:
                p->qWorldX -= Q(spriteOffsetY - p->spriteOffsetY);
                break;
        }
    }
}

void sub_80043B8(void)
{
    Player *p = &gPlayers[PLAYER_1];
    s16 i;

    for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++, p++) {
        if ((p->charFlags.someIndex == 1) || (p->charFlags.someIndex == 4)) {
            p->unkA8 = -1;
            p->unkAC = -1;
            p->unkB0 = -1;
            p->unkB4 = -1;
            p->unkB8 = -1;
            p->unkBC = -1;
            p->unkC0 |= 0xFFFF;
            p->unkC2 |= 0xFFFF;
        }
    }
}

void sub_8004428(s32 qWorldX, s32 qWorldY)
{
    Player *player = gPlayers;
    s16 i = 0;

    for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++, player++) {
        if ((player->charFlags.someIndex == 1) || (player->charFlags.someIndex == 4)) {
            switch (player->charFlags.character) {
                case 0:
                    sub_8004BD0(player, qWorldX, qWorldY);
                    sub_8005130(player, qWorldX, qWorldY);
                    break;
                case 1:
                    sub_8005130(player, qWorldX, qWorldY);
                    break;
                case 2:
                    sub_8004BD0(player, qWorldX, qWorldY);
                    sub_8005130(player, qWorldX, qWorldY);
                    break;
                case 3:
                    sub_80051CC(player, qWorldX, qWorldY);
                    sub_8005130(player, qWorldX, qWorldY);
                    break;
                case 4:
                    sub_8005130(player, qWorldX, qWorldY);
                    break;
            }
        }
    }
}

void sub_80044CC(Player *p)
{
    p->moveState |= MOVESTATE_4000;

    if (gStageData.act == 7) {
        if (p->moveState & MOVESTATE_IN_AIR) {
            p->qSpeedAirX = 0;

            if (gStageData.zone == ZONE_3) {
                p->qSpeedAirY = 0;
            } else {
                p->qSpeedAirY = -Q(3);
            }
            Player_800DB30(p);
        }
    } else if (((p->moveState & MOVESTATE_JUMPING) == MOVESTATE_JUMPING) || (p->charFlags.stateId == PAS__AMY__MIDAIR_HAMMER_JUMP)
               || (p->charFlags.stateId == PAS__AMY__HAMMER_JUMP)) {
        p->qSpeedAirX >>= 1;

        if (p->qSpeedAirY >= 0) {
            p->qSpeedAirY = -Q(3);
        }

        Player_800DB30(p);
        Player_BoostModeDisengage(p);
    }
}

void Task_8004550(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        Player *p = &gPlayers[i];
        s32 magic = 0x68FC;

        if (((p->charFlags.someIndex == 1) || (p->charFlags.someIndex == 3))) {
            union MultiSioData *sioData = &gMultiSioRecv[i];
            if (sioData->pat0.unk0 != magic) {
                return;
            }
        }
    }

    sub_8003D2C();

    TasksDestroyAll();
    PAUSE_BACKGROUNDS_QUEUE();
    gBgSpritesCount = 0;
    PAUSE_GRAPHICS_QUEUE();

    CreateCharacterSelect(CSCI_SONIC_FACTORY);
}

void Task_80045EC(void)
{
    Player *p;
    Player *partner;
    u16 temp_r0_8;
    u16 temp_r2_5;
    u16 temp_r6_4;

    PlayerUnkC4 *strc = TASK_DATA(gCurTask);

    p = &gPlayers[strc->playerId];

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        Player_SetRingSpeedFactor(p);
        sub_80143E0(p);
    }

    sub_80142CC(p);
    sub_80144B4(p);

    switch (p->charFlags.someIndex) {
        case 1:
            sub_8004B14();

            if (CURRENT_LEVEL == 11) {
                if (SELECT_BUTTON & p->keyInput2) {
                    sub_8003D2C();
                    TasksDestroyAll();
                    PAUSE_BACKGROUNDS_QUEUE();
                    gBgSpritesCount = 0;
                    PAUSE_GRAPHICS_QUEUE();
                    CreateChaoMap();
                    return;
                }
            }
            break;
        case 2:
        case 5:
            partner = GET_SP_PLAYER_V0(PLAYER_2);

            if (MOVESTATE_1000000 & p->moveState) {
                if (p->unk44 > 30) {
                    s32 qX;
                    if (SPRITE_FLAG_GET(&partner->spriteInfoBody->s, X_FLIP)) {
                        qX = partner->qWorldX + Q(10);
                    } else {
                        qX = partner->qWorldX - Q(10);
                    }
                    p->qWorldX = qX;
                    p->qWorldY = partner->qWorldY;

                    if (partner->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                        p->moveState |= MOVESTATE_GRAVITY_SWITCHED;
                    } else {
                        p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
                    }
                }

                p->keyInput = 0;
                p->keyInput2 = 0;
                break;
            } else {
                if (p->charFlags.someIndex == 5) {
                    return;
                }

                if (CURRENT_GAME_MODE != GAME_MODE_DEMO && CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO) {
                    if (p->charFlags.partnerIndex != gStageData.playerIndex) {
                        p->charFlags.someIndex = 5;
                        return;
                    }
                }

                temp_r6_4 = p->keyInput;
                if ((gStageData.unk4 != 9) && (gStageData.unk4 != 4)) {
                    if (MOVESTATE_2000000 & p->moveState) {
                        p->keyInput = partner->keyInput;
                        p->keyInput2 = partner->keyInput2;
                    } else {
                        if (gStageData.zone != 8) {
                            sub_80B7968(&gUnknown_03001150, p, partner);
                            p->keyInput = sub_80B7A94(&gUnknown_03001150);
                        } else {
                            p->keyInput = 0;

                            if (p->qWorldY < partner->qWorldY - Q(32)) {
                                p->keyInput |= DPAD_DOWN;
                            } else if (p->qWorldY > partner->qWorldY + Q(32)) {
                                p->keyInput |= DPAD_UP;
                            }

                            if (p->qWorldX < partner->qWorldX - Q(32)) {
                                p->keyInput |= DPAD_RIGHT;
                            } else if (p->qWorldX > partner->qWorldX + Q(32)) {
                                p->keyInput |= DPAD_LEFT;
                            }
                        }

                        p->keyInput2 = (temp_r6_4 ^ p->keyInput) & p->keyInput;
                    }
                }
            }
            break;
        case 3:
            sub_80268B8(strc->playerId);
            partner = &gPlayers[p->charFlags.partnerIndex];

            if (MOVESTATE_TAG_ACTION_CHARGED & partner->moveState) {
                if (!(partner->moveState & MOVESTATE_DEAD)) {
                    s32 qX = partner->qWorldX;
                    p->qWorldX = qX;

                    if (partner->moveState & 1) {
                        p->qWorldX = qX - Q(10);
                        p->qWorldY = partner->qWorldY;
                    } else {
                        p->qWorldX = qX + Q(10);
                        p->qWorldY = partner->qWorldY;
                    }
                }
            }
            break;
        case 4:
            temp_r2_5 = *p->demoplayInput_Current;
            p->demoplayInput_Current++;

            if (p->moveState & MOVESTATE_IGNORE_INPUT) {
                p->keyInput = 0;
                p->keyInput2 = 0;
            } else {
                temp_r0_8 = p->keyInput;
                p->keyInput = temp_r2_5;
                p->keyInput2 = p->keyInput & ~temp_r0_8;
            }
            break;

        default:
            return;
    }

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        sub_80153BC(p);
        if (gStageData.zone != 8) {
            if ((p->charFlags.someIndex == 1) || (p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 4)) {
                if (!(p->moveState & MOVESTATE_10000000)) {
                    p->callback(p);
                }
                if (gStageData.unk4 == 3) {
                    if ((u32)GAME_MODE_IS_MULTI_PLAYER_NO_COOP(CURRENT_GAME_MODE)) {
                        sub_8015A44(p);
                    }
                }
            }
        } else if (!(p->moveState & MOVESTATE_10000000)) {
            p->callback(p);
        }

        if (gStageData.unk4 == 3) {
            if (!(p->moveState & MOVESTATE_DEAD)) {
                if (MOVESTATE_TAG_ACTION_CHARGING & p->moveState) {
                    Player_InitializeTagAction(p);
                    if (++p->timeSinceTagActionCharge == TAG_ACTION_PARTNER_MOVE_START) {
                        Player *partner = GET_SP_PLAYER_V0(PLAYER_2);
                        if (!(partner->moveState & MOVESTATE_DEAD) || ((partner->charFlags.someIndex) == 2)) {
                            partner->unk44 = 0;
                            partner->moveState = (partner->moveState & ~(MOVESTATE_COLLIDING_ENT | MOVESTATE_DEAD | MOVESTATE_10000000))
                                | MOVESTATE_1000000;
                            partner->sprColliding = NULL;
                            Player_8007930(partner);
                            if (gStageData.unkBD == 0) {
                                gStageData.unkBD = 1;
                            } else if ((partner->charFlags.someIndex) == 1) {
                                u16 map = CURRENT_LEVEL;
                                gCamera.minX = 0;
                                gCamera.minY = 0;
                                gCamera.maxX = gCameraMaxCoords[map][0];
                                gCamera.maxY = gCameraMaxCoords[map][1];
                            }
                        }
                    }
                } else if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                    Player *partner = GET_SP_PLAYER_V0(PLAYER_2);
                    sub_80193A4(p);
                    p->timeSinceTagActionCharge = 0;

                    if (partner->moveState & MOVESTATE_DEAD) {
                        sub_8016F28(p);
                        sub_8016F28(partner);
                    }
                } else {
                    if (MOVESTATE_1000000 & p->moveState) {
                        Player *partner = GET_SP_PLAYER_V0(PLAYER_2);
                        sub_8016F28(p);
                        sub_801816C(p);
                        p->moveState &= ~MOVESTATE_COLLIDING_ENT;
                        p->sprColliding = NULL;
                        p->timeSinceTagActionCharge = 0;

                        if (partner->moveState & MOVESTATE_DEAD) {
                            sub_8016F28(p);
                            sub_8016F28(partner);
                        }
                    } else {
                        sub_80193CC(p);
                        p->timeSinceTagActionCharge = 0;
                    }
                }
            }
        }

        if (p->moveState & MOVESTATE_200) {
            if ((p->unk5C != 0) && (--p->unk5C == 0)) {
                if (gStageData.act == 7) {
                    Player_800613C(p);
                    return;
                }
                Player_8005E80(p);
                return;
            }
        }
    } else {
        if (p->charFlags.someIndex == 1) {
            if (!(p->moveState & MOVESTATE_10000000)) {
                p->callback(p);
            }
            sub_8015A44(p);
        }
    }
}

// TODO: Fake-match!
void sub_8004B14(void)
{
    Player *p;
#ifndef NON_MATCHING
    register u32 var_r0 asm("r0");
    register s32 var_r1 asm("r1");
#else
    u32 var_r0;
    s32 var_r1;
#endif
    u16 var_r4;
    u8 var_r2;
    u32 input;

    PlayerUnkC4 *strc = TASK_DATA(gCurTask);

    p = &gPlayers[strc->playerId];
    if (gStageData.unk4 != 9) {
        if (p->moveState & MOVESTATE_IGNORE_INPUT) {
            p->keyInput = 0;
            p->keyInput2 = 0;
            p->unk22 = gInput;
        } else {
            if (p->unk22) {
                var_r4 = p->unk22;
                p->unk22 = 0;
            } else {
                var_r4 = p->keyInput;
            }
            input = gInput;
            p->keyInput = input;
            if ((CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) && (p->unk62 != 0)) {
                u32 dpadAny;
                u32 dpad;
#ifndef NON_MATCHING
                asm("mov %0, #0xF0" : "=r"(dpadAny));
#else
                dpadAny = DPAD_ANY;
#endif
                dpad = (input & dpadAny) >> 4;

                var_r0 = ((gStageData.timer));
                var_r1 = var_r0 >> 6;
                var_r1 = var_r1 % 4u;
                if (var_r1 == 0) {
                    var_r1 = 1;
                }

                var_r2 = dpad << var_r1;
                p->keyInput = (var_r2 | (var_r2 >> 4));
                var_r1 = ((u16) ~(DPAD_ANY)&input);
                var_r1 |= (((var_r2 | (var_r2 >> 4)) << 4) & DPAD_ANY);
                p->keyInput = var_r1;
            }

            p->keyInput2 = (var_r4 ^ p->keyInput) & p->keyInput;
        }
    }
}

void sub_8004BD0(Player *p, s32 qWorldX, s32 qWorldY)
{
    s32 qPlayerX, qPlayerY;
    s32 dx, dy;
    s32 squaredDistance;
    s32 maxSquaredDistance;
    s16 angle;
    Player *partner = &gPlayers[p->charFlags.partnerIndex];

    if (partner->charFlags.character == CREAM) {
        qPlayerX = p->qWorldX;
        qPlayerY = p->qWorldY;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (qPlayerY >= qWorldY) {
                if (p->moveState & MOVESTATE_FACING_LEFT) {
                    if (qPlayerX > qWorldX) {
                        return;
                    }
                } else if (qPlayerX < qWorldX) {
                    return;
                }
            } else {
                return;
            }
        } else {
            if (qPlayerY <= qWorldY) {
                if (p->moveState & MOVESTATE_FACING_LEFT) {
                    if (qPlayerX < qWorldX) {
                        return;
                    }
                } else if (qPlayerX > qWorldX) {
                    return;
                }
            } else {
                return;
            }
        }
        qPlayerX = p->qWorldX; // duplicate assignment for matching
        dx = I(qWorldX - qPlayerX);
        dy = I(qWorldY - qPlayerY);

        maxSquaredDistance = SQUARE(80);
        squaredDistance = SQUARE(dx) + SQUARE(dy);
        if ((maxSquaredDistance >= squaredDistance) && (p->unkB8 >= squaredDistance)) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                dy = -dy;
            }
            angle = SA2_LABEL(sub_8004418)(dy, dx);
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                angle = CLAMP_SIN_PERIOD((s32)SIN_PERIOD - angle);
            }
            p->unkA8 = qWorldX;
            p->unkAC = qWorldY;
            p->unkB8 = squaredDistance;
            p->unkC0 = angle;
        }
    }
}

void sub_8004CC8(s16 playerId)
{
    Player *p = &gPlayers[playerId];

    TaskDestroy(p->unkC4[0]);
    p->unkC4[0] = NULL;
    TaskDestroy(p->unkC4[1]);
    p->unkC4[1] = NULL;
    TaskDestroy(p->unkC4[2]);
    p->unkC4[2] = NULL;

    p->taskTagAction = NULL;
    p->unkD4 = 0;
    p->unkD8 = 0;
    p->unkDC = 0;

    if (playerId != PLAYER_1) {
        sub_80B794C(&gUnknown_03001150);
    }
}

void TaskDestructor_8004D2C(Task *t) { }

void sub_8004D30(void)
{
    Player *p = &gPlayers[gStageData.playerIndex];
    gMultiSioSend.pat0.unk0 = 0x68FC;
    p->unkC4[0]->main = Task_8004550;
}

void sub_8004D68(s32 x, s32 y)
{
    Player *p;
    s16 i;

    p = &gPlayers[PLAYER_1];
    for (i = 0; i < 4; i++, p++) {
        if (((p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 5)) && sub_80B7AA4(&gUnknown_03001150)) {
            sub_80B8E24(&gUnknown_03001150.unk1C, p, x, y);
        }
    }
    sub_8004428(x, y);
}

void sub_8004DD8(s32 qWorldX, s32 qWorldY)
{
    Player *p;
    s16 i;

    p = &gPlayers[PLAYER_1];
    for (i = 0; i < 4; i++, p++) {
        if ((p->charFlags.someIndex == 1) || (p->charFlags.someIndex == 4)) {
            sub_8005130(p, qWorldX, qWorldY);
        }
    }
}

// Result:
// TRUE     : In water
// FALSE    : Not in water
// *outYPos : Water's upper y-position
#ifndef NON_MATCHING
bool16 IsInWater(s16 worldX, s16 worldY, s16 *outYPos)
#else
// TODO: WaterRange contains u16 values.
//       It is unlikely to cause problems, because maps would have to be huge,
//       but we may have to account for that.
//       Even so, the original IsInWater() code taking s16 coords leads to
//       ranges effectively only being half as big as they could be,
//       because of signed vs. unsigned checks of the same integer width.
bool16 IsInWater(CamCoord worldX, CamCoord worldY, s16 *outYPos)
#endif
{
    // TODO: waterRange type: (WaterRange *)
    u16 *waterRange;
    s16 i;
    s32 max;
    s16 temp_r1;

    temp_r1 = gStageData.waterRangesCount;
    if (temp_r1 == 0) {
        return FALSE;
    }

    waterRange = (u16 *)gStageData.waterRanges;
    for (i = 0; i < temp_r1; i++, waterRange += 4) {
        if ((waterRange[0] < worldX) && (waterRange[2] > worldX)) {
            if (outYPos != NULL) {
                *outYPos = waterRange[1];
            }

            if ((waterRange[1] < worldY) && (waterRange[3] > worldY)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

bool32 Player_PlaySong(Player *p, u16 song)
{
    if ((&gPlayers[gStageData.playerIndex] == p) && (CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO)) {
        m4aSongNumStart(song);
        return TRUE;
    }
    return FALSE;
}

s32 Player_PlayOrContinueSong(Player *p, u16 arg1)
{
    if ((&gPlayers[gStageData.playerIndex] == p) && (CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO)) {
        m4aSongNumStartOrContinue(arg1);
        return TRUE;
    }
    return FALSE;
}

void Player_StopSong(Player *p, u16 song)
{
    if ((&gPlayers[gStageData.playerIndex] == p) && (CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO)) {
        m4aSongNumStop(song);
    }
}

extern u8 *gDemoRecordings[];
void DemoPlayAlloc(Player *p, s16 zoneIndex)
{
    const s32 BUFFER_SIZE = 0x1000;

    void *compressedInput = gDemoRecordings[zoneIndex];
    void *inputBuffer = EwramMalloc(BUFFER_SIZE);
    CpuFill16(0, inputBuffer, BUFFER_SIZE);
    LZ77UnCompWram(compressedInput, inputBuffer);

    p->demoplayInput_Start = p->demoplayInput_Current = inputBuffer;
}

// // DemoPlayAlloc gets called on demo creation, but DemoPlayFree is not called when it is done.
void DemoPlayFree(Player *p)
{
    u16 *inputBuffer = p->demoplayInput_Start;

    if (inputBuffer) {
        EwramFree(inputBuffer);
    }

    p->demoplayInput_Start = NULL;
    p->demoplayInput_Current = NULL;
}

void Player_8004FC4(Player *p)
{
    u16 prevInput;
    u16 newInput;
    u16 *temp_r0;

    temp_r0 = p->demoplayInput_Current;
    newInput = *p->demoplayInput_Current;
    p->demoplayInput_Current = temp_r0 += 1;

    if (p->moveState & MOVESTATE_IGNORE_INPUT) {
        p->keyInput = 0;
        p->keyInput2 = 0;
    } else {
        prevInput = p->keyInput;
        p->keyInput = newInput;
        p->keyInput2 = newInput & ~prevInput;
    }
}

void Player_Flyer_SoundStop(Player *p)
{
    switch (p->charFlags.character) {
        case TAILS:
            if ((&gPlayers[gStageData.playerIndex] == p) && (CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO)) {
                m4aSongNumStop(SE_TAILS__FLYING);
                return;
            }
            return;
        case CREAM:
            if ((&gPlayers[gStageData.playerIndex] == p) && (CURRENT_GAME_MODE != GAME_MODE_CREDITS_DEMO)) {
                m4aSongNumStop(SE_CREAM__FLYING);
            }
            break;
    }
}

void Task_8005068(void)
{
    PlayerUnkC4 *temp_r1 = TASK_DATA(gCurTask);
    Player *p = &gPlayers[temp_r1->playerId];

    if (p->charFlags.someIndex != 5) {
        sub_801320C(p, p->spriteInfoBody);
        Player_AnimateAndDisplay(temp_r1->playerId);
        if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
            Player_RollingAnimateAndDisplayLimbs(temp_r1->playerId);
        }
        sub_8014670(p);
        if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
            sub_8017618(p);
        }
    }
}

void Task_80050E0(void)
{
    PlayerUnkC4 *temp_r1 = TASK_DATA(gCurTask);
    Player *p;

    p = &gPlayers[temp_r1->playerId];
    p->prevMoveState = p->moveState;

    if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) {
        if (p->charFlags.someIndex == 1) {
            sub_8026254(p);
        }
    }
}

// (95.99%) https://decomp.me/scratch/WQnfu
NONMATCH("asm/non_matching/game/stage/player__sub_8005130.inc", void sub_8005130(Player *p, s32 qWorldX, s32 qWorldY))
{
    s32 dy;
    s32 dx;
    s32 distance;
    s32 max;
    s16 temp_r2;
    s32 qPlayerWorldX = p->qWorldX;
    s32 qPlayerWorldY = p->qWorldY;

    dx = I(qWorldX - qPlayerWorldX);
    dy = I(qWorldY - qPlayerWorldY);
    max = SQUARE(120);
    distance = SQUARE(dx) + SQUARE(dy);
    if ((max >= distance) && (p->unkBC >= distance)) {
        temp_r2 = SA2_LABEL(sub_8004418)(dy, dx);

        if (((p->moveState & MOVESTATE_FACING_LEFT) && ((temp_r2 > 256) && (temp_r2 < 768)))
            || (!(p->moveState & MOVESTATE_FACING_LEFT) && ((temp_r2 < 256) || (temp_r2 > 768)))) {
            p->unkB0 = qWorldX;
            p->unkB4 = qWorldY;
            p->unkBC = distance;
            p->unkC2 = temp_r2;
        }
    }
}
END_NONMATCH

void sub_80051CC(Player *p, s32 qWorldX, s32 qWorldY)
{
    s32 dy;
    s32 dx;
    s32 distance;
    s32 max;
    s16 temp_r2;
    s32 qPlayerWorldX = p->qWorldX;
    s32 qPlayerWorldY = p->qWorldY;

    dx = I(qWorldX - qPlayerWorldX);
    dy = I(qWorldY - qPlayerWorldY);
    max = SQUARE(120);
    distance = SQUARE(dx) + SQUARE(dy);

    if ((max >= distance) && (p->unkBC >= distance)) {
        temp_r2 = SA2_LABEL(sub_8004418)(dy, dx);

        p->unkA8 = qWorldX;
        p->unkAC = qWorldY;
        p->unkB8 = distance;
        p->unkC0 = temp_r2;
    }
}

void Player_800522C(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IGNORE_INPUT;

    if (gStageData.act == ACT_HUB) {
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        p->moveState |= MOVESTATE_JUMPING;
        sub_8012FC0(p);
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        sub_8012FA0(p);
        p->charFlags.stateId = PAS__IDLE;
    }

    p->callback = Player_80052C8;
    Player_80052C8(p);
}

void Player_80052C8(Player *p)
{
    s16 *var_r1;
    s16 var_r0_2;
    u32 temp_r0;
    void (*var_r0)(Player * p);

    if (!sub_8015064(p)) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            sub_8005800(p);
            sub_8015144(p);
            Player_801479C(p);
            sub_8016D30(p);
            sub_8012EB8(p);
        } else {
            sub_801350C(p);
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
        }
        if ((gStageData.unk4 == 1) || (gStageData.unk4 == 8) || (gStageData.unk4 == 2)) {
            p->callback = Player_80052C8;
        } else {
            if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
                p->framesInvulnerable = 120;
            } else {
                p->framesInvulnerable = 0;
            }

            p->moveState &= ~MOVESTATE_IGNORE_INPUT;
            if (p->moveState & MOVESTATE_IN_AIR) {
                p->callback = Player_800DB30;
            } else {
                p->callback = Player_8005380;
            }
        }
    }
}

void Player_8005380(Player *p)
{
    s16 temp_r1_2;
    u16 *temp_r2;
    u8 *temp_r1;
    u8 *temp_r2_2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    sub_8012FA0(p);
    if ((p->qSpeedGround != 0) || (temp_r1_2 = (p->unk26 + 0x20) & 0xC0, (temp_r1_2 != 0))) {
        Player_8005528(p);
        return;
    }
    p->idleAndCamCounter = TIME(0, 6);
    p->charFlags.stateId = PAS__IDLE;
    p->charFlags.unk2D_0 = 0;
    Player_BoostModeDisengage(p);
    p->callback = Player_8005434;
    Player_8005434(p);
}

void Player_8005434(Player *p)
{
    Player *partner = GET_SP_PLAYER_V0(PLAYER_2);

    if (((p->moveState & 0x224) != 0x200) && !sub_8014BC4(p) && !sub_8014A60(p) && !sub_8016EDC(p) && !sub_8015568(p)) {
        sub_8015228(p);
        sub_8005800(p);

        if (!sub_801480C(p)) {
            sub_8015144(p);
            sub_8014AF8(p);

            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8012EB8(p);
                sub_8016E00(p);

                if (!sub_8015064(p)) {
                    if (p->qSpeedGround != 0) {
                        p->callback = Player_8005528;
                        return;
                    }

                    if (((p->charFlags.someIndex == 2) && (p->charFlags.character == AMY))
                        && ((partner->charFlags.character == SONIC) && (p->charFlags.stateId == PAS__IDLE))) {
                        p->charFlags.stateId = PAS__AMY__AWAIT_INPUT_AMY_HEARTS;
                    }
                }
            }
        }
    }
}

void Player_8005528(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);

    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    sub_8012FA0(p);
    p->charFlags.stateId = PAS__RUN;
    p->unk5A = 0;
    p->idleAndCamCounter = 0;
    p->charFlags.unk2D_0 = 0;
    p->callback = Player_80055B8;
    Player_80055B8(p);
}

void Player_80055B8(Player *p)
{
    Player *partner = GET_SP_PLAYER_V0(PLAYER_2);

    if (((p->moveState & (MOVESTATE_200 | MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR)) != MOVESTATE_200) && !sub_8014BC4(p)
        && !sub_8014A60(p) && !sub_8015568(p)) {
        sub_8015228(p);
        sub_8005800(p);

        if (!sub_801480C(p)) {
            sub_8015144(p);

            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8012EB8(p);
                sub_8016E00(p);
                sub_800D7C8(p);

                if ((p->qSpeedGround == 0) && !((p->unk26 + 0x20) & 0xC0)) {
                    {
                        if (p->idleAndCamCounter < 10) {
                            p->idleAndCamCounter++;
                        } else {
                            p->callback = Player_8005380;
                            return;
                        }
                    }
                } else {
                    p->idleAndCamCounter = 0;
                }

                if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
                    if (((p->charFlags.someIndex == 2) && (p->charFlags.character == AMY))
                        && ((partner->charFlags.character == SONIC) && (p->charFlags.stateId == PAS__RUN))) {
                        p->charFlags.stateId = PAS__AMY__RUN_2;
                    }
                }
            }
        }
    }
}

void sub_80056CC(Player *p)
{
    if (p->moveState & MOVESTATE_IN_AIR) {
        p->unk26 = 0;
    }

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    sub_8012FA0(p);

    p->moveState |= (MOVESTATE_20000000 | MOVESTATE_2000000);
    p->charFlags.stateId = PAS__RUN;

    p->unk5A = 0;
    p->idleAndCamCounter = 30;
    p->charFlags.unk2D_0 = 0;
    p->callback = Player_80055B8;
    Player_80055B8(p);
}

void sub_8005778(Player *p)
{
    if (!sub_8014BC4(p) && !sub_8014A60(p) && !sub_8015568(p)) {
        sub_8005800(p);

        if (!sub_801480C(p)) {
            sub_8015144(p);
            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8012EB8(p);
                sub_8016E00(p);

                if (--p->idleAndCamCounter == 0) {
                    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000);
                    Player_8005528(p);
                }
            }
        }
    }
}

void sub_8005800(Player *p)
{
    s8 newState = PAS__NONE;

    if ((p->unk4E == 0) && (DPAD_SIDEWAYS & p->keyInput) != 0) {
        if (p->qSpeedGround > 0) {
            if (DPAD_RIGHT & p->keyInput) {
                sub_80059A0(p, 0);
            } else {
                newState = sub_8005A24(p, 0);
            }
        } else if (p->qSpeedGround < 0) {
            if (DPAD_LEFT & p->keyInput) {
                sub_80059A0(p, 1);
            } else {
                newState = sub_8005A24(p, 1);
            }
        } else {
            newState = sub_8005B78(p);
        }
    } else {
        newState = sub_8005B04(p);
    }
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            if (p->charFlags.runPattern > 3U) {
                p->qSpeedGround = Q(7);
                if (p->moveState & MOVESTATE_FACING_LEFT) {
                    p->qSpeedGround = -p->qSpeedGround;
                }
                p->charFlags.runPattern = 3;
            }

            switch (newState) {
                case PAS__BRAKE:
                case PAS__BRAKE_SLIDING:
                    newState = PAS__BRAKE_TAG_ACTION;
                    break;
                case PAS__IDLE:
                    newState = PAS__TAG_ACTION_HOLD;
                    break;
                case PAS__RUN:
                    newState = PAS__TAG_ACTION_RUN;
                    break;
            }
        }

        if (newState != PAS__NONE) {
            p->charFlags.stateId = newState;
        }
    }
    sub_8014E70(p);
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (((0x44 & p->moveState) == 0x40) && !((p->unk26 + 0x20) & 0xC0)) {
            if (((DPAD_RIGHT & p->keyInput) && !(DPAD_RIGHT & p->keyInput2))
                || ((DPAD_LEFT & p->keyInput) && !(DPAD_LEFT & p->keyInput2))) {
                if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                    p->charFlags.stateId = PAS__PUSH;
                }
            } else {
                p->charFlags.stateId = PAS__IDLE;
            }
        } else {
            EPlayerAnimStatesSA3 state = p->charFlags.stateId;
            if ((state != PAS__IDLE) && (state != PAS__BRAKE_SLIDING) && (state != PAS__BRAKE) && (state != PAS__TAG_ACTION_HOLD)
                && (state != PAS__PLY_014) && (state != PAS__PLY_015) && (state != PAS__BRAKE_TAG_ACTION)) {
                if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                    p->charFlags.stateId = PAS__TAG_ACTION_RUN;
                } else {
                    p->charFlags.stateId = PAS__RUN;
                }
            }
        }
        if (p->prevMoveState & MOVESTATE_40) {
            p->moveState &= ~MOVESTATE_40;
        }
    }
}

// TODO: Fake-match!
void sub_80059A0(Player *p, u16 arg1)
{
    s16 temp_r4;
#ifndef NON_MATCHING
    register s32 r0 asm("r0");
#else
    s32 r0;
#endif
    s32 temp_r5;
    s32 temp_r6 = p->unk90;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->charFlags.stateId = PAS__TAG_ACTION_RUN;
    } else {
        p->charFlags.stateId = PAS__RUN;
    }

    r0 = arg1 << 0x10;
    temp_r5 = r0;
#ifndef NON_MATCHING
    asm("" ::"r"(r0));
#endif
    if (temp_r5 == 0) {
        temp_r4 = +p->qSpeedGround;
    } else {
        temp_r4 = -p->qSpeedGround;
    }

    if (temp_r4 < p->unk8C) {
        temp_r4 += temp_r6;
        if (temp_r4 > p->unk8C) {
            temp_r4 = (u16)p->unk8C;
        }
    } else {
        p->boostEffectCounter += temp_r6;
    }
    if (temp_r5 == 0) {
        p->qSpeedGround = +temp_r4;
        p->moveState &= ~MOVESTATE_FACING_LEFT;
    } else {
        p->qSpeedGround = -temp_r4;
        p->moveState |= MOVESTATE_FACING_LEFT;
    }
}

s8 sub_8005A24(Player *p, s32 unused)
{
    s8 result = PAS__NONE;
    s16 qSpeed = ABS(p->qSpeedGround);
    s16 var_r6 = qSpeed - p->unk94;

    if (p->charFlags.stateId == PAS__BRAKE || p->charFlags.stateId == PAS__BRAKE_SLIDING || p->charFlags.stateId == PAS__BRAKE_TAG_ACTION) {
        result = p->charFlags.stateId;
    } else {
        if (var_r6 >= 512) {
            if (p->charFlags.runPattern > 3U) {
                result = PAS__BRAKE_SLIDING;
            } else {
                if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                    result = PAS__BRAKE_TAG_ACTION;
                } else {
                    result = PAS__BRAKE;
                }
            }

            Player_PlayOrContinueSong(p, SE_STOPPING);
        }
    }

    if (var_r6 > 0 && var_r6 < 512) {
        if ((((p->qSpeedGround < 0)) && (1 & p->moveState)) || ((p->qSpeedGround > 0) && !(MOVESTATE_FACING_LEFT & p->moveState))) {
            if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) && (p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                p->callback = Player_800E084;
            } else {
                p->callback = Player_800D9F4;
            }
        }
    }
    if (p->qSpeedGround < 0) {
        var_r6 = -var_r6;
    }
    p->qSpeedGround = (s16)var_r6;

    return result;
}

u8 sub_8005B04(Player *p)
{
    s16 qSpeed;

    if ((p->qSpeedGround == 0) && !((p->unk26 + 0x20) & 0xC0)) {
        return 0U;
    }

    qSpeed = ABS(p->qSpeedGround);

    qSpeed -= 8;
    if (qSpeed < 0) {
        if (((p->unk26 + 0x20) & 0xC0) == 0) {
            p->qSpeedGround = 0;
            p->idleAndCamCounter = 360;
            return 0U;
        }
    }

    if (p->qSpeedGround < 0) {
        qSpeed = -qSpeed;
    }
    p->qSpeedGround = qSpeed;
    return 8U;
}

s8 sub_8005B78(Player *p)
{
    s8 result;
    s32 temp_r5;
    u32 temp_r3;
    void (*var_r0_2)(Player * p);

    temp_r5 = p->unk90;
    if ((MOVESTATE_FACING_LEFT & p->moveState) != ((DPAD_RIGHT & p->keyInput) >> 4)) {
        if (MOVESTATE_FACING_LEFT & p->moveState) {
            p->qSpeedGround -= temp_r5;
        } else {
            p->qSpeedGround += temp_r5;
        }
        result = 8;

        sub_8012FA0(p);
    } else {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            p->callback = Player_800E084;
        } else {
            p->callback = Player_800D9F4;
        }

        result = 8;
    }

    return result;
}

void Player_8005BD4(Player *p)
{
    u32 temp_r2;
    u32 r6 = ((-((s32)p->moveState & 0x4)) >> 31) & 4;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~MOVESTATE_10000000;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_200);
    p->moveState |= r6;
    p->unk5C = 0x78;
    gStageData.unk4 = 5;
    sub_8012FA0(p);
    p->charFlags.unk2D_0 = 0;
    sub_8016F28(p);
    sub_8016F28(GET_SP_PLAYER_V0(PLAYER_2));
    Player_BoostModeDisengage(p);
    p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
    p->callback = Player_8005CB8;
    Player_8005CB8(p);
}

void Player_8005CB8(Player *p)
{
    s32 var_r1;
    s32 var_r2;
    s16 screenX = I(p->qWorldX) - gCamera.x;

    if ((uintptr_t)p < (uintptr_t)GET_SP_PLAYER_V0(PLAYER_2)) {
        var_r2 = 150;
        var_r1 = 130;
    } else {
        var_r2 = 110;
        var_r1 = 90;
    }

    if (screenX < var_r1) {
        p->keyInput2 = DPAD_RIGHT;
        p->keyInput = DPAD_RIGHT;
    } else if (screenX > var_r2) {
        p->keyInput = DPAD_LEFT;
        p->keyInput2 = DPAD_LEFT;
    } else {
        p->keyInput = 0;
        p->keyInput2 = 0;
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            if (p->qSpeedGround == 0) {
                p->charFlags.stateId = PAS__IDLE;
            }
        }
    }
    if (!sub_8015064(p)) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            sub_8005800(p);
            sub_8015144(p);
            Player_801479C(p);
            sub_8016D30(p);
            sub_8012EB8(p);
            p->charFlags.stateId = PAS__RUN;
        } else {
            sub_8014940(p);
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            p->charFlags.stateId = PAS__FALL;

            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                p->charFlags.stateId = PAS__RUN;
                Player_Flyer_SoundStop(p);
            }
        }
        p->callback = Player_8005CB8;
    }
}

void Player_8005DAC(Player *p)
{
    u32 temp_r2;
    u32 r6 = ((-((s32)p->moveState & 0x4)) >> 31) & 4;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~MOVESTATE_10000000;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_200);
    p->moveState |= r6;
    sub_8016F28(p);
    sub_8016F28(GET_SP_PLAYER_V0(PLAYER_2));
    Player_BoostModeDisengage(p);
    p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
    gStageData.unk4 = 5;
    p->unk5C = 0x78;
    sub_8012FA0(p);
    p->callback = Player_800D8DC;
    Player_800D8DC(p);
}

// TODO: Fake-match!
void Player_8005E80(Player *p)
{
    u16 voiceIds[NUM_CHARACTERS][2] = {
        [SONIC] = { VOICE__SONIC__ALRIGHT, VOICE__SONIC__ALRIGHT },
        [CREAM] = { VOICE__CREAM__ALRIGHT, VOICE__CREAM__ALRIGHT },
        [TAILS] = { VOICE__TAILS__HEHEHE, VOICE__TAILS__ALRIGHT },
        [KNUCKLES] = { VOICE__KNUCKLES__HUARGH, VOICE__KNUCKLES__ALRIGHT },
        [AMY] = { VOICE__AMY__YEAH, VOICE__AMY__YEAH },
    };
    s16 *temp_r0_2;
    s16 temp_r2;
    u8 *temp_r0;
    u8 var_r0;
#ifndef NON_MATCHING
    register s32 r1 asm("r1");
    register u32 gameMode asm("r2");
#else
    s32 r1;
    u32 gameMode;
#endif
    u16 time;
    StageData *pStageData;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8016F28(p);
    sub_8016F28(GET_SP_PLAYER_V0(PLAYER_2));
    Player_BoostModeDisengage(p);
    p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
    p->unk13C = 0;
    p->unk13D = 0;
    p->moveState &= ~MOVESTATE_COLLIDING_ENT;
    p->sprColliding = NULL;
    p->qCamOffsetY = -0x320;
    if (p->charFlags.someIndex == 2) {
        p->qWorldX = Q(gCamera.x + 100);
        p->qWorldY = Q(gCamera.y + 120);
        p->layer = gPlayers[p->charFlags.partnerIndex].layer;
    }

    gameMode = CURRENT_GAME_MODE;
    if (gameMode == GAME_MODE_MP_MULTI_PACK) {
        r1 = gStageData.unk5;
        r1 >>= (gStageData.playerIndex * 2);
        r1 &= 3;
        if (r1 == 0) {
            p->charFlags.stateId = PAS__STAGE_CLEAR_GOLD;
        } else {
            p->charFlags.stateId = gameMode; // TODO: = PAS__AWAIT_INPUT_A
        }
    } else if ((gStageData.levelTimer <= gMedalTimes[CURRENT_LEVEL][0]) && (gStageData.unk20 == 0)) {
        p->charFlags.stateId = PAS__STAGE_CLEAR_GOLD;
        Player_PlaySong(p, voiceIds[p->charFlags.character][1]);
    } else {
        p->charFlags.stateId = PAS__STAGE_CLEAR_NEUTRAL;
        Player_PlaySong(p, voiceIds[p->charFlags.character][0]);
    }

    if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) && (p->charFlags.character == CREAM)) {
        if ((CURRENT_GAME_MODE != GAME_MODE_MP_MULTI_PACK) || (p->charFlags.stateId == PAS__STAGE_CLEAR_GOLD)) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
            if (p->charFlags.stateId == PAS__STAGE_CLEAR_NEUTRAL) {
                sub_801EBC0(6U, p);
            } else {
                sub_801EBC0(7U, p);
            }
        }
    }
    if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
        p->idleAndCamCounter = 30;
        p->callback = Player_800D944;
        Player_800D944(p);
        return;
    }
    sub_80299FC();
    if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        u8 zone = gStageData.zone;
        if (gStageData.act == 7) {
            var_r0 = 3;
        } else {
            var_r0 = gStageData.act - 3;
        }

        if (LOADED_SAVE->timeRecords.table[zone][var_r0][0].time > gStageData.levelTimer) {
            sub_8003DF0(MUS_TIME_ATTACK_CLEAR_2);
        } else {
            sub_8003DF0(MUS_TIME_ATTACK_CLEAR_1);
        }
    } else if (gStageData.zone == 7) {
        sub_8003DF0(MUS_FINAL_CLEAR);
    } else {
        u8 map = CURRENT_LEVEL;
        if ((gStageData.levelTimer <= gMedalTimes[map][0]) && (gStageData.unk20 == 0)) {
            sub_8003DF0(MUS_STAGE_CLEAR_GOLD);
        } else {
            sub_8003DF0(MUS_STAGE_CLEAR);
        }
    }
    p->idleAndCamCounter = 30;
    p->callback = Player_800D944;
    Player_800D944(p);
}

void Player_800613C(Player *p)
{
    u32 temp_r2;
    u32 r5;
    sub_8016F28(p);
    r5 = ((-((s32)p->moveState & 0x4)) >> 31) & 4;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_200);
    p->moveState |= r5;
    p->moveState &= ~MOVESTATE_FACING_LEFT;
    gStageData.unk4 = 5;
    sub_8012FA0(p);
    p->callback = Player_80061D8;
    Player_80061D8(p);
}

void Player_80061D8(Player *p)
{
    p->keyInput = DPAD_RIGHT;
    p->keyInput2 = DPAD_RIGHT;

    if (!(p->moveState & MOVESTATE_IN_AIR)) {
        sub_8005800(p);
        sub_8015144(p);
        Player_801479C(p);
        sub_8016D30(p);
        sub_8012EB8(p);
    } else {
        sub_8014940(p);
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        p->charFlags.stateId = PAS__FALL;

        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            p->charFlags.stateId = PAS__RUN;
            Player_Flyer_SoundStop(p);
        }
    }

    p->callback = Player_80061D8;
}

void Player_Shared_SpinJumpInit(Player *p)
{
    u32 movestateMask = (p->moveState & MOVESTATE_2) ? MOVESTATE_8 : 0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_JUMPING | movestateMask;
    p->moveState &= ~MOVESTATE_COLLIDING_ENT;
    Player_8012FF0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    sub_80063B4(p, (p->moveState & MOVESTATE_80) ? 0x2A0 : 0x4E0);
    p->callback = sub_800EDC8;
    sub_800EDC8(p);
}

void Player_Shared_JumpInit(Player *p)
{
    u32 movestateMask = (p->moveState & MOVESTATE_2) ? MOVESTATE_8 : 0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IN_AIR | movestateMask;
    sub_8012FA0(p);

    p->charFlags.stateId = PAS__JUMP;

    sub_80063B4(p, (p->moveState & MOVESTATE_80) ? 0x2A0 : 0x4E0);
    p->callback = Player_Shared_JumpUpdate;
    Player_Shared_JumpUpdate(p);
}

void sub_80063B4(Player *p, s32 arg1)
{
    u8 temp_r2 = p->unk26 - 0x40;

    p->qSpeedAirX += I(arg1 * (COS_24_8(temp_r2 * 4)));
    p->qSpeedAirY += I(arg1 * (SIN_24_8(temp_r2 * 4)));
    p->charFlags.unk2C_04 = 0;
    Player_PlayOrContinueSong(p, SE_JUMP);

    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
}

void Player_8006424(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_JUMPING;
    sub_8012FC0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    {
        PlayerSpriteInfo *playerSprite = p->spriteInfoBody;
        SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    }
    Player_PlaySong(p, SE_113);
    p->callback = sub_800EDC8;
    sub_800EDC8(p);
}

void Player_Shared_JumpUpdate(Player *p)
{
    s16 qMinSpeedY = -Q(3);

    if (p->moveState & MOVESTATE_80) {
        qMinSpeedY = -Q(1.5);
    }

    if ((sub_8017058(p) == 0) && !sub_8014BC4(p)) {
        if ((p->qSpeedAirY < qMinSpeedY) && !(p->keyInput & gStageData.buttonConfig.jump)) {
            p->qSpeedAirY = qMinSpeedY;
            p->callback = sub_800EE64;
        } else if (p->qSpeedAirY > 0) {
            p->callback = sub_800EE64;
        }

        if ((p->charFlags.animPattern == 0) && (p->qSpeedAirY >= 0)) {
            p->charFlags.animPattern = 1;
        } else if (p->charFlags.animPattern == 1) {
            if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                p->charFlags.animPattern = 2;
            }
        }
        sub_800EF18(p);
    }
}

void Player_800657C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState ^= 1;
    p->unk26 = 0;
    p->qSpeedAirX = +Q(3);
    p->qSpeedAirY = -Q(2.625);

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedAirX = -p->qSpeedAirX;
    }

    if (p->actions & PDA_SPIN_JUMP) {
        p->moveState |= MOVESTATE_JUMPING;
        Player_8012FF0(p);
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
        p->callback = sub_800EE38;
    } else {
        p->moveState |= MOVESTATE_IN_AIR;
        Player_8012FE0(p);
        p->charFlags.stateId = PAS__JUMP;
        p->callback = sub_800EE64;
    }
}

void sub_800DF10(Player *);

void Player_8006654(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    u8 v;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IN_AIR;
    Player_8012FE0(p);
    p->charFlags.stateId = PAS__CORKSCREW_RUN;
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    v = p->unk26 - 0x40;
    p->qSpeedAirX += ((COS_24_8(v * 4) * 39) >> 3);
    p->qSpeedAirY += ((SIN_24_8(v * 4) * 39) >> 3);

    p->charFlags.unk2C_04 = 1;
    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_800673C(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    u8 v;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IN_AIR;
    Player_8012FE0(p);
    p->charFlags.stateId = PAS__SONIC__GRINDING_2_SPIN;
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    v = p->unk26 - 0x40;
    p->qSpeedAirX += ((COS_24_8(v * 4) * 39) >> 3);
    p->qSpeedAirY += ((SIN_24_8(v * 4) * 39) >> 3);

    p->charFlags.unk2C_04 = 1;
    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_8006824(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IN_AIR;
    Player_8012FE0(p);
    p->charFlags.unk2C_04 = 1;

    p->charFlags.stateId = PAS__CORKSCREW_RUN;
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);

    if (p->qSpeedAirX < Q(0.00)) {
        p->qSpeedAirX = -Q(5);
    } else {
        p->qSpeedAirX = +Q(5);
    }
    p->qSpeedAirY = -Q(7);

    p->qWorldX += p->qSpeedAirX;
    p->qWorldY += p->qSpeedAirY;

    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_80068EC(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    u8 v;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_JUMPING;
    Player_8012FF0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    if (p->moveState & MOVESTATE_80) {
        var_r3 = 0x2A0;
    } else {
        var_r3 = 0x4E0;
    }

    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    v = p->unk26 - 0x40;
    p->qSpeedAirX += ((COS_24_8(v * 4) * var_r3) >> 8);
    p->qSpeedAirY += ((SIN_24_8(v * 4) * var_r3) >> 8);
    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_80069E4(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    u8 v;
    s32 qSpeed;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_JUMPING;
    Player_8012FF0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    if (p->moveState & MOVESTATE_80) {
        var_r3 = 0x2A0;
    } else {
        var_r3 = 0x4E0;
    }

    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    v = p->unk26 - 0x40;
    p->qSpeedAirX += ((COS_24_8(v * 4) * var_r3) >> 8);
    p->qSpeedAirY += ((SIN_24_8(v * 4) * var_r3) >> 8);
    p->qSpeedAirY >>= 2;
    p->qSpeedAirY += p->qSpeedAirY >> 2;
    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_8006AE4(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_JUMPING;
    sub_8012FC0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    {
        PlayerSpriteInfo *playerSprite = p->spriteInfoBody;
        SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    }

    p->callback = sub_800DF5C;
    sub_800DF5C(p);
}

void Player_8006B8C(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    u8 v;
    s32 qSpeed;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~0x20;
    p->moveState |= MOVESTATE_IN_AIR;
    sub_8012FA0(p);

    p->charFlags.stateId = PAS__JUMP;

    if (p->moveState & MOVESTATE_80) {
        var_r3 = 0x2A0;
    } else {
        var_r3 = 0x4E0;
    }

    v = p->unk26 - 0x40;
    p->qSpeedAirX += ((COS_24_8(v * 4) * var_r3) >> 8);
    p->qSpeedAirY += ((SIN_24_8(v * 4) * var_r3) >> 8);
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_8006C70(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u16 temp_r0;
    u16 var_r0;

    if (!sub_8014BC4(p)) {
        if ((p->charFlags.animPattern == 0) && ((s32)p->qSpeedAirY >= 0)) {
            var_r0 = 1;
            p->charFlags.animPattern = 1;
        } else if (p->charFlags.animPattern == 1) {
            if (0x4000 & p->spriteInfoBody->s.frameFlags) {
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                p->charFlags.animPattern = 2;
            }
        }
        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_8006CF0(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    u8 v;
    s32 qSpeed;
    s32 theta;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~0x20;
    p->moveState |= MOVESTATE_IN_AIR;
    sub_8012FA0(p);

    p->charFlags.stateId = PAS__SPIN_NEUTRAL;

    theta = 768;
    var_r3 = 0x4E0;
    p->qSpeedAirX += ((COS_24_8(theta) * var_r3) >> 8);
    p->qSpeedAirY += ((SIN_24_8(theta) * var_r3) >> 8);
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    p->callback = Player_800EB5C;
    Player_800EB5C(p);
}

void Player_8006DB8(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    s32 var_r5;
    u8 v;

    var_r5 = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT);

    p->moveState |= (MOVESTATE_20000000 | MOVESTATE_IN_AIR);
    p->moveState |= var_r5;

    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);
    p->idleAndCamCounter = 0xa;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        sub_800E150(p);
    } else {
        p->charFlags.stateId = PAS__JUMP;
        p->callback = Player_8006E70;
        Player_8006E70(p);
    }
}

void Player_8006E70(Player *p)
{
    if (!sub_8014BC4(p)) {
        if ((p->charFlags.animPattern == 0) && ((s32)p->qSpeedAirY >= 0)) {
            p->charFlags.animPattern = 1;
        } else if (p->charFlags.animPattern == 1) {
            if (0x4000 & p->spriteInfoBody->s.frameFlags) {
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                p->charFlags.animPattern = 2;
            }
        }
        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);

            if (--p->idleAndCamCounter == 0) {
                p->callback = Player_8006F98;
            }
        }
    }
}

void Player_8006F08(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s16 var_r0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    s32 var_r5;
    u8 v;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_8 | MOVESTATE_2);

    p->moveState |= (MOVESTATE_IN_AIR);

    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);

    p->charFlags.stateId = PAS__JUMP;

    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_8006F98(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s32 var_r5;
    u8 v;

    var_r5 = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT);

    p->moveState |= (MOVESTATE_IN_AIR);
    p->moveState |= var_r5;

    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        sub_800E150(p);
    } else {
        p->charFlags.stateId = PAS__JUMP;
        p->callback = Player_8006C70;
        Player_8006C70(p);
    }
}

void Player_8007044(Player *p)
{
    PlayerSpriteInfo *playerSprite;
    s32 var_r5;
    u8 v;

    var_r5 = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT);

    p->moveState |= (MOVESTATE_IN_AIR);
    p->moveState |= var_r5;

    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        s32 qSpeed = p->qSpeedAirY;
        p->qSpeedAirY = -qSpeed;
    }

    p->charFlags.unk2C_04 = 1;
    p->charFlags.animPattern = 0;
    playerSprite = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&playerSprite->s, ANIM_OVER);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        sub_800E150(p);
    } else {
        p->charFlags.stateId = PAS__CORKSCREW_RUN;
        p->callback = sub_800DFA0;
        sub_800DFA0(p);
    }
}

void Player_8007110(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_40000);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->charFlags.stateId = PAS__AIR_DASH_2;
    p->charFlags.animPattern = 0;
    p->callback = sub_800DFA0;
    sub_800DFA0(p);
}

void Player_80071A8(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_40000);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->charFlags.stateId = PAS__JUMP;
    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_8007240(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState |= (MOVESTATE_IGNORE_INPUT | MOVESTATE_40000);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->charFlags.stateId = PAS__FALL;
    p->callback = sub_800DFA0;
    sub_800DFA0(p);
}

void Player_80072D8(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT);
    p->moveState |= MOVESTATE_IN_AIR;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->charFlags.stateId = PAS__BOUNCE_CAPSULE_TOP;
    p->callback = sub_800DFA0;
    sub_800DFA0(p);
}

void Player_Speed_UpTrickInit(Player *p)
{
    s16 var_r0;
    s32 var_r1;
    u32 temp_r0;
    u8 *temp_r1;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState = (p->moveState & ~0x20) | 4;
    sub_8012FA0(p);

    switch (p->charFlags.character) {
        case SONIC:
            p->charFlags.stateId = PAS__SONIC__TRICK_UP;
            break;
        case AMY:
            p->charFlags.stateId = PAS__AMY__TRICK_UP;
            break;
    }

    if (p->moveState & MOVESTATE_80) {
        var_r1 = 0x2A0;
    } else {
        var_r1 = 0x4E0;
    }
    p->qSpeedAirX = 0;
    p->qSpeedAirY = -var_r1;

    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->callback = Player_8007430;
    Player_8007430(p);
}

void Player_8007430(Player *p)
{
    if (!sub_8014BC4(p)) {
        if ((p->charFlags.animPattern == 0) && SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            p->charFlags.animPattern = 1;
        } else if ((p->charFlags.animPattern == 1) && (p->qSpeedAirY >= 0)) {
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
            p->charFlags.animPattern = 2;
        }
        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_Flyer_SideTrickInit(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    Player_8012FE0(p);

    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->moveState |= MOVESTATE_IN_AIR;

    switch (p->charFlags.character) {
        case CREAM:
            p->charFlags.stateId = PAS__CREAM__TRICK_SIDE;
            break;
        case TAILS:
            p->charFlags.stateId = PAS__TAILS__TRICK_SIDE;
            break;
    }

    p->callback = Player_Flyer_SideTrickUpdate;
    Player_Flyer_SideTrickUpdate(p);
}

void Player_Flyer_SideTrickUpdate(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 0) {
            p->charFlags.animPattern = 1;
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                if (p->qSpeedAirX > -Q(3)) {
                    p->qSpeedAirX -= Q(3);

                    if (p->qSpeedAirX < -Q(5)) {
                        p->qSpeedAirX = -Q(5);
                    }
                }
            } else if (p->qSpeedAirX < Q(3)) {
                p->qSpeedAirX += Q(3);
                if (p->qSpeedAirX > +Q(5)) {
                    p->qSpeedAirX = +Q(5);
                }
            }
            p->qSpeedAirY = -Q(3);
        }
    }

    if (p->charFlags.animPattern != 0) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_8007620(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r1_2;
    u8 *temp_r1;

    if (p->unkB8 != -1) {
        SongStopCheck_inline(p, SE_281);

        p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                          | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                          | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
        p->charFlags.someFlag0 = 0;
        p->charFlags.SA2_LABEL(unk61) = 0;
        p->unk99 = 0;
        p->unk9A = 0;
        p->qCamOffsetY = 0;
        p->moveState |= 0x8006;
        temp_r2 = p->spriteInfoBody;
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
        sub_8012FC0(p);
        temp_r1_2 = (s16)p->unkC0;
        p->qSpeedAirX = COS(temp_r1_2) >> 4; // = COS_24_8(temp_r1_2) * 4;
        p->qSpeedAirY = SIN(temp_r1_2) >> 4; // = SIN_24_8(temp_r1_2) * 4;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            s32 qSpeedAirY = p->qSpeedAirY;
            p->qSpeedAirY = -qSpeedAirY;
        }
        p->idleAndCamCounter = 30;
        Player_PlaySong(p, SE_112);
        Player_BoostModeEngage(p);
        p->callback = Player_8007714;
        Player_8007714(p);
    }
}

void Player_8007714(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 theta;
    u8 *temp_r1;

    if ((--p->idleAndCamCounter == 0) || (p->unkB8 == -1)) {
        p->moveState &= 0xFFFF7FFF;
        p->callback = Player_800DB30;
        Player_BoostModeDisengage(p);
        return;
    }

    theta = (s16)p->unkC0;
    p->qSpeedAirX = COS(theta) >> 3; // = COS_24_8(theta) * 2;
    p->qSpeedAirY = SIN(theta) >> 3; // = SIN_24_8(theta) * 2;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        s32 qSpeedAirY = p->qSpeedAirY;
        p->qSpeedAirY = -qSpeedAirY;
    }

    sub_801350C(p);
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_80077CC(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r1_2;
    u8 *temp_r1;
    u32 moveState = (p->moveState & (MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR));

    if (moveState || !(p->moveState & MOVESTATE_800)) {
        SongStopCheck_inline(p, SE_281);

        p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                          | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                          | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
        p->charFlags.someFlag0 = 0;
        p->charFlags.SA2_LABEL(unk61) = 0;
        p->unk99 = 0;
        p->unk9A = 0;
        p->qCamOffsetY = 0;
        p->moveState |= MOVESTATE_TAG_ACTION_CHARGED;
        temp_r2 = p->spriteInfoBody;
        sub_8012FA0(p);
        p->unk5A = 0;

        if (p->qSpeedGround) {
            p->charFlags.stateId = PAS__TAG_ACTION_RUN;
        } else if (p->moveState & MOVESTATE_40) {
            p->charFlags.stateId = PAS__PUSH;
            p->callback = Player_80077CC;
            return;
        } else {
            p->charFlags.stateId = PAS__TAG_ACTION_HOLD;
        }

        p->charFlags.unk2D_0 = 0;
        p->callback = Player_8007898;
        Player_8007898(p);
    }
}

void Player_8007898(Player *p)
{
    u32 temp_r1 = p->moveState & 0x24;

    if ((temp_r1 || !(p->moveState & MOVESTATE_800)) && sub_8014BC4(p) && !sub_8014D70(p) && !sub_8014A60(p) && !sub_8016EDC(p)) {
        sub_8005800(p);
        sub_8015144(p);
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        if (!sub_801480C(p)) {
            sub_8012EB8(p);
            sub_8016E00(p);
            if (!sub_8015064(p)) {
                sub_800D7C8(p);
            }
        }
    }
}

void Player_8007930(Player *p)
{
    PlayerUnkC4 *unkC4 = TASK_DATA(gCurTask);
    Player *partner;
    Task *temp_r0_2;
    s16 temp_r1_3;
    s16 colorId;
    s32 temp_r2_2;
    s32 screenY;
    s32 screenX;
    u16 temp_r1_2;
    u16 temp_r1_4;
    u32 temp_r1;
    void *temp_r0;

    partner = GET_SP_PLAYER_V0(PLAYER_2);
    p->moveState &= 0xFDFFFEFF;
    if (partner->moveState & MOVESTATE_1000000) {
        p->moveState &= ~MOVESTATE_1000000;
        p->callback = Player_8005380;
        return;
    }
    p->moveState &= ~0x40;
    p->moveState |= MOVESTATE_1000000;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->timeSinceTagActionCharge = 0;
    p->unk44 = 0;
    p->qCamOffsetY = 0;
    p->layer = partner->layer;
    p->moveState = (p->moveState & 0xFFFEFFFE) | (partner->moveState & 0x10001);

    for (colorId = 0; colorId < 16; colorId++) {
        p->palette[colorId] = gObjPalette[unkC4->playerId * 16 + colorId];
    }

    sub_8016F28(p);
    if ((p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 5) || (p->charFlags.someIndex == 4)) {
        screenX = I(p->qWorldX) - gCamera.x;
        screenY = I(p->qWorldY) - gCamera.y;
    } else {
        screenX = I(partner->qWorldX) - gCamera.x;
        screenY = I(partner->qWorldY) - gCamera.y;
    }
    p->qUnk38 = partner->qWorldX;
    p->qUnk3C = partner->qWorldY;

    // TODO: Use cam-range macros!
    if (((u32)(screenX + 32) <= (DISPLAY_WIDTH + 32) + 32) && (screenY >= -32) && (screenY <= (DISPLAY_HEIGHT + 32))) {
        p->qUnkF0 = p->qWorldY;
        p->callback = Player_8007B00;
        Player_8007B00(p);
    } else {
        p->callback = Player_8007C28;
        Player_8007C28(p);
    }

    if (gStageData.taskCheese != NULL) {
        Cheese *taskCheese = TASK_DATA(gStageData.taskCheese);
        screenX = I(taskCheese->qWorldX) - gCamera.x;
        screenY = I(taskCheese->qWorldY) - gCamera.y;

        // TODO: Use cam-range macros!
        if ((((u32)(screenX + 32) > (DISPLAY_WIDTH + 32) + 32)) || (screenY < -32) || (screenY > (DISPLAY_HEIGHT + 32))) {
            taskCheese->qWorldX = partner->qWorldX - Q(150);
            taskCheese->qWorldY = partner->qWorldY;
        }
    }
}

void Player_8007B00(Player *p)
{
    Player *partner;
    s16 temp_r0;
    s32 temp_r1_2;
    s16 *temp_r1;
    s32 temp_r3;
    s32 temp_r4_2;
    s32 qWorldY;
    s32 var_r1;
    s32 var_r2;
    u32 temp_r1_3;
    s32 qWorldX;

    partner = GET_SP_PLAYER_V0(PLAYER_2);
    p->layer = partner->layer;
    p->moveState = (p->moveState & 0xFFFEFFFE) | (partner->moveState & 0x10001);
    if (!(partner->moveState & MOVESTATE_1000000)) {
        p->qUnk38 = partner->qWorldX;
        p->qUnk3C = partner->qWorldY;
    }
    qWorldX = p->qUnk38;
    qWorldY = p->qUnk3C;

    if (++p->unk44 <= 30) {
        s32 qUnkF0 = p->qUnkF0;

        if (qUnkF0 < qWorldY) {
            var_r2 = qUnkF0 - Q(32);
        } else {
            var_r2 = qWorldY - Q(32);
        }
        temp_r1_2 = SIN(p->unk44 * 16);
        if (p->unk44 > 0xF) {
            var_r1 = (temp_r1_2 * (var_r2 - qWorldY)) >> 0xE;
            p->qWorldY = qWorldY;
        } else {
            var_r1 = (temp_r1_2 * (var_r2 - qUnkF0)) >> 0xE;
            p->qWorldY = qUnkF0;
        }
        p->qWorldY += var_r1;
        p->qWorldX += partner->qSpeedAirX;
#ifdef BUG_FIX
        // Prevent div. by zero.
        if (p->unk44 < 30)
#endif
        {
            p->qWorldX += ((qWorldX - p->qWorldX) / (30 - p->unk44));
        }
    } else {
        p->qWorldX = partner->qWorldX;
        p->qWorldY = partner->qWorldY;
        if (!(MOVESTATE_TAG_ACTION_CHARGING & partner->moveState)) {
            if (!(partner->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                p->callback = Player_8005380;
            } else {
                p->callback = Player_8007DF4;
            }
        }
    }
}

void Player_8007C28(Player *p)
{
    Player *partner;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r0_2;
    s32 var_r2;
    s32 var_r4;
    s32 var_r5;
    u32 var_r0_3;
    u32 var_r0_4;
    void (*var_r0)(Player *);

    partner = GET_SP_PLAYER_V0(PLAYER_2);
    var_r5 = 0;
    p->layer = partner->layer;
    p->moveState = (p->moveState & ~(MOVESTATE_GRAVITY_SWITCHED | MOVESTATE_FACING_LEFT))
        | (partner->moveState & (MOVESTATE_GRAVITY_SWITCHED | MOVESTATE_FACING_LEFT));
    if (!(partner->moveState & MOVESTATE_1000000)) {
        p->qUnk38 = partner->qWorldX;
        p->qUnk3C = partner->qWorldY;
    }

    if (p->qWorldX < p->qUnk38) {
        var_r5 = 1;
    }
    p->qWorldX = p->qUnk38;
    p->qWorldY = p->qUnk3C;
    if (++p->unk44 <= 30) {
        p->qWorldY -= SIN(p->unk44 * 16) >> 1;
        if (var_r5 != 0) {
            p->qWorldX = p->qWorldX - ((30 - p->unk44) * Q(5));
        } else {
            p->qWorldX = p->qWorldX + ((30 - p->unk44) * Q(5));
        }

        if (p->qWorldX < 0) {
            p->qWorldX = 0;
        } else {
            var_r0_3 = Q(gCameraMaxCoords[CURRENT_LEVEL][0]) - 1;

            if (p->qWorldX > var_r0_3) {
                p->qWorldX = var_r0_3;
            }
        }

        if (p->qWorldY < 0) {
            p->qWorldY = 0;
        } else {
            var_r0_4 = Q(gCameraMaxCoords[CURRENT_LEVEL][1]) - 1;

            if (p->qWorldY > var_r0_4) {
                p->qWorldY = var_r0_4;
            }
        }

        if (p->qWorldX < 0) {
            p->qWorldX = 0;
        }

        if (p->charFlags.someIndex == 1) {
            var_r4 = I(p->qWorldX) - DISPLAY_CENTER_X;
            var_r2 = I(p->qWorldY) - DISPLAY_CENTER_Y;
            if (var_r4 < 0) {
                var_r4 = 0;
            } else {
                temp_r0_2 = gCameraMaxCoords[CURRENT_LEVEL][0] - 0xF1;
                if (var_r4 > temp_r0_2) {
                    var_r4 = temp_r0_2;
                }
            }
            if (var_r2 < 0) {
                var_r2 = 0;
            } else {
                temp_r0_3 = gCameraMaxCoords[CURRENT_LEVEL][1] - 0xA1;
                if (var_r2 > temp_r0_3) {
                    var_r2 = temp_r0_3;
                }
            }
            gCamera.x = var_r4;
            gCamera.SA2_LABEL(unk10) = var_r4;
            gCamera.y = var_r2;
            gCamera.SA2_LABEL(unk14) = var_r2;
        }
    } else {
        if (!(MOVESTATE_TAG_ACTION_CHARGING & partner->moveState)) {
            if (!(partner->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                p->callback = Player_8005380;
            } else {
                p->callback = Player_8007DF4;
            }
        }
    }
}

void Player_8007DF4(Player *p)
{
    Player *partner;
    s16 *temp_r1;
    s32 temp_r2;
    s32 var_r1;

    partner = GET_SP_PLAYER_V0(PLAYER_2);
    p->layer = partner->layer;
    p->moveState = (p->moveState & 0xFFFEFFFE) | (partner->moveState & 0x10001);
    temp_r2 = partner->qWorldX;
    p->qWorldX = temp_r2;
    if (partner->moveState & 1) {
        p->qWorldX += -Q(10);
    } else {
        p->qWorldX += +Q(10);
    }

    p->qWorldY = partner->qWorldY;
    p->unk44++;
    if (MOVESTATE_2000000 & partner->moveState) {
        sub_800BF78(partner);
        p->moveState &= ~(MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED);
        Player_StopSong(p, SE_TAG_ACTION_CHARGING);
        return;
    }
    if (!(partner->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
        p->qWorldX = partner->qWorldX;
        p->qWorldY = partner->qWorldY;
        p->callback = Player_8005380;
    }
}

void Player_8007EAC(Player *p)
{
    s32 var_r5;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~MOVESTATE_20000000;
    p->moveState |= MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
    var_r5 = (p->moveState & MOVESTATE_80) ? 0x2A0 : 0x4E0;

    sub_8012FA0(p);
    sub_80063B4(p, var_r5);

    p->callback = Player_8007F4C;
    Player_8007F4C(p);
}

void Player_8007F4C(Player *p)
{
    s16 qSpeedY = -Q(3);

    if (p->moveState & MOVESTATE_80) {
        qSpeedY = -Q(1.5);
    }

    if (!sub_8017058(p) && sub_8014BC4(p)) {
        if ((p->qSpeedAirY < qSpeedY) && !(p->keyInput & gStageData.buttonConfig.jump)) {
            p->qSpeedAirY = qSpeedY;
            p->callback = sub_800EEC4;
        } else if (p->qSpeedAirY > 0) {
            p->callback = sub_800EEC4;
        }
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_8007FE8(Player *p)
{
    s32 r5 = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= r5;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->charFlags.stateId = PAS__TAG_ACTION_HOLD_LOOK_DOWN;
    } else {
        p->charFlags.stateId = PAS__LOOK_DOWN;
    }

    p->qSpeedGround = 0;
    p->qCamOffsetY = 0;
    p->idleAndCamCounter = 40;
    p->callback = Player_8008080;
    Player_8008080(p);
}

void Player_8008080(Player *p)
{
    Sprite *s = (Sprite *)&p->spriteInfoBody->s;
    u16 charAnim = p->charFlags.anim - gPlayerCharacterIdleAnims[p->charFlags.character];

    if (sub_8016D88(p)) {
        p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGED;
        p->qCamOffsetY = 0;
        return;
    }
    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        if (sub_8014BC4(p) == 0) {
            p->qCamOffsetY = 0;
            return;
        }
    } else {
        sub_8014BC4(p);
    }

    if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
        p->charFlags.stateId = PAS__LOOK_DOWN;

        if (sub_8015568(p) != 0) {
            p->qCamOffsetY = 0;
            return;
        }
    } else {
        p->charFlags.stateId = PAS__TAG_ACTION_HOLD_LOOK_DOWN;
    }

    if ((DPAD_ANY & p->keyInput) == 0) {
        u16 state1 = p->charFlags.animPattern;
        if (((charAnim == CHAR_ANIM(SA3, LOOK_DOWN)) && (state1 == 0))) {
            p->charFlags.animPattern = 1;
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        } else if ((charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_DOWN)) && (p->charFlags.animPattern == 0)) {
            p->charFlags.animPattern = 1;
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        }
    } else if ((DPAD_ANY & p->keyInput) != DPAD_DOWN) {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            p->callback = Player_80077CC;
        } else {
            p->callback = Player_8005380;
        }
        p->qCamOffsetY = 0;
    }
    if (((charAnim == CHAR_ANIM(SA3, LOOK_DOWN)) || (charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_DOWN)))
        && (p->charFlags.animPattern == 0)) {
        if (p->idleAndCamCounter > 0) {
            p->idleAndCamCounter = p->idleAndCamCounter - 1;
        } else if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (p->qCamOffsetY > -Q(3.75)) {
                p->qCamOffsetY -= 0x20;
            }
        } else {
            if (p->qCamOffsetY <= 0x3BF) {
                p->qCamOffsetY += 0x20;
            }
        }
    } else if ((charAnim == CHAR_ANIM(SA3, LOOK_DOWN)) || (charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_DOWN))) {
        if (p->charFlags.animPattern == 1) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                if (p->qCamOffsetY < 0) {
                    p->qCamOffsetY += 0x20;
                }
            } else {
                if (p->qCamOffsetY > 0) {
                    p->qCamOffsetY -= 0x20;
                }
            }
        } else {
            goto block_48;
        }
    }

    if ((p->charFlags.animPattern == 1) && SPRITE_FLAG_GET(s, ANIM_OVER)) {
        if (charAnim == CHAR_ANIM(SA3, LOOK_DOWN)) {
            p->callback = Player_8005380;
        } else {
            if (charAnim != 5) {
                p->callback = Player_8005380;
                return;
            }
            p->callback = Player_80077CC;
        }

        p->qCamOffsetY = 0;
    }
block_48:
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);

        if (sub_801480C(p)) {
            p->qCamOffsetY = 0;
        } else {
            sub_8012EB8(p);
            sub_8016E00(p);
            if (p->moveState & MOVESTATE_IN_AIR) {
                p->qCamOffsetY = 0;
            }
        }
    }
}

void Player_80082BC(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r1_2;
    s32 var_r5;
    u8 *temp_r1;
    s32 r5 = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= r5;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->charFlags.stateId = PAS__TAG_ACTION_HOLD_LOOK_UP;
    } else {
        p->charFlags.stateId = PAS__LOOK_UP;
    }

    p->qSpeedGround = 0;
    p->qCamOffsetY = 0;
    p->idleAndCamCounter = 0x28;
    p->callback = Player_8008354;
    Player_8008354(p);
}

void Player_8008354(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    Sprite2 *s;
    s16 temp_r1;
    s16 temp_r6_2;
    s16 var_r0_2;
    s16 var_r5;
    s16 *temp_r2_2;
    s16 *temp_r2_3;
    s16 *var_r1;
    s32 temp_r1_2;
    u16 charAnim;
    void (*var_r0)(Player *);
    void (*var_r0_3)(Player *);

    s = &p->spriteInfoBody->s;
    charAnim = p->charFlags.anim - gPlayerCharacterIdleAnims[p->charFlags.character];

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        if (sub_8014BC4(p) == 0) {
            p->qCamOffsetY = 0;
            return;
        }
    } else {
        sub_8014BC4(p);
    }

    if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
        p->charFlags.stateId = PAS__LOOK_UP;
        if (sub_8015568(p)) {
            p->qCamOffsetY = 0;
            return;
        }
    } else {
        p->charFlags.stateId = PAS__TAG_ACTION_HOLD_LOOK_UP;
    }

    if ((DPAD_ANY & p->keyInput) == 0) {
        u16 state1 = p->charFlags.animPattern;
        if (((charAnim == CHAR_ANIM(SA3, LOOK_UP)) && (state1 == 0))) {
            p->charFlags.animPattern = 1;
            temp_r2 = p->spriteInfoBody;
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        } else if ((charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_UP)) && (p->charFlags.animPattern == 0)) {
            p->charFlags.animPattern = 1;
            temp_r2 = p->spriteInfoBody;
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        }
    } else if ((DPAD_ANY & p->keyInput) != DPAD_UP) {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            p->callback = Player_80077CC;
        } else {
            p->callback = Player_8005380;
        }
        p->qCamOffsetY = 0;
    }
    if (((charAnim == CHAR_ANIM(SA3, LOOK_UP)) || (charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_UP)))
        && (p->charFlags.animPattern == 0)) {
        if (p->idleAndCamCounter > 0) {
            p->idleAndCamCounter = p->idleAndCamCounter - 1;
        } else if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (p->qCamOffsetY < +Q(4.3125)) {
                p->qCamOffsetY += 0x20;
            }
        } else {
            if (p->qCamOffsetY > -Q(4.3125)) {
                p->qCamOffsetY -= 0x20;
            }
        }
    } else if ((charAnim == CHAR_ANIM(SA3, LOOK_UP)) || (charAnim == CHAR_ANIM(SA3, TAG_ACTION_HOLD_LOOK_UP))) {
        if (p->charFlags.animPattern == 1) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                if (p->qCamOffsetY > 0) {
                    p->qCamOffsetY -= 4;
                }
            } else {
                if (p->qCamOffsetY < 0) {
                    p->qCamOffsetY += 4;
                }
            }
        } else {
            goto block_48;
        }
    }

    if ((p->charFlags.animPattern == 1) && SPRITE_FLAG_GET(s, ANIM_OVER)) {
        if (charAnim == CHAR_ANIM(SA3, LOOK_UP)) {
            p->callback = Player_8005380;
        } else {
            if (charAnim != 4) {
                p->callback = Player_8005380;
                return;
            }
            p->callback = Player_80077CC;
        }

        p->qCamOffsetY = 0;
    }
block_48:
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);

        if (sub_801480C(p)) {
            p->qCamOffsetY = 0;
        } else {
            sub_8012EB8(p);
            sub_8016E00(p);
            if (p->moveState & MOVESTATE_IN_AIR) {
                p->qCamOffsetY = 0;
            }
        }
    }
}

// TODO: Fake-match!
void Player_StandOnEdgeForwardUpdate(Player *p)
{
    s32 var_r0;
    s32 var_r5;

    if (!sub_8014BC4(p)) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            if (DPAD_SIDEWAYS & p->keyInput) {
                if (DPAD_RIGHT & p->keyInput) {
                    p->moveState &= ~MOVESTATE_FACING_LEFT;
                }
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
        } else {
            if (DPAD_SIDEWAYS & p->keyInput) {
                if (DPAD_LEFT & p->keyInput) {
                    p->moveState |= MOVESTATE_FACING_LEFT;
                }

                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
        }

#ifndef NON_MATCHING
        asm("mov %0, %1" : "=r"(var_r5) : "r"(var_r0));
#else
        var_r5 = var_r0;
#endif

        if (var_r5 != 0) {
            sub_8005800(p);
            if (var_r5 == 1) {
                p->callback = Player_8005380;
                sub_8015228(p);
                if (p->callback == &Player_StandOnEdgeForwardInit) {
                    p->callback = Player_StandOnEdgeForwardUpdate;
                } else {
                    return;
                }
            } else {
                p->charFlags.stateId = PAS__EDGE_FORWARD;
            }
        }

        if ((p->keyInput & gStageData.buttonConfig.trick) && (p->charFlags.stateId == PAS__EDGE_FORWARD)) {
            p->charFlags.stateId = PAS__IDLE;
        }
        sub_8015144(p);
        if (!sub_8015064(p)) {
            Player_801479C(p);
            sub_8016D30(p);
            sub_8014E70(p);
            if (!sub_801480C(p)) {
                sub_8012EB8(p);
                sub_8016E00(p);
            }
        }
    }
}

void Player_StandOnEdgeBackwardUpdate(Player *p)
{
    if (!sub_8014BC4(p)) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            if (DPAD_RIGHT & p->keyInput) {
                p->moveState &= ~MOVESTATE_FACING_LEFT;
                p->callback = Player_StandOnEdgeForwardInit;
                return;
            }
        } else if (DPAD_LEFT & p->keyInput) {
            p->moveState |= MOVESTATE_FACING_LEFT;
            p->callback = Player_StandOnEdgeForwardInit;
            return;
        }

        sub_8005800(p);
        p->callback = Player_8005380;
        sub_8015228(p);

        if (p->callback == Player_StandOnEdgeBackwardInit) {
            p->callback = Player_StandOnEdgeBackwardUpdate;
            if (p->qSpeedGround == 0) {
                p->charFlags.stateId = PAS__EDGE_BACKWARD;
            }
            if ((p->keyInput & gStageData.buttonConfig.trick) && (p->charFlags.stateId == PAS__EDGE_BACKWARD)) {
                p->charFlags.stateId = PAS__IDLE;
            }
            sub_8015144(p);
            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8014E70(p);
                if (!sub_801480C(p)) {
                    sub_8012EB8(p);
                    sub_8016E00(p);
                }
            }
        }
    }
}

void Player_800872C(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_10 | MOVESTATE_2;
    p->charFlags.stateId = PAS__SPIN_DASH;
    sub_8012FC0(p);

    p->Spindash_Velocity = Q(2);
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->qSpeedGround = 0;

    sub_8016F28(p);
    sub_80170A0(p);

    Player_PlaySong(p, SE_SPIN_ATTACK);

    p->callback = Player_80087CC;
    Player_80087CC(p);
}

// (92.40%) https://decomp.me/scratch/z8Vt4
NONMATCH("asm/non_matching/game/stage/player__Player_80087CC.inc", void Player_80087CC(Player *p))
{
    s16 temp_r1;
    s32 qSpeed;
    s16 temp_r0;
    u16 temp_r0_3;
    u16 temp_r7;
    s16 qVelocity;
    Sprite2 *temp_r8 = &p->spriteInfoBody->s;

    temp_r7 = p->charFlags.anim - gPlayerCharacterIdleAnims[p->charFlags.character];
    if (!(DPAD_DOWN & p->keyInput)) {
        s16 velocityLutIndex;
        p->moveState &= ~MOVESTATE_10;
        velocityLutIndex = (s32)(p->Spindash_Velocity << 0x10) >> 0x18;
        if (velocityLutIndex > 8) {
            velocityLutIndex = 8;
        }

        qSpeed = gUnknown_080CE5B8[velocityLutIndex];
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            qSpeed = -qSpeed;
        }
        p->qSpeedGround = qSpeed;
        p->callback = Player_800891C;
        Player_PlaySong(p, SE_SPIN_RELEASE);
        return;
    }

    qVelocity = p->Spindash_Velocity;
    temp_r1 = (s16)qVelocity;
    if (temp_r1 != 0) {
        temp_r0 = temp_r1 - (qVelocity >> 5);
        qVelocity = temp_r0;
        if (temp_r0 << 0x10 <= 0) {
            qVelocity = 0;
        }
    }
    if (p->keyInput2 & gStageData.buttonConfig.jump) {
        qVelocity += Q(2);
        temp_r0 = qVelocity;
        if (temp_r0 < Q(8)) {
            qVelocity = Q(8);
        }

        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
        Player_PlaySong(p, SE_SPIN_ATTACK);
    }
    p->Spindash_Velocity = qVelocity;
    if ((temp_r7 == 10) && (p->charFlags.animPattern == 1) && SPRITE_FLAG_GET(temp_r8, ANIM_OVER)) {
        p->charFlags.animPattern = 0;
    }
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (p->moveState & MOVESTATE_IN_AIR) {
            p->callback = Player_8005380;
        }
    }
}
END_NONMATCH

void Player_800891C(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r1_2;
    u8 *temp_r1;
    u32 moveState = (p->moveState & (MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR));

    if (moveState || !(p->moveState & MOVESTATE_800)) {
        SongStopCheck_inline(p, SE_281);

        p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                          | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                          | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
        p->charFlags.someFlag0 = 0;
        p->charFlags.SA2_LABEL(unk61) = 0;
        p->unk99 = 0;
        p->unk9A = 0;
        p->qCamOffsetY = 0;
        p->moveState |= MOVESTATE_2;
        sub_8012FC0(p);
        sub_8016F28(p);
        p->charFlags.stateId = PAS__SPIN_NEUTRAL;
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->unk78[0] = 0;

        p->callback = Player_80089CC;
        Player_80089CC(p);
    }
}

void Player_80089CC(Player *p)
{
    u32 moveState = p->moveState;

    if ((((MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR) & p->moveState) || !(moveState & MOVESTATE_800)) && !sub_8014BC4(p)) {
        if (p->qSpeedGround > 0) {
            p->qSpeedGround = p->qSpeedGround - 8;
        } else if (p->qSpeedGround < 0) {
            p->qSpeedGround = p->qSpeedGround + 8;
        }
        if ((u16)(p->qSpeedGround + Q(0.5) - 1) < Q(1) - 1) {
            p->qSpeedGround = 0;
        }

        if (p->qSpeedGround == 0) {
            Player_8005380(p);
        } else {
            sub_8015144(p);
            if (!sub_8015064(p)) {
                Player_801479C(p);
                if (p->moveState & MOVESTATE_IN_AIR) {
                    sub_8016E50(p);
                }
                sub_8016D30(p);
                sub_8014E70(p);

                if (p->unk78[0] != 0) {
                    p->unk78[0] -= 1;
                } else if (sub_801480C(p)) {
                    return;
                }

                sub_8012EB8(p);
                sub_8016E00(p);
            }
        }
    }
}

// (90.44%) https://decomp.me/scratch/FrTJ0
NONMATCH("asm/non_matching/game/stage/player__Player_8008A8C.inc", void Player_8008A8C(Player *p))
{
    Vec2_16 *temp_r1;
    Vec2_16 *temp_r1_2;
    s16 temp_r0;
    s32 temp_r2_2;
    s32 var_r0;
    s32 var_r1_2;
    s32 var_r3;
    u32 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 var_r1;
    s32 var_r6;

    if (++p->idleAndCamCounter > 0x1F) {
        p->qCamOffsetY = 0;
        temp_r0_2 = (p->moveState & ~(0x22000040)) | 4;
        p->moveState = temp_r0_2;
        if (temp_r0_2 & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(p);
            return;
        }
        p->callback = sub_800DF10;
        sub_800DF10(p);
        return;
    }
    if (gUnknown_03001060.unk7 != gUnknown_03001060.unk8) {
        return;
    }

    var_r6 = 0;
    for (var_r1 = 0; var_r1 < 4; var_r1++) {
        if (p == &gPlayers[var_r1]) {
            var_r6 = var_r1;
            break;
        }
    }

    var_r3 = (2 & var_r6) | (1 & ~(var_r6 & 1));
    if (!((gUnknown_03001060.unk7 >> var_r3) & 1)) {
        var_r3 &= 1;
    }
    if ((gUnknown_03001060.unk8 >> var_r3) & 1) {
        if (((gUnknown_03001060.unk9 >> (var_r3 + 4)) & 1) && ((gUnknown_03001060.unk9 >> (var_r6 + 4)) & 1)) {
            p->unkE8.x = I(gPlayers[var_r3].qWorldX);
            p->unkE8.y = I(gPlayers[var_r3].qWorldY);
            temp_r0_3 = GetBit(gUnknown_03001060.unk9, var_r3) | (-0x10 & p->unkEC);
            p->unkEC = temp_r0_3;
            var_r1_2 = ((gPlayers[var_r3].moveState >> 16) & 0x1) << 4;
            var_r0 = temp_r0_3 & 0xF;
        } else {
            u8 unk27, *pUnkEC;
            u8 unkEC;
            s32 mask;
            p->unkE8.x = I(p->qWorldX);
            p->unkE8.y = I(p->qWorldY);
            unk27 = p->layer;
            pUnkEC = &p->unkEC;
            unk27 = (0xF & unk27);
            unkEC = *pUnkEC;
            mask = -0x10;
            p->unkEC = (unkEC & mask) | unk27;
            var_r1_2 = ((p->moveState >> 16) & 0x1) << 4;
            var_r0 = p->unkEC & 0xF;
        }
        p->unkEC = (s8)(var_r0 | var_r1_2);
    }
    p->idleAndCamCounter = 0;
    p->callback = Player_800ED80;
}
END_NONMATCH

void Player_8008C1C(Player *p)
{
    p->qWorldX = Q((u16)p->unkE8.x);
    p->qWorldY = Q((u16)p->unkE8.y);
    p->layer = (u8)((u32)(p->unkEC << 0x1C) >> 0x1C);

    if (0xF0 & p->unkEC) {
        p->moveState |= MOVESTATE_GRAVITY_SWITCHED;
    } else {
        p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
    }

    p->framesInvulnerable = TIME(0, 2);
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->qSpeedGround = 0;
    p->qCamOffsetY = 0;
    gUnknown_03001060.unk8 = 0;
    gUnknown_03001060.unk9 = 0;

    if (&gPlayers[gStageData.playerIndex] == p) {
        gCamera.x = I(p->qWorldX) - DISPLAY_CENTER_X;
        gCamera.SA2_LABEL(unk10) = gCamera.x;
        gCamera.y = I(p->qWorldY) - DISPLAY_CENTER_Y;
        gCamera.SA2_LABEL(unk14) = gCamera.y;
    }
    p->callback = Player_800DAF4;
}

void Player_8008CD0(Player *p)
{
    s16 temp_r1;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    u8 *temp_r1_2;

    p->framesInvulnerable = TIME(0, 2);
    sub_8016F28(p);
    p->moveState &= ~MOVESTATE_2000000;
    Player_BoostModeDisengage(p);
    Player_Flyer_SoundStop(p);

    if (ABS(p->qSpeedAirX) <= Q(2.5)) {
        temp_r1 = p->qSpeedAirX;
        if (temp_r1 > 0xA0) {
            var_r0 = -Q(1.5);
            p->qSpeedAirX = var_r0;
        } else if (temp_r1 < -Q(0.625)) {
            p->qSpeedAirX = Q(1.5);
        } else {
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                p->qSpeedAirX = +Q(1.5);
            } else {
                p->qSpeedAirX = -Q(1.5);
            }
        }
        p->charFlags.stateId = PAS__HIT;
    } else {
        if (p->qSpeedAirX >= 0) {
            p->qSpeedAirX = +Q(1.5);
        } else {
            p->qSpeedAirX = -Q(1.5);
        }
        p->charFlags.stateId = PAS__HIT;
    }
    p->qSpeedAirY = -Q(3);
    if (MOVESTATE_80 & p->moveState) {
        p->qSpeedAirY >>= 1;
        p->qSpeedAirX >>= 1;
    }

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    temp_r1_2 = &p->filler6A[0x2F];
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    // TODO: Match without goto!
    if ((p->charFlags.character) == CREAM) {
        if (p->unk54 == 0) {
            goto block_26;
        }
    } else if (p->unk54 != 0) {
    block_26:
        sub_801EBC0(4U, p);
    }
    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_COLLIDING_ENT | MOVESTATE_2);
    sub_8012FA0(p);
    p->callback = Player_800E1E4;
    Player_800E1E4(p);
}

void Player_HitWithoutRingsUpdate(Player *p)
{
    u16 voiceIds[NUM_CHARACTERS] = { [SONIC] = VOICE__SONIC__WHOA,
                                     [CREAM] = VOICE__CREAM__OH,
                                     [TAILS] = VOICE__TAILS__UARGH,
                                     [KNUCKLES] = VOICE__KNUCKLES__HUH,
                                     [AMY] = VOICE__AMY__NO };
    Player *partner;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState &= ~(MOVESTATE_COLLIDING_ENT | MOVESTATE_FACING_LEFT);
    p->moveState &= ~MOVESTATE_10000000;
    p->moveState |= MOVESTATE_DEAD;
    Player_8012FE0(p);
    p->charFlags.stateId = PAS__DIED;
    p->unk13C = 0;
    p->unk13D = 0;
    p->framesInvincible = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = (p->moveState & MOVESTATE_80) ? -Q(2.625) : -Q(4.875);
    p->qCamOffsetY = 0;

    if ((gStageData.levelTimer == (MAX_COURSE_TIME - 1)) && (gStageData.unk2 == 0)) {
        // TODO: You get longer invulnerability when you reached the max timer?
        p->framesInvulnerable = TIME(0, 10);
    } else if ((p->moveState & MOVESTATE_80) && (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER)) {
        p->framesInvulnerable = TIME(0, 3);
    } else {
        p->framesInvulnerable = TIME(0, 2);
    }

    sub_8016F28(p);
    p->moveState &= ~(MOVESTATE_2000000);
    Player_PlaySong(p, SE_HIT_WITH_NO_RINGS);
    Player_PlaySong(p, voiceIds[p->charFlags.character]);
    if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) {
        if (p->charFlags.someIndex == 1) {
            partner = &gPlayers[p->charFlags.partnerIndex];
            if (!(partner->moveState & MOVESTATE_DEAD)) {
                Player_8009518(partner);
            }
            sub_80278DC();
            if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
                sub_8027878(gStageData.lives);
            }
        }
    }
    p->callback = Player_800913C;
    Player_800913C(p);
}

void Player_HitWithoutRings(Player *p)
{
    u16 charDeadSongIDs[NUM_CHARACTERS] = { [SONIC] = VOICE__SONIC__WHOA,
                                            [CREAM] = VOICE__CREAM__OH,
                                            [TAILS] = VOICE__TAILS__UARGH,
                                            [KNUCKLES] = VOICE__KNUCKLES__HUH,
                                            [AMY] = VOICE__AMY__NO };
    Player *partner;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;

    p->moveState &= ~(MOVESTATE_COLLIDING_ENT | MOVESTATE_FACING_LEFT);
    p->moveState &= ~MOVESTATE_10000000;
    p->moveState |= MOVESTATE_DEAD;
    Player_8012FE0(p);
    p->charFlags.stateId = PAS__DIED;
    p->unk13C = 0;
    p->unk13D = 0;
    p->framesInvincible = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->qCamOffsetY = 0;
    p->framesInvulnerable = TIME(0, 2);

    sub_8016F28(p);
    p->moveState &= ~MOVESTATE_2000000;
    Player_PlaySong(p, SE_HIT_WITH_NO_RINGS);
    Player_PlaySong(p, charDeadSongIDs[p->charFlags.character]);
    if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) {
        if (p->charFlags.someIndex == 1) {
            partner = &gPlayers[p->charFlags.partnerIndex];
            if (!(partner->moveState & MOVESTATE_DEAD)) {
                Player_8009518(partner);
            }
            sub_80278DC();
            if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
                sub_8027878(gStageData.lives);
            }
        }
    }
    p->callback = Player_800913C;
    Player_800913C(p);
}

#define Player_800913C_PSET(_player)                                                                                                       \
    (_player)->moveState = MOVESTATE_IGNORE_INPUT;                                                                                         \
    (_player)->qWorldX = Q(gStageData.respawnX);                                                                                           \
    (_player)->qWorldY = Q(gStageData.respawnY);                                                                                           \
    (_player)->qSpeedAirX = 0;                                                                                                             \
    (_player)->qSpeedAirY = 0;                                                                                                             \
    (_player)->qSpeedGround = 0;                                                                                                           \
    (_player)->charFlags.boostIsActive = 0;                                                                                                \
    (_player)->boostEffectCounter = 0;                                                                                                     \
    (_player)->layer = PLAYER_LAYER_BACK;                                                                                                  \
    (_player)->timeSinceTagActionDelay = 0;                                                                                                \
    (_player)->timeSinceTagActionCharge = 0;                                                                                               \
    (_player)->unk44 = 0;                                                                                                                  \
    (_player)->Spindash_Velocity = 0;                                                                                                      \
    (_player)->unk48 = 0;                                                                                                                  \
    (_player)->framesInvulnerable = 0;                                                                                                     \
    (_player)->framesInvincible = 0;                                                                                                       \
    (_player)->unk4E = 0;                                                                                                                  \
    (_player)->boostEffectCounter = 0;                                                                                                     \
    (_player)->idleAndCamCounter = 0;                                                                                                      \
    (_player)->unk54 = 0;                                                                                                                  \
    (_player)->unk59 = 0;                                                                                                                  \
    (_player)->unk5A = 0;                                                                                                                  \
    (_player)->unk5B = 0;                                                                                                                  \
    (_player)->timerSpeedup = 0;                                                                                                           \
    (_player)->timerSlowItem = 0;                                                                                                          \
    (_player)->unk62 = 0;                                                                                                                  \
    (_player)->unk64 = 0;                                                                                                                  \
    (_player)->unk66 = 0;                                                                                                                  \
    (_player)->unk68 = 0;

void Player_800913C(Player *p)
{
    Player *partner;
    u32 temp_r0;

    sub_8016E50(p);
    sub_8016D30(p);
    if (I(p->qWorldY) - gCamera.y > 0xD0) {
        p->qSpeedAirY = 0;
    }

    if (p->framesInvulnerable > 0) {
        return;
    }

    partner = &gPlayers[p->charFlags.partnerIndex];
    if (p->charFlags.someIndex == 2) {
        if (((s32)partner->framesInvulnerable > 0) && (CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER)) {
            return;
        }
        if ((CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER) && (gStageData.lives == 0) && (partner->moveState & MOVESTATE_DEAD)) {
            return;
        }
        p->qSpeedGround = 0;
        p->qSpeedAirY = 0;
        p->qSpeedAirX = 0;
        p->qWorldX = partner->qWorldX;
        p->qWorldY = partner->qWorldY;
        p->layer = partner->layer;
        p->framesInvulnerable = 0x78;
        p->unk56 = 0xE;
        p->unk57 = 0x3C;
        temp_r0 = p->moveState & ~MOVESTATE_DEAD;
        p->moveState = temp_r0;
        p->moveState = (temp_r0 & ~MOVESTATE_GRAVITY_SWITCHED) | (partner->moveState & MOVESTATE_GRAVITY_SWITCHED);
        p->callback = Player_8005380;
        return;
    }

    if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK) {
        sub_8003D2C();
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        CreateMainMenu(0, 2);
        return;
    }

    if (CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        sub_8003D2C();
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        CreateMainMenu(0, 3);
        return;
    }

    if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
        if (gStageData.lives == 0) {
            if (gStageData.act != 9) {
                sub_8002414();
            }
            goto block_22;
        } else if (gStageData.act == 9) {
        block_22:
            p->callback = Player_800DF9C;
            return;
        }
        gStageData.lives--;
        if (((u32)gStageData.zone < 7) && ((u32)gStageData.act > 2U) && ((u32)gStageData.act < 7)) {
            gStageData.flagSpKey = 0;
        }
        partner = &gPlayers[p->charFlags.partnerIndex];
        if (partner->charFlags.someIndex == 2) {
            partner->framesInvulnerable = 0;
        }
        sub_8001D58(&sub_8002388, 0);
        return;
    }
    if (gStageData.unk4 == 5) {
        p->framesInvulnerable = TIME(0, 0.5);
        return;
    }

    Player_800913C_PSET(p);
    p->unk56 = 14;
    p->unk57 = 60;

    gStageData.unkBD = 1;
    p->callback = Player_800522C;
    if (p->charFlags.someIndex == 1) {
        gStageData.rings = 1;
    }
    gStageData.unkBB = 7;
    MPlayStop(&gMPlayInfo_SE1);
    MPlayStop(&gMPlayInfo_SE2);
    MPlayStop(&gMPlayInfo_SE3);
    partner = &gPlayers[p->charFlags.partnerIndex];
    if (partner->charFlags.someIndex == 2) {
        Player_800913C_PSET(partner);
        p->unk56 = 14; // TODO: Should these not be set to partner->?
        p->unk57 = 60;
        partner->callback = Player_800522C;
    }
    gCamera.x = gCamera.SA2_LABEL(unk10) = gStageData.respawnX - DISPLAY_CENTER_X;
    gCamera.y = gCamera.SA2_LABEL(unk14) = gStageData.respawnY - DISPLAY_CENTER_Y;
}

void Player_8009518(Player *p)
{
    Player *partner;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8016F28(p);

    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_10000000);
    p->moveState &= ~(MOVESTATE_COLLIDING_ENT | MOVESTATE_FACING_LEFT);
    p->moveState |= MOVESTATE_DEAD;
    p->charFlags.stateId = PAS__SNAP;
    p->unk13C = 0;
    p->unk13D = 0;
    p->framesInvincible = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;

    if ((gStageData.levelTimer == (MAX_COURSE_TIME - 1)) && (gStageData.unk2 == 0)) {
        // TODO: You get longer invulnerability when you reached the max timer?
        p->framesInvulnerable = TIME(0, 10);
    } else {
        p->framesInvulnerable = TIME(0, 2);
    }

    p->callback = Player_80095E8;
    Player_80095E8(p);
}

void Player_80095E8(Player *p)
{
    if (p->framesInvulnerable > 0) {
        return;
    }

    if (CURRENT_GAME_MODE == GAME_MODE_TIME_ATTACK || CURRENT_GAME_MODE == GAME_MODE_BOSS_TIME_ATTACK) {
        sub_8003D2C();
        TasksDestroyAll();
        PAUSE_BACKGROUNDS_QUEUE();
        gBgSpritesCount = 0;
        PAUSE_GRAPHICS_QUEUE();
        CreateMainMenu(0, 2);
        return;
    }

    if (CURRENT_GAME_MODE != GAME_MODE_MP_MULTI_PACK) {
        if ((gStageData.lives == 0) && (gStageData.act != ACT_BONUS_ENEMIES)) {
            sub_8002414();
            p->callback = Player_800DF9C;
            return;
        } else {
            gStageData.lives--;
            sub_8001D58(sub_8002388, 0);
            return;
        }
    }

    MPlayStop(&gMPlayInfo_SE1);
    MPlayStop(&gMPlayInfo_SE2);
    MPlayStop(&gMPlayInfo_SE3);

    if (p->charFlags.someIndex == 1) {
        gStageData.rings = 1;
    }

    gStageData.unkBB = 7;

    Player_800913C_PSET(p);

    p->unk56 = 14;
    p->unk57 = 60;
    gStageData.unkBD = 1;

    p->callback = Player_800522C;

    gCamera.x = gStageData.respawnX;
    gCamera.y = gStageData.respawnY;
}

void Player_Shared_InitPikoPikoAttack(Player *p)
{
    EPlayerAnimStatesSA3 stateIds[NUM_CHARACTERS] = { PAS__SONIC__ATK_PIKO_PIKO, PAS__CREAM__ATK_PIKO_PIKO, PAS__TAILS__ATK_PIKO_PIKO,
                                                      PAS__KNUCKLES__ATK_PIKO_PIKO, PAS__AMY__ATK_PIKO_PIKO };

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8016F28(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->qSpeedGround = 0;
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = stateIds[p->charFlags.character];
    p->unk5B = 0xA;

    if (p->charFlags.character == AMY) {
        Player_8017D18(p);
    }

    p->callback = Player_Shared_PikoPikoAttack;
    Player_Shared_PikoPikoAttack(p);
}

void Player_8009850(Player *p)
{
    u8 *temp_r0;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8016F28(p);
    p->moveState &= ~MOVESTATE_2000000;
    if (p->charFlags.stateId != PAS__HIT) {
        p->charFlags.stateId = PAS__HIT;
    }
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->qSpeedGround = 0;
    p->callback = Player_800EB58;
}

void Player_80098D8(Player *p)
{
    Player *partner;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState = (p->moveState & ~6) | MOVESTATE_GRINDING;
    sub_8012FA0(p);

    partner = GET_SP_PLAYER_V1(PLAYER_2);
    if ((p->charFlags.character == SONIC) && (partner->charFlags.character == AMY)) {
        p->charFlags.stateId = PAS__SONIC__GRINDING_2;
    } else {
        p->charFlags.stateId = PAS__GRINDING_NEUTRAL;
    }

    if (p->qSpeedAirX > -Q(1) && p->qSpeedAirX < +Q(1)) {
        if (p->qSpeedAirX < 0) {
            p->qSpeedGround = -Q(1);
        } else {
            p->qSpeedGround = +Q(1);
        }
    } else {
        p->qSpeedGround = p->qSpeedAirX;
    }

    p->layer = PLAYER_LAYER_FRONT;
    p->charFlags.unk2D_0 = p->unkA4;
    p->charFlags.unk2C_04 = 0;
    p->unk5A = 0;
    Player_PlaySong(p, SE_GRINDING);
    p->callback = sub_80099FC;
    sub_80099FC(p);
}

void sub_80099FC(Player *p)
{
    s8 dir;

    if (p->moveState & MOVESTATE_IN_AIR) {
        Player_StopSong(p, SE_GRINDING);
        p->callback = Player_800DAF4;
    } else {
        sub_80151C4(p);
        if (sub_8015064(p)) {
            return;
        }
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014FA4(p);
        dir = +1;
        if (p->qSpeedGround < 0) {
            dir = -1;
        }
        if (dir < 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        if (sub_801480C(p) != 0) {
            p->moveState &= ~MOVESTATE_GRINDING;
            Player_StopSong(p, SE_GRINDING);
            p->layer = PLAYER_LAYER_BACK;
            p->charFlags.unk2C_01 = 0;
            return;
        } else {
            sub_800D81C(p);
            sub_8012EB8(p);
            if ((p->qSpeedGround == 0) && (p->unk26 == 0)) {
                p->layer = PLAYER_LAYER_BACK;
                p->charFlags.unk2C_01 = 0;
                Player_StopSong(p, SE_GRINDING);
                p->moveState &= ~MOVESTATE_GRINDING;
                Player_8012FE0(p);
                p->charFlags.stateId = PAS__FALL;
                p->callback = Player_800DAF4;
                return;
            }
        }
    }

    sub_8014BC4(p);
    if (MOVESTATE_GRINDING & p->moveState) {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            p->layer = PLAYER_LAYER_BACK;
            Player_StopSong(p, SE_GRINDING);
            p->moveState &= ~MOVESTATE_GRINDING;
            p->moveState |= MOVESTATE_IN_AIR;
            p->callback = sub_800E150;
        }
    }

    p->charFlags.unk2C_01 = 0;
}

void Player_8009B4C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    sub_8009D74(p);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        temp_r2 = p->spriteInfoBody;
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
        return;
    } else {
        p->charFlags.stateId = PAS__CORKSCREW_RUN;
        p->callback = sub_800DFA0;
        if ((sub_8014BC4(p) << 0x10) == 0) {
            sub_801350C(p);
            sub_8014940(p);
            if ((sub_8015064(p) << 0x10) == 0) {
                sub_8016E50(p);
                sub_8016D30(p);
                sub_8016EB0(p);
                Player_80149E4(p);
                sub_8017004(p);
            }
        }
    }
}

void Player_8009BF0(Player *p)
{
    sub_8009D74(p);
    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
        return;
    }
    p->charFlags.stateId = PAS__FALL;
    p->callback = sub_800DFA0;
    if ((sub_8014BC4(p) << 0x10) == 0) {
        sub_801350C(p);
        sub_8014940(p);
        if ((sub_8015064(p) << 0x10) == 0) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_8009C94(Player *p)
{
    sub_8009D74(p);
    p->qSpeedAirX += p->qSpeedAirX >> 1;
    p->qSpeedAirY += p->qSpeedAirY >> 1;
    p->charFlags.stateId = PAS__CORKSCREW_RUN;
    p->callback = sub_800DFA0;

    if (!sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_8009D04(Player *p)
{
    sub_8009D74(p);
    p->qSpeedAirX += p->qSpeedAirX >> 1;
    p->qSpeedAirY += p->qSpeedAirY >> 1;
    p->charFlags.stateId = PAS__FALL;
    p->callback = sub_800DFA0;

    if (!sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void sub_8009D74(Player *p)
{
    PlayerSpriteInfo *temp_r2_2;
    s16 qSpeedFactorX;
    s32 temp_r6;
    s16 qSpeedFactorY;
    u32 moveState;
    u32 temp_r7;
    u8 temp_r0;

    temp_r0 = p->unkA4;
    temp_r7 = temp_r0 >> 4;
    temp_r6 = 0xF & temp_r0;
    moveState = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT);
    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState |= moveState;
    qSpeedFactorX = gQSpringDirectionNormals[temp_r7][0];
    qSpeedFactorY = gQSpringDirectionNormals[temp_r7][1];

    if (MOVESTATE_GRAVITY_SWITCHED & p->moveState) {
        qSpeedFactorY = -qSpeedFactorY;
    }

    if (qSpeedFactorX != 0) {
        p->qSpeedAirX = (qSpeedFactorX * gUnknown_080CF468[temp_r6]) >> 4;
        if (p->qSpeedAirX < 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else if (p->qSpeedAirX > 0) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
    }

    if (qSpeedFactorY != 0) {
        p->qSpeedAirY = (qSpeedFactorY * gUnknown_080CF468[temp_r6]) >> 4;
    }
    temp_r2_2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->charFlags.unk2C_04 = 1;
    p->charFlags.animPattern = 0;
    p->charFlags.unk2D_0 = 0;
}

void Player_8009E8C(Player *p)
{
    PlayerSpriteInfo *temp_r2_2;
    s16 qSpeedFactorX;
    s32 temp_r6;
    s16 qSpeedFactorY;
    u32 moveState;
    u32 temp_r7;
    u8 temp_r0;

    moveState = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_COLLIDING_ENT);
    p->sprColliding = NULL;
    p->moveState |= MOVESTATE_IN_AIR;
    p->moveState |= moveState;
    sub_8012FA0(p);

    p->charFlags.unk2D_0 = 0;
    temp_r2_2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_2);
        p->moveState |= MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
    } else {
        p->charFlags.stateId = PAS__JUMP;
        p->charFlags.animPattern = 0;
        p->callback = Player_8006C70;
        Player_8006C70(p);
    }
}

void Player_8009F7C(Player *p, s16 someX, s16 someY)
{
    PlayerSpriteInfo **temp_r5;
    PlayerSpriteInfo *temp_r1_2;
    PlayerSpriteInfo *temp_r1_4;
    u32 moveState;
    u32 temp_r1_3;
    u8 *temp_r0;

    moveState = p->moveState & MOVESTATE_TAG_ACTION_CHARGED;
    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_COLLIDING_ENT);
    p->sprColliding = NULL;
    p->moveState |= 0xC;
    p->moveState |= moveState;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->qSpeedAirX += someX;
    p->qSpeedAirY = someY - Q(4.875);
    Player_PlaySong(p, SE_LAUNCH_PAD);
    temp_r1_3 = p->moveState;
    if (temp_r1_3 & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (temp_r1_3 & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
        return;
    }
    p->charFlags.unk2C_04 = 1;
    p->charFlags.stateId = PAS__AIR_DASH_2;
    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_800A094(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r1;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState = (p->moveState | MOVESTATE_JUMPING) & ~MOVESTATE_10000000;
    sub_8012FC0(p);
    p->charFlags.stateId = PAS__SPIN_JUMP_A;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->callback = sub_800DF10;
    if ((sub_8014BC4(p) << 0x10) == 0) {
        sub_801350C(p);
        sub_8014940(p);
        if ((sub_8015064(p) << 0x10) == 0) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_800A168(Player *p)
{
    u8 *temp_r1;
    u8 *temp_r2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState = (p->moveState & ~6) | 0x30000000;
    sub_8012FC0(p);
    p->charFlags.stateId = PAS__HANDLE_HANGING;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->callback = Player_800DF9C;
    Player_800DF9C(p);
}

void Player_800A218(Player *p)
{
    u32 moveState = p->moveState & MOVESTATE_2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState = (p->moveState & ~(MOVESTATE_40 | MOVESTATE_IN_AIR)) | moveState;

    if (!(p->moveState & MOVESTATE_2)) {
        p->charFlags.stateId = PAS__CORKSCREW_RUN_3;
    }
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->callback = sub_800A2B8;
    sub_800A2B8(p);
}

void sub_800A2B8(Player *p)
{
    u16 theta;
    s32 var_r7;
    s16 var_r5;
    s32 cosValue;
    s32 cosValueB;
    s32 v;

    if (p->qWorldX < p->qUnk70) {
        var_r5 = I(p->qUnk70 - p->qWorldX);
        var_r7 = 1;
    } else {
        var_r5 = I(p->qWorldX - p->qUnk70);
        var_r7 = 0;
    }

    if (ABS(p->qSpeedGround) < Q(4)) {
        if (!(p->moveState & 2)) {
            p->callback = Player_8005380;
        } else {
            p->callback = Player_800DB30;
        }

        return;
    }

    sub_8005800(p);

    if (!sub_801480C(p)) {
        sub_8016D30(p);
        p->qSpeedAirX = p->qSpeedGround;
        theta = ((((var_r5 << 16) >> 6) + 0x1000) / 288);
        cosValue = COS(theta & 0x3FF);
        cosValueB = (0x26 - p->spriteOffsetY);
        v = cosValue;
        v *= cosValueB;
        v >>= 6;
        v -= Q(35);
        p->qWorldY = p->qUnk74 + v;

        if (!(p->moveState & MOVESTATE_2)) {
            p->charFlags.stateId = PAS__CORKSCREW_RUN_3;
            p->charFlags.anim = gPlayerCharacterIdleAnims[p->charFlags.character] + 0x81;
            var_r5 = ((unsigned)((theta & 0x3FF) * 11) >> 10);
            if (var_r7 == 0) {
                p->charFlags.animPattern = 00 + var_r5;
            } else {
                p->charFlags.animPattern = 10 - var_r5;
            }
        } else {
            p->charFlags.stateId = PAS__SPIN_NEUTRAL;
        }
    }
}

void Player_800A3C0(Player *p)
{
    u8 *temp_r2_2;

    sub_8012FA0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_8 | MOVESTATE_2)) | MOVESTATE_20000000;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__FALL_GRIP;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = Q(5);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->callback = Player_800A438;
    Player_800A438(p);
}

void Player_800A438(Player *p)
{
    if (p->qSpeedAirY <= -Q(10)) {
        p->charFlags.unk2C_04 = 1;
        p->callback = Player_8006F98;
        p->moveState &= ~0x20;
        p->sprColliding = NULL;
        Player_PlaySong(p, SE_591);
    } else {
        if (p->qSpeedAirY > 0) {
            p->qSpeedAirY -= 24;
        } else if (p->qSpeedAirY > -Q(10)) {
            p->qSpeedAirY -= 80;
        }

        if (!sub_8015064(p)) {
            sub_8016D30(p);

            if ((p->qSpeedAirY > 0) && sub_801480C(p)) {
                p->moveState &= ~MOVESTATE_COLLIDING_ENT;
                p->sprColliding = NULL;
            }
        }
    }
}

void Player_800A4C8(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    sub_8012FA0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_8 | MOVESTATE_JUMPING));
    p->moveState |= MOVESTATE_20000000;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__UNKNOWN_137;
    p->charFlags.animPattern = 0;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = Q(0);
    p->qSpeedAirY = Q(0);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->callback = sub_800A540;
    sub_800A540(p);
}

void sub_800A540(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->qSpeedAirX = Q(3.5);
        p->qSpeedAirY = -Q(6);

        if (MOVESTATE_FACING_LEFT & p->moveState) {
            p->qWorldX += Q(20);
        } else {
            p->qSpeedAirX = -p->qSpeedAirX;
            p->qWorldX -= Q(20);
        }
        p->qWorldY -= Q(20);
        p->moveState = (~(MOVESTATE_20000000 | MOVESTATE_COLLIDING_ENT) & p->moveState);
        p->moveState |= MOVESTATE_IN_AIR;
        p->sprColliding = NULL;
        p->charFlags.animPattern = 1;
        p->callback = Player_800DAF4;
    }
}

void Player_800A5B0(Player *p)
{
    sub_8012FA0(p);
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT | MOVESTATE_8 | MOVESTATE_JUMPING);
    sub_8016F28(p);
    p->charFlags.stateId = PAS__POLE_DANCE;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = Q(0);
    p->qSpeedAirY = Q(1);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    Player_PlaySong(p, SE_290);
    p->callback = sub_800A62C;
    sub_800A62C(p);
}

void sub_800A62C(Player *p)
{
    sub_8016D30(p);

    if (sub_801480C(p)) {
        enum { TMPDIR_LEFT, TMPDIR_RIGHT } dir;

        Player_StopSong(p, SE_290);

        if (DPAD_LEFT & p->keyInput) {
            dir = TMPDIR_LEFT;
        } else {
            dir = TMPDIR_RIGHT;
        }

        p->qSpeedAirX = Q(3);

        if (dir == TMPDIR_LEFT) {
            p->qSpeedAirX = -p->qSpeedAirX;
        }

        p->qWorldX += p->qSpeedAirX * 2;
        p->qSpeedAirY = -Q(1);
        p->moveState |= MOVESTATE_IN_AIR;
        p->callback = Player_800DB30;
    }
}

void Player_800A690(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    Player_8012FE0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT | MOVESTATE_8 | MOVESTATE_JUMPING)) | MOVESTATE_20000000;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__BARREL_HANG;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;

    if (p->qSpeedAirX < 0) {
        p->qSpeedAirX = -Q(1);
    } else {
        p->qSpeedAirX = +Q(1);
    }

    p->qSpeedAirY = Q(0);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    Player_PlaySong(p, SE_607);
    p->callback = Player_800A724;
    Player_800A724(p);
}

void Player_800A724(Player *p)
{
    u8 tempUnk26;

    p->unk26 += 8;
    p->charFlags.animPattern = p->unk26 / 26U;
    tempUnk26 = p->unk26;
    p->unk26 = 0;
    sub_8016D30(p);
    if (sub_801480C(p)) {
        Player_StopSong(p, SE_607);
        p->qSpeedAirX = 0;
        if (tempUnk26 & 0x80) {
            p->qSpeedAirY = +Q(7);
        } else {
            p->qSpeedAirY = -Q(7);
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY -= (p->qSpeedAirY * 2);
        } else {
            p->qWorldY += (p->qSpeedAirY * 2);
        }

        p->moveState = MOVESTATE_IN_AIR | ((~MOVESTATE_20000000) & p->moveState);
        p->callback = Player_800DB30;
        return;
    } else {
        Player_80149E4(p);
        p->unk26 = tempUnk26;
    }
}

void Player_800A7CC(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_8012FE0(p);
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->moveState |= MOVESTATE_20000000;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__BARREL_HANG;
    temp_r2 = p->spriteInfoBody;
    p->spriteInfoBody->s.frameFlags &= ~SPRITE_FLAG_MASK_ANIM_OVER;
    p->unk26 = 0;
    p->qSpeedGround = 0;

    if (p->qSpeedAirX < 0) {
        p->qSpeedAirX = -Q(1);
    } else {
        p->qSpeedAirX = +Q(1);
    }

    p->qSpeedAirY = Q(0);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    Player_PlaySong(p, SE_607);
    p->callback = Player_800A860;
    Player_800A860(p);
}

void Player_800A860(Player *p)
{
    u8 tempUnk26;

    p->unk26 += 8;
    p->charFlags.animPattern = 9 - (p->unk26 / 26U);
    tempUnk26 = p->unk26;
    p->unk26 = 0;
    sub_8016D30(p);
    if (sub_801480C(p)) {
        Player_StopSong(p, SE_607);
        p->qSpeedAirX = 0;
        if (tempUnk26 & 0x80) {
            p->qSpeedAirY = +0x700;
        } else {
            p->qSpeedAirY = -0x700;
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY = p->qWorldY - (p->qSpeedAirY * 2);
        } else {
            p->qWorldY = p->qWorldY + (p->qSpeedAirY * 2);
        }

        p->moveState = MOVESTATE_IN_AIR | (~MOVESTATE_20000000 & p->moveState);
        p->callback = Player_800DB30;
        return;
    } else {
        Player_80149E4(p);
        p->unk26 = tempUnk26;
    }
}

void Player_800A90C(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    u8 tempUnk26 = p->unk26;
    p->unk26 = 0;
    sub_8012FA0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT | MOVESTATE_8 | MOVESTATE_JUMPING)) | MOVESTATE_20000000;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__BARREL_HANG;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->qSpeedGround = 0;

    p->qSpeedAirX = Q(0);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->unk26 = tempUnk26;
    Player_PlaySong(p, SE_610);
    p->callback = Player_800A98C;
    Player_800A98C(p);
}

void Player_800A98C(Player *p)
{
    PlayerSpriteInfo *temp_r2_3;
    PlayerSpriteInfo *temp_r2_4;
    PlayerSpriteInfo *temp_r2_5;
    PlayerSpriteInfo *temp_r2_6;
    PlayerSpriteInfo *var_r2;
    PlayerSpriteInfo **temp_r3;
    PlayerSpriteInfo **temp_r3_2;
    PlayerSpriteInfo **temp_r3_3;
    s16 *temp_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    u32 var_r0;
    u8 tempUnk26;
    s32 var_r1;

    p->unk26 += 8;
    p->idleAndCamCounter += 8;

    p->charFlags.animPattern = (0x80 & p->unk26) ? (((p->unk26 - 128) / 26) + 5) : (((p->unk26 + 000) / 26) + 0);

    tempUnk26 = p->unk26;
    p->unk26 = 0;
    p->qWorldY = p->qUnk74 + COS_24_8(tempUnk26 * 4) * 24;

    if (p->idleAndCamCounter > 0x180) {
        p->qSpeedAirX = 0;

        if (tempUnk26 & 0x80) {
            p->qSpeedAirY -= Q(8);
        } else {
            p->qSpeedAirY += Q(3);
        }

        p->qWorldY += p->qSpeedAirY * 2;
        p->spriteInfoBody->s.frameFlags &= 0xFFFFCFFF;
        p->spriteInfoBody->s.frameFlags |= 0x1000;
        p->moveState |= MOVESTATE_IN_AIR;
        p->callback = Player_800DB30;
        Player_StopSong(p, SE_610);
        return;
    }
    if (0x80 & tempUnk26) {
        p->spriteInfoBody->s.frameFlags &= 0xFFFFCFFF;
        p->spriteInfoBody->s.frameFlags |= 0x2000;
    } else {
        p->spriteInfoBody->s.frameFlags &= 0xFFFFCFFF;
        p->spriteInfoBody->s.frameFlags |= 0x1000;
    }
    Player_80149E4(p);
    p->unk26 = tempUnk26;
}

void Player_800AAC0(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    sub_8012FC0(p);
    p->moveState = (p->moveState & 0xFDFFFFD7) | 0x20000006;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->idleAndCamCounter = 0x3C;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->moveState |= 0x20000000;
    p->callback = Player_800AB48;
    Player_800AB48(p);
}

void Player_800AB48(Player *p)
{
    s32 temp_r1;
    s32 temp_r2;

    temp_r1 = p->qUnk70;
    temp_r2 = p->qUnk74 - Q(24);

    if (p->qWorldX > temp_r1) {
        p->qWorldX -= Q(1);
    }

    if (p->qWorldX < temp_r1) {
        p->qWorldX += Q(1);
    }

    if (p->qWorldY > temp_r2) {
        p->qWorldY -= Q(1);
    }

    if (p->qWorldY < temp_r2) {
        p->qWorldY += Q(1);
    }

    p->charFlags.unk2C_40 = 1;
    if (--p->idleAndCamCounter == 0) {
        p->qSpeedAirX = +Q(0);
        p->qSpeedAirY = -Q(11);
        p->moveState &= ~MOVESTATE_20000000;
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
        p->callback = Player_800E67C;
    }
}

void Player_UseSpecialSpringWithKey(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;
    u8 *temp_r2_2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IGNORE_INPUT;
    p->moveState |= 0x204;
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = -Q(5);
    sub_8016F28(p);
    p->charFlags.stateId = PAS__JUMP;
    p->charFlags.animPattern = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->idleAndCamCounter = 0;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    gCamera.minX = gCamera.x;
    gCamera.maxX = gCamera.x + DISPLAY_WIDTH;
    gCamera.minY = gCamera.y;
    gCamera.maxY = gCamera.y + DISPLAY_HEIGHT;
    p->callback = sub_800ACAC;
    sub_800ACAC(p);
}

void sub_800ACAC(Player *p)
{
    sub_8016D30(p);

    // TODO: Macro!
    if (((gCamera.x - 32) > I(p->qWorldX)) || ((gCamera.x + (DISPLAY_WIDTH + 32)) < I(p->qWorldX)) || (((gCamera.y - 32) > I(p->qWorldY)))
        || (((gCamera.y + (DISPLAY_HEIGHT + 32)) < I(p->qWorldY)))) {
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        p->qSpeedGround = 0;
        p->idleAndCamCounter++;
    }

    if (p->idleAndCamCounter > 89) {
        sub_80533F4(p->charFlags.character);
        p->callback = Player_800EB4C;
    }
}

// Used by Special Spring, Act Ring and Final Zone Ring.
void Player_800AD24(Player *p)
{
    s16 *temp_r0_2;
    u8 *temp_r0;
    u8 *temp_r2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IGNORE_INPUT;
    p->moveState |= MOVESTATE_4000000;
    p->moveState |= MOVESTATE_200 | MOVESTATE_IN_AIR;
    sub_8016F28(p);
    Player_BoostModeDisengage(p);
    gStageData.unk4 = 8;
    p->charFlags.stateId = PAS__SPIN_DASH;
    p->idleAndCamCounter = 90;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    if (gStageData.playerIndex != 0) {
        p->idleAndCamCounter += 30;
    }
    sub_80173F0(p);
    gCamera.minX = gCamera.x;
    gCamera.maxX = gCamera.x + DISPLAY_WIDTH;
    gCamera.minY = gCamera.y;
    gCamera.maxY = gCamera.y + DISPLAY_HEIGHT;
    Player_Flyer_SoundStop(p);
    p->callback = Player_800EAAC;
    Player_800EAAC(p);
}

void Player_800AE14(Player *p)
{
    u8 *temp_r0;
    u8 *temp_r2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IGNORE_INPUT;
    p->moveState |= MOVESTATE_4000000;
    p->moveState |= MOVESTATE_200 | MOVESTATE_IN_AIR;
    gStageData.unk4 = 8;
    sub_8016F28(p);
    Player_BoostModeDisengage(p);
    gCamera.minX = gCamera.x;
    gCamera.maxX = gCamera.x + DISPLAY_WIDTH;
    gCamera.minY = gCamera.y;
    gCamera.maxY = gCamera.y + DISPLAY_HEIGHT;
    p->charFlags.stateId = PAS__SPIN_DASH;
    p->idleAndCamCounter = 90;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    sub_80173F0(p);
    Player_Flyer_SoundStop(p);
    p->callback = sub_800EAEC;
    sub_800EAEC(p);
}

void Player_800AEF4(Player *p)
{
    u8 *temp_r0;
    u8 *temp_r2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8016F28(p);
    p->moveState |= MOVESTATE_IGNORE_INPUT;
    p->moveState |= MOVESTATE_200 | MOVESTATE_IN_AIR;
    p->idleAndCamCounter = 90;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    p->callback = sub_800EB14;
    sub_800EB14(p);
}

void Player_800AF98(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    sub_8012FC0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT)) | 0x20000006;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->idleAndCamCounter = 0x3C;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
}

void Player_800B004(Player *p)
{
    u8 *temp_r5;

    if (p->moveState & MOVESTATE_IN_AIR) {
        p->qWorldX += p->qSpeedAirX;
        p->qWorldY += p->qSpeedAirY;
        sub_800F0BC(p);
        Player_80149E4(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            p->charFlags.stateId = PAS__SPIN_NEUTRAL;
            p->callback = Player_800B004;
        }
    } else {
        p->qSpeedGround = Q(12);
        p->qSpeedAirX = Q_MUL(p->qSpeedGround, COS_24_8(p->unk26 * 4));
        p->qSpeedAirY = Q(0);
        p->qSpeedAirY = Q_MUL(p->qSpeedGround, SIN_24_8(p->unk26 * 4));
        sub_800B0B0(p);
        p->qWorldX += p->qSpeedAirX;
        p->qWorldY += p->qSpeedAirY;
        sub_8012EA8(p);
    }
}

void sub_800B0B0(Player *p)
{
    s32 temp_r1;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r1;
    u8 temp_r5;

    var_r1 = 0x40;
    if ((s32)p->qSpeedGround >= 0) {
        var_r1 = 0xC0;
    }
    temp_r5 = p->unk26 + var_r1;
    temp_r2 = Q(sub_8011BFC(temp_r5, p));
    if (temp_r2 <= 0) {
        temp_r1 = (s32)((temp_r5 + 0x20) & 0xC0) >> 6;
        switch (temp_r1) {
            case 0:
                p->qWorldY += temp_r2;
                p->qSpeedAirY = (s16)temp_r1;
                return;
            case 1:
                var_r0 = p->qWorldX - temp_r2;
                p->qWorldX = var_r0;
                p->qSpeedAirX = 0;
                break;
            case 2:
                p->qWorldY -= temp_r2;
                p->qSpeedAirY = 0;
                return;
            case 3:
                var_r0 = p->qWorldX + temp_r2;
                p->qWorldX = var_r0;
                p->qSpeedAirX = 0;
                break;
        }
    }
}

void Player_800B128(Player *p)
{
    s32 qSomeX;
    s32 qSomeY;

    qSomeX = p->qUnk70;
    qSomeY = p->qUnk74;
    if (p->qWorldX > qSomeX) {
        p->qWorldX -= Q(5);
        if (p->qWorldX < qSomeX) {
            p->qWorldX = qSomeX;
            goto block_3;
        }
    } else {
    block_3:
        if (p->qWorldX < qSomeX) {
            p->qWorldX += Q(5);
            if (p->qWorldX > qSomeX) {
                p->qWorldX = qSomeX;
            }
        }
    }

    if (p->qWorldY > qSomeY) {
        p->qWorldY -= Q(5);

        if (p->qWorldY < qSomeY) {
            p->qWorldY = qSomeY;
            goto block_9;
        }
    } else {
    block_9:
        if (p->qWorldY < qSomeY) {
            p->qWorldY += Q(5);
            if (p->qWorldY > qSomeY) {
                p->qWorldY = qSomeY;
            }
        }
    }

    if (--p->idleAndCamCounter == 0) {
        sub_8003DF0(SE_594);
        p->idleAndCamCounter = 0xA;
        p->qWorldX = qSomeX;
        p->qWorldY = qSomeY;
        p->callback = Player_800E564;
        Player_800E564(p);
    }
}

void Player_800B1B8(Player *p)
{
    p->moveState &= 0xFDFFFFF9;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__IDLE_3;
    gPlayers[p->charFlags.partnerIndex].moveState &= ~MOVESTATE_2000000;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->callback = Player_800B240;
    Player_800B240(p);
}

void Player_800B240(Player *p)
{
    u16 temp_r1;
    u16 temp_r1_2;
    u8 var_r5;

    var_r5 = p->unk26;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r5 = (u8)((u32)(((0 - var_r5) << 0x18) + 0x80000000) >> 0x18);
    }
    if ((sub_801480C(p) << 0x10) != 0) {
        p->qWorldX = p->qUnk70 + (SIN_24_8(var_r5 * 4) << 6);
        p->qWorldY = p->qUnk74 - (COS_24_8(var_r5 * 4) << 6);
        p->qSpeedGround = 0;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        p->moveState |= MOVESTATE_IN_AIR;
        return;
    }

    if (DPAD_LEFT & p->keyInput) {
        p->charFlags.stateId = PAS__RUN;
        p->qSpeedGround = -Q(3);
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        } else {
            p->moveState |= MOVESTATE_FACING_LEFT;
        }
    } else if (DPAD_RIGHT & p->keyInput) {
        var_r5 += 4;
        p->charFlags.stateId = PAS__RUN;
        p->qSpeedGround = +Q(6);
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
    } else {
        var_r5 += 2;
        p->qSpeedGround = Q(0);
        p->charFlags.stateId = PAS__IDLE_3;
    }
    p->qWorldX = p->qUnk70 + (0x34 * SIN_24_8(var_r5 * 4));
    p->qWorldY = p->qUnk74 - (0x34 * COS_24_8(var_r5 * 4));
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r5 = (u8)((u32)(((0 - var_r5) << 0x18) + 0x80000000) >> 0x18);
    }
    p->unk26 = var_r5 & 0xFE;
}

void Player_800B374(Player *p)
{
    p->moveState &= 0xFDFFFFF9;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__IDLE_3;
    gPlayers[p->charFlags.partnerIndex].moveState &= ~MOVESTATE_2000000;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->callback = Player_800B3FC;
    Player_800B3FC(p);
}

void Player_800B3FC(Player *p)
{
    u16 temp_r1;
    u16 temp_r1_2;
    u8 var_r5;

    var_r5 = p->unk26;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r5 = (u8)((u32)(((0 - var_r5) << 0x18) + 0x80000000) >> 0x18);
    }
    if ((sub_801480C(p) << 0x10) != 0) {
        p->qWorldX = p->qUnk70 + (SIN_24_8(var_r5 * 4) << 6);
        p->qWorldY = p->qUnk74 - (COS_24_8(var_r5 * 4) << 6);
        p->qSpeedGround = 0;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        p->moveState |= MOVESTATE_IN_AIR;
        return;
    }

    if (DPAD_LEFT & p->keyInput) {
        var_r5 -= 4;
        p->charFlags.stateId = PAS__RUN;
        p->qSpeedGround = -Q(6);
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        } else {
            p->moveState |= MOVESTATE_FACING_LEFT;
        }
    } else if (DPAD_RIGHT & p->keyInput) {
        p->charFlags.stateId = PAS__RUN;
        p->qSpeedGround = +Q(3);
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
    } else {
        var_r5 -= 2;
        p->qSpeedGround = Q(0);
        p->charFlags.stateId = PAS__IDLE_3;
    }
    p->qWorldX = p->qUnk70 + (0x34 * SIN_24_8(var_r5 * 4));
    p->qWorldY = p->qUnk74 - (0x34 * COS_24_8(var_r5 * 4));
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r5 = (u8)((u32)(((0 - var_r5) << 0x18) + 0x80000000) >> 0x18);
    }
    p->unk26 = var_r5 & 0xFE;
}

void sub_800B530(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    sub_8012FC0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT)) | 0x20000006;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->idleAndCamCounter = TIME(0, 5);
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
}

void Player_800B5A4(Player *p)
{
    sub_800F170(p);

    if (p->idleAndCamCounter & MOVESTATE_COLLIDING_ENT) {
        p->qSpeedAirY = -Q(8);
    } else {
        p->qSpeedAirY = +Q(8);
    }

    p->charFlags.unk2C_40 = 1;
    if ((p->idleAndCamCounter == 0) || (p->keyInput2 & gStageData.buttonConfig.jump)) {
        Player_PlaySong(p, SE_608);

        p->qWorldX = p->qUnk70;
        p->qWorldY = p->qUnk74;

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            s32 qSpeedAirY = p->qSpeedAirY;
            p->qSpeedAirY = -qSpeedAirY;
        }
        p->callback = Player_800DDD0;
        Player_800DDD0(p);
    }
}

void Player_800B628(Player *p)
{
    s32 qUnk70 = p->qUnk70;
    s32 qUnk74 = p->qUnk74;

    sub_8016F28(p);

    if (p->qWorldX > qUnk70) {
        p->qWorldX -= Q(2);
    }
    if (p->qWorldX < qUnk70) {
        p->qWorldX += Q(2);
    }
    if (p->qWorldY > qUnk74) {
        p->qWorldY -= Q(2);
    }
    if (p->qWorldY < qUnk74) {
        p->qWorldY += Q(2);
    }

    if (--p->idleAndCamCounter == 0) {
        Player_PlaySong(p, SE_608);

        p->qWorldX = p->qUnk70 + p->qSpeedAirX;
        p->qWorldY = p->qUnk74 + p->qSpeedAirY;

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            s32 qSpeedAirY = p->qSpeedAirY;
            p->qSpeedAirY = -qSpeedAirY;
        }
        p->callback = Player_800DDD0;
        Player_800DDD0(p);
    }
}

void Player_800B6C4(Player *p)
{
    s32 qUnk70 = p->qUnk70;
    s32 qUnk74 = p->qUnk74;

    sub_8016F28(p);

    if (p->qWorldX > qUnk70) {
        p->qWorldX -= Q(2);
    }

    if (p->qWorldX < qUnk70) {
        p->qWorldX += Q(2);
    }

    if (p->qWorldY > qUnk74) {
        p->qWorldY -= Q(2);
    }

    if (p->qWorldY < qUnk74) {
        p->qWorldY += Q(2);
    }

    p->idleAndCamCounter--;
    p->charFlags.unk2C_40 = 1;

    if (p->idleAndCamCounter == 0) {
        p->idleAndCamCounter = 30;
        p->qWorldX = p->qUnk70;
        p->qWorldY = p->qUnk74;
        p->callback = Player_800B748;
        Player_800B748(p);
    }
}

void Player_800B748(Player *p)
{
    p->charFlags.unk2C_40 = 1;

    if (--p->idleAndCamCounter == 0) {
        Player_PlaySong(p, SE_608);

        if (p->qSpeedAirX > Q(0)) {
            p->qWorldX += Q(28);
        } else if (p->qSpeedAirX < Q(0)) {
            p->qWorldX -= Q(28);
        } else {
            if (p->qSpeedAirY > Q(0)) {
                p->qWorldY += Q(32);
            } else if (p->qSpeedAirY < Q(0)) {
                p->qWorldY -= Q(32);
            }
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            s32 qSpeedAirY = p->qSpeedAirY;
            p->qSpeedAirY = -qSpeedAirY;
        }
        if (p->qSpeedAirX == Q(0)) {
            p->charFlags.stateId = PAS__SPIN_JUMP_A;
        } else {
            p->charFlags.stateId = PAS__SPIN_JUMP_B;
        }

        p->callback = Player_800DAF4;
        p->moveState = (p->moveState & ~(MOVESTATE_40 | MOVESTATE_2000000 | MOVESTATE_20000000)) | MOVESTATE_IN_AIR;
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(p);
            return;
        }
        p->callback = sub_800DF10;
        sub_800DF10(p);
    }
}

void Player_AtopUfoPlatformUpdate(Player *p)
{
    sub_8005800(p);
    sub_8016E00(p);
    p->callback = Player_AtopUfoPlatformUpdate;

    if (sub_801480C(p)) {
        p->moveState &= ~MOVESTATE_COLLIDING_ENT;
        p->qWorldY -= Q(8);
        Player_StopSong(p, SE_UFO_PLATFORM);
        return;
    }

    if (DPAD_SIDEWAYS & p->keyInput) {
        if (DPAD_LEFT & p->keyInput) {
            if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
                p->moveState |= MOVESTATE_FACING_LEFT;
                return;
            }
        }
        if (DPAD_RIGHT & p->keyInput) {
            if (MOVESTATE_FACING_LEFT & p->moveState) {
                p->moveState &= ~MOVESTATE_FACING_LEFT;
            }
        }
    }
}

void Player_IceLauncherLaunch(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r2_2;

    sub_8012FC0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT)) | 0x20000006;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->idleAndCamCounter = 30;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->callback = Player_800B920;
}

// TODO: Fake-match
void Player_800B920(Player *p)
{
    s16 temp_r0_5;
    s16 temp_r2;
    s16 temp_r5;
    s16 var_r0;
    s16 *temp_r1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
#ifndef NON_MATCHING
    register s32 temp_r3 asm("r3");
#else
    s32 temp_r3;
#endif
    s32 temp_r6;

    temp_r3 = p->qUnk70 & 0xFFFFFF00;
    temp_r6 = p->qUnk74;

    if (p->qWorldX > temp_r3) {
        p->qWorldX -= Q(2);
    }

    if (p->qWorldX < temp_r3) {
        p->qWorldX += Q(2);
    }

    if (p->qWorldY > temp_r6) {
        p->qWorldY -= Q(2);
    }

    if (p->qWorldY < temp_r6) {
        p->qWorldY += Q(2);
    }
    if (--p->idleAndCamCounter == 0) {
        temp_r2 = (p->qUnk70 & 3);
        p->qWorldX = temp_r3;
        p->qWorldY = temp_r6;
        p->qSpeedGround = 0;

        if ((p->qUnk70 & 3) == 0) {
            p->qSpeedAirX = 0;
            p->qSpeedAirY = -Q(12);
        } else {
            p->qSpeedAirX = Q(8);
            if ((p->qUnk70 & 3) == 2) {
                p->qSpeedAirX = -p->qSpeedAirX;
            }
            p->qSpeedAirY = -Q(11);
        }

        p->idleAndCamCounter = 30;
        p->charFlags.stateId = PAS__FROZEN;
        sub_8003DF0(SE_604);
        p->callback = Player_800DEC4;
        Player_800DEC4(p);
    }
}

void Player_CollideGroundAfterIceLauncher(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            p->qSpeedAirX >>= 1;
            p->qSpeedAirY = -Q(3);
            p->callback = Player_800DB30;
            CreateIceShiver(I(p->qWorldX) - 8, I(p->qWorldY) + 0, 0x200, 0x2C4U, 0x1E);
            CreateIceShiver(I(p->qWorldX) + 0, I(p->qWorldY) + 0, 0x200, 0x314U, 0x1E);
            CreateIceShiver(I(p->qWorldX) + 8, I(p->qWorldY) + 0, 0x200, 0x33CU, 0x1E);
        }
    }
}

void Player_800BA78(Player *p)
{
    u8 *temp_r0;
    u8 *temp_r2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_20000000;
    p->moveState &= ~MOVESTATE_COLLIDING_ENT;
    p->sprColliding = NULL;
    p->charFlags.stateId = PAS__HANGING_2;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->callback = Player_800E5CC;
    Player_800E5CC(p);
}

void Player_800BB34(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r0;
    s16 var_r0;

    sub_8016F28(p);
    if (p->qSpeedAirX < 0) {
        p->qSpeedAirX = +0x200;
    } else if (p->qSpeedAirX > 0) {
        p->qSpeedAirX = -0x200;
    }
    p->moveState = (p->moveState & 0xDDFFFFDF) | 6;
    Player_8012FF0(p);
    p->charFlags.stateId = PAS__SPIN_JUMP_A;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->callback = Player_800E6CC;
    Player_800E6CC(p);
}

void Player_Shared_BreatheInit(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;
    u8 *temp_r2_2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    Player_BoostModeDisengage(p);
    sub_8016F28(p);
    sub_8012FA0(p);
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->charFlags.stateId = PAS__BREATHE;
    p->callback = sub_800EC20;
    sub_800EC20(p);
}

void Player_800BC38(Player *p)
{
    p->moveState = (p->moveState & ~(MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_2000000 | MOVESTATE_8 | MOVESTATE_2)) | 4;
    p->charFlags.unk2C_04 = 1;
    p->charFlags.animPattern = 0;
    p->charFlags.unk2D_0 = 0;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        s32 qSpeedAirY = p->qSpeedAirY;
        p->qSpeedAirY = -qSpeedAirY;
    }

    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
        return;
    }
    p->charFlags.stateId = PAS__JUMP;
    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_800BCE0(Player *p)
{
    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState &= ~6;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__HIT_2;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    Player_BoostModeDisengage(p);
    sub_8016F28(p);
    sub_8017914(p);
    p->callback = Player_800BD88;
    Player_800BD88(p);
}

void Player_800BD88(Player *p)
{
    s32 qAccel = (SIN_24_8(p->unk26 * 4) * 15) >> 6;

    if (p->qSpeedGround == 0) {
        p->qSpeedGround += qAccel;
    } else if (p->qSpeedGround > 0) {
        if (qAccel <= 0) {
            p->qSpeedGround >>= 1;
        }
    } else if (qAccel >= 0) {
        p->qSpeedGround >>= 1;
    }
    p->qSpeedGround += qAccel;

    if (ABS(p->qSpeedGround) < Q(1)) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->qSpeedGround = -Q(1);
        } else {
            p->qSpeedGround = +Q(1);
        }
    }
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        if (sub_801480C(p)) {
            p->moveState |= MOVESTATE_IN_AIR;
            return;
        }
        sub_8012EB8(p);
        sub_8016E00(p);

        if ((p->charFlags.unk2C_02 == 0) || (p->moveState & MOVESTATE_IN_AIR)) {
            sub_800EC68(p);
        }
        p->charFlags.unk2C_02 = 0;
    }
}

void Player_800BE60(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r0;
    u8 *temp_r2_2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_10000000;
    p->charFlags.stateId = PAS__HANDLE_HANGING;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    temp_r2 = p->spriteInfoBody;
    p->callback = Player_800EB58;
}

void Player_800BEE8(Player *p)
{
    u8 *temp_r1;
    void *temp_r2;

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->charFlags.stateId = PAS__HANDLE_HANGING;
    p->charFlags.unk2C_04 = 1;
    sub_8016F28(p);
    p->moveState |= MOVESTATE_20000000;
    sub_8012FA0(p);
    p->callback = Player_nullsub_800EAA8;
    Player_nullsub_800EAA8(p);
}

void sub_800BF78(Player *p)
{
    Player *partner;
    u32 charPartner;

    partner = &gPlayers[p->charFlags.partnerIndex];
    charPartner = partner->charFlags.character;
    partner->layer = p->layer;
    partner->moveState = (partner->moveState & ~MOVESTATE_GRAVITY_SWITCHED) | (p->moveState & MOVESTATE_GRAVITY_SWITCHED);
    if (p->moveState & MOVESTATE_IN_AIR) {
#ifndef NON_MATCHING
        register s32 var_r0 asm("r0") = charPartner;
#else
        s32 var_r0 = charPartner;
#endif
        switch (var_r0) {
            case SONIC:
                sub_800C064(p);
                break;
            case CREAM:
                sub_800C104(p);
                break;
            case TAILS:
                sub_800C1FC(p);
                break;
            case KNUCKLES:
                sub_800C338(p);
                break;
            case AMY:
                sub_800F004(p);
                break;
        }
    } else {
#ifndef NON_MATCHING
        register s32 charPartner_r0 asm("r0") = charPartner;
#else
        s32 charPartner_r0 = charPartner;
#endif
        switch (charPartner_r0) {
            case SONIC:
                sub_800C064(p);
                break;
            case CREAM:
                sub_800C104(p);
                break;
            case TAILS:
                sub_800EF50(p);
                break;
            case KNUCKLES:
                sub_800EFB0(p);
                break;
            case AMY:
                sub_800F004(p);
                break;
            default:
                break;
        }
    }
}

void sub_800C064(Player *p)
{
    Player *partner = &gPlayers[p->charFlags.partnerIndex];
    s16 qSpeedX = +Q(12);

    p->unk99 = 0;
    Player_BoostModeEngage(p);

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        // TODO: Macro?
        partner->moveState |= MOVESTATE_FACING_LEFT;
        qSpeedX = -qSpeedX;
    } else {
        partner->moveState &= ~MOVESTATE_FACING_LEFT;
    }
    if (p->moveState & MOVESTATE_IN_AIR) {
        p->unk26 = 0;
        partner->unk26 = 0;
    }
    partner->moveState |= p->moveState & MOVESTATE_IN_AIR;
    partner->qWorldX = p->qWorldX;
    partner->qWorldY = p->qWorldY;
    sub_800E724(partner);
    p->qSpeedAirX = qSpeedX;
    p->qSpeedAirY = 0;
    p->qSpeedGround = qSpeedX;
    sub_80056CC(p);

    Player_PlaySong(p, SE_SPEED_BOOSTER);
}

void sub_800C104(Player *p)
{
    Player *partner = &gPlayers[p->charFlags.partnerIndex];
    s32 r5 = GetBit(p->moveState, 2);

    SongStopCheck_inline(p, SE_281);
    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;

    if (r5) {
        p->unk26 = 0;
        partner->unk26 = 0;
        if (p->actions & PDA_SPIN_JUMP) {
            sub_800C5D0(p);
        } else {
            sub_800C714(p);
        }
        if (partner->actions & PDA_SPIN_JUMP) {
            sub_800C5D0(partner);
        } else {
            sub_800C714(partner);
        }
        Player_PlaySong(p, SE_JUMP);
    } else {
        sub_800E218(p);
        sub_800E218(partner);
    }
    p->unk54 = 600;
    partner->unk54 = 600;
    sub_801EBC0(0xC, p);
}

void sub_800C1FC(Player *p)
{
    Player *partner;
    s32 temp_r6;
    s32 var_r1;
    u32 temp_r1;
    u32 var_r1_2;

    partner = GET_SP_PLAYER_V1(PLAYER_2);
    temp_r6 = p->qWorldY;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        p->qWorldY += -Q(32);
    } else {
        p->qWorldY += +Q(32);
    };
    p->unk26 = 0;
    partner->unk26 = 0;
    if (sub_8012E18(1, p, 0, 0) < 0) {
        p->qWorldY = temp_r6;
        sub_8016F28(p);
        Player_8012FE0(p);
        p->charFlags.stateId = PAS__FALL;
        if ((s32)p->qSpeedAirY < 0) {
            p->qSpeedAirY = 0;
        }

        p->moveState = (p->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | MOVESTATE_IN_AIR;
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(p);
        } else {
            p->callback = sub_800DF10;
            sub_800DF10(p);
        }
        partner->qWorldX = p->qWorldX;
        partner->qWorldY = p->qWorldY;
        sub_8016F28(partner);
        Player_8012FE0(partner);
        partner->charFlags.stateId = PAS__FALL;
        if ((s32)partner->qSpeedAirY < 0) {
            partner->qSpeedAirY = 0;
        }
        partner->moveState = (partner->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | MOVESTATE_IN_AIR;
        if (partner->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(partner);
        } else {
            partner->callback = sub_800DF10;
            sub_800DF10(partner);
        }
    } else {
        p->qWorldY = temp_r6;
        partner->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_IN_AIR;
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            partner->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            partner->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        partner->qWorldX = p->qWorldX;
        partner->qWorldY = p->qWorldY;
        sub_801BE40(partner);
        Player_800E7BC(p);
    }
}

void sub_800C338(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    p->unk26 = 0;
    partner->unk26 = 0;
    sub_800CF08(p);
    partner->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        partner->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        partner->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    partner->qWorldX = p->qWorldX;
    partner->qWorldY = p->qWorldY;
    partner->qSpeedAirY = -Q(2);
    partner->charFlags.stateId = PAS__KNUCKLES__GLIDE;
    sub_801D8A8(partner);
}

void Player_InitTrick(Player *p)
{
    u16 trickVoices[NUM_CHARACTERS] = { VOICE__SONIC__YEAH, VOICE__CREAM__YEAH, VOICE__TAILS__YEAH, 0, VOICE__AMY__HEY };

    if ((p->charFlags.character != KNUCKLES) && (p->moveState & MOVESTATE_IN_AIR) && (p->actions & PDA_800000)) {
        s32 character = p->charFlags.character;
        Player_PlaySong(p, trickVoices[character]);

        if (DPAD_UP & p->keyInput) {
            switch (character) {
                case CREAM:
                    Player_Flyer_InitTrick_Up(p);
                    break;
                case TAILS:
                    Player_Flyer_InitTrick_Up(p);
                    break;
                case SONIC:
                    Player_Speed_InitTrick_Up(p);
                    break;
                case AMY:
                    Player_Speed_InitTrick_Up(p);
                    break;
            }
        } else if (DPAD_DOWN & p->keyInput) {
            switch (character) {
                case SONIC:
                    Player_Sonic_InitTrick_Down(p);
                    break;
                case CREAM:
                    Player_Flyer_InitTrick_Down(p);
                    break;
                case TAILS:
                    Player_Flyer_InitTrick_Down(p);
                    break;
                case AMY:
                    Player_Amy_InitTrick_Down(p);
                    break;
            }
        } else {
            // No Back-Flip in SA3, so no DPAD_SIDEWAYS check for Humming Top etc.
            switch (character) {
                case SONIC:
                    Player_Speed_InitTrick_Side(p);
                    break;
                case CREAM:
                    Player_Flyer_InitTrick_Side(p);
                    break;
                case TAILS:
                    Player_Flyer_InitTrick_Side(p);
                    break;
                case AMY:
                    Player_Speed_InitTrick_Side(p);
                    break;
            }
        }
    }
}

void Player_800C494(Player *p)
{
    if (!sub_8014BC4(p) && !sub_8014A60(p) && !sub_8016EDC(p) && !sub_8015568(p)) {
        sub_8015228(p);
        sub_8005800(p);

        if (!sub_801480C(p)) {
            sub_8015144(p);

            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8012EB8(p);
                sub_8016E00(p);
                if (p->qSpeedGround != 0) {
                    p->callback = sub_800E27C;
                    return;
                }

                if (--p->idleAndCamCounter == 0) {
                    p->moveState &= 0xDDFFFFFF;
                    Player_8005380(p);
                }
            }
        }
    }
}

void sub_800C540(Player *p)
{
    if (!sub_8014BC4(p) && !sub_8014A60(p) && !sub_8015568(p)) {
        sub_8015228(p);
        sub_8005800(p);

        if (!sub_801480C(p)) {
            sub_8015144(p);

            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8012EB8(p);
                sub_8016E00(p);

                if (--p->idleAndCamCounter == 0) {
                    p->moveState &= 0xDDFFFFFF;
                    Player_8005528(p);
                }
            }
        }
    }
}

void sub_800C5D0(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 var_r0;
    s32 qSpeed;

    p->moveState = (p->moveState | MOVESTATE_JUMPING) & ~MOVESTATE_20000000;
    Player_8012FF0(p);

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    if (p->moveState & MOVESTATE_80) {
        qSpeed = 0x2A0;
    } else {
        qSpeed = 0x4E0;
    }
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    p->unk26 = 0;
    p->qSpeedAirX += Q_MUL(qSpeed, COS_24_8(0x300));
    p->qSpeedAirY += Q_MUL(qSpeed, SIN_24_8(0x300));
    p->idleAndCamCounter = 30;
    p->callback = sub_800C684;
    sub_800C684(p);
}

void sub_800C684(Player *p)
{
    s16 temp_r0;
    s16 *temp_r1;
    u32 temp_r0_2;

    if (!sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);

            if (--p->idleAndCamCounter == 0) {
                p->moveState &= 0xDDFFFFFF;
                p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40);
                p->moveState |= MOVESTATE_IN_AIR;

                if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                    sub_800E150(p);
                } else {
                    p->callback = sub_800DF10;
                    sub_800DF10(p);
                }
            }
        }
    }
}

void sub_800C714(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s32 var_r3;
    u8 temp_r1;

    p->moveState &= ~0x20;
    p->moveState &= ~MOVESTATE_20000000;
    p->moveState |= MOVESTATE_IN_AIR;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__JUMP;
    if (p->moveState & MOVESTATE_80) {
        var_r3 = 0x2A0;
    } else {
        var_r3 = 0x4E0;
    }
    temp_r1 = p->unk26 - 0x40;
    p->qSpeedAirX += Q_MUL(var_r3, COS_24_8(temp_r1 * 4));
    p->qSpeedAirY += Q_MUL(var_r3, SIN_24_8(temp_r1 * 4));
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->idleAndCamCounter = 30;
    p->callback = sub_800C7B8;
    sub_800C7B8(p);
}

void sub_800C7B8(Player *p)
{
    if (!sub_8014BC4(p)) {
        if ((p->charFlags.animPattern == 0) && (p->qSpeedAirY >= 0)) {
            p->charFlags.animPattern = 1;
        } else if (p->charFlags.animPattern == 1) {
            if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                p->charFlags.animPattern = 2;
            }
        }

        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);

            if (--p->idleAndCamCounter == 0) {
                p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000);
                p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40);
                p->moveState |= MOVESTATE_IN_AIR;

                if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                    sub_800E150(p);
                } else {
                    p->callback = sub_800DF10;
                    sub_800DF10(p);
                }
            }
        }
    }
}

void sub_800C87C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);

    if (p->qSpeedGround == 0) {
        p->charFlags.stateId = PAS__COMMAND_CHEESE;
    } else {
        p->charFlags.stateId = PAS__COMMAND_CHEESE_AIR;
    }

    p->callback = sub_801AA78;
    sub_801AA78(p);
}

void sub_800C910(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    u8 *temp_r1;

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);

    p->moveState |= MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__COMMAND_CHEESE_AIR_2;
    p->callback = Player_800DAF4;
    p->moveState &= 0xddffffbf;
    p->moveState |= MOVESTATE_IN_AIR;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        sub_800E150(p);
    } else {
        p->callback = sub_800DF10;
        sub_800DF10(p);
    }
}

void sub_800C9C4(Player *p)
{
    Player *partner;
    s32 var_r1_2;
    u16 temp_r1_2;
    u32 temp_r0;
    u32 temp_r1;
    void (*callback)(Player *);

    partner = GET_SP_PLAYER_V1(PLAYER_2);
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        p->qWorldY += -Q(32);
    } else {
        p->qWorldY += +Q(32);
    }

    if (partner->moveState & 1) {
        p->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        p->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    temp_r1 = p->moveState & 0xFFFEFFFF;
    p->moveState = temp_r1;
    p->moveState = temp_r1 | (partner->moveState & MOVESTATE_GRAVITY_SWITCHED);
    if (sub_8015064(p)) {
        return;
    }
    sub_8011D08(p);
    sub_8011E70(p);
    sub_8011FB8(p);
    sub_8012118(p);
    if ((p->charFlags.stateId != PAS__HANGING) || (callback = p->callback, (callback != sub_800C9C4))
        || (sub_8017004(p), (p->charFlags.stateId != PAS__HANGING)) || (p->callback != callback)) {
        do {
            partner->moveState &= ~MOVESTATE_2000000;
        } while (0);
        p->callback(p);
        return;
    }
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        p->qWorldY += +Q(32);
    } else {
        p->qWorldY += -Q(32);
    }

    if ((GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) || (p->charFlags.someIndex == 2) || (partner->charFlags.someIndex == 2)) {
        if (partner->charFlags.stateId == PAS__TAILS__FLY || partner->charFlags.stateId == PAS__TAILS__FLY_TURN
            || partner->charFlags.stateId == PAS__TAILS__FLY_EXHAUSTED) {
            return;
        } else {
            goto block_25;
        }
    }
    {
        if ((partner->charFlags.anim != 0x151) && (partner->charFlags.anim != 0x15F) && (partner->charFlags.anim != 0x19D)
            && (partner->charFlags.anim != 0x160)) {
        block_25:
            p->qSpeedAirX = 0;
            partner->moveState &= ~MOVESTATE_2000000;
            Player_8012FE0(p);
            p->charFlags.stateId = PAS__FALL;
            temp_r0 = (p->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | 4;
            p->moveState = temp_r0;
            if (temp_r0 & MOVESTATE_TAG_ACTION_CHARGED) {
                sub_800E150(p);
                return;
            }
            p->callback = sub_800DF10;
            sub_800DF10(p);
        }
    }
}

void sub_800CB5C(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;
    p->charFlags.stateId = PAS__PIGGY_BACK;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    p->qSpeedGround = 0;

    p->callback = sub_800CBE8;
    sub_800CBE8(p);
}

void sub_800CBE8(Player *p)
{
    COPY_PARTNER_MOVESTATES(p, MOVESTATE_GRAVITY_SWITCHED);

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, X_FLIP)) {
            p->qSpeedAirX = +Q(2);
            p->qWorldX += +Q(5);
            p->qSpeedAirY = -Q(11);
        } else {
            p->qSpeedAirX = -Q(2);
            p->qWorldX += -Q(5);
            p->qSpeedAirY = -Q(11);
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += +Q(5);
        } else {
            p->qWorldY += -Q(5);
        }

        p->moveState |= MOVESTATE_IN_AIR;
        p->callback = Player_800E808;
        p->charFlags.animPattern += 1;
        Player_PlaySong(p, SE_JUMP);
    }
    sub_8014E70(p);
}

void sub_800CCB0(Player *p)
{
    Player *partner;
    u32 temp_r0_2;

    partner = GET_SP_PLAYER_V1(PLAYER_2);

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_20000000;
    p->moveState &= ~MOVESTATE_FACING_LEFT;
    p->moveState |= (partner->moveState & MOVESTATE_FACING_LEFT);
    p->charFlags.stateId = PAS__TAILS__NULL_85;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->qSpeedGround = 0;
    p->callback = sub_800E880;
    sub_800E880(p);
}

void sub_800CD68(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s32 character_r0;
    s32 character_r5;
    u8 *temp_r1;

    character_r5 = p->charFlags.character;
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;

#ifndef NON_MATCHING
    asm("mov %0, %1" : "=r"(character_r0) : "r"(character_r5));
#else
    character_r0 = character_r5;
#endif

    // TODO: Is this a macro?
    switch (character_r0) {
        case SONIC:
            p->charFlags.stateId = PAS__SONIC__THROW;
            break;
        case CREAM:
            p->charFlags.stateId = PAS__CREAM__THROW;
            break;
        case TAILS:
            p->charFlags.stateId = PAS__TAILS__THROW;
            break;
        case AMY:
            p->charFlags.stateId = PAS__AMY__THROW;
            break;
    }

    p->idleAndCamCounter = 20;
    p->qSpeedGround = 0;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->callback = sub_800CE30;
    sub_800CE30(p);
}

void sub_800CE30(Player *p)
{
    Player *temp_r2;
    s16 temp_r0;
    u16 temp_r3;

    temp_r2 = GET_SP_PLAYER_V1(PLAYER_2);

    if (p->idleAndCamCounter > 0) {
        p->idleAndCamCounter--;
        temp_r2->qWorldX = p->qWorldX;
        temp_r2->qWorldY = p->qWorldY;
    } else if (p->idleAndCamCounter == 0) {
        p->idleAndCamCounter = -1;
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            temp_r2->qSpeedAirX = -Q(7);
        } else {
            temp_r2->qSpeedAirX = +Q(7);
        }
        temp_r2->qSpeedAirY = -Q(2);

        temp_r2->idleAndCamCounter = 0;
        Player_PlaySong(p, SE_542);
    }

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->moveState &= 0xDDFFFFFF;
        p->callback = Player_8005380;
    }

    sub_8015144(p);

    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void sub_800CF08(Player *p)
{
    u32 temp_r2;
    s8 character = p->charFlags.character;

    p->moveState = (p->moveState & ~MOVESTATE_40) | MOVESTATE_20000000 | MOVESTATE_2000000;
    switch (character) {
        case SONIC:
            p->charFlags.stateId = PAS__SONIC__GLIDE;
            break;
        case CREAM:
            p->charFlags.stateId = PAS__CREAM__GLIDE;
            break;
        case TAILS:
            p->charFlags.stateId = PAS__TAILS__GLIDE;
            break;
        case AMY:
            p->charFlags.stateId = PAS__AMY__GLIDE;
            break;
    }
    p->qSpeedGround = 0;
    p->callback = sub_800CF60;
}

// TODO: Fake-match!
void sub_800CF60(Player *p)
{
    Player *partner;
    s32 var_r0_5;
    s32 var_r2;
    s32 var_r5;
    u16 temp_r1;
    u32 temp_r0_3;

    partner = GET_SP_PLAYER_V1(PLAYER_2);
    var_r5 = 0;

    // Adjust player's orientation based on partner's.
    if (partner->moveState & MOVESTATE_FACING_LEFT) {
        p->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        p->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    p->moveState &= ~MOVESTATE_GRAVITY_SWITCHED;
    p->moveState |= (partner->moveState & MOVESTATE_GRAVITY_SWITCHED);

    if (GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) {
        if (partner->charFlags.stateId == PAS__KNUCKLES__GLIDE_TURN) {
            var_r2 = 1;
        } else {
            var_r2 = 2;
        }
    } else {
        if (partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_TURN)) {
            var_r2 = 1;
        } else {
            var_r2 = 2;
        }
    }

    var_r0_5 = var_r2;
    if (var_r0_5 == 1) {
        switch (p->charFlags.character) {
            case SONIC:
                p->charFlags.stateId = PAS__SONIC__GLIDE_TURN;
                p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GLIDE_TURN);
                break;
            case CREAM:
                p->charFlags.stateId = PAS__CREAM__GLIDE_TURN;
                p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, GLIDE_TURN);
                break;
            case TAILS:
                p->charFlags.stateId = PAS__TAILS__GLIDE_TURN;
                p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, GLIDE_TURN);
                break;
            case AMY:
                p->charFlags.stateId = PAS__AMY__GLIDE_TURN;
                p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, AMY, GLIDE_TURN);
                break;
        }
        p->charFlags.animPattern = partner->charFlags.animPattern;
    } else if (var_r0_5 == 2) {
        switch (p->charFlags.character) {
            case SONIC:
                p->charFlags.stateId = PAS__SONIC__GLIDE;
                break;
            case CREAM:
                p->charFlags.stateId = PAS__CREAM__GLIDE;
                break;
            case TAILS:
                p->charFlags.stateId = PAS__TAILS__GLIDE;
                break;
            case AMY:
                p->charFlags.stateId = PAS__AMY__GLIDE;
                break;
        }
    }
    if (((u32)GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) || ((p->charFlags.someIndex) == 2) || (partner->charFlags.someIndex == 2)) {
        if (partner->charFlags.stateId != PAS__KNUCKLES__GLIDE && partner->charFlags.stateId != PAS__KNUCKLES__GLIDE_TURN) {
#ifndef NON_MATCHING
            // NOTE: Weirdly the fake-match compile only matches with var_r5 as input, not as output variable.
            asm("mov %0, #1" ::"r"(var_r5));
#else
            var_r5 = 1;
#endif
            goto block_44;
        }
    } else {
        temp_r1 = partner->charFlags.anim;
        if (((u32)(u16)(temp_r1 - 514) > 1U) && (temp_r1 != 0x1F4)) {
            var_r5 = 1;
        }
    }
block_43:
    if (var_r5 != 0) {
    block_44:
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += +0x900;
        } else {
            p->qWorldY += -0x900;
        }

        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        partner->moveState &= ~MOVESTATE_2000000;
        Player_8012FE0(p);
        p->charFlags.stateId = PAS__FALL;
        temp_r0_3 = (p->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | 4;
        p->moveState = temp_r0_3;
        if (temp_r0_3 & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(p);
            return;
        }
        p->callback = sub_800DF10;
        sub_800DF10(p);
        return;
    }
    if (sub_80110E8(3U, p, NULL, NULL) < 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += Q(9);
        } else {
            p->qWorldY -= Q(9);
        }

        if (p->moveState & MOVESTATE_FACING_LEFT) {
            var_r0_5 = p->qWorldX + Q(16);
        } else {
            var_r0_5 = p->qWorldX - Q(16);
        }
        p->qWorldX = var_r0_5;
    }
    Player_80149E4(p);
    sub_8017004(p);
    sub_8015064(p);
}

void sub_800D19C(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->idleAndCamCounter = 0xF;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->callback = sub_800D500;
    sub_800D500(p);
}

void sub_800D238(Player *p)
{
    s32 var_r6 = 0;

    COPY_PARTNER_MOVESTATES(p, MOVESTATE_GRAVITY_SWITCHED);

    if (--p->idleAndCamCounter == 0) {
        p->moveState |= MOVESTATE_IN_AIR;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (SA2_LABEL(sub_801E6D4)(I(p->qWorldY), I(p->qWorldX), (s32)p->layer, 8, NULL, SA2_LABEL(sub_801EE64)) < 40) {
                var_r6 = 1;
            }
        } else {
            if (SA2_LABEL(sub_801E6D4)(I(p->qWorldY), I(p->qWorldX), (s32)p->layer, -8, NULL, SA2_LABEL(sub_801EE64)) < 40) {
                var_r6 = 1;
            }
        }

        if (var_r6) {
            p->qSpeedAirY = -Q(6);
            p->callback = Player_8006F08;
        } else {
            p->charFlags.stateId = PAS__UPPER_SPIN;
            sub_8012FA0(p);
            p->callback = sub_800D32C;
        }
        Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL);
    }

    if (!sub_8015064(p)) {
        sub_8014E70(p);
        sub_8016E00(p);
    }
}

void sub_800D32C(Player *p)
{
    s16 var_r3 = 0;

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 0) {
            p->charFlags.animPattern = 1;
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                p->qWorldY += Q(1);
            } else {
                p->qWorldY -= Q(1);
            }
            p->qSpeedAirY = -Q(4);
        } else {
            var_r3 = 1;
        }

        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    }

    if (var_r3) {
        p->idleAndCamCounter = -1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += Q(1);
        } else {
            p->qWorldY -= Q(1);
        }

        p->qSpeedAirY = -Q(4);
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        if (p->idleAndCamCounter == -1) {
            p->idleAndCamCounter = -2;
            p->qSpeedAirX = 0;
            p->qSpeedAirY = -Q(10);
        } else if (p->idleAndCamCounter == -2) {
            p->callback = Player_8006F08;
            p->moveState |= MOVESTATE_IN_AIR;
        }
    }
    if (!sub_8015064(p)) {
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8016E00(p);
    }
}

void sub_800D424(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState |= MOVESTATE_20000000;
    p->qWorldX = partner->qWorldX;
    p->qWorldY = partner->qWorldY;

    if (partner->moveState & MOVESTATE_FACING_LEFT) {
        p->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        p->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    p->qWorldY = partner->qWorldY;
    p->idleAndCamCounter = 20;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    Player_8017D18(p);
    p->callback = sub_800E924;
    sub_800E924(p);
}

void sub_800D500(Player *p)
{
    bool32 var_r6 = 0;

    COPY_PARTNER_MOVESTATES(p, MOVESTATE_GRAVITY_SWITCHED);

    if (--p->idleAndCamCounter == 0) {
        p->moveState |= MOVESTATE_IN_AIR;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (SA2_LABEL(sub_801E6D4)(I(p->qWorldY), I(p->qWorldX), p->layer, 8, NULL, SA2_LABEL(sub_801EE64)) < 40) {
                var_r6 = 1;
            }
        } else {
            if (SA2_LABEL(sub_801E6D4)((s32)p->qWorldY >> 8, (s32)p->qWorldX >> 8, (s32)p->layer, -8, NULL, SA2_LABEL(sub_801EE64)) < 40) {
                var_r6 = 1;
            }
        }

        if (var_r6) {
            p->qSpeedAirY = -Q(6);
            p->callback = Player_800DB30;
        } else {
            p->charFlags.stateId = PAS__UPPER_SPIN;
            sub_8012FA0(p);
            p->callback = sub_800D5F4;
        }

        Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL);
    }

    if (!sub_8015064(p)) {
        sub_8014E70(p);
        sub_8016E00(p);
    }
}

void sub_800D5F4(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 var_r3 = 0;

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 0) {
            p->charFlags.animPattern = 1;
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                p->qWorldY += Q(1);
            } else {
                p->qWorldY -= Q(1);
            }
            p->qSpeedAirY = -Q(4);
        } else {
            var_r3 = 1;
        }
        temp_r2 = p->spriteInfoBody;
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    }

    if (var_r3) {
        p->idleAndCamCounter = -1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += Q(1);
        } else {
            p->qWorldY -= Q(1);
        }
        p->qSpeedAirY = -Q(4);
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        if (p->idleAndCamCounter == -1) {
            p->idleAndCamCounter = -2;
            p->qSpeedAirX = +Q(0);
            p->qSpeedAirY = -Q(7);
        } else if (p->idleAndCamCounter == -2) {
            p->callback = Player_800DB30;
            p->moveState |= MOVESTATE_IN_AIR;
        }
    }
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8016E00(p);
    }
}

void sub_800D6EC(Player *p)
{
    Player *temp_r5 = GET_SP_PLAYER_V1(PLAYER_2);

    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    p->moveState |= MOVESTATE_20000000 | MOVESTATE_IN_AIR;
    p->qWorldX = temp_r5->qWorldX;
    p->qWorldY = temp_r5->qWorldY;

    if (temp_r5->moveState & 1) {
        p->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        p->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    p->qWorldY = temp_r5->qWorldY;
    p->idleAndCamCounter = 30;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    sub_8017DB4(p);
    p->callback = sub_800E968;
    sub_800E968(p);
}

void sub_800D7C8(Player *p)
{
    if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK)
        && (((p->charFlags.someIndex == 1)) || (p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 4))
        && (p->charFlags.stateId == PAS__BRAKE || p->charFlags.stateId == PAS__BRAKE_SLIDING
            || p->charFlags.stateId == PAS__BRAKE_TAG_ACTION)) {
        s32 r0, r1;
        r0 = p->unk5A = (p->unk5A + 1) % 16u;
        r1 = 3;
        r1 &= r0;
        if (r1 == 3) {
            sub_8017134(p);
        }
    }
}

void sub_800D81C(Player *p)
{
    s32 r0, r1;
    u8 temp_r1_2;
    u8 *temp_r2;

    if (((p->charFlags.someIndex == 1) || (p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 4))
        && (p->moveState & MOVESTATE_GRINDING)) {
        temp_r2 = &p->unk5A;
        temp_r1_2 = (*temp_r2 + 1) & 0xF;
        *temp_r2 = temp_r1_2;

        if (p->charFlags.stateId == PAS__SONIC__GRINDING_2 || p->charFlags.stateId == PAS__SONIC__GRINDING_2_2) {
            r0 = 7;
            r1 = temp_r1_2;
            r0 &= r1;
            if (r0 == 7) {
                sub_8017258(p);
            }
        } else {
            r0 = 7;
            r1 = temp_r1_2;
            r0 &= r1;
            if (r0 == 7) {
                sub_80171C0(p);
            }
        }
    }
}

void SetPlayerCallback(Player *p, void (*callback)(Player *)) { p->callback = callback; }

void Player_800D880(Player *p)
{
    // NOTE: This only matches without call to SongStopCheck_inline().
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (p->moveState & MOVESTATE_1000) {
            Player_StopSong(p, SE_281);
        }
    }

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
}

void Player_800D8DC(Player *p)
{
    if (!(MOVESTATE_10000000 & p->moveState)) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            sub_8005800(p);
            sub_8015144(p);
            Player_801479C(p);
            sub_8016D30(p);
            sub_8012EB8(p);
        } else {
            sub_8014940(p);
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);

            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                p->charFlags.stateId = PAS__RUN;
            }
        }
    }
}

void Player_800D944(Player *p)
{
    if (p->idleAndCamCounter != -1) {
        p->idleAndCamCounter--;
    }
    if ((p->idleAndCamCounter == 0) && (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE))) {
        sub_8002508();
    }
}

void Player_800D978(Player *p)
{
    p->moveState &= ~MOVESTATE_GRINDING;
    p->layer = PLAYER_LAYER_BACK;
    Player_StopSong(p, SE_GRINDING);

    p->charFlags.unk2D_0 = 0;
    Player_8005380(p);
}

void Player_800D9B4(Player *p)
{
    p->moveState &= ~MOVESTATE_GRINDING;
    p->layer = PLAYER_LAYER_BACK;
    Player_StopSong(p, SE_GRINDING);

    if ((u32)(u16)((u16)p->charFlags.stateId - 0xB1) <= 1U) {
        Player_800673C(p);
        return;
    }
    Player_8006654(p);
}

void Player_800D9F4(Player *p)
{
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_40);
    if (p->charFlags.stateId == PAS__BRAKE || p->charFlags.stateId == PAS__BRAKE_SLIDING) {
        p->charFlags.stateId = PAS__PLY_013;
    } else {
        p->charFlags.stateId = PAS__TURN;
    }

    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->charFlags.unk2D_0 = 0;
    Player_BoostModeDisengage(p);
    p->qSpeedGround = 0;
    p->moveState ^= 1;
    p->callback = sub_800DA60;
    sub_800DA60(p);
}

void sub_800DA60(Player *p)
{
    if (!sub_8014A60(p) && !sub_8016EDC(p)) {
        if (sub_8014BC4(p)) {
            p->callback = Player_80077CC;
            return;
        }
        if (sub_8015568(p) == 0) {
            if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
                p->callback = Player_8005380;
                return;
            }
            if (!sub_8015064(p)) {
                Player_801479C(p);
                sub_8016D30(p);
                sub_8014E70(p);
                if (!sub_801480C(p)) {
                    sub_8012EB8(p);
                    sub_8016E00(p);
                }
            }
        }
    }
}

void Player_800DAF4(Player *p)
{
    p->moveState = (p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | MOVESTATE_IN_AIR;

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        sub_800E150(p);
    } else {
        p->callback = sub_800DF10;
        sub_800DF10(p);
    }
}

void Player_800DB30(Player *p)
{
    p->moveState = (p->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | MOVESTATE_JUMPING;

    if (ABS(p->qSpeedAirX) < Q(1.25)) {
        p->charFlags.stateId = PAS__SPIN_JUMP_A;
    } else {
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
    }

    Player_8012FF0(p);
    p->callback = sub_800DF10;
    sub_800DF10(p);
}

void Player_800DB7C(Player *p)
{
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_8 | MOVESTATE_2)) | MOVESTATE_20000000;
    sub_8016F28(p);
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->charFlags.stateId = PAS__SP_STAGE_PILOT;
    sub_8016F28(p);
    Player_BoostModeDisengage(p);
    Player_PlaySong(p, SE_PANDA_CART);
    p->callback = Player_800DCB4;
    Player_800DCB4(p);
}

void Player_800DBE8(Player *p)
{
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_8 | MOVESTATE_2)) | MOVESTATE_20000000;
    sub_8016F28(p);
    Player_BoostModeDisengage(p);
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    p->charFlags.stateId = PAS__IDLE_3;
    Player_PlaySong(p, SE_MINECART_ROLL);
    p->callback = Player_800DC50;
    Player_800DC50(p);
}

void Player_800DC50(Player *p)
{
    if ((sub_801480C(p) << 0x10) != 0) {
        Player_StopSong(p, SE_MINECART_ROLL);
        return;
    }

    Player_PlayOrContinueSong(p, SE_MINECART_ROLL);
    if (!(p->moveState & MOVESTATE_COLLIDING_ENT)) {
        p->unk26 = 0;
        p->qSpeedGround = Q(0);
        p->qSpeedAirX = Q(0);
        p->qSpeedAirY = Q(0);
        p->qWorldY -= Q(32);
        p->callback = Player_80068EC;
        Player_StopSong(p, SE_MINECART_ROLL);
    }
}

void Player_800DCB4(Player *p)
{
    if (sub_801480C(p)) {
        Player_StopSong(p, SE_PANDA_CART);
        return;
    }

    if (!(p->moveState & MOVESTATE_COLLIDING_ENT)) {
        p->unk26 = 0;
        p->qSpeedGround = Q(0);
        p->qSpeedAirX = Q(0);
        p->qSpeedAirY = Q(0);
        p->qWorldY -= Q(32);
        p->callback = Player_80068EC;
        Player_StopSong(p, SE_PANDA_CART);
    }
}

void Player_800DD0C(Player *p)
{
    sub_800B530(p);
    p->callback = Player_800B5A4;
    Player_800B5A4(p);
}

void Player_800DD28(Player *p)
{
    sub_800B530(p);
    p->callback = Player_800DD44;
    Player_800DD44(p);
}

void Player_800DD44(Player *p)
{
    sub_800F170(p);

    if (0x20 & (u16)p->idleAndCamCounter) {
        p->qSpeedAirX = -Q(8);
    } else {
        p->qSpeedAirX = +Q(8);
    }

    p->charFlags.unk2C_40 = 1;
    if ((p->idleAndCamCounter == 0) || (p->keyInput2 & gStageData.buttonConfig.jump)) {
        Player_PlaySong(p, SE_608);
        p->qWorldX = p->qUnk70;
        p->qWorldY = p->qUnk74;
        p->callback = Player_800DDD0;
        Player_800DDD0(p);
    }
}

void Player_800DDB4(Player *p)
{
    p->idleAndCamCounter = 10;
    p->callback = Player_800B628;
    Player_800B628(p);
}

void Player_800DDD0(Player *p)
{
    s16 screenX, screenY;

    p->qWorldX += p->qSpeedAirX;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        p->qWorldY = p->qWorldY - p->qSpeedAirY;
    } else {
        p->qWorldY = p->qWorldY + p->qSpeedAirY;
    }

    screenX = I(p->qWorldX) - gCamera.x;
    screenY = I(p->qWorldY) - gCamera.y;

    if ((screenX <= -128) || (screenX >= (DISPLAY_WIDTH + 128)) || (((s32)screenY <= -128)) || ((s32)screenY >= DISPLAY_HEIGHT + 128)) {
        Player_8005380(p);
    }
}

void Player_800DE48(Player *p)
{
    p->idleAndCamCounter = TIME(0, 0.5);
    p->callback = Player_800B6C4;
    Player_800B6C4(p);
}

void Player_AtopUfoPlatformInit(Player *p)
{
    sub_8012FA0(p);
    p->moveState = (p->moveState & ~(0x02000006)) | 0x20000000;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk26 = 0;
    p->charFlags.stateId = PAS__RUN;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
    sub_8016F28(p);
    p->callback = Player_AtopUfoPlatformUpdate;
    Player_AtopUfoPlatformUpdate(p);
}

void Player_800DEC4(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (--p->idleAndCamCounter == 0) {
            p->callback = Player_CollideGroundAfterIceLauncher;
        }
    }
}

void sub_800DF10(Player *p)
{
    if (!sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void sub_800DF5C(Player *p)
{
    sub_801350C(p);
    sub_8014940(p);
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_800DF9C(Player *p) { }

void sub_800DFA0(Player *p)
{
    if (!sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_StandOnEdgeForwardInit(Player *p)
{
    p->moveState &= ~MOVESTATE_2000000;
    p->charFlags.stateId = PAS__EDGE_FORWARD;
    p->qSpeedGround = 0;
    p->unk26 = 0;
    p->callback = Player_StandOnEdgeForwardUpdate;
    Player_StandOnEdgeForwardUpdate(p);
}

void Player_StandOnEdgeBackwardInit(Player *p)
{
    p->moveState &= ~MOVESTATE_2000000;
    p->charFlags.stateId = PAS__EDGE_BACKWARD;
    p->qSpeedGround = 0;
    p->unk26 = 0;
    p->callback = Player_StandOnEdgeBackwardUpdate;
    Player_StandOnEdgeBackwardUpdate(p);
}

void sub_800E04C(Player *p)
{
    p->unk90 >>= 1;

    sub_8014940(p);
    sub_8016D30(p);
    sub_8016EB0(p);
    Player_80149E4(p);
    sub_8017004(p);
    sub_8015064(p);
}

void Player_800E084(Player *p)
{
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_40);
    p->moveState |= MOVESTATE_TAG_ACTION_CHARGED;
    p->charFlags.stateId = PAS__PLY_014;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->qSpeedGround = 0;
    p->moveState ^= MOVESTATE_FACING_LEFT;
    p->callback = sub_800E0CC;
    sub_800E0CC(p);
}

void sub_800E0CC(Player *p)
{
    if (sub_8014BC4(p) && !sub_8014A60(p) && !sub_8016EDC(p)) {
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            p->callback = Player_80077CC;
        }

        sub_8015144(p);

        if (!sub_8015064(p)) {
            Player_801479C(p);
            sub_8016D30(p);
            sub_8014E70(p);
            if (!sub_801480C(p)) {
                sub_8012EB8(p);
                sub_8016E00(p);
            }
        }
    }
}

void sub_800E150(Player *p)
{
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_2);
    p->moveState |= MOVESTATE_TAG_ACTION_CHARGED;
    p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
    sub_8012FA0(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->callback = sub_800E198;
    sub_800E198(p);
}

void sub_800E198(Player *p)
{
    if (sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);

        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void Player_800E1E4(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8014E70(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_800E218(Player *p)
{
    p->moveState = (p->moveState | MOVESTATE_2000000) & ~MOVESTATE_20000000;

    sub_8012FA0(p);

    p->idleAndCamCounter = TIME(0, 6);

    if (p->qSpeedGround != 0) {
        sub_800E27C(p);
    } else {
        p->charFlags.stateId = PAS__IDLE;
        p->idleAndCamCounter = TIME(0, 0.5);
        p->charFlags.unk2D_0 = 0;
        Player_BoostModeDisengage(p);
        p->callback = Player_800C494;
        Player_800C494(p);
    }
}

void sub_800E27C(Player *p)
{
    p->moveState = (p->moveState | MOVESTATE_2000000) & ~MOVESTATE_20000000;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__RUN;
    p->unk5A = 0;
    p->charFlags.unk2D_0 = 0;
    p->callback = sub_800C540;
    sub_800C540(p);
}

void Player_Shared_PikoPikoAttack(Player *p)
{
    sub_8015144(p);

    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);

        if (p->unk5B != 0) {
            if (--p->unk5B == 0) {
                Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL);
            }
        }
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            p->callback = Player_8005380;
        }
        if (p->moveState & MOVESTATE_IN_AIR) {
            p->callback = Player_800DB30;
        }
    }
}

void Player_800E348(Player *p)
{
    Player_800AF98(p);
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = -Q(12);
    p->callback = Player_800E3EC;
    Player_800E3EC(p);
}

void Player_800E370(Player *p)
{
    Player_800AF98(p);
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = +Q(12);
    p->callback = Player_800E3EC;
    Player_800E3EC(p);
}

void Player_800E398(Player *p)
{
    Player_800AF98(p);
    p->qSpeedAirX = -Q(12);
    p->qSpeedAirY = -Q(0.5);
    p->callback = Player_800E3EC;
    Player_800E3EC(p);
}

void Player_800E3C4(Player *p)
{
    Player_800AF98(p);
    p->qSpeedAirX = +Q(12);
    p->qSpeedAirY = +Q(0.5);
    p->callback = Player_800E3EC;
    Player_800E3EC(p);
}

void Player_800E3EC(Player *p)
{
    s32 qWorldX = p->qUnk70;
    s32 qWorldY = p->qUnk74;

    if (p->qWorldX > qWorldX) {
        p->qWorldX -= Q(2);
    }
    if (p->qWorldX < qWorldX) {
        p->qWorldX += Q(2);
    }
    if (p->qWorldY > qWorldY) {
        p->qWorldY -= Q(2);
    }
    if (p->qWorldY < qWorldY) {
        p->qWorldY += Q(2);
    }

    if (--p->idleAndCamCounter == 0) {
        sub_8003E28(SE_SUCTION);
        sub_8003DF0(SE_594);
        p->qWorldX = qWorldX;
        p->qWorldY = qWorldY;
        p->callback = Player_800B004;
        Player_800B004(p);
    }
}

void Player_800E468(Player *p)
{
    sub_800E508(p);
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = -Q(10);
    p->callback = Player_800B128;
    Player_800B128(p);
}

void Player_800E490(Player *p)
{
    sub_800E508(p);
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = +Q(10);
    p->callback = Player_800B128;
    Player_800B128(p);
}

void Player_800E4B8(Player *p)
{
    sub_800E508(p);
    p->qSpeedAirX = -Q(10);
    p->qSpeedAirY = +Q(0);
    p->callback = Player_800B128;
    Player_800B128(p);
}

void Player_800E4E0(Player *p)
{
    sub_800E508(p);
    p->qSpeedAirX = +Q(10);
    p->qSpeedAirY = 0;
    p->callback = Player_800B128;
    Player_800B128(p);
}

void sub_800E508(Player *p)
{
    sub_8012FC0(p);
    p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT)) | 6;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->idleAndCamCounter = 30;
    p->charFlags.unk2D_0 = 0;
    p->charFlags.unk2C_04 = 0;
}

void Player_800E564(Player *p)
{
    p->qWorldX += p->qSpeedAirX;
    p->qWorldY += p->qSpeedAirY;

    if (--p->idleAndCamCounter == 0) {
        p->callback = Player_800DAF4;
        p->moveState = (p->moveState & ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_40)) | MOVESTATE_IN_AIR;

        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            sub_800E150(p);
        } else {
            p->callback = sub_800DF10;
            sub_800DF10(p);
        }
    }
}

void Player_800E5CC(Player *p) { }

void Player_800E5D0(Player *p)
{
    p->moveState &= ~MOVESTATE_FACING_LEFT;
    p->qSpeedGround = +Q(3);
    sub_800F1C4(p);
}

void Player_800E5EC(Player *p)
{
    p->moveState |= MOVESTATE_FACING_LEFT;
    p->qSpeedGround = -Q(3);
    sub_800F1C4(p);
}

void Player_800E604(Player *p)
{
    if (ABS(p->qSpeedGround) < Q(3)) {
        if (p->qSpeedGround < 0) {
            p->qSpeedGround = -Q(3);
        } else {
            p->qSpeedGround = +Q(3);
        }
    }

    sub_8015144(p);

    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8012EB8(p);
        sub_8016E00(p);

        if (p->callback != Player_800E604) {
            Player_StopSong(p, SE_PANDA_CART);
        }
    }
}

void Player_800E67C(Player *p)
{
    p->moveState = (p->moveState & 0xDDFFFFDF) | 6;
    Player_8012FF0(p);
    p->charFlags.stateId = PAS__SPIN_JUMP_A;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk26 = 0;
    p->qSpeedGround = 0;
    p->callback = Player_800E6CC;
    Player_800E6CC(p);
}

void Player_800E6CC(Player *p)
{
    sub_801350C(p);

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (p->qSpeedAirY >= 0) {
            p->charFlags.stateId = PAS__FALL;
            Player_8012FE0(p);
            p->callback = Player_800DAF4;
        }
    }
}

void sub_800E720(void) { }

void sub_800E724(Player *p)
{
    p->moveState &= ~MOVESTATE_40;
    p->moveState |= MOVESTATE_2 | MOVESTATE_20000000;
    sub_8012FC0(p);
    p->charFlags.stateId = PAS__SPIN_DASH;
    p->qSpeedGround = 0;
    p->idleAndCamCounter = 10;
    p->callback = sub_800E764;
    sub_800E764(p);
}

void sub_800E764(Player *p)
{
    if (--p->idleAndCamCounter == 0) {
        p->moveState &= ~MOVESTATE_20000000;

        if (p->moveState & MOVESTATE_IN_AIR) {
            p->callback = Player_800DB30;
        } else {
            p->callback = Player_8005380;
        }
    }

    if (!sub_8015064(p)) {
        sub_8014E70(p);
        sub_8017004(p);
    }
}

void Player_800E7BC(Player *p)
{
    p->moveState &= ~MOVESTATE_40;
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__HANGING;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk26 = 0;
    Player_8012FE0(p);
    Player_PlaySong(p, SE_TAILS__FLYING);
    p->callback = sub_800C9C4;
    sub_800C9C4(p);
}

void Player_800E808(Player *p)
{
    if (p->qSpeedAirY >= 0) {
        if (p->charFlags.animPattern == 1) {
            p->charFlags.animPattern++;
        }
    }
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 2) {
            p->charFlags.animPattern++;
            p->callback = sub_800DF10;
        }
    }
    sub_801350C(p);
    sub_8014940(p);

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_800E880(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 1) {
            p->callback = Player_8005380;
        } else {
            p->charFlags.animPattern++;
        }
    }

    sub_8015144(p);

    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void sub_800E8E0(Player *p)
{
    p->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;
    p->charFlags.stateId = PAS__SPIN_NEUTRAL;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->idleAndCamCounter = 10;
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->callback = sub_800D238;
    sub_800D238(p);
}

void sub_800E924(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8014E70(p);
        sub_8016E00(p);
        if (--p->idleAndCamCounter == 0) {
            p->moveState &= ~MOVESTATE_20000000;
            p->callback = Player_8005380;
        }
    }
}

void sub_800E968(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8017004(p);

        if (--p->idleAndCamCounter == 0) {
            p->moveState |= MOVESTATE_20000000;
            p->callback = Player_800DAF4;
        }
    }
}

void Player_800E9A4(Player *p)
{
    sub_8009D74(p);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
    } else {
        p->charFlags.stateId = PAS__JUMP;
        p->callback = Player_8006C70;
        Player_8006C70(p);
    }
}

void Player_800EA0C(Player *p)
{
    sub_8009D74(p);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState = (p->moveState & ~(MOVESTATE_2000000 | MOVESTATE_2)) | MOVESTATE_TAG_ACTION_CHARGED;
        p->charFlags.stateId = PAS__JUMP_TAG_ACTION;
        sub_8012FA0(p);
        SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
        p->callback = sub_800E198;
        sub_800E198(p);
    } else {
        p->charFlags.stateId = PAS__JUMP;
        p->callback = Player_8006C70;
        Player_8006C70(p);
    }
}

void Player_800EA74(Player *p)
{
    sub_8009D74(p);

    p->qSpeedAirX += p->qSpeedAirX >> 1;
    p->qSpeedAirY += p->qSpeedAirY >> 1;
    p->charFlags.stateId = PAS__JUMP;
    p->callback = Player_8006C70;
    Player_8006C70(p);
}

void Player_nullsub_800EAA8(Player *p) { }

void Player_800EAAC(Player *p)
{
    if (--p->idleAndCamCounter <= 0) {
        if (p->charFlags.someIndex == 1) {
            sub_8056120(gStageData.nextMapIndex);
        }
        p->callback = Player_800EB4C;
    }
}

void sub_800EAEC(Player *p)
{
    if (--p->idleAndCamCounter <= 0) {
        sub_8056168();
        p->callback = Player_800EB4C;
    }
}

void sub_800EB14(Player *p)
{
    p->charFlags.unk2C_40 = 1;
    if (--p->idleAndCamCounter == 0) {
        sub_8056120((s16)p->unkA4);
        p->callback = Player_800EB4C;
    }
}

void Player_800EB4C(Player *p) { p->charFlags.unk2C_40 = 1; }

void Player_800EB58(Player *p) { }

void Player_800EB5C(Player *p)
{
    sub_8016F28(p);
    sub_8014940(p);
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_800EB9C(Player *p)
{
    p->charFlags.stateId = PAS__RUN;
    p->qWorldY = Q(177);
    sub_8016F28(p);
    p->moveState &= ~MOVESTATE_2000000;
    p->moveState &= ~MOVESTATE_IN_AIR;
    p->callback = sub_800EBD8;
    sub_800EBD8(p);
}

void sub_800EBD8(Player *p)
{
    p->qSpeedGround = Q(3);
    Player_801479C(p);
    sub_8016D30(p);
    sub_8012EB8(p);
    sub_8016E00(p);

    if (I(p->qWorldX) > Q(6.421875)) {
        p->charFlags.stateId = PAS__LOOK_UP;
        p->qSpeedGround = 0;
        p->callback = sub_800F228;
    }
}

void sub_800EC20(Player *p)
{
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8012EB8(p);
        sub_8016E00(p);

        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            p->callback = Player_8005380;
        }
    }
}

void sub_800EC68(Player *p)
{
    SongStopCheck_inline(p, SE_281);

    p->moveState &= ~(MOVESTATE_20000000 | MOVESTATE_2000000 | MOVESTATE_1000000 | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_200000
                      | MOVESTATE_80000 | MOVESTATE_40000 | MOVESTATE_GRINDING | MOVESTATE_8000 | MOVESTATE_4000 | MOVESTATE_2000
                      | MOVESTATE_1000 | MOVESTATE_400 | MOVESTATE_40 | MOVESTATE_10 | MOVESTATE_8 | MOVESTATE_JUMPING);
    p->charFlags.someFlag0 = 0;
    p->charFlags.SA2_LABEL(unk61) = 0;
    p->unk99 = 0;
    p->unk9A = 0;
    p->qCamOffsetY = 0;
    p->moveState |= MOVESTATE_IN_AIR;
    Player_BoostModeDisengage(p);
    p->callback = sub_800ECE0;
    sub_800ECE0(p);
}

void sub_800ECE0(Player *p)
{
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_800ED14(Player *p)
{
    sub_8016F28(p);
    p->charFlags.stateId = PAS__OMOCHAO_PICK_UP;
    p->callback = Player_800ED4C;
    Player_800ED4C(p);
}

void Player_800ED34(Player *p)
{
    p->charFlags.stateId = PAS__OMOCHAO_PICK_SIT_DOWN;
    p->callback = Player_800ED4C;
    Player_800ED4C(p);
}

void Player_800ED4C(Player *p) { }

void sub_800ED50(Player *p)
{
    p->framesInvulnerable = TIME(0, 1);
    sub_8016F28(p);
    p->idleAndCamCounter = 0;
    p->callback = Player_8008A8C;
    Player_8008A8C(p);
}

void Player_800ED80(Player *p)
{
    if (((p->idleAndCamCounter & 7) == 0) && (p->charFlags.someIndex == 1)) {
        sub_802785C();
    }

    if (++p->idleAndCamCounter >= 32) {
        p->qCamOffsetY = 0;
        Player_8008C1C(p);
    }
}

void sub_800EDC8(Player *p)
{
    s16 qSpeed = -Q(3);
    if (p->moveState & MOVESTATE_80) {
        qSpeed = -Q(1.5);
    }

    if (!sub_8017058(p) && (sub_8014BC4(p) == 0)) {
        if ((p->qSpeedAirY < qSpeed) && !(p->keyInput & gStageData.buttonConfig.jump)) {
            p->qSpeedAirY = qSpeed;
            p->callback = sub_800EE38;
        } else if (p->qSpeedAirY > 0) {
            p->callback = sub_800EE38;
        }
        sub_801350C(p);
        sub_800EF18(p);
    }
}

void sub_800EE38(Player *p)
{
    if ((sub_8017058(p) == 0) && !sub_8014BC4(p)) {
        sub_801350C(p);
        sub_800EF18(p);
    }
}

void sub_800EE64(Player *p)
{
    if (!sub_8017058(p) && !sub_8014BC4(p)) {
        if ((p->charFlags.animPattern == 0) && (p->qSpeedAirY >= 0)) {
            p->charFlags.animPattern = 1;
        } else if (p->charFlags.animPattern == 1) {
            if (0x4000 & p->spriteInfoBody->s.frameFlags) {
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                p->charFlags.animPattern = 2;
            }
        }
        sub_800EF18(p);
    }
}

void sub_800EEC4(Player *p)
{
    if (!sub_8017058(p) && sub_8014BC4(p)) {
        sub_801350C(p);
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void sub_800EF18(Player *p)
{
    sub_8014940(p);

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_800EF50(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    Player_StopSong(p, SE_TAILS__FLYING);
    partner->charFlags.stateId = PAS__TAILS__NULL_85;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        partner->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        partner->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    sub_800CCB0(partner);
    sub_800CB5C(p);
    partner->qWorldX = p->qWorldX;
    partner->qWorldY = p->qWorldY;
}

void sub_800EFB0(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    partner->moveState |= MOVESTATE_20000000 | MOVESTATE_2000000;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        partner->moveState |= MOVESTATE_FACING_LEFT;
    } else {
        partner->moveState &= ~MOVESTATE_FACING_LEFT;
    }

    sub_801D978(partner);
    sub_800CD68(p);
}

void sub_800F004(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    if (p->moveState & MOVESTATE_IN_AIR) {
        partner->charFlags.stateId = PAS__AMY__HAMMER_SPRING;
        p->unk26 = 0;
        partner->unk26 = 0;
        sub_800D19C(p);
        sub_800D6EC(partner);
    } else {
        partner->charFlags.stateId = PAS__AMY__ATK_PIKO_PIKO_2;
        sub_800E8E0(p);
        sub_800D424(partner);
    }
}

void Player_Speed_InitTrick_Up(Player *p) { p->callback = Player_Speed_UpTrickInit; }

void Player_Flyer_InitTrick_Up(Player *p) { p->callback = Player_Flyer_UpTrickInit; }

void Player_Sonic_InitTrick_Down(Player *p) { p->callback = Player_Sonic_BoundAttackInit; }

void Player_Flyer_InitTrick_Down(Player *p) { p->callback = Player_Flyer_DownTrickInit; }

void Player_Amy_InitTrick_Down(Player *p) { p->callback = Player_Amy_HammerSwirlInit; }

void Player_Speed_InitTrick_Side(Player *p) { p->callback = Player_Speed_SideTrickInit; }

void Player_Flyer_InitTrick_Side(Player *p) { p->callback = Player_Flyer_SideTrickInit; }

void sub_800F0BC(Player *p)
{
    if (p->qSpeedAirY >= 0) {
        sub_800F0E8(p);
        sub_800F12C(p);
    } else {
        sub_800F12C(p);
        sub_800F0E8(p);
    }
}

void sub_800F0E8(Player *p)
{
    u8 sp[4];
    u32 sp4;
    s32 temp_r0 = sub_8012E18(1U, p, sp, &sp4);

    if (temp_r0 <= 0) {
        p->moveState &= ~0xC;
        p->qWorldY += temp_r0 << 8;
        p->unk26 = sp[0];
        p->qSpeedAirY = 0;
        p->qSpeedGround = p->qSpeedAirX;
    }
}

void sub_800F12C(Player *p)
{
    u8 sp[4];
    u32 sp4;
    s32 temp_r0 = sub_8012E18(0U, p, sp, &sp4);

    if (temp_r0 <= 0) {
        p->moveState &= ~0xC;
        p->qWorldY += temp_r0 << 8;
        p->unk26 = sp[0];
        p->qSpeedAirY = 0;
        p->qSpeedGround = p->qSpeedAirX;
    }
}

void sub_800F170(Player *p)
{
    s32 temp_r5 = p->qUnk70;
    s32 temp_r6 = p->qUnk74;

    sub_8016F28(p);
    if (p->qWorldX > temp_r5) {
        p->qWorldX -= Q(2);
    }
    if (p->qWorldX < temp_r5) {
        p->qWorldX += Q(2);
    }
    if (p->qWorldY > temp_r6) {
        p->qWorldY -= Q(2);
    }
    if (p->qWorldY < temp_r6) {
        p->qWorldY += Q(2);
    }
    p->idleAndCamCounter--;
}

void sub_800F1C4(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    sub_8012FC0(p);
    p->moveState &= ~(MOVESTATE_2000000 | MOVESTATE_COLLIDING_ENT);
    p->moveState |= MOVESTATE_2;
    sub_8016F28(p);
    p->charFlags.stateId = PAS__ICE_SLIDE;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->charFlags.unk2D_0 = 0;
    Player_PlaySong(p, SE_PANDA_CART);
    p->callback = Player_800E604;
    Player_800E604(p);
}

/* TODO: Might be a module break between general logic and callbacks?
 *        With one exception in sub_8013F4C() p->callback is never directly set.
 */

void sub_800F228(Player *p) { }

void Player_800F22C(Player *p)
{
    PlayerUnk148 *unk148 = p->unk148.ptr;

    Player_800D880(p);
    gStageData.rings = 50;
    p->charFlags.stateId = PAS__SUPER_SONIC__MOVE_0;
    p->charFlags.character = SONIC;
    p->framesInvincible = 0;
    p->framesInvulnerable = 0;
    unk148->a.unkB = 0;
    unk148->a.unk7 = 0;
    unk148->a.unkC = 0;
    p->qWorldX = Q(gCamera.x);
    p->qWorldY = Q(gCamera.y + 104);
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk14C.arr_u8[0] = 0;
    SetPlayerCallback(p, Player_801080C);
    Player_801080C(p);
}

void sub_800F2B0(Player *p)
{
    PlayerUnk148 *unk148;
    u16 keyInput;

    unk148 = p->unk148.ptr;
    Player_800D880(p);
    p->charFlags.stateId = PAS__SUPER_SONIC__MOVE_0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk26 = 0;
    p->unk48 = 0;
    if ((CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) && (gStageData.playerIndex != 0)) {
        SetPlayerCallback(p, sub_8010F38);
        sub_8010E04(p);
        sub_8010E94(p);
        sub_800FABC(p);

        BoostEngage_inline(p);

        if (p->charFlags.animPattern == 0) {
            p->charFlags.stateId = PAS__SUPER_SONIC__MOVE_3;
        } else {
            p->charFlags.stateId = PAS__NONE;
        }
    } else {
        keyInput = p->keyInput & gStageData.buttonConfig.trick;
        if (keyInput != 0) {
            keyInput = A_BUTTON;
        }
        unk148->a.unkB = keyInput;
        SetPlayerCallback(p, Player_801086C);
        Player_801086C(p);
    }
}

const EPlayerAnimStatesSA3 gUnknown_080CE5FC[8] = {
    PAS__SUPER_SONIC__MOVE_4, PAS__SUPER_SONIC__MOVE_9,  PAS__SUPER_SONIC__MOVE_7, PAS__SUPER_SONIC__MOVE_11,
    PAS__SUPER_SONIC__MOVE_5, PAS__SUPER_SONIC__MOVE_10, PAS__SUPER_SONIC__MOVE_6, PAS__SUPER_SONIC__MOVE_8,
};

const EPlayerAnimStatesSA3 gUnknown_080CE60C[8] = {
    PAS__SUPER_SONIC__MOVE_12, PAS__SUPER_SONIC__MOVE_17, PAS__SUPER_SONIC__MOVE_15, PAS__SUPER_SONIC__MOVE_19,
    PAS__SUPER_SONIC__MOVE_13, PAS__SUPER_SONIC__MOVE_18, PAS__SUPER_SONIC__MOVE_14, PAS__SUPER_SONIC__MOVE_16,
};

// NOTE(Jace):
// It seems like the diagonal values are LOWER than they should be to me.
// From the axis-aligned values we can infer dash accelerations should be 8.00.
// That means, in the diagonal it should be ~5.65685 per axis (or: sin(+/- 45 deg|135 deg) * 8.0)
//
// sin(45 deg) * 8  = ~5.65685
// 0.65685 * 256 = ~168.155 (so the fraction should be 168 (0xA8))
//
// But the fraction they chose is 153 (0x99).
// 153 / 256 = ~0.59765625
// 168 / 256 =  0.65625
//
// A delta of ~9%!
//
// I might be missing something here,
// but it seems like they made diagonal movement lower than it should have been.
// Whether or not it was an error or on purpose, I don't know.

#if !FIX_SUPER_SONIC_DIAGONAL_DASH_SPEED
#define SUPER_DASH_SPEED_AXIS Q(8.0)
#define SUPER_DASH_SPEED_DIAG Q(5.59765625)
#else
#define SUPER_DASH_SPEED_AXIS Q(8.0)
#define SUPER_DASH_SPEED_DIAG Q(5.65685424)
#endif

const s16 sQSuperSonicDashAccels[8][2] = {
    { +SUPER_DASH_SPEED_AXIS, +0 }, //
    { +SUPER_DASH_SPEED_DIAG, +SUPER_DASH_SPEED_DIAG }, //
    { +0, +SUPER_DASH_SPEED_AXIS }, //
    { -SUPER_DASH_SPEED_DIAG, +SUPER_DASH_SPEED_DIAG }, //
    { -SUPER_DASH_SPEED_AXIS, +0 }, //
    { -SUPER_DASH_SPEED_DIAG, -SUPER_DASH_SPEED_DIAG }, //
    { +0, -SUPER_DASH_SPEED_AXIS }, //
    { +SUPER_DASH_SPEED_DIAG, -SUPER_DASH_SPEED_DIAG }, //
};

void sub_800F378(Player *p)
{
    PlayerUnk148 *temp_r2 = p->unk148.ptr;

    p->charFlags.stateId = gUnknown_080CE5FC[temp_r2->a.unk4];
    p->qSpeedAirX = sQSuperSonicDashAccels[temp_r2->a.unk4][0];
    p->qSpeedAirY = sQSuperSonicDashAccels[temp_r2->a.unk4][1];
    temp_r2->a.unk6 = 0;
    p->unk14C.arr_u8[0] |= 1;
    Player_BoostModeDisengage(p);
    m4aSongNumStart(SE_112);
    SetPlayerCallback(p, sub_800F3E8);
    sub_800F3E8(p);
}

void sub_800F3E8(Player *p)
{
    PlayerUnk148 *unk148;
    s32 temp_r0;
    s16 temp_r1;

    unk148 = p->unk148.ptr;
    sub_8010E4C(p);
    sub_8010ED0(p);
    sub_800FABC(p);
    temp_r0 = p->qSpeedAirX;
    temp_r1 = p->qSpeedAirX;
    if (temp_r1 != 0) {
        if ((s32)temp_r1 < 0) {
            p->qSpeedAirX += 0x64;
            if (p->qSpeedAirX >= 0) {
                p->qSpeedAirX = 0;
            }
        } else {
            p->qSpeedAirX -= 0x64;
            if (p->qSpeedAirX <= 0) {
                p->qSpeedAirX = 0;
            }
        }
    }

    if (p->qSpeedAirY != 0) {
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY += 0x64;
            if (p->qSpeedAirY >= 0) {
                p->qSpeedAirY = 0;
            }
        } else {
            p->qSpeedAirY -= 0x64;
            if (p->qSpeedAirY <= 0) {
                p->qSpeedAirY = 0;
            }
        }
    }

    unk148->a.unk6 += 1;
    switch (unk148->a.unk6) {
        case 8:
            p->charFlags.stateId = gUnknown_080CE60C[unk148->a.unk4];
            return;
        case 20:
            unk148->a.unk6 = 0;
            unk148->a.unkC = 8;
            p->unk14C.arr_u8[0] &= 0xFE;
            SetPlayerCallback(p, sub_800F2B0);
            return;
    }
}

void sub_800F4A4(Player *p)
{
    s32 var_r6 = 0;
    PlayerUnk148 *temp_r4 = p->unk148.ptr;

    sub_8010E04(p);
    sub_800FD60(p);
    sub_8010E94(p);
    sub_800FABC(p);

    BoostEngage_inline(p);

    if (p->keyInput & gStageData.buttonConfig.trick) {
        if (++temp_r4->a.unk0 > 480) {
            temp_r4->a.unk0--;
        }
    } else {
        if (temp_r4->a.unk0 < 120) {
            temp_r4->a.unk2 = 0;
            SetPlayerCallback(p, sub_800F2B0);
        } else {
            if (temp_r4->a.unk0 < 240) {
                temp_r4->a.unk2 = 60;
                var_r6 = 1;
            } else if (temp_r4->a.unk0 < 360) {
                temp_r4->a.unk2 = 120;
                var_r6 = 1;
            } else {
                temp_r4->a.unk2 = 240;
                var_r6 = 1;
            }
        }
    }

    if (var_r6) {
        SetPlayerCallback(p, Player_80109C0);
    }
}

void sub_800F55C(Player *p)
{
    PlayerUnk148 *temp_r5 = p->unk148.ptr;

    sub_8010E04(p);
    if (p->qSpeedAirX != 0) {
        p->qSpeedAirX += Q(0.125);
    }
    sub_8010E94(p);
    sub_800FABC(p);

    BoostEngage_inline(p);

    if (--temp_r5->a.unk5 == 0) {
        SetPlayerCallback(p, sub_800F2B0);
    }
}

void sub_800F5C8(Player *p)
{
    p->unk26 -= 0x10;

    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);

    if (p->unk148.ptr->a.unkC != 0) {
        p->unk148.ptr->a.unkC -= 1;
    } else {
        Player_BoostModeEngage(p);
    }

    if (p->framesInvulnerable <= 60) {
        p->unk14C.arr_u8[0] &= ~2;
        SetPlayerCallback(p, sub_800F2B0);
    }
}

void sub_800F634(Player *p)
{
    PlayerUnk148 *temp_r5 = p->unk148.ptr;
    s32 var_r3;

    sub_8010E4C(p);
    sub_8010ED0(p);
    sub_800FABC(p);

    BoostEngage_inline(p);

    if (temp_r5->a.unk8 == 0) {
        p->unk14C.arr_u8[0] &= 0xF7;
        SetPlayerCallback(p, sub_800F2B0);
        return;
    }
    var_r3 = 1;
    if ((DPAD_ANY | gStageData.buttonConfig.jump | gStageData.buttonConfig.attack) & p->keyInput2) {
        var_r3 = 5;
    }

    temp_r5->a.unk8 -= var_r3;
    if (temp_r5->a.unk8 <= 0) {
        temp_r5->a.unk8 = 0U;
    }
}

void sub_800F6C8(Player *p)
{
    PlayerUnk148 *temp_r2 = p->unk148.ptr;

    if (p->qSpeedAirX != 0) {
        s32 qSpeedAirX = -sQSuperSonicDashAccels[temp_r2->a.unk4][0];
        p->qSpeedAirX = qSpeedAirX;
    }
    if (p->qSpeedAirY != 0) {
        s32 qSpeedAirY = sQSuperSonicDashAccels[temp_r2->a.unk4][1];
        p->qSpeedAirY = -qSpeedAirY;
    }

    p->unk14C.arr_u8[0] &= ~1;
    SetPlayerCallback(p, sub_800F734);
    sub_800F734(p);
}

void sub_800F734(Player *p)
{
    PlayerUnk148 *temp_r5 = p->unk148.ptr;

    sub_8010E04(p);

    if (p->qSpeedAirX != 0) {
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX += Q(100. / 256.);
            if (p->qSpeedAirX >= 0) {
                p->qSpeedAirX = 0;
            }
        } else {
            p->qSpeedAirX -= Q(100. / 256.);
            if (p->qSpeedAirX <= 0) {
                p->qSpeedAirX = 0;
            }
        }
    }

    if (p->qSpeedAirY != 0) {
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY += Q(100. / 256.);
            if (p->qSpeedAirY >= 0) {
                p->qSpeedAirY = 0;
            }
        } else {
            p->qSpeedAirY -= Q(100. / 256.);
            if (p->qSpeedAirY <= 0) {
                p->qSpeedAirY = 0;
            }
        }
    }

    if (p->qSpeedAirX == 0 && p->qSpeedAirY == 0) {
        temp_r5->a.unkC = 8;
        SetPlayerCallback(p, sub_800F2B0);
    }

    sub_8010E94(p);
    sub_800FABC(p);
}

void Player_800F7C0(Player *p)
{
    PlayerUnk148 *temp_r4;
    s16 *temp_r0;

    temp_r4 = p->unk148.ptr;
    Player_800D880(p);
    p->charFlags.stateId = PAS__NEO_EGGMOBILE__A;
    p->charFlags.character = TAILS;
    p->framesInvincible = 0;
    p->framesInvulnerable = 0;
    p->qWorldX = Q(gCamera.x);
    p->qWorldY = Q(gCamera.y + 104);
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    temp_r4->a.unk0 = 0;
    p->unk14C.arr_u8[0] = 0;
    SetPlayerCallback(p, Player_80108B8);
    Player_80108B8(p);
}

void sub_800F838(Player *p)
{
    PlayerUnk148 *temp_r4;
    s32 temp_r1;
    u32 var_r6;
    u8 var_r7;

    var_r7 = 0;
    var_r6 = 0;
    temp_r4 = gPlayers->unk148.ptr;
    sub_8010E04(p);
    sub_800FD60(p);
    sub_8010E94(p);
    sub_800FABC(p);
    if ((CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) && (gStageData.playerIndex != 0)) {
        temp_r1 = (gStageData.buttonConfig.jump | gStageData.buttonConfig.attack | gStageData.buttonConfig.trick) & p->keyInput;
        var_r6 = (u32)((0 - temp_r1) | temp_r1) >> 0x1F;
    } else if ((gStageData.buttonConfig.jump | gStageData.buttonConfig.attack) & p->keyInput) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        if (++temp_r4->a.unk0 > 0x01E0) {
            temp_r4->a.unk0--;
        }
    } else if (temp_r4->a.unk0 < 0x78) {
        temp_r4->a.unk2 = (s16)var_r6;
        SetPlayerCallback(p, Player_80108FC);
    } else if (temp_r4->a.unk0 < 0xF0) {
        temp_r4->a.unk2 = 0x3C;
        var_r7 = 2;
    } else if (temp_r4->a.unk0 < 0x168) {
        temp_r4->a.unk2 = 0x78;
        var_r7 = 3;
    } else {
        temp_r4->a.unk2 = 0xF0;
        var_r7 = 4;
    }
    if (var_r7 != 0) {
        p->unk26 = var_r7;
        SetPlayerCallback(p, Player_8010AA0);
    }
    sub_8010430(p);
}

void sub_800F920(Player *p)
{
    s16 sp[4] = { 60, 120, 240, 0 };
    PlayerUnk148 *temp_r5 = gPlayers->unk148.ptr;
    PlayerUnk148 *temp_r6 = p->unk148.ptr;

    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);

    switch (p->unk26) {
        case 2:
        case 3:
        case 4:
            temp_r5->a.unk2 = sp[p->unk26 - 2];
            temp_r6->b.unk8 = 1;
            m4aSongNumStart(SE_543);
            SetPlayerCallback(p, sub_8010FE0);
            break;
        case 0:
            SetPlayerCallback(p, Player_8010F88);
            break;
        case 1:
            if (++temp_r5->a.unk0 > 0x01E0) {
                temp_r5->a.unk0--;
            }
            break;
    }
    sub_8010430(p);
}

void sub_800F9C0(Player *p)
{
    PlayerUnk148 *temp_r2;
    u8 *temp_r2_2;

    temp_r2 = p->unk148.ptr;
    p->charFlags.stateId = PAS__NEO_EGGMOBILE__H;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    if (temp_r2->b.unk0 == 0) {
        temp_r2->b.unk0 = 240;
        temp_r2->b.unk2 = 0;
        m4aSongNumStart(SE_578);
    }

    p->unk14C.arr_u8[0] |= 8;
    SetPlayerCallback(p, Player_800FA1C);
    Player_800FA1C(p);
}

void Player_800FA1C(Player *p)
{
    PlayerUnk148 *temp_r4;
    s16 temp_r1_2;
    u16 temp_r1;
    s16 var_r2;
    u8 *temp_r2;

    temp_r4 = p->unk148.ptr;
    sub_8010E4C(p);
    sub_8010ED0(p);
    sub_800FABC(p);
    if (temp_r4->a.unk0 == 0) {
        temp_r2 = &p->unk14C.arr_u8[0];
        *temp_r2 &= 0xF7;
        SetPlayerCallback(p, Player_80108FC);
    } else {
        var_r2 = 1;
        if (DPAD_LEFT & p->keyInput) {
            if (temp_r4->b.unk2 == 0) {
                temp_r4->b.unk2 += 1;
            }
        } else if ((DPAD_RIGHT & p->keyInput) && (temp_r4->b.unk2 == 1)) {
            temp_r4->b.unk2 += 1;
        }
        if (temp_r4->b.unk2 == 2) {
            var_r2 += 2;
            temp_r4->b.unk2 = 0;
        }

        temp_r4->b.unk0 -= var_r2;
        if (temp_r4->b.unk0 <= 0) {
            temp_r4->b.unk0 = 0;
        }
    }
    sub_8010430(p);
}

void sub_800FABC(Player *p)
{
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 var_r2;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r0;
    s16 var_r3;

    if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        if ((gStageData.playerIndex == 0) && (p->charFlags.character != SONIC)) {
            p->qWorldX += 0x1000;
            return;
        }
        if ((gStageData.playerIndex != 1) || (p->charFlags.character != SONIC)) {
            goto block_6;
        }
    } else {
    block_6:
        temp_r4 = p->qWorldX;
        var_r3 = (temp_r4 >> 8) - gCamera.x;
        if (CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
            if (ABS(var_r3) > 0x1E0) {
                temp_r0 = temp_r4 + 0xFFF5B000;
                p->qWorldX = temp_r0;
                var_r3 = (temp_r0 >> 8) - gCamera.x;
            }
        }
        temp_r0_2 = (s16)var_r3;
        if ((s32)temp_r0_2 <= 7) {
            var_r0 = gCamera.x + 8;
            goto block_15;
        }
        if ((s32)temp_r0_2 > 0xE8) {
            var_r0 = gCamera.x + 0xE8;
        block_15:
            p->qWorldX = var_r0 << 8;
        }
        temp_r0_3 = ((s32)p->qWorldY >> 8) - gCamera.y;
        if ((s32)temp_r0_3 <= 7) {
            p->qWorldY = Q(gCamera.y + 8);
            return;
        }
        if ((s32)temp_r0_3 > 0xA0) {
            p->qWorldY = Q(gCamera.y + DISPLAY_HEIGHT);
        }
    }
}

void sub_800FB94(Player *p, u8 arg1)
{
    s16 temp_r0;
    if ((CURRENT_GAME_MODE != GAME_MODE_MP_STORY_COOP)
        || (((gStageData.playerIndex != PLAYER_1) || (p->charFlags.character == SONIC))
            && ((gStageData.playerIndex != PLAYER_2) || (p->charFlags.character != SONIC)))) {
        if (arg1 == 0) {
            temp_r0 = (p->qWorldX >> 8) - gCamera.x;
            if (temp_r0 <= 7) {
                p->qWorldX = Q(gCamera.x + 8);
            } else if (temp_r0 > DISPLAY_WIDTH) {
                p->qWorldX = Q(gCamera.x + DISPLAY_WIDTH);
            }
        } else {
            temp_r0 = (p->qWorldY >> 8) - gCamera.y;
            if (temp_r0 <= 7) {
                p->qWorldY = Q(gCamera.y + 8);
            } else if (temp_r0 > DISPLAY_HEIGHT) {
                p->qWorldY = Q(gCamera.y + DISPLAY_HEIGHT);
            }
        }
    }
}

void sub_800FC30(Player *p)
{
    s32 temp_r0_3;
    s32 temp_r1_3;
    s32 temp_r1_5;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    u16 temp_r0_2;
    u16 temp_r1_2;
    u16 temp_r1_4;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_5;
    s16 var_r0_6;
    bool32 playerNotSonic = (p->charFlags.character == SONIC) ? FALSE : TRUE;

    if (DPAD_UP & p->keyInput) {
        p->qSpeedAirY -= 0x40;
    } else if (DPAD_DOWN & p->keyInput) {
        p->qSpeedAirY += 0x40;
    } else {
        if (p->qSpeedAirY != 0) {
            if (p->qSpeedAirY < 0) {
                p->qSpeedAirY += 0x10;
            } else {
                p->qSpeedAirY -= 0x10;
            }
        }

        if (ABS(p->qSpeedAirY) < 0x40) {
            p->qSpeedAirY = 0;
        }
    }

    if (ABS(p->qSpeedAirY) > Q(2)) {
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY = -Q(2);
        } else {
            p->qSpeedAirY = +Q(2);
        }
    }

    if (DPAD_LEFT & p->keyInput) {
        p->qSpeedAirX -= Q(0.25);
    } else if (DPAD_RIGHT & p->keyInput) {
        p->qSpeedAirX += Q(0.25);
    } else {
        if (p->qSpeedAirX != 0) {
            if (p->qSpeedAirX < 0) {
                p->qSpeedAirX += 0x10;
            } else {
                p->qSpeedAirX -= 0x10;
            }
        }

        if (ABS(p->qSpeedAirX) < 0x40) {
            p->qSpeedAirX = 0;
        }
    }

    if (ABS(p->qSpeedAirX) > Q(2)) {
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX = -Q(2);
        } else {
            p->qSpeedAirX = +Q(2);
        }
    }
    temp_r0_3 = (s16)p->qSpeedAirY;
    if ((s32)temp_r0_3 < 0) {
        p->charFlags.stateId = (!playerNotSonic) ? 0x10F : 0x12D;
    } else if ((s32)temp_r0_3 > 0) {
        p->charFlags.stateId = (!playerNotSonic) ? 0x110 : 0x12E;
    } else {
        p->charFlags.stateId = (!playerNotSonic) ? 0x10E : 0x12C;
    }
}

void sub_800FD60(Player *p)
{
    if (DPAD_UP & p->keyInput) {
        p->qSpeedAirY -= Q(0.25);
    } else if (DPAD_DOWN & p->keyInput) {
        p->qSpeedAirY += Q(0.25);
    } else {
        if (p->qSpeedAirY != 0) {
            if (p->qSpeedAirY < 0) {
                p->qSpeedAirY += 0x10;
            } else {
                p->qSpeedAirY -= 0x10;
            }
        }

        if (ABS(p->qSpeedAirY) < Q(0.25)) {
            p->qSpeedAirY = 0;
        }
    }

    if (ABS(p->qSpeedAirY) > Q(1.5)) {
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY = -Q(1.5);
        } else {
            p->qSpeedAirY = +Q(1.5);
        }
    }

    if (DPAD_LEFT & p->keyInput) {
        p->qSpeedAirX -= Q(0.25);
    } else if (DPAD_RIGHT & p->keyInput) {
        p->qSpeedAirX += Q(0.25);
    } else {
        if (p->qSpeedAirX != 0) {
            if (p->qSpeedAirX < 0) {
                p->qSpeedAirX += 0x10;
            } else {
                p->qSpeedAirX -= 0x10;
            }
        }

        if (ABS(p->qSpeedAirX) <= 0x3F) {
            p->qSpeedAirX = 0;
        }
    }

    if (ABS(p->qSpeedAirX) > Q(1.5)) {
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX = -Q(1.5);
        } else {
            p->qSpeedAirX = +Q(1.5);
        }
    }
}

void Player_800FE44(Player *p)
{
    PlayerUnk148 *temp_r2;

    if (p->charFlags.character == SONIC) {
        temp_r2 = p->unk148.ptr;
        if (CURRENT_GAME_MODE != GAME_MODE_MP_STORY_COOP) {
            if ((p->keyInput2 & gStageData.buttonConfig.trick) || (temp_r2->a.unkB != 0)) {
                temp_r2->a.unkB = 0;
                SetPlayerCallback(p, sub_801098C);
            }
        } else {
            temp_r2->a.unkB = 0;
        }
    } else if (CURRENT_GAME_MODE != GAME_MODE_MP_STORY_COOP) {
        if (gPlayers->charFlags.stateId == PAS__SUPER_SONIC__TAG_ACTION_0) {
            SetPlayerCallback(p, sub_80109FC);
        }
    } else {
        if ((gStageData.buttonConfig.jump | gStageData.buttonConfig.attack | gStageData.buttonConfig.trick) & p->keyInput2) {
            SetPlayerCallback(p, sub_8010DC4);
        }
    }
}

void Player_800FED8(Player *p)
{
    u8 var_r3 = 0;
    PlayerUnk148 *unk148 = p->unk148.ptr;

    if (!(p->keyInput & gStageData.buttonConfig.trick)
        && ((gStageData.buttonConfig.jump | gStageData.buttonConfig.attack) & p->keyInput2)) {
        if (DPAD_UP & p->keyInput) {
            var_r3 = 6;
            if (DPAD_LEFT & p->keyInput) {
                var_r3 = 5;
            } else if (DPAD_RIGHT & p->keyInput) {
                var_r3 = 7;
            }
        } else if (DPAD_DOWN & p->keyInput) {
            var_r3 = 2;
            if (DPAD_LEFT & p->keyInput) {
                var_r3 = 3;
            } else if (DPAD_RIGHT & p->keyInput) {
                var_r3 = 1;
            }
        } else if (DPAD_LEFT & p->keyInput) {
            var_r3 = 4;
        }
        unk148->a.unk4 = var_r3;
        SetPlayerCallback(p, sub_800F378);
    }
}

void sub_800FF68(Player *p)
{
    PlayerUnk148 *temp_r6;
    Sprite *s;
    struct Task *t;
    Strc_800FF68 *strc;

    temp_r6 = p->unk148.ptr;
    t = TaskCreate(Task_SuperSonic_TagActionAnimUpdate, sizeof(Strc_800FF68), 0x2100U, 0U, TaskDestructor_8010F34);

    strc = TASK_DATA(t);
    strc->p = p;
    strc->unk8 = 1;
    strc->unkA = 0;
    strc->qWorldX = p->qWorldX;
    strc->qWorldY = p->qWorldY;

    s = &strc->s;
    s->tiles = temp_r6->c.tiles;
    s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGING);
    s->variant = 0;
    s->oamFlags = SPRITE_OAM_ORDER(11);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->x = I(strc->qWorldX) - gCamera.x;
    s->y = I(strc->qWorldY) - gCamera.y;
    UpdateSpriteAnimation(s);
}

// (99.86%) https://decomp.me/scratch/pBsMo
// NOTE: Reg-swap
NONMATCH("asm/non_matching/game/stage/player__Task_SuperSonic_TagActionAnimUpdate.inc", void Task_SuperSonic_TagActionAnimUpdate(void))
{
    Player *p0 = &gPlayers[PLAYER_1];
    PlayerUnk148 *unk148 = p0->unk148.ptr;
    struct Task **t = &gCurTask;
    Strc_800FF68 *strc = TASK_DATA(*t);
    Sprite *s = &strc->s;
    Player *p;

    switch (strc->unkA) {
        case 0x0:
            if (unk148->a.unk0 >= 70) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGING);
                s->variant = 1;
                strc->unkA = 10;
            }
            break;
        case 10:
            if (unk148->a.unk0 >= 120) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGED);
                s->variant = 0;
                strc->unkA = 11;
            }
            break;
        case 11:
            if (unk148->a.unk0 >= 180) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGED);
                s->variant = 1;
                strc->unkA = 20;
            }
            break;
        case 20:
            if (unk148->a.unk0 >= 240) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGED);
                s->variant = 2;
                strc->unkA = 21;
            }
            break;
        case 21:
            if (unk148->a.unk0 >= 300) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGED);
                s->variant = 3;
                strc->unkA = 100;
            }
            break;
        case 100:
            if (unk148->a.unk0 >= 360) {
                s->anim = ANIM__ID(SA3, SUPER_TAG_ACTION_CHARGED);
                s->variant = 4;
                strc->unkA = 200;
            }
            break;
    }

    p = strc->p;
    strc->qWorldX = p->qWorldX;
    strc->qWorldY = p->qWorldY;

    if (CURRENT_GAME_MODE != GAME_MODE_MP_STORY_COOP) {
        if (gPlayers->charFlags.stateId != PAS__SUPER_SONIC__TAG_ACTION_0) {
            TaskDestroy(*t);
            return;
        }
    } else if (gStageData.playerIndex == 0) {
        if (p->unk26 != 1) {
            TaskDestroy(*t);
            return;
        }
    } else if (!((gStageData.buttonConfig.jump | gStageData.buttonConfig.attack | gStageData.buttonConfig.trick) & p->keyInput)
               || (0xA & p->unk14C.arr_u8[0])) {
        TaskDestroy(*t);
        return;
    }

    s->x = I(strc->qWorldX) - gCamera.x;
    s->y = I(strc->qWorldY) - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}
END_NONMATCH

bool32 sub_8010184(Sprite *s, s32 offsetX, s32 offsetY, s16 hbIndex, Player *p)
{
    Sprite2 *sprite = &p->spriteInfoBody->s;

    if (!(p->moveState & MOVESTATE_DEAD)) {
        if ((s->hitboxes[hbIndex].index != -1) && (sprite->hitboxes[0].index != -1)) {
            if (HB_COLLISION(offsetX, offsetY, s->hitboxes[hbIndex].b, I(p->qWorldX) + gCamera.unk6A, I(p->qWorldY),
                             sprite->hitboxes[0].b)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

bool32 sub_8010288(Sprite *s, s32 offsetX, s32 offsetY, s16 hbIndex, Player *p)
{
    Sprite2 *sprite = &p->spriteInfoBody->s;

    if (!(p->moveState & MOVESTATE_DEAD)) {
        if ((s->hitboxes[hbIndex].index != -1) && (sprite->hitboxes[1].index != -1)) {
            if (HB_COLLISION(offsetX, offsetY, s->hitboxes[hbIndex].b, I(p->qWorldX) + gCamera.unk6A, I(p->qWorldY),
                             sprite->hitboxes[1].b)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

void sub_801038C(Player *p, u8 arg1)
{
    if (p->framesInvulnerable <= 0) {
        p->unk48 = 1;
        if (p->charFlags.character == SONIC) {
            PlayerUnk148 *unk148 = p->unk148.ptr;
            if (arg1 == 1) {
                if (8 & p->unk14C.arr_u8[0]) {
                    unk148->a.unk8 = 0;
                    return;
                }
                p->framesInvulnerable = 120;

                SetPlayerCallback(p, sub_8010BBC);
            } else {
                SetPlayerCallback(p, sub_8010C04);
            }
        } else {
            PlayerUnk148 *unk148 = p->unk148.ptr;
            PlayerUnk148_A *unk148_A = &unk148->a;

            if (arg1 == 1) {
                if (8 & p->unk14C.arr_u8[0]) {
                    unk148_A->unk0 = 0;
                    return;
                }
                p->framesInvulnerable = 120;
                SetPlayerCallback(p, sub_8010D28);
                return;
            } else {
                SetPlayerCallback(p, sub_800F9C0);
            }
        }
    }
}

void sub_8010430(Player *p)
{
    PlayerUnk148 *temp_r5;
    s16 temp_r0_2;
    Sprite *s;
    s32 var_r0_2;
    s32 var_r8;
    s8 var_r0;

    temp_r5 = p->unk148.ptr;
    s = &temp_r5->d.s;
    var_r8 = 0;
    if ((CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) && (gStageData.playerIndex == PLAYER_1)) {
        switch (p->charFlags.animPattern) {
            case 0:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 0;
                break;
            case 2:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 9;
                break;
            case 3:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 0xA;
                break;
            case 1:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 1;
                break;
            case 4:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 0xB;
                break;
            case 5:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 0xC;
                break;
        }
    } else if (p->charFlags.stateId != temp_r5->d.someAnim0) {
        switch (p->charFlags.stateId) {
            case 300:
                s->anim = ANIM_EGGMAN_SIDE;
                s->variant = 0;
                break;
            case 301:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 9;
                s->variant = var_r0;
                break;
            case 302:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 0xA;
                s->variant = var_r0;
                break;
            case 303:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 1;
                s->variant = var_r0;
                break;
            case 304:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 0xB;
                s->variant = var_r0;
                break;
            case 305:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 2;
                s->variant = var_r0;
                break;
            case 306:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 0xC;
                s->variant = var_r0;
                break;
            case 307:
                s->anim = ANIM_EGGMAN_SIDE;
                var_r0 = 6;
                s->variant = var_r0;
                break;
        }
        temp_r5->d.someAnim0 = p->charFlags.stateId;
    }

    s->x = (I(p->qWorldX) - gCamera.x);
    s->y = (I(p->qWorldY) - gCamera.y);

    if (gStageData.unk4 == 1) {
        if (gStageData.unkBC & 1) {
            s->frameFlags |= SPRITE_FLAG(OBJ_MODE, 1);
        } else {
            s->frameFlags &= ~SPRITE_FLAG(OBJ_MODE, 1);
        }

        if (2 & gStageData.unkBC) {
            var_r8 = 1;
        }
    } else {
        s->frameFlags &= ~0x80;
    }
    UpdateSpriteAnimation(s);
    if (var_r8 == 0) {
        DisplaySprite(s);
    }
}

void sub_80105F0(Player *p)
{
    s16 *temp_r1;
    s16 *var_r1_2;
    s16 temp_r4;
    s16 var_r0;
    u32 temp_r0;

    if (p->charFlags.character == SONIC) {
        Player_800D880(p);
        p->moveState &= ~(MOVESTATE_COLLIDING_ENT | MOVESTATE_FACING_LEFT);
        p->moveState |= MOVESTATE_DEAD;
        p->charFlags.stateId = PAS__DIED;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = (p->moveState & MOVESTATE_80) ? -Q(2.625) : -Q(4.875);

        p->framesInvulnerable = TIME(0, 2);
        p->unk48 = 1;
        Player_PlaySong(p, SE_HIT_WITH_NO_RINGS);
        Player_PlaySong(p, VOICE__SONIC__WHOA);
        Player_BoostModeDisengage(p);
        SetPlayerCallback(p, sub_80106E0);
        sub_80106E0(p);
    } else {
        p->moveState |= MOVESTATE_DEAD;
        if ((gStageData.levelTimer == (MAX_COURSE_TIME - 1)) && (gStageData.unk2 == 0)) {
            p->framesInvulnerable = TIME(0, 10);
        } else {
            p->framesInvulnerable = TIME(0, 2);
        }
        p->unk48 = 1;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        SetPlayerCallback(p, sub_80107B4);
        sub_80107B4(p);
    }
    gStageData.rings = 0;
}

void sub_80106E0(Player *p)
{
    PlayerUnk148 *temp_r5;
    s32 var_r0;
    s32 var_r1;
    s32 var_r2;
    u8 prevLives;

    temp_r5 = p->unk148.ptr;
    if (gCamera.unk6A != 0) {
        var_r0 = p->qWorldX + Q(gCamera.unk6A) + Q(4.5);
        var_r1 = 0;
        p->qWorldX = var_r0 + var_r1;
    } else {
        if (gCamera.x == 0) {
            p->qWorldX -= 896;
        }
        var_r1 = Q(gCamera.unk6A);
        var_r0 = p->qWorldX;
        p->qWorldX = var_r0 + var_r1;
    }

    var_r2 = Q(3.5);
    if (p->charFlags.someIndex != 0x3) {
        if (gStageData.unk4 != 3) {
            var_r2 = 0;
        }
        p->qWorldX += p->qSpeedAirX + var_r2;
        p->qWorldY += p->qSpeedAirY;
    }
    sub_8016E50(p);
    sub_800FB94(p, 0);

    if (p->framesInvulnerable <= 0) {
        if (gStageData.lives == 0) {
            sub_8002414();
            SetPlayerCallback(p, Player_800DF9C);
            temp_r5->a.unk7 = 1;
        } else {
            gStageData.lives--;
            sub_8001D58(&sub_8002388, 0);
        }
    }
}

void sub_80107B4(Player *p)
{
    s32 temp_r3;
    s32 qPrevWorldX;
    s32 var_r0;

    qPrevWorldX = p->qWorldX;
    temp_r3 = qPrevWorldX - Q(1);
    p->qWorldX -= Q(1);

    if (gCamera.unk6A != 0) {
        p->qWorldX = temp_r3 + Q(gCamera.unk6A) + Q(4.5);
    } else {
        if (gCamera.x == 0) {
            p->qWorldX = qPrevWorldX - Q(4.5);
        }
        p->qWorldX = p->qWorldX + Q(gCamera.unk6A);
    }

    sub_8010430(p);
}

void Player_801080C(Player *p)
{
    PlayerUnk148 *temp_r1;

    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    temp_r1 = p->unk148.ptr;
    if (temp_r1->a.unkC != 0) {
        temp_r1->a.unkC--;
    } else {
        Player_BoostModeEngage(p);
    }
    if (gStageData.unk4 == 3) {
        gStageData.timer = 8;
        p->moveState &= ~MOVESTATE_IGNORE_INPUT;
        SetPlayerCallback(p, sub_800F2B0);
    }
}

void Player_801086C(Player *p)
{
    PlayerUnk148 *temp_r1;

    sub_8010E04(p);
    sub_800FC30(p);
    sub_8010E94(p);
    sub_800FABC(p);
    temp_r1 = p->unk148.ptr;
    if (temp_r1->a.unkC != 0) {
        temp_r1->a.unkC--;
    } else {
        Player_BoostModeEngage(p);
    }
    Player_800FE44(p);
    Player_800FED8(p);
}

void Player_80108B8(Player *p)
{
    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    sub_8010430(p);
    if (gStageData.unk4 == 3) {
        p->moveState &= ~MOVESTATE_IGNORE_INPUT;
        SetPlayerCallback(p, Player_80108FC);
    }
}

void Player_80108FC(Player *p)
{
    Player_800D880(p);
    p->charFlags.stateId = PAS__NEO_EGGMOBILE__A;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk26 = 0;
    p->unk48 = 0;

    if ((CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) && (gStageData.playerIndex == PLAYER_1)) {
        SetPlayerCallback(p, Player_8010F88);
        Player_8010F88(p);
        return;
    }
    SetPlayerCallback(p, sub_8010960);
    sub_8010960(p);
}

void sub_8010960(Player *p)
{
    sub_8010E04(p);
    sub_800FC30(p);
    sub_8010E94(p);
    sub_800FABC(p);
    Player_800FE44(p);
    sub_8010430(p);
}

void sub_801098C(Player *p)
{
    PlayerUnk148 *unk148;

    unk148 = p->unk148.ptr;
    p->charFlags.stateId = PAS__SUPER_SONIC__TAG_ACTION_0;
    unk148->a.unk0 = 0;
    unk148->a.unk2 = 0;
    SetPlayerCallback(p, sub_800F4A4);
    sub_800F4A4(p);
}

void Player_80109C0(Player *p)
{
    PlayerUnk148 *unk148 = p->unk148.ptr;

    p->charFlags.stateId = PAS__SUPER_SONIC__TAG_ACTION_1;
    p->qSpeedAirX = -Q(2);
    p->qSpeedAirY = 0;
    unk148->a.unk5 = 0x14;
    SetPlayerCallback(p, sub_800F55C);
    sub_800F55C(p);
}

void sub_80109FC(Player *p)
{
    p->unk148.ptr->b.unk8 = 0;
    p->unk14C.arr_u8[0] |= 4;
    sub_800FF68(p);
    SetPlayerCallback(p, sub_8010A3C);
    sub_8010A3C(p);
}

// TODO: Remove gotos!
void sub_8010A3C(Player *p)
{
    p->qWorldX = gPlayers->qWorldX + Q(48);
    p->qWorldY = gPlayers->qWorldY;

    if (gPlayers->charFlags.stateId == PAS__SUPER_SONIC__TAG_ACTION_0) {
        goto lbl;
    } else if (gPlayers->charFlags.stateId > PAS__SUPER_SONIC__TAG_ACTION_0) {
        if (gPlayers->charFlags.stateId == PAS__SUPER_SONIC__TAG_ACTION_1) {
            SetPlayerCallback(p, Player_8010AA0);
            goto lbl;
        }
    }

    p->unk14C.arr_u8[0] &= 0xFB;
    SetPlayerCallback(p, Player_80108FC);

lbl:

    sub_8010430(p);
}

void Player_8010AA0(Player *p)
{
    PlayerUnk148 *unk148 = p->unk148.ptr;

    p->charFlags.stateId = PAS__NEO_EGGMOBILE__E;
    unk148->b.unk8 = 1;
    p->qSpeedAirX = Q(8);
    p->qSpeedAirY = 0;
    m4aSongNumStart(SE_543);
    SetPlayerCallback(p, sub_8010AE4);
    sub_8010AE4(p);
}

void sub_8010AE4(Player *p)
{
    PlayerUnk148 *unk148;
    s16 temp_r1;
    u8 *temp_r2;

    unk148 = p->unk148.ptr;
    sub_8010E04(p);
    if (p->qSpeedAirX != 0) {
        p->qSpeedAirX -= Q(0.25);
    } else {
        // NOTE: union variant b might not  be correct!
        unk148->b.unk8 = 0;
        p->unk14C.arr_u8[0] &= 0xFB;
        SetPlayerCallback(p, Player_80108FC);
    }
    sub_8010E94(p);
    sub_800FABC(p);
    sub_8010430(p);
}

void sub_8010B3C(Player *p)
{
    p->unk148.ptr->b.unk8 = 0;
    p->unk14C.arr_u8[0] &= ~4;
    p->qSpeedAirX = -Q(8);
    p->qSpeedAirY = 0;
    SetPlayerCallback(p, sub_8010B7C);
    sub_8010B7C(p);
}

void sub_8010B7C(Player *p)
{
    sub_8010E04(p);
    if (p->qSpeedAirX != 0) {
        p->qSpeedAirX += Q(0.5);
    } else {
        SetPlayerCallback(p, Player_80108FC);
    }
    sub_8010E94(p);
    sub_800FABC(p);
    sub_8010430(p);
}

void sub_8010BBC(Player *p)
{
    p->charFlags.stateId = PAS__SUPER_SONIC__MOVE_3;
    p->qSpeedAirX = -Q(4);
    p->qSpeedAirY = +Q(0);
    m4aSongNumStart(SE_578);
    p->unk14C.arr_u8[0] |= 2;
    SetPlayerCallback(p, sub_800F5C8);
    sub_800F5C8(p);
}

void sub_8010C04(Player *p)
{
    PlayerUnk148 *temp_r2 = p->unk148.ptr;
    p->charFlags.stateId = PAS__SUPER_SONIC__PARALYSED;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    temp_r2->a.unk8 = 0xF0;
    temp_r2->a.unkA = 0;
    m4aSongNumStart(SE_578);
    p->unk14C.arr_u8[0] |= 8;
    SetPlayerCallback(p, sub_800F634);
    sub_800F634(p);
}

void sub_8010C58(Player *p)
{
    if (p->charFlags.character == SONIC) {
        SetPlayerCallback(p, sub_8010C98);
    } else {
        SetPlayerCallback(p, sub_8010B3C);
    }
}

void sub_8010C88(Player *p) { SetPlayerCallback(p, sub_800F6C8); }

void sub_8010C98(Player *p)
{
    p->unk14C.arr_u8[0] &= ~1;
    p->qSpeedAirX = -Q(8);
    p->qSpeedAirY = 0;
    SetPlayerCallback(p, sub_8010CD0);
    sub_8010CD0(p);
}

void sub_8010CD0(Player *p)
{
    PlayerUnk148 *temp_r1;

    sub_8010E04(p);
    if (p->qSpeedAirX != 0) {
        p->qSpeedAirX += Q(0.5);
    } else {
        SetPlayerCallback(p, sub_800F2B0);
    }
    sub_8010E94(p);
    sub_800FABC(p);
    temp_r1 = p->unk148.ptr;

    if (temp_r1->a.unkC != 0) {
        temp_r1->a.unkC--;
    } else {
        Player_BoostModeEngage(p);
    }
}

void sub_8010D28(Player *p)
{
    p->charFlags.stateId = PAS__NEO_EGGMOBILE__F;
    p->qSpeedAirX = -Q(4);
    p->qSpeedAirY = 0;
    m4aSongNumStart(SE_578);
    p->unk14C.arr_u8[0] |= 2;
    SetPlayerCallback(p, sub_8010D70);
    sub_8010D70(p);
}

void sub_8010D70(Player *p)
{
    p->unk26 -= 0x10;
    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    if ((s32)p->framesInvulnerable <= TIME(0, 1)) {
        p->unk14C.arr_u8[0] &= 0xFD;
        SetPlayerCallback(p, Player_80108FC);
    }
    sub_8010430(p);
}

void sub_8010DC4(Player *p)
{
    PlayerUnk148 *temp_r2;

    temp_r2 = gPlayers->unk148.ptr;
    p->unk26 = 1;
    temp_r2->a.unk0 = 0;
    temp_r2->a.unk2 = 0;
    sub_800FF68(p);
    SetPlayerCallback(p, sub_800F838);
    sub_800F838(p);
}

void sub_8010E04(Player *p)
{
    s32 qWorldX;

    if (gCamera.unk6A != 0) {
        qWorldX = p->qWorldX + Q(gCamera.unk6A);
        p->qWorldX = qWorldX + Q(4.5);
    } else {
        if (gCamera.x == 0) {
            p->qWorldX -= Q(3.5);
        }

        p->qWorldX += Q(gCamera.unk6A);
    }
}

void sub_8010E4C(Player *p)
{
    s32 qWorldX;

    if (gCamera.unk6A != 0) {
        qWorldX = p->qWorldX + Q(gCamera.unk6A);
        p->qWorldX = qWorldX + Q(4.0);
    } else {
        if (gCamera.x == 0) {
            p->qWorldX -= Q(4.0);
        }

        p->qWorldX += Q(gCamera.unk6A);
    }
}

void sub_8010E94(Player *p)
{
    s32 var_r3;

    var_r3 = Q(3.5);
    if (p->charFlags.someIndex != 3) {
        if (gStageData.unk4 != 3) {
            var_r3 = 0;
        }
        p->qWorldX += p->qSpeedAirX + var_r3;
        p->qWorldY += p->qSpeedAirY;
    }
}

void sub_8010ED0(Player *p)
{
    s32 var_r3;

    var_r3 = Q(4.0);
    if (p->charFlags.someIndex != 3) {
        if (gStageData.unk4 != 3) {
            var_r3 = 0;
        }
        p->qWorldX += p->qSpeedAirX + var_r3;
        p->qWorldY += p->qSpeedAirY;
    }
}

void sub_8010F0C(Player *p)
{
    PlayerUnk148 *unk148;

    unk148 = p->unk148.ptr;
    if ((s16)unk148->a.unkC != 0) {
        unk148->a.unkC -= 1;
        return;
    }
    Player_BoostModeEngage(p);
}

void TaskDestructor_8010F34(Task *t) { }

void sub_8010F38(Player *p)
{
    PlayerUnk148 *unk148;
    s16 var_r0;

    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    unk148 = p->unk148.ptr;
    if (unk148->a.unkC != 0) {
        unk148->a.unkC--;
    } else {
        Player_BoostModeEngage(p);
    }

    if (p->charFlags.animPattern == 0) {
        p->charFlags.stateId = PAS__SUPER_SONIC__MOVE_3;
    } else {
        p->charFlags.stateId = PAS__NONE;
    }
}

void Player_8010F88(Player *p)
{
    PlayerUnk148 *temp_r5;
    PlayerUnk148 *temp_r6;

    temp_r5 = gPlayers->unk148.ptr;
    temp_r6 = p->unk148.ptr;
    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    if (p->unk26 != 0) {
        temp_r6->b.unk8 = 0;
        temp_r5->a.unk0 = 0;
        temp_r5->a.unk2 = 0;
        sub_800FF68(p);
        SetPlayerCallback(p, sub_800F920);
    }
    sub_8010430(p);
}

void sub_8010FE0(Player *p)
{
    PlayerUnk148 *unk148;
    u8 temp_r0;

    unk148 = p->unk148.ptr;
    sub_8010E04(p);
    sub_8010E94(p);
    sub_800FABC(p);
    temp_r0 = p->unk26;
    if (temp_r0 == 0) {
        unk148->b.unk8 = temp_r0;
        SetPlayerCallback(p, Player_8010F88);
    }
    sub_8010430(p);
}

s32 sub_8011024(s16 arg0, Player *p, u8 *arg2, u32 *arg3)
{
    u8 dummyArg2;
    u32 dummyArg3;
    s32 temp_r2;
    u16 tempArg0;
    u16 var_r0;
    s32 tempArg2;

    tempArg0 = arg0;
    if (arg2 == NULL) {
        arg2 = &dummyArg2;
    }
    if (arg3 == NULL) {
        arg3 = &dummyArg3;
    }
    if ((tempArg0 != 2) && sub_80114CC(p)) {
        *arg2 = 0;
        *arg3 = 0;
        p->qSpeedGround = p->qSpeedAirX;

        if (p->moveState & MOVESTATE_2) {
            SetPlayerCallback(p, Player_800891C);
        } else {
            SetPlayerCallback(p, Player_8005380);
        }
        return 0;
    }
    switch (tempArg0) {
        case 0:
            var_r0 = 0;
            temp_r2 = sub_80110E8(var_r0, p, arg2, arg3);
            break;
        case 1:
            var_r0 = 1;
            temp_r2 = sub_80110E8(var_r0, p, arg2, arg3);
            break;
        case 2:
            var_r0 = 2;
            temp_r2 = sub_80110E8(var_r0, p, arg2, arg3);
            break;
        case 3:
            var_r0 = 3;
            temp_r2 = sub_80110E8(var_r0, p, arg2, arg3);
            break;
        default:
            return 0;
    }

    tempArg2 = *arg2;
    if (1 & tempArg2) {
        *arg2 = 0;
    } else if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        s32 v = (0 - 128) - tempArg2;
        *arg2 = v;
    }
    return temp_r2;
}

s32 sub_80110E8(u16 arg0, Player *p, u8 *arg2, u32 *arg3)
{
    u8 sp08;
    u8 sp09;
    u8 sp0A;
    u32 sp0C;
    s32 sp18;
    s32 var_r1;
    s32 var_r8;
    s32 var_r5;
    s16 worldX;
    s16 worldY;
    u32 var_r2;

    if (arg2 == NULL) {
        arg2 = &sp08;
    }
    if (arg3 == NULL) {
        arg3 = &sp0C;
    }
    worldX = I(p->qWorldX);
    worldY = I(p->qWorldY);
    switch (arg0) {
        case 0: {
            s32 px, px2, py, py2;
            s32 tempX = worldX - 2;
            px = tempX - p->spriteOffsetX;
            py = worldY - p->spriteOffsetY;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r8 = SA2_LABEL(sub_801E4E4)(px, py, var_r2, -8, &sp09, SA2_LABEL(sub_801ED24));

            px2 = tempX - p->spriteOffsetX;
            py2 = worldY + p->spriteOffsetY;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r5 = SA2_LABEL(sub_801E4E4)(px2, py2, var_r2, -8, &sp0A, SA2_LABEL(sub_801ED24));
            break;
        }
        case 1: {
            s32 py, px, py2, px2;
            s32 tempX = worldX + 2;
            px = tempX + p->spriteOffsetX;
            py = worldY - p->spriteOffsetY;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r8 = SA2_LABEL(sub_801E4E4)(px, py, var_r2, +8, &sp09, SA2_LABEL(sub_801ED24));

            px2 = tempX + p->spriteOffsetX;
            py2 = worldY + p->spriteOffsetY;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r5 = SA2_LABEL(sub_801E4E4)(px2, py2, var_r2, +8, &sp0A, SA2_LABEL(sub_801ED24));
            break;
        }
        case 2: {
            s32 py, px, py2, px2;
            py = worldY - p->spriteOffsetY;
            px = (worldX - 2);
            px -= p->spriteOffsetX;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r8 = SA2_LABEL(sub_801E4E4)(py, px, var_r2, -8, &sp09, SA2_LABEL(sub_801EE64));

            py2 = worldY - p->spriteOffsetY;
            px2 = worldX + 2;
            px2 += p->spriteOffsetX;
            var_r2 = p->layer;
            if (p->qSpeedAirY < Q(3)) {
                var_r2 |= 0x80;
            }
            var_r5 = SA2_LABEL(sub_801E4E4)(py2, px2, var_r2, -8, &sp0A, SA2_LABEL(sub_801EE64));
            break;
        }
        case 3: {
            s32 py, px, py2, px2;
            py = worldY + p->spriteOffsetY;
            px = (worldX - 2);
            px -= p->spriteOffsetX;
            var_r2 = p->layer;
            if (p->qSpeedAirY < 0) {
                var_r2 |= 0x80;
            }
            var_r8 = SA2_LABEL(sub_801E4E4)(py, px, var_r2, +8, &sp09, SA2_LABEL(sub_801EE64));

            py2 = worldY + p->spriteOffsetY;
            px2 = worldX + 2;
            px2 += p->spriteOffsetX;
            var_r2 = p->layer;
            if (p->qSpeedAirY < 0) {
                var_r2 |= 0x80;
            }

            var_r5 = SA2_LABEL(sub_801E4E4)(py2, px2, var_r2, +8, &sp0A, SA2_LABEL(sub_801EE64));
            break;
        }
    }
    if (var_r8 < var_r5) {
        var_r1 = var_r8;
        *arg2 = sp09;
        *arg3 = var_r5;
    } else {
        var_r1 = var_r5;
        *arg2 = sp0A;
        *arg3 = var_r8;
    }
    return var_r1;
}

// NOTE: Basically identical to sub_8011434()!
s16 sub_801139C(Player *p)
{
    s32 param;
    u8 var_r0_2;
    s8 var_r3 = 0;

    if (0x20 & p->moveState) {
        p->charFlags.unk29 = 0;
        p->charFlags.unk28 = 0;
    } else {
        var_r3 = p->unk26;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r3 = ((s32)(0 - ((var_r3 << 0x18) + 0x40000000)) >> 0x18) - 0x40;
        }

        if (var_r3 + 0x20 > 0) {
            if (var_r3 <= 0) {
                var_r3 += 0x20;
            } else {
                var_r3 += 0x1F;
            }
        } else if (var_r3 > 0) {
            var_r3 += 0x20;
        } else {
            var_r3 += 0x1F;
        }

        switch ((u8)var_r3 >> 6) {
            case 0:
                param = 0;
                break;
            case 1:
                param = 2;
                break;
            case 2:
                param = 1;
                break;
            case 3:
                param = 3;
                break;
            default:
                goto ret0;
        }

        return sub_80116A4(param, p);
    }
    {
    ret0:
        return 0;
    }
}

// NOTE: Basically identical to sub_801139C()!
s16 sub_8011434(Player *p)
{
    s32 param;
    u8 var_r0_2;
    s8 var_r3 = 0;

    if (0x20 & p->moveState) {
        p->charFlags.unk29 = 0;
        p->charFlags.unk28 = 0;
    } else {
        var_r3 = p->unk26;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r3 = ((s32)(0 - ((var_r3 << 0x18) + 0x40000000)) >> 0x18) - 0x40;
        }

        if (var_r3 + 0x20 > 0) {
            if (var_r3 <= 0) {
                var_r3 += 0x20;
            } else {
                var_r3 += 0x1F;
            }
        } else if (var_r3 > 0) {
            var_r3 += 0x20;
        } else {
            var_r3 += 0x1F;
        }

        switch ((u8)var_r3 >> 6) {
            case 0:
                param = 0;
                break;
            case 1:
                param = 2;
                break;
            case 2:
                param = 1;
                break;
            case 3:
                param = 3;
                break;
            default:
                goto ret0;
        }

        return sub_8011978(param, p);
    }
    {
    ret0:
        return 0;
    }
}

u16 sub_80114CC(Player *p)
{
    s16 outYPos;
    s16 temp_r6;
    u32 mask;

    if (gCamera.unk69 == 0) {
        return 0U;
    }
    temp_r6 = I(p->qWorldY);
    IsInWater(I(p->qWorldX), (p->spriteOffsetY + I(p->qWorldY)), &outYPos);
    mask = ~3;
    temp_r6 = (u16)temp_r6 & mask;
    outYPos = (outYPos - p->spriteOffsetY) & mask;
    if ((temp_r6 == outYPos) && (p->qSpeedAirY >= 0)) {
        if ((u8)(p->unk26 + 24) <= 48) {
            if ((!(p->moveState & MOVESTATE_IN_AIR) && (ABS(p->qSpeedGround) >= Q(4)))
                || ((p->moveState & MOVESTATE_IN_AIR) && ((ABS(p->qSpeedAirX) >= Q(4)) && (ABS(p->qSpeedAirY) <= Q(1.5))))) {
                sub_80116A4(0, p);
                if (p->qWorldY >= Q(outYPos)) {
                    if (!(p->moveState & MOVESTATE_1000)) {
                        p->moveState |= MOVESTATE_1000;
                        Player_8017364(p);
                        Player_PlaySong(p, SE_281);
                    }
                    Player_PlayOrContinueSong(p, SE_281);
                    p->qWorldY = Q(outYPos);
                    p->unk26 = 0;
                    p->moveState &= ~MOVESTATE_IN_AIR;
                    return 1U;
                }
                if (p->moveState & MOVESTATE_1000) {
                    Player_StopSong(p, SE_281);
                }

                p->moveState &= ~MOVESTATE_1000;
                return 0;
            }
        }
    }

    if ((temp_r6 >= outYPos) && (temp_r6 <= (outYPos + 8)) && ((PDA_80000 | PDA_100000) & p->actions)) {
        if (p->moveState & MOVESTATE_IN_AIR) {
            if (p->actions & PDA_80000) {
                SetPlayerCallback(p, sub_801A504);
            } else {
                SetPlayerCallback(p, sub_801C234);
            }
        }
        Player_StopSong(p, SE_281);
        p->moveState |= MOVESTATE_1000;
        p->moveState &= ~MOVESTATE_IN_AIR;
        return 0U;
    } else {
        if (p->moveState & MOVESTATE_1000) {
            p->moveState &= ~MOVESTATE_1000;
            Player_StopSong(p, SE_281);
        }

        return 0U;
    }
}

s16 sub_80116A4(s16 arg0, Player *p)
{
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 var_r0;
    s32 var_r0_3;
    s32 var_r2;
    s32 var_r3;
    u8 var_r0_n;
    u8 var_r6;
    s32 a;
    s32 b;
    s32 ispC;
    s32 isp10;
    spC = p->qWorldX;
    sp10 = p->qWorldY;
    sp14 = (s32)p->layer;
    var_r2 = +2;
    switch (arg0) {
        case 0:
            isp10 = I(sp10);
            a = isp10 + p->spriteOffsetY;
            ispC = I(spC);
            b = ispC - 2;
            b -= p->spriteOffsetX;
            sp18 = SA2_LABEL(sub_801E4E4)(a, b, sp14, 8, &p->charFlags.unk28, SA2_LABEL(sub_801EE64));
            var_r3 = SA2_LABEL(sub_801E4E4)(isp10 + p->spriteOffsetY, (ispC += 2) + p->spriteOffsetX, sp14, 8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801EE64));
            break;

        case 1:
            sp18 = SA2_LABEL(sub_801E4E4)(I(sp10) - p->spriteOffsetY, ((+(I(spC) & 0xFFFFFFFFFFFFFFFF)) + 2) + p->spriteOffsetX, sp14, -8,
                                          &p->charFlags.unk28, SA2_LABEL(sub_801EE64));
            var_r3 = SA2_LABEL(sub_801E4E4)(I(sp10) - p->spriteOffsetY, ((-2) - p->spriteOffsetX) + I(spC), sp14, -8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801EE64));
            break;

        case 2:
            sp18 = SA2_LABEL(sub_801E4E4)(I(spC) - p->spriteOffsetY, ((-2) - p->spriteOffsetX) + I(sp10), sp14, -8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801ED24));
            var_r3 = SA2_LABEL(sub_801E4E4)(I(spC) - p->spriteOffsetY, (var_r2 + I(sp10)) + p->spriteOffsetX, sp14, -8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801ED24));
            break;

        case 3:
            sp18 = SA2_LABEL(sub_801E4E4)(I(spC) + p->spriteOffsetY, (var_r2 + I(sp10)) + p->spriteOffsetX, sp14, 8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801ED24));
            var_r3 = SA2_LABEL(sub_801E4E4)(I(spC) + p->spriteOffsetY, ((-2) - p->spriteOffsetX) + I(sp10), sp14, 8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801ED24));
            break;

        default:
            return 0;
    }

    var_r2 = var_r3;
    if (var_r2 > sp18) {
        var_r2 = sp18;
    }
    if (var_r2 != 0) {
        if (var_r2 < 0) {
            if (var_r2 >= (-14)) {
                switch (arg0) {
                    case 0:
                        sp10 += Q(var_r2);
                        break;

                    case 1:
                        sp10 -= Q(var_r2);
                        break;

                    case 2:
                        spC -= Q(var_r2);
                        break;

                    case 3:
                        spC += Q(var_r2);
                        break;
                }

            } else {
                return 0;
            }
        } else {
            if (!(arg0 & 2)) {
                var_r0 = p->qSpeedAirX;
            } else {
                var_r0 = p->qSpeedAirY;
            }
            var_r0_3 = I(ABS(var_r0)) + 3;
            if (var_r0_3 > 11) {
                var_r0_3 = 11;
            }
            if (var_r2 <= var_r0_3) {
                switch (arg0) {
                    case 0:
                        sp10 += Q(var_r2);
                        break;

                    case 1:
                        sp10 -= Q(var_r2);
                        break;

                    case 2:
                        spC -= Q(var_r2);
                        break;

                    case 3:
                        spC += Q(var_r2);
                        break;
                }

            } else {
                return 1;
            }
        }
    }
block_43:
    if (sp18 < var_r3) {
        var_r0_n = p->charFlags.unk28;
    } else {
        var_r0_n = p->charFlags.unk29;
    }

    var_r6 = var_r0_n;
    if (!(((s16)arg0) & 2)) {
        p->qWorldY = sp10;
    } else {
        p->qWorldX = spC;
    }
    if (!(1 & var_r6)) {
        p->unk26 = var_r6;
        if (p->moveState & 0x00010000) {
            var_r6 = p->unk26;
            var_r6 = ((u32)(0 - ((var_r6 + 0x40) << 0x18))) >> 0x18;
            p->unk26 = var_r6 - 0x40;
        }
    }
    return 0;
}

// (87.57%) https://decomp.me/scratch/0sHHf
NONMATCH("asm/non_matching/game/stage/player__sub_8011978.inc", s16 sub_8011978(s16 arg0, Player *p))
{
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 var_r0_2;
    s32 var_r2;
    u8 temp_r1;
    u8 var_r6;
    u8 var_r0_n;

    spC = p->qWorldX;
    sp10 = p->qWorldY;
    temp_r1 = p->layer;
    sp8 = (u16)arg0;
    switch (arg0) {
        case 0:
            sp14 = SA2_LABEL(sub_801E4E4)(I(sp10) + p->spriteOffsetY, +I(spC) - 2 - p->spriteOffsetX, temp_r1, +8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801EE64));
            var_r2 = SA2_LABEL(sub_801E4E4)(I(sp10) + p->spriteOffsetY, +I(spC) + 2 + p->spriteOffsetX, temp_r1, +8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801EE64));
            break;
        case 1:
            sp14 = SA2_LABEL(sub_801E4E4)(I(sp10) - p->spriteOffsetY, +2 + I(spC) + p->spriteOffsetX, temp_r1, -8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801EE64));
            var_r2 = SA2_LABEL(sub_801E4E4)(I(sp10) - p->spriteOffsetY, -2 + I(spC) - p->spriteOffsetX, temp_r1, -8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801EE64));
            break;
        case 2:
            sp14 = SA2_LABEL(sub_801E4E4)(I(spC) - p->spriteOffsetY, +I(sp10) - 2 - p->spriteOffsetX, temp_r1, -8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801ED24));
            var_r2 = SA2_LABEL(sub_801E4E4)(I(spC) - p->spriteOffsetY, +I(sp10) + 2 + p->spriteOffsetX, temp_r1, -8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801ED24));
            break;
        case 3:
            sp14 = SA2_LABEL(sub_801E4E4)(I(spC) + p->spriteOffsetY, +2 + I(sp10) + p->spriteOffsetX, temp_r1, +8, &p->charFlags.unk28,
                                          SA2_LABEL(sub_801ED24));
            var_r2 = SA2_LABEL(sub_801E4E4)(I(spC) + p->spriteOffsetY, -2 - p->spriteOffsetX + I(sp10), temp_r1, +8, &p->charFlags.unk29,
                                            SA2_LABEL(sub_801ED24));
            break;
    }

    var_r0_2 = var_r2;

    if (var_r0_2 > sp14) {
        var_r0_2 = sp14;
    }
    if (var_r0_2 != 0) {
        switch (arg0) {
            case 0:
                sp10 += Q(var_r0_2);
                break;
            case 1:
                sp10 -= Q(var_r0_2);
                break;
            case 2:
                spC -= Q(var_r0_2);
                break;
            case 3:
                spC += Q(var_r0_2);
                break;
        }
    }

    if (sp14 < var_r0_2) {
        var_r0_n = p->charFlags.unk28;
    } else {
        var_r0_n = p->charFlags.unk29;
    }
    var_r6 = var_r0_n;

    if (!(arg0 & 2)) {
        p->qWorldY = sp10;
    } else {
        p->qWorldX = spC;
    }
    if (!(1 & var_r6)) {
        p->unk26 = var_r6;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r6 = p->unk26;
            var_r6 = ((u32)(0 - ((var_r6 + 0x40) << 0x18)) >> 0x18);
            p->unk26 = var_r6 - 0x40;
        }
    }
    return 0;
}
END_NONMATCH

// (94.17%) https://decomp.me/scratch/EeIHZ
NONMATCH("asm/non_matching/game/stage/player__sub_8011BFC.inc", s32 sub_8011BFC(u8 arg0, Player *p))
{
    s32 worldY;
    s32 worldX;
    s8 var_r0;
    s8 var_r0_2;
    s32 var_r1;
    s32 var_r3;
    u8 var_r2;
    s32 temp;
    s32 r1;
    s32 r2;

    worldX = I(p->qWorldX);
    worldY = I(p->qWorldY);
    p->charFlags.unk29 = arg0;
    var_r3 = (s8)arg0;
    p->charFlags.unk28 = arg0;
    var_r0 = (arg0 + 0x20);
    arg0 += (((var_r0 > 0) && (var_r3 > 0)) || ((var_r0 <= 0) && (var_r3 <= 0))) ? 0x1F : 0x20;

    switch (arg0 >> 6) {
        case 0: {
            s32 p0 = +2 + worldY;
            return SA2_LABEL(sub_801E4E4)(p0 + p->spriteOffsetX, worldX, p->layer, +8, NULL, SA2_LABEL(sub_801EE64));
        } break;

        case 2: {
            s32 p0 = -2 + worldY;
            return SA2_LABEL(sub_801E4E4)(p0 - p->spriteOffsetX, worldX, p->layer, -8, NULL, SA2_LABEL(sub_801EE64));
        } break;

        case 1: {
            s32 p0 = -2 + worldX;
            return SA2_LABEL(sub_801E4E4)(p0 - p->spriteOffsetX, worldY, p->layer, -8, NULL, SA2_LABEL(sub_801ED24));
        } break;

        case 3: {
            s32 p0 = worldX + 2;
            return SA2_LABEL(sub_801E4E4)(p0 + p->spriteOffsetX, worldY, p->layer, +8, NULL, SA2_LABEL(sub_801ED24));
        } break;
        default:
            return 0;
    }
}
END_NONMATCH

// TODO: Fake-match!
void sub_8011D08(Player *p)
{
    s8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 temp_r1_2;
    s32 var_r1;
    s32 temp_r0;
    s32 var_r0;
    s32 var_r2_3;
    s32 var_r2_4;
    s8 *temp_r1;
    s32 var_r0_2;
    u8 temp_r2;
#ifndef NON_MATCHING
    register s32 temp_r0_2 asm("r0");
    register s32 var_r3 asm("r3");
    register s32 temp_r5 asm("r5");
#else
    s32 temp_r0_2;
    s32 var_r3;
    s32 temp_r5;
#endif
    u8 var_r2;
    u8 var_r2_2;
    s32 worldX, worldY;

    temp_r5 = p->layer;
    worldX = -3 - p->spriteOffsetX + I(p->qWorldX);
    worldY = I(p->qWorldY);
    var_r2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80;
        var_r2 |= temp_r5;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    var_r2_4 = temp_r0;
    if (var_r2_4 <= 0) {
        p->qWorldX -= Q(var_r2_4);
        p->qSpeedAirX = 0;
    }
    temp_r0_2 = I(p->qWorldX);
    temp_r0_2 += 3;
    var_r1 = p->spriteOffsetX;
    var_r3 = temp_r0_2 + var_r1;
    worldY = I(p->qWorldY);
    var_r2_2 = temp_r5;
    if ((s32)p->qSpeedAirY < Q(3)) {
        var_r2_2 |= 0x80;
    }
    temp_r0_2 = SA2_LABEL(sub_801E4E4)(var_r3, worldY, (s32)var_r2_2, 8, NULL, SA2_LABEL(sub_801ED24));
    var_r2_4 = temp_r0_2;
    if (var_r2_4 <= 0) {
        p->qWorldX += Q(var_r2_4);
        p->qSpeedAirX = 0;
    }
    pSpC = &spC;
    var_r2_3 = 1;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r2_3 = 0;
    }
    if (var_r2_3 == 0) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_4 = var_r0;
    if (var_r2_4 < 0) {
        p->unk26 = sp8;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_4 = -var_r2_4;
        }
        p->qWorldY += var_r2_4 << 8;
        sub_8012F10(p);
        temp_r2 = sp8;
        if ((temp_r2 + 0x20) & 0x40) {
            p->qSpeedAirX = 0;
            if ((s32)p->qSpeedAirY > Q(11.8125)) {
                p->qSpeedAirY = Q(11.8125);
            }
            goto block_22;
        }
        temp_r1_2 = (temp_r2 + 0x10) & 0x20;
        if (temp_r1_2 == 0) {
            p->qSpeedAirY = 0;
            p->qSpeedGround = p->qSpeedAirX;
        } else {
            p->qSpeedAirY >>= 1;
        block_22:
            var_r1 = ABS(p->qSpeedAirY);
            p->qSpeedGround = var_r1;
            if (sp8 < 0) {
                p->qSpeedGround = -var_r1;
            }
        }
    }
}

// (95.85%) https://decomp.me/scratch/HDLzj
NONMATCH("asm/non_matching/game/stage/player__sub_8011E70.inc", void sub_8011E70(Player *p))
{
    u8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r2_3;
    u8 temp_r2;
    s32 temp_r6;
    s32 worldX, worldY;
    u8 var_r2;
    u8 var_r2_2;
    s32 var_r2_m;
    s32 var_r2_n;

    temp_r6 = p->layer;
    temp_r5 = p->moveState & 0x80000;
    if (temp_r5 != 0) {
        sub_8016E70(p);
        return;
    }

    worldX = -3 - p->spriteOffsetX + I(p->qWorldX);
    worldY = I(p->qWorldY);
    var_r2 = temp_r6;
    if (p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80;
        var_r2 |= temp_r6;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    var_r2_m = temp_r0;
    if (var_r2_m <= 0) {
        p->qWorldX -= Q(var_r2_m);
        p->qSpeedAirX = Q(0);
    }
    temp_r0 = I(p->qWorldX);
    temp_r0 += 3;
    worldX = temp_r0 + p->spriteOffsetX;
    worldY = I(p->qWorldY);
    var_r2_2 = temp_r6;
    if (p->qSpeedAirY < Q(3)) {
        var_r2_2 |= 0x80;
    }
    temp_r0_2 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2_2, 8, NULL, SA2_LABEL(sub_801ED24));
    var_r2_n = temp_r0_2;
    if (var_r2_n <= 0) {
        p->qWorldX += Q(var_r2_n);
        p->qSpeedAirX = Q(0);
    }
    pSpC = &spC;
    if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_3 = var_r0;
    if (var_r2_3 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_3 = 0 - var_r2_3;
        }
        p->qWorldY -= var_r2_3 << 8;
        temp_r2 = sp8;
        if (((temp_r2 + 0x20) & 0x40) && ((s32)((s8)sp8 - 0x40) > 0)) {
            p->unk26 = temp_r2;
            sub_8012F10(p);
            p->qSpeedGround = ABS(p->qSpeedAirY);
            return;
        }
        p->qSpeedAirY = 0;
    }
}
END_NONMATCH

// Very close to sub_8012118
// (93.50%) https://decomp.me/scratch/kE8GO
NONMATCH("asm/non_matching/game/stage/player__sub_8011FB8.inc", void sub_8011FB8(Player *p))
{
    u8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r1;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 temp_r0;
    u8 var_r2;
    u32 moveState;

    temp_r0 = p->layer;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r0 = -3 - p->spriteOffsetX + I(p->qWorldX);
        var_r1 = I(p->qWorldY);
        var_r2 = temp_r0;
        temp_r0_2 = SA2_LABEL(sub_801E4E4)(var_r0, var_r1, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    } else {
        var_r0 = -3 - p->spriteOffsetX + I(p->qWorldX);
        var_r1 = I(p->qWorldY);
        var_r2 = temp_r0;
        if (p->qSpeedAirY < Q(3)) {
            var_r2 |= 0x80;
        }
        temp_r0_2 = SA2_LABEL(sub_801E4E4)(var_r0, var_r1, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    }
    var_r2_2 = temp_r0_2;
    if (var_r2_2 <= 0) {
        p->qWorldX -= Q(var_r2_2);
        p->qSpeedAirX = 0;
        p->qSpeedGround = p->qSpeedAirY;
    }

    moveState = p->moveState & 0x10000;
    pSpC = &spC;
    if (moveState == 0) {
        var_r0_2 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0_2 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_2 = var_r0_2;
    if (var_r2_2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_2 = -var_r2_2;
        }
        p->qWorldY -= Q(var_r2_2);
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY = 0;
        }
    } else if (p->qSpeedAirY >= 0) {
        pSpC = &spC;
        var_r2_3 = 1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_3 = 0;
        }
        if (var_r2_3 == 0) {
            var_r0_3 = sub_8011024(2, p, &sp8, pSpC);
        } else {
            var_r0_3 = sub_8011024(3, p, &sp8, pSpC);
        }
        var_r2_4 = var_r0_3;
        if (var_r2_4 <= 0) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r2_4 = 0 - var_r2_4;
            }
            p->qWorldY += var_r2_4 << 8;
            p->unk26 = sp8;
            sub_8012F10(p);
            p->qSpeedAirY = 0;
            p->qSpeedGround = p->qSpeedAirX;
        }
    }
}
END_NONMATCH

// Very close to sub_8011FB8
// (83.60%) https://decomp.me/scratch/nAeTi
NONMATCH("asm/non_matching/game/stage/player__sub_8012118.inc", void sub_8012118(Player *p))
{
    u8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r1;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 temp_r0;
    u8 var_r2;
    u32 moveState;

    temp_r0 = p->layer;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r0 = +3 + p->spriteOffsetX + I(p->qWorldX);
        var_r1 = I(p->qWorldY);
        var_r2 = temp_r0;
        temp_r0_2 = SA2_LABEL(sub_801E4E4)(var_r0, var_r1, var_r2, +8, NULL, SA2_LABEL(sub_801ED24));
    } else {
        var_r0 = +3 + p->spriteOffsetX + I(p->qWorldX);
        var_r1 = I(p->qWorldY);
        var_r2 = temp_r0;
        if (p->qSpeedAirY < Q(3)) {
            var_r2 |= 0x80;
        }
        temp_r0_2 = SA2_LABEL(sub_801E4E4)(var_r0, var_r1, var_r2, +8, NULL, SA2_LABEL(sub_801ED24));
    }
    var_r2_2 = temp_r0_2;
    if (var_r2_2 <= 0) {
        p->qWorldX += Q(var_r2_2);
        p->qSpeedAirX = 0;
        p->qSpeedGround = p->qSpeedAirY;
    }

    moveState = p->moveState & 0x10000;
    pSpC = &spC;
    if (moveState == 0) {
        var_r0_2 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0_2 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_2 = var_r0_2;
    if (var_r2_2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_2 = -var_r2_2;
        }
        p->qWorldY -= Q(var_r2_2);
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY = 0;
        }
    } else if (p->qSpeedAirY >= 0) {
        pSpC = &spC;
        var_r2_3 = 1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_3 = 0;
        }
        if (var_r2_3 == 0) {
            var_r0_3 = sub_8011024(2, p, &sp8, pSpC);
        } else {
            var_r0_3 = sub_8011024(3, p, &sp8, pSpC);
        }
        var_r2_4 = var_r0_3;
        if (var_r2_4 <= 0) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r2_4 = 0 - var_r2_4;
            }
            p->qWorldY += var_r2_4 << 8;
            p->unk26 = sp8;
            sub_8012F10(p);
            p->qSpeedAirY = 0;
            p->qSpeedGround = p->qSpeedAirX;
        }
    }
}
END_NONMATCH

// (88.00%) https://decomp.me/scratch/tA5Se
NONMATCH("asm/non_matching/game/stage/player__sub_801226C.inc", s32 sub_801226C(Player *p))
{
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r0;
    s8 *temp_r7;
    u8 temp_r5;
    u8 var_r2;
    u8 var_r2_2;
    s32 worldX, worldY;
    s32 worldX2, worldY2;

    temp_r5 = p->layer;
    sp8 = p->qWorldX;
    spC = p->qWorldY;
    sp10 = p->qSpeedAirX;
    sp14 = p->qSpeedAirY;
    worldX = -3 - p->spriteOffsetX + I(sp8);
    worldY = I(spC);
    var_r2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80 | temp_r5;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0 <= 0) {
        p->qWorldX -= Q(temp_r0);
    }
    worldX2 = +3 + I(p->qWorldX) + p->spriteOffsetX;
    worldY2 = I(p->qWorldY);
    var_r2_2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2_2 |= 0x80;
    }
    temp_r0_2 = SA2_LABEL(sub_801E4E4)(worldX2, worldY2, var_r2_2, 8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0_2 <= 0) {
        p->qWorldX += temp_r0_2 << 8;
    }
    if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
        var_r0 = sub_8011024(2, p, NULL, NULL);
    } else {
        var_r0 = sub_8011024(3, p, NULL, NULL);
    }
    p->qWorldX = sp8;
    p->qWorldY = spC;
    p->qSpeedAirX = sp10;
    p->qSpeedAirY = sp14;
    return var_r0;
}
END_NONMATCH

// Very close to sub_801226C
// (88.39%) https://decomp.me/scratch/vRdzU
NONMATCH("asm/non_matching/game/stage/player__sub_8012368.inc", s32 sub_8012368(Player *p))
{
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r0;
    s8 *temp_r7;
    u8 temp_r5;
    u8 var_r2;
    u8 var_r2_2;
    s32 worldX, worldY;
    s32 worldX2, worldY2;
    s32 r2;

    temp_r5 = p->layer;
    sp8 = p->qWorldX;
    spC = p->qWorldY;
    sp10 = p->qSpeedAirX;
    sp14 = p->qSpeedAirY;
    worldX = -3 - p->spriteOffsetX + I(sp8);
    worldY = I(spC);
    var_r2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80 | temp_r5;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0 <= 0) {
        p->qWorldX -= Q(temp_r0);
    }
    worldX2 = +3 + I(p->qWorldX) + p->spriteOffsetX;
    worldY2 = I(p->qWorldY);
    var_r2_2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2_2 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX2, worldY2, var_r2_2, 8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0 <= 0) {
        p->qWorldX += Q(temp_r0);
    }

    r2 = TRUE;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        r2 = FALSE;
    }
    if (!r2) {
        var_r0 = sub_8011024(2, p, NULL, NULL);
    } else {
        r2 = FALSE;
        var_r0 = sub_8011024(3, p, NULL, NULL);
    }
    p->qWorldX = sp8;
    p->qWorldY = spC;
    p->qSpeedAirX = sp10;
    p->qSpeedAirY = sp14;
    return var_r0;
}
END_NONMATCH

// NOTE: There has GOT to be a way to make inlines work!
//       I cannot explain not being able to match all these functions, otherwise...
static inline void test(Player *p, s32 qSpeedCap, u8 layer, bool32 negative)
{
    s32 worldX;
    s32 worldY;
    s32 res;
    s32 delta;
    u8 mask;

    if (negative) {
        worldX = -3 - p->spriteOffsetY + I(p->qWorldX);
        worldY = I(p->qWorldY);
    } else {
        worldX = +I(p->qWorldY);
        worldX += +3 + p->spriteOffsetY;
        worldY = I(p->qWorldX);
    }

    mask = layer;
    if (p->qSpeedAirY <= qSpeedCap - 1) {
        mask |= 0x80;
    }

    if (negative) {
        delta = -8;
    } else {
        delta = +8;
    }
    res = SA2_LABEL(sub_801E4E4)(worldX, worldY, mask, delta, NULL, SA2_LABEL(sub_801EE64));
    if (res <= 0) {
        p->qWorldY -= Q(res);
    }
}

// (77.20%) https://decomp.me/scratch/ldMnN
NONMATCH("asm/non_matching/game/stage/player__sub_801246C.inc", s32 sub_801246C(Player *p))
{
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r1;
    u8 layer;
    u8 var_r2;
    u8 var_r2_2;

    layer = p->layer;
    temp_r0_2 = p->qWorldX;
    sp8 = temp_r0_2;
    temp_r1 = p->qWorldY;
    spC = temp_r1;
    sp10 = (s32)p->qSpeedAirX;
    sp14 = (s32)p->qSpeedAirY;

#if 0
    // TODO: Something is inaccurate with the inlines...
    test(p, Q(3), layer, TRUE);
    test(p, Q(0), layer, FALSE);
#else
    var_r2 = layer;
    if ((s32)p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80 | layer;
    }
    temp_r0_3 = SA2_LABEL(sub_801E4E4)(((temp_r1 >> 8) - 3) - p->spriteOffsetY, temp_r0_2 >> 8, var_r2, -8, NULL, SA2_LABEL(sub_801EE64));
    if (temp_r0_3 <= 0) {
        p->qWorldY -= temp_r0_3 << 8;
    }

    var_r2_2 = layer;
    if ((s32)p->qSpeedAirY < 0) {
        var_r2_2 |= 0x80;
    }
    temp_r0_4 = SA2_LABEL(sub_801E4E4)(((s32)p->qWorldY >> 8) + 3 + p->spriteOffsetY, (s32)p->qWorldX >> 8, (s32)var_r2_2, 8, NULL,
                                       SA2_LABEL(sub_801EE64));
    if (temp_r0_4 <= 0) {
        p->qWorldY += temp_r0_4 << 8;
    }
#endif

    temp_r0 = sub_8011024(0, p, NULL, NULL);
    p->qWorldX = sp8;
    p->qWorldY = spC;
    p->qSpeedAirX = sp10;
    p->qSpeedAirY = sp14;
    return temp_r0;
}
END_NONMATCH

// (91.03%) https://decomp.me/scratch/K83Y8
NONMATCH("asm/non_matching/game/stage/player__sub_8012550.inc", s32 sub_8012550(Player *p))
{
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r0;
    s8 *temp_r7;
    u8 temp_r5;
    u8 var_r2;
    u8 var_r2_2;
    s32 worldX, worldY;
    s32 worldX2, worldY2;
    s32 r2;

    temp_r5 = p->layer;
    sp8 = p->qWorldX;
    spC = p->qWorldY;
    sp10 = p->qSpeedAirX;
    sp14 = p->qSpeedAirY;
    worldX = -3 - p->spriteOffsetY + I(sp8);
    worldY = I(spC);
    var_r2 = temp_r5;
    if (p->qSpeedAirY < Q(3)) {
        var_r2 = 0x80 | temp_r5;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0 <= 0) {
        p->qWorldY -= Q(temp_r0);
    }
    worldX2 = +I(p->qWorldY);
    worldX2 += +3;
    worldX2 += p->spriteOffsetY;
    worldY2 = I(p->qWorldX);
    var_r2_2 = temp_r5;
    if (p->qSpeedAirY < Q(0)) {
        var_r2_2 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX2, worldY2, var_r2_2, 8, NULL, SA2_LABEL(sub_801ED24));
    if (temp_r0 <= 0) {
        p->qWorldY += Q(temp_r0);
    }

    var_r0 = sub_8011024(1, p, NULL, NULL);

    p->qWorldX = sp8;
    p->qWorldY = spC;
    p->qSpeedAirX = sp10;
    p->qSpeedAirY = sp14;
    return var_r0;
}
END_NONMATCH

// NOTE: Fake-match!
void sub_8012634(Player *p)
{
    s16 qSpeedAirX = p->qSpeedAirX;
    s16 qSpeedAirY = p->qSpeedAirY;
    u16 zero = 0;

    if (p->moveState & 0x20) {
        p->unk148.arr_u8[2] &= ~0x4;
        p->charFlags.unk29 = zero;
        p->charFlags.unk28 = zero;
        return;
    }

    zero = ArcTan2(qSpeedAirX, qSpeedAirY) >> 8;
    zero = zero;
    zero = ((zero - 0x20) & 0xC0);
    zero = zero >> 6;

    switch (zero) {
        case 0:
            sub_80126B8(p);
            return;
        case 1:
            sub_8012930(p);
            return;
        case 2:
            sub_8012804(p);
            return;
        case 3:
            sub_8012A6C(p);
            return;
    }
}

// NOTE: Fake-match!
void sub_80126B8(Player *p)
{
    u8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 var_r0;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 var_r2;
    s32 worldX, worldY;
    s32 worldX2, worldY2;
    s32 worldX3, worldY3;
#ifndef NON_MATCHING
    register s32 temp_r0 asm("r0");
    register s32 off asm("r2");
    register u32 unk27 asm("r5") = p->layer;
#else
    s32 temp_r0;
    s32 off;
    u32 unk27 = p->layer;
#endif

    worldX = -3 - p->spriteOffsetX + I(p->qWorldX);
    worldY = I(p->qWorldY);

    var_r2 = unk27;
    if ((s32)p->qSpeedAirY <= 0x2FF) {
        var_r2 = 0x80;
        var_r2 |= unk27;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, (s32)var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    off = temp_r0;
    if (off <= 0) {
        temp_r0 = Q(off);
        p->qWorldX -= temp_r0;
        if ((s32)p->qSpeedAirX < 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }

    worldX2 = I(p->qWorldX);
    worldX2 += 3;
    worldX3 = worldX2 + p->spriteOffsetX;
    worldY3 = I(p->qWorldY);

    var_r2 = unk27;
    if ((s32)p->qSpeedAirY <= 0x2FF) {
        var_r2 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX3, worldY3, var_r2, 8, NULL, SA2_LABEL(sub_801ED24));
    off = temp_r0;
    if (off <= 0) {
        temp_r0 = Q(off);
        p->qWorldX += temp_r0;
        if (p->qSpeedAirX > 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }
    pSpC = &spC;
    var_r2_3 = 1;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r2_3 = 0;
    }
    if (var_r2_3 == 0) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_4 = var_r0;
    if (var_r2_4 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_4 = 0 - var_r2_4;
        }
        p->qWorldY += var_r2_4 << 8;
        p->unk26 = sp8;
        p->qSpeedAirY = 0;
        p->unk148.arr_u8[2] &= ~0x4;
    }
}

// NOTE: Fake-match!
void sub_8012804(Player *p)
{
    u8 sp8;
    u32 spC;
    u32 *pSpC;
    s32 var_r0;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 var_r2;
    s32 worldX, worldY;
    s32 worldX2, worldY2;
    s32 worldX3, worldY3;
#ifndef NON_MATCHING
    register s32 temp_r0 asm("r0");
    register s32 off asm("r2");
    register u32 unk27 asm("r5") = p->layer;
#else
    s32 temp_r0;
    s32 off;
    u32 unk27 = p->layer;
#endif

    worldX = -3 - p->spriteOffsetX + I(p->qWorldX);
    worldY = I(p->qWorldY);

    var_r2 = unk27;
    if ((s32)p->qSpeedAirY <= 0x2FF) {
        var_r2 = 0x80;
        var_r2 |= unk27;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, (s32)var_r2, -8, NULL, SA2_LABEL(sub_801ED24));
    off = temp_r0;
    if (off <= 0) {
        temp_r0 = Q(off);
        p->qWorldX -= temp_r0;
        if ((s32)p->qSpeedAirX < 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }

    worldX2 = I(p->qWorldX);
    worldX2 += 3;
    worldX3 = worldX2 + p->spriteOffsetX;
    worldY3 = I(p->qWorldY);

    var_r2 = unk27;
    if ((s32)p->qSpeedAirY <= 0x2FF) {
        var_r2 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX3, worldY3, var_r2, 8, NULL, SA2_LABEL(sub_801ED24));
    off = temp_r0;
    if (off <= 0) {
        temp_r0 = Q(off);
        p->qWorldX += temp_r0;
        if (p->qSpeedAirX > 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }
    pSpC = &spC;

    if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_4 = var_r0;
    if (var_r2_4 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_4 = -var_r2_4;
        }
        p->qWorldY -= Q(var_r2_4);
        p->qSpeedAirY = 0;
    }
}

// NOTE: Fake-match!
void sub_8012930(Player *p)
{
    u8 sp8;
    u32 spC;
    u32 *pSpC, *pSpC2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 unk27;
    u8 *pUnk27;
    s32 worldX, worldY;
    u32 mask;
#ifndef NON_MATCHING
    register s32 temp_r0 asm("r0");
    register s32 res asm("r2");
#else
    s32 temp_r0;
    s32 res;
#endif

    pUnk27 = &p->layer;
    worldX = -2 - p->spriteOffsetX + I(p->qWorldX);
    worldY = I(p->qWorldY);
    unk27 = *pUnk27;
    if ((s32)p->qSpeedAirY <= 0x2FF) {
        unk27 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX, worldY, unk27, -8, NULL, SA2_LABEL(sub_801ED24));
    res = temp_r0;
    if (res <= 0) {
        temp_r0 = Q(res);
        p->qWorldX -= temp_r0;
        if ((s32)p->qSpeedAirX < 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }

    mask = p->moveState & 0x10000;
    pSpC = &spC;

    if (!mask) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_2 = var_r0;
    if (var_r2_2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_2 = 0 - var_r2_2;
        }
        p->qWorldY -= var_r2_2 << 8;
        if ((s32)p->qSpeedAirY < 0) {
            p->qSpeedAirY = 0;
        }
    } else if ((s32)p->qSpeedAirY >= 0) {
        pSpC2 = &spC;
        var_r2_3 = 1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_3 = 0;
        }
        if (var_r2_3 == 0) {
            var_r0_2 = sub_8011024(2, p, &sp8, pSpC2);
        } else {
            var_r0_2 = sub_8011024(3, p, &sp8, pSpC2);
        }
        var_r2_4 = var_r0_2;
        if (var_r2_4 <= 0) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r2_4 = 0 - var_r2_4;
            }
            p->qWorldY += var_r2_4 << 8;
            p->unk26 = sp8;
            p->qSpeedAirY = 0;
            p->unk148.arr_u8[2] &= 0xFB;
        }
    }
}

void sub_8012A6C(Player *p)
{
    u8 sp8;
    u32 spC;
    u32 *pSpC, *pSpC2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    u8 unk27;
    u8 *pUnk27;
    s32 worldX, worldY;
    s32 worldX2;
    u32 mask;
#ifndef NON_MATCHING
    register s32 temp_r0 asm("r0");
    register s32 res asm("r2");
#else
    s32 temp_r0;
    s32 res;
#endif

    pUnk27 = &p->layer;
    worldX = I(p->qWorldX) + 2;
    worldX2 = worldX + p->spriteOffsetX;
    worldY = I(p->qWorldY);
    unk27 = *pUnk27;
    if (p->qSpeedAirY < Q(3)) {
        unk27 |= 0x80;
    }
    temp_r0 = SA2_LABEL(sub_801E4E4)(worldX2, worldY, unk27, +8, NULL, SA2_LABEL(sub_801ED24));
    res = temp_r0;
    if (res <= 0) {
        temp_r0 = Q(res);
        p->qWorldX += temp_r0;
        if (p->qSpeedAirX > 0) {
            p->unk148.arr_u8[2] |= 0x40;
        }
        p->qSpeedAirX = 0;
    }

    mask = p->moveState & 0x10000;
    pSpC = &spC;

    if (!mask) {
        var_r0 = sub_8011024(2, p, &sp8, pSpC);
    } else {
        var_r0 = sub_8011024(3, p, &sp8, pSpC);
    }
    var_r2_2 = var_r0;
    if (var_r2_2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_2 = 0 - var_r2_2;
        }
        p->qWorldY -= var_r2_2 << 8;
        if (p->qSpeedAirY < 0) {
            p->qSpeedAirY = 0;
        }
    } else if (p->qSpeedAirY >= 0) {
        pSpC2 = &spC;
        var_r2_3 = 1;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_3 = 0;
        }
        if (var_r2_3 == 0) {
            var_r0_2 = sub_8011024(2, p, &sp8, pSpC2);
        } else {
            var_r0_2 = sub_8011024(3, p, &sp8, pSpC2);
        }
        var_r2_4 = var_r0_2;
        if (var_r2_4 <= 0) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r2_4 = 0 - var_r2_4;
            }
            p->qWorldY += var_r2_4 << 8;
            p->unk26 = sp8;
            p->qSpeedAirY = 0;
            p->unk148.arr_u8[2] &= 0xFB;
        }
    }
}

void sub_8012BA4(Player *p)
{
    s32 worldY;

    if (!(p->moveState & MOVESTATE_2)) {
        p->spriteOffsetX = 6;
        p->spriteOffsetY = 14;
    } else {
        p->moveState &= ~MOVESTATE_2;
        p->charFlags.stateId = PAS__IDLE;
        worldY = p->spriteOffsetY - 14;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            worldY = -worldY;
        }
        if ((s8)(p->unk26 + 0x40) <= 0) {
            worldY = -worldY;
        }
        p->spriteOffsetX = 6;
        p->spriteOffsetY = 14;
        p->qWorldY += Q(worldY);
    }
    p->moveState &= ~(MOVESTATE_40 | MOVESTATE_IN_AIR | MOVESTATE_2);
    p->charFlags.SA2_LABEL(unk61) = 0;

    if (p->charFlags.stateId > 230) {
        p->charFlags.stateId = PAS__IDLE;
    }
}

void sub_8012C34(Player *p)
{
    u8 sp0;
    u32 sp4;
    u32 *pSp4;
    s32 var_r0;
    s32 var_r2;
    s32 var_r2_2;
    s8 *temp_r1_2;
    u32 temp_r1;

    pSp4 = &sp4;
    var_r2 = 1;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r2 = 0;
    }
    if (var_r2 == 0) {
        var_r0 = sub_8011024(2, p, &sp0, pSp4);
    } else {
        var_r0 = sub_8011024(3, p, &sp0, pSp4);
    }
    var_r2_2 = var_r0;
    if (var_r2_2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2_2 = 0 - var_r2_2;
        }
        p->qWorldY += var_r2_2 << 8;
        p->unk26 = sp0;
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            SetPlayerCallback(p, Player_80077CC);
        } else {
            SetPlayerCallback(p, Player_8005380);
        }
        temp_r1 = p->moveState;
        if (2 & temp_r1) {
            p->moveState = temp_r1 & ~2;
            sub_80042F4(p, 0xE);
        }
        p->spriteOffsetX = 6;
        p->spriteOffsetY = 14;
        p->moveState &= ~0xC;
        p->qSpeedAirY = 0;
        p->qSpeedGround = p->qSpeedAirX;
    }
}

void sub_8012CF8(Player *p)
{
    s8 sp0;
    u32 sp4;
    s16 var_r1;
    s32 var_r0;
    s32 var_r2;
    s8 *temp_r1_2;
    u32 temp_r0;
    u32 temp_r1;
    u32 var_r0_2;
    u32 *pSp4 = &sp4;
    u8 state0_other;

    if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
        var_r0 = sub_8011024(2, p, &sp0, pSp4);
    } else {
        var_r0 = sub_8011024(3, p, &sp0, pSp4);
    }
    var_r2 = var_r0;
    if (var_r2 <= 0) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2 = -var_r2;
        }
        p->qWorldY -= var_r2 << 8;
        p->unk26 = sp0;
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            SetPlayerCallback(p, Player_80077CC);
        } else {
            SetPlayerCallback(p, Player_8005380);
        }
        temp_r1 = p->moveState;
        if (2 & temp_r1) {
            p->moveState = temp_r1 & ~2;
            sub_80042F4(p, 0xE);
        }
        p->spriteOffsetX = 6;
        p->spriteOffsetY = 14;
        p->moveState &= ~0xC;
        p->qSpeedGround = ABS(p->qSpeedAirY);
        if (sp0 >= 0) {
            p->qSpeedGround = -p->qSpeedGround;
        }

        state0_other = p->charFlags.state0_other;
        switch (state0_other) {
            case 0:
                break;
            case 1:
                p->moveState &= ~MOVESTATE_FACING_LEFT;
                break;
            case 2:
                p->moveState |= MOVESTATE_FACING_LEFT;
                break;
            case 3:
                p->moveState ^= 1;
                break;
        }
        if (p->charFlags.state0_subHighBit) {
            p->moveState ^= MOVESTATE_FACING_LEFT;
            p->qSpeedGround = 0 - (u16)p->qSpeedGround;
        }
    }
}

s32 sub_8012E18(s32 arg0, Player *p, u8 *arg2, u32 *arg3)
{
    s32 result;
    u16 var_r2;

    var_r2 = arg0;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        var_r2 = (var_r2 ^ 1) & 1;
    }

    if (var_r2 == 0) {
        result = sub_8011024(2, p, arg2, arg3);
    } else {
        result = sub_8011024(3, p, arg2, arg3);
    }

    return result;
}

s32 sub_8012E54(u8 arg0, Player *p)
{
    s16 var_r0;
    s32 temp_r0_2;
    s32 var_r3;
    u8 temp_r0;

    temp_r0 = arg0;
    var_r3 = 0;
    p->charFlags.unk29 = temp_r0;
    p->charFlags.unk28 = temp_r0;
    temp_r0_2 = (s32)((temp_r0 + 0x20) & 0xC0) >> 6;
    switch (temp_r0_2) {
        case 0:
            var_r0 = 3;
        block_11:
            var_r3 = sub_8011024(var_r0, p, NULL, NULL);
            break;
        case 1:
            var_r0 = 0;
            var_r3 = sub_8011024(var_r0, p, NULL, NULL);
            break;
        case 2:
            var_r0 = 2;
            var_r3 = sub_8011024(var_r0, p, NULL, NULL);
            break;
        case 3:
            var_r0 = 1;
            var_r3 = sub_8011024(var_r0, p, NULL, NULL);
            break;
    }
    return var_r3;
}

s16 sub_8012EA8(Player *p) { return sub_801139C(p); }

void sub_8012EB8(Player *p)
{
    if ((sub_80114CC(p) << 0x10) == 0) {
        if ((sub_801139C(p) << 0x10) != 0) {
            p->moveState |= MOVESTATE_IN_AIR;
            SetPlayerCallback(p, Player_800DAF4);
            return;
        }
        p->charFlags.unk2C_04 = 0;
        p->moveState &= ~MOVESTATE_IN_AIR;
    }
}

void sub_8012F04(Player *p) { sub_8011434(p); }

void sub_8012F10(Player *p)
{
    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        SetPlayerCallback(p, Player_80077CC);
    } else {
        SetPlayerCallback(p, Player_8005380);
    }

    if (p->moveState & MOVESTATE_2) {
        p->moveState &= ~MOVESTATE_2;
        sub_80042F4(p, 0xE);
    }
    p->spriteOffsetX = 6;
    p->spriteOffsetY = 14;
    p->moveState &= ~0xC;
}

void sub_8012F74(Player *p, s32 spriteOffsetX, s32 spriteOffsetY)
{
    sub_80042F4(p, spriteOffsetY);
    p->spriteOffsetX = spriteOffsetX;
    p->spriteOffsetY = spriteOffsetY;
}

void sub_8012F94(Player *p, s8 spriteOffsetX, s8 spriteOffsetY)
{
    p->spriteOffsetX = spriteOffsetX;
    p->spriteOffsetY = spriteOffsetY;
}

void sub_8012FA0(Player *p)
{
    s32 offsetX = 6;
    s32 offsetY = 14;
    sub_80042F4(p, offsetY);
    p->spriteOffsetX = offsetX;
    p->spriteOffsetY = offsetY;
}

void sub_8012FC0(Player *p)
{
    s32 offsetX = 6;
    s32 offsetY = 9;
    sub_80042F4(p, offsetY);
    p->spriteOffsetX = offsetX;
    p->spriteOffsetY = offsetY;
}

void Player_8012FE0(Player *p)
{
    s32 offsetX = 6;
    s32 offsetY = 14;
    p->spriteOffsetX = offsetX;
    p->spriteOffsetY = offsetY;
}

void Player_8012FF0(Player *p)
{
    s32 offsetX = 6;
    s32 offsetY = 9;
    p->spriteOffsetX = offsetX;
    p->spriteOffsetY = offsetY;
}

void sub_8013000(Player *p) { sub_801139C(p); }

void sub_801300C(s16 playerId)
{
    Player *p = &gPlayers[playerId];
    PlayerSpriteInfo *playerSprite = p->spriteInfoBody;
    Sprite2 *s = &playerSprite->s;
    u8 priority;

    if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
        if (playerId == PLAYER_1) {
            playerSprite->s.tiles = (u8 *)(OBJ_VRAM0 + (0 * 64 * TILE_SIZE_4BPP));
        } else {
            playerSprite->s.tiles = (u8 *)(OBJ_VRAM0 + (1 * 64 * TILE_SIZE_4BPP));
        }
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
        switch (playerId) {
            case PLAYER_1:
                playerSprite->s.tiles = (OBJ_VRAM0 + (0 * 64 * TILE_SIZE_4BPP));
                break;
            case PLAYER_2:
                playerSprite->s.tiles = (OBJ_VRAM0 + (1 * 64 * TILE_SIZE_4BPP));
                break;
            case PLAYER_3:
                playerSprite->s.tiles = (OBJ_VRAM0 + (2 * 64 * TILE_SIZE_4BPP));
                break;
            case PLAYER_4:
                playerSprite->s.tiles = (OBJ_VRAM0 + (3 * 64 * TILE_SIZE_4BPP));
                break;
        }
    } else {
        playerSprite->s.tiles = OBJ_VRAM0 + (playerId * 64 * TILE_SIZE_4BPP);
    }

    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->frameFlags |= playerId | SPRITE_FLAG(ROT_SCALE_ENABLE, 1);
    s->anim = p->charFlags.anim;
    s->x = I(p->qWorldX);
    s->y = I(p->qWorldY);

    if (gStageData.playerIndex == playerId) {
        priority = 16;
    } else {
        priority = 17 + playerId;
    }

    s->oamFlags = SPRITE_OAM_ORDER(priority);
    s->qAnimDelay = 0;
    s->prevAnim = 0xFFFF;
    s->variant = p->charFlags.animPattern;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = playerId;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    playerSprite->tf.rotation = 0;
    playerSprite->tf.qScaleX = Q(1);
    playerSprite->tf.qScaleY = Q(1);
    playerSprite->tf.x = 0;
    playerSprite->tf.y = 0;
}

void sub_801310C(s16 playerIndex)
{
    Player *p;
    s32 var_r0;
    s32 var_r0_2;
    void *var_r0_4;
    PlayerSpriteInfo *temp_r3;
    u8 prio;
    Sprite2 *s;
    u8 *tiles;

    p = &gPlayers[playerIndex];
    temp_r3 = p->spriteInfoLimbs;
    s = &temp_r3->s;

    switch (p->charFlags.character) {
        case CREAM:
            if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
                s->tiles = OBJ_VRAM0 + 192 * TILE_SIZE_4BPP;
            } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
                s->tiles = OBJ_VRAM0 + 384 * TILE_SIZE_4BPP;
            }

            s->anim = ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, SPIN_NEUTRAL);
            s->variant = 1;
            s->frameFlags = SPRITE_FLAG(ROT_SCALE, 2);
            break;
        case TAILS:
            if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
                s->tiles = OBJ_VRAM0 + 128 * TILE_SIZE_4BPP;
            } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
                s->tiles = OBJ_VRAM0 + 320 * TILE_SIZE_4BPP;
            }
            s->anim = ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, SPIN_NEUTRAL);
            s->variant = 1;
            s->frameFlags = SPRITE_FLAG(ROT_SCALE, 3);
            break;
        default:
            return;
    }
    s->frameFlags |= MOVESTATE_1000;
    s->frameFlags |= (MOVESTATE_40000 | MOVESTATE_COLLIDING_ENT);
    s->x = I(p->qWorldX);
    s->y = I(p->qWorldY);
    if (gStageData.playerIndex == playerIndex) {
        prio = 16;
    } else {
        prio = 17 + playerIndex;
    }
    s->oamFlags = SPRITE_OAM_ORDER(prio);
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = (s8)playerIndex;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;

    temp_r3->tf.rotation = 0;
    temp_r3->tf.qScaleX = Q(1);
    temp_r3->tf.qScaleY = Q(1);
    temp_r3->tf.x = 0;
    temp_r3->tf.y = 0;
}

extern const u16 gUnknown_080CE7E2[][2];

void sub_801320C(Player *p, PlayerSpriteInfo *spriteInfoBody)
{
    Player *partner;
    Sprite2 *s;
    s32 var_r7;
    u16 temp_r1_4;
    u32 var_r0;

    s = &spriteInfoBody->s;
    if (p->charFlags.stateId != PAS__NONE) {
        if (p->charFlags.stateId != p->charFlags.prevStateId) {
            AnimId anim = gUnknown_080CE7E2[p->charFlags.stateId][0];
            s16 pattern = gUnknown_080CE7E2[p->charFlags.stateId][1];
            if (pattern != -1) {
                p->charFlags.anim = anim;
                p->charFlags.animPattern = pattern;
            }
            s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        }

        switch (p->charFlags.stateId) {
            case PAS__RUN: {
                p->charFlags.anim = gPlayerCharacterIdleAnims[p->charFlags.character] + 8;
                p->charFlags.animPattern = p->charFlags.runPattern;
                sub_8014230(p, s);
            } break;

            case PAS__AMY__RUN_2: {
                p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, AMY, RUN_2);
                p->charFlags.animPattern = MIN(4, p->charFlags.runPattern);
                sub_8014230(p, s);
            } break;

            case PAS__TAG_ACTION_RUN: {
                p->charFlags.anim = gPlayerCharacterIdleAnims[p->charFlags.character] + 9;
                p->charFlags.animPattern = MIN(3, p->charFlags.runPattern);
                sub_8014230(p, s);
            } break;

            default:
                if ((p->charFlags.stateId < PAS_SHARED_COUNT) && (p->charFlags.stateId != PAS__NONE)) {
                    p->charFlags.anim = gUnknown_080CE7E2[p->charFlags.stateId][0] + gPlayerCharacterIdleAnims[p->charFlags.character];
                }
                break;
        }
    }
    if (p->charFlags.someIndex == 3) {
        if ((p->charFlags.anim == CHAR_ANIM(SA3, RUN) + gPlayerCharacterIdleAnims[p->charFlags.character])
            || (p->charFlags.anim == CHAR_ANIM(SA3, TAG_ACTION_RUN) + gPlayerCharacterIdleAnims[p->charFlags.character])) {
            sub_8014230(p, s);
        } else {
            s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        }
    }
    if ((p->charFlags.someFlag1) || (s->anim != p->charFlags.anim) || (s->variant != p->charFlags.animPattern)) {
        p->charFlags.someFlag1 = 0;
        s->anim = p->charFlags.anim;
        s->variant = (u8)p->charFlags.animPattern;
        s->prevVariant = -1;
        s->hitboxes[0].index = -1;
        s->hitboxes[1].index = -1;
    }

    Player_Shared_StopStateSpecificSfx(p);

    var_r7 = 0;
    partner = &gPlayers[p->charFlags.partnerIndex];
    if (partner->charFlags.someIndex != 5) {
        if (((s->anim == gPlayerCharacterIdleAnims[p->charFlags.character] + CHAR_ANIM(SA3, HANGING))
             || (s->anim == gPlayerCharacterIdleAnims[p->charFlags.character] + CHAR_ANIM(SA3, HANGING_TURN)))
            && (((partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY)))
                || (partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_TURN))
                || (partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_EXHAUSTED)))) {
            var_r7 = 1;
        }
        if ((s->anim == (gPlayerCharacterIdleAnims[p->charFlags.character] + CHAR_ANIM(SA3, GLIDE)))
            && (partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE))) {
            var_r7 = 1;
        }
        if ((s->anim == (gPlayerCharacterIdleAnims[p->charFlags.character] + CHAR_ANIM(SA3, GLIDE_TURN)))
            && (partner->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_TURN))) {
            var_r7 = 2;
        }

        if ((MOVESTATE_1000000 & p->moveState) && (gPlayers[p->charFlags.partnerIndex].moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
            var_r7 = 3;
        }
        if (var_r7 != 0) {
            Player *partner = &gPlayers[p->charFlags.partnerIndex];
            p->qWorldX = partner->qWorldX;
            p->qWorldY = partner->qWorldY;
            p->moveState |= (p->moveState & ~MOVESTATE_FACING_LEFT) | (partner->moveState & MOVESTATE_FACING_LEFT);
            if (var_r7 == 2) {
                p->charFlags.animPattern = partner->charFlags.animPattern;
                s->variant = (u8)partner->charFlags.animPattern;
            }
            if (var_r7 == 3) {
                if (partner->moveState & MOVESTATE_FACING_LEFT) {
                    p->qWorldX -= Q(10);
                } else {
                    p->qWorldX += Q(10);
                }
            }
        }
    }
    p->charFlags.prevStateId = p->charFlags.stateId;
}

void sub_801350C(Player *p)
{
    Sprite2 *s;
    s32 temp_r2_2;
    s32 temp_r3;
    s32 var_r0;
    u16 temp_r2;
    u16 pattern;
    u16 anim2;

    s = &p->spriteInfoBody->s;
    temp_r2 = p->charFlags.stateId;
    anim2 = p->charFlags.anim;
    pattern = p->charFlags.animPattern;
    anim2 -= gPlayerCharacterIdleAnims[p->charFlags.character];
    if (p->charFlags.stateId == PAS__SPIN_JUMP_A || p->charFlags.stateId == PAS__SPIN_JUMP_B) {
        if ((pattern == 0) && (SPRITE_FLAG_GET(s, ANIM_OVER))
            && (anim2 == CHAR_ANIM(SA3, SPIN_JUMP_A) || anim2 == CHAR_ANIM(SA3, SPIN_JUMP_B))) {
            p->charFlags.animPattern = 1;
            p->moveState |= MOVESTATE_2;
            Player_8012FF0(p);
            return;
        }
        if (p->qSpeedAirY <= 0) {
            return;
        }
        if (pattern != 1) {
            return;
        }
        if (anim2 == CHAR_ANIM(SA3, SPIN_JUMP_A) || anim2 == CHAR_ANIM(SA3, SPIN_JUMP_B)) {
            temp_r3 = p->moveState & MOVESTATE_GRAVITY_SWITCHED;
            if (temp_r3 != 0) {
                var_r0
                    = SA2_LABEL(sub_801E6D4)(I(p->qWorldY) - p->spriteOffsetY, I(p->qWorldX), p->layer, -8, NULL, SA2_LABEL(sub_801EE64));
            } else {
                var_r0
                    = SA2_LABEL(sub_801E6D4)(I(p->qWorldY) + p->spriteOffsetY, I(p->qWorldX), p->layer, +8, NULL, SA2_LABEL(sub_801EE64));
            }
            if (var_r0 <= 32) {
                p->charFlags.animPattern = 2;
                return;
            }
        }
    } else if ((p->charFlags.stateId == PAS__JUMP_TAG_ACTION) && ((s32)p->qSpeedAirY > 0)) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2_2 = SA2_LABEL(sub_801E6D4)(I(p->qWorldY) - p->spriteOffsetY, I(p->qWorldX), p->layer, -8, NULL, SA2_LABEL(sub_801EE64));
        } else {
            temp_r2_2 = SA2_LABEL(sub_801E6D4)(I(p->qWorldY) + p->spriteOffsetY, I(p->qWorldX), p->layer, +8, NULL, SA2_LABEL(sub_801EE64));
        }
        if ((anim2 == CHAR_ANIM(SA3, JUMP_TAG_ACTION)) && (pattern == 0)) {
            p->charFlags.animPattern = 1;
            return;
        }
        if ((p->charFlags.animPattern == 1) && (anim2 == CHAR_ANIM(SA3, JUMP_TAG_ACTION)) && (SPRITE_FLAG_GET(s, ANIM_OVER))) {
            p->charFlags.animPattern = 2;
            return;
        }
        if (temp_r2_2 <= 0x20) {
            if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                p->charFlags.anim = CHAR_ANIM(SA3, LANDING_TAG_ACTION) + gPlayerCharacterIdleAnims[p->charFlags.character];
                p->charFlags.animPattern = 0;
            }
        }
    }
}

void Player_AnimateAndDisplay(s16 playerId)
{
    Player *p;
    Sprite *s;
    s8 display;
    bool32 transform;
    SpriteTransform *tf;
    s16 camX, camY;
    s32 moveState;
    bool32 playerDead;

    p = &gPlayers[playerId];
    s = (Sprite *)&p->spriteInfoBody->s;
    tf = &p->spriteInfoBody->tf;
    camX = gCamera.x;
    camY = gCamera.y;
    transform = FALSE;
    s->x = I(p->qWorldX) - camX;
    s->y = I(p->qWorldY) - camY;
    tf->x = I(p->qWorldX) - camX;
    tf->y = I(p->qWorldY) - camY;
    if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {
        if (gStageData.playerIndex != playerId) {
            SPRITE_FLAG_SET(s, MOSAIC);
        } else {
            SPRITE_FLAG_CLEAR(s, MOSAIC);
        }
    }
    if (p->charFlags.someIndex == 3) {
        u16 anim = p->charFlags.anim;
        u16 state = p->charFlags.animPattern;
        if (anim - gPlayerCharacterIdleAnims[p->charFlags.character] <= 0xA4) {
            anim -= gPlayerCharacterIdleAnims[p->charFlags.character];
        }
        if ((anim != 8) && (anim != 0x6F) && (anim != 0x8C) && (anim != 0x8D) && (anim != 0x2BD) && (anim != 0x73) && (anim != 0x2BD)) {
            if ((anim == 0x519) && (state == 0)) {
                transform = TRUE;
            }
        } else {
            transform = TRUE;
        }
    } else if ((p->charFlags.stateId == PAS__RUN) || (p->charFlags.stateId == PAS__GRINDING_NEUTRAL)
               || (p->charFlags.stateId == PAS__HANGING_2) || (p->charFlags.stateId == PAS__IDLE_3)
               || (p->charFlags.stateId == PAS__AMY__RUN_2) || (p->charFlags.stateId == PAS__SONIC__GRINDING_2)
               || (p->charFlags.stateId == PAS__SONIC__GRINDING_2_2) || (p->charFlags.stateId == PAS__SUPER_SONIC__MOVE_3)) {
        transform = TRUE;
    }

    if (transform) {
        s32 qScaleX, qScaleY;
        tf->rotation = p->unk26 * 4;
        s->frameFlags &= ~(SPRITE_FLAG_MASK_X_FLIP | SPRITE_FLAG_MASK_Y_FLIP);
        SPRITE_FLAG_CLEAR(s, ROT_SCALE);
        s->frameFlags |= (playerId | SPRITE_FLAG_MASK_ROT_SCALE_ENABLE);
        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            tf->qScaleX = Q(-1);
        } else {
            tf->qScaleX = Q(+1);
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleX = Q(0) - (u16)tf->qScaleX;
        }
        if (tf->qScaleX < Q(0)) {
            tf->x--;
        }
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleY = Q(1);
            tf->rotation = (-(tf->rotation + DEG_TO_SIN(90)) - DEG_TO_SIN(90));
            tf->rotation = CLAMP_SIN_PERIOD(tf->rotation);
        } else {
            tf->qScaleY = Q(1);
        }
        qScaleX = Q_MUL(tf->qScaleX, p->unkA0);
        qScaleY = Q_MUL(tf->qScaleY, p->unkA2);
        tf->qScaleX = qScaleX;
        tf->qScaleY = qScaleY;
        SPRITE_FLAG_CLEAR(s, PRIORITY);
        if ((p->charFlags.stateId != PAS__GRINDING_NEUTRAL) && (p->charFlags.stateId != PAS__SONIC__GRINDING_2)
            && (p->charFlags.stateId != PAS__SONIC__GRINDING_2_2)) {
            SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
        }
        UpdateSpriteAnimation(s);
        TransformSprite(s, tf);
    } else {
        tf->rotation = 0;
        s->frameFlags &= ~(SPRITE_FLAG_MASK_ROT_SCALE | SPRITE_FLAG_MASK_ROT_SCALE_ENABLE);

        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            SPRITE_FLAG_SET(s, X_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
            s->x++;
        }
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            SPRITE_FLAG_SET(s, Y_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, Y_FLIP);
        }

        if (p->charFlags.stateId == PAS__DIED) {
            SPRITE_FLAG_CLEAR(s, PRIORITY);
        } else if ((p->charFlags.anim - gPlayerCharacterIdleAnims[p->charFlags.character]) != 0x8E) {
            SPRITE_FLAG_CLEAR(s, PRIORITY);
            SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
        }
        UpdateSpriteAnimation(s);
    }
    display = TRUE;
    playerDead = p->moveState & MOVESTATE_DEAD;
    moveState = p->moveState;
    if (!playerDead) {
        if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) || (gStageData.levelTimer != 0)) {
            if (moveState & MOVESTATE_4000000) {
                display = FALSE;
            } else {
                moveState = p->moveState;
                if (!(moveState & MOVESTATE_200)) {
                    if ((p->framesInvulnerable != 0) && (gStageData.timer & 2)) {
                        display = FALSE;
                    }

                    if (p->unk66 != 0) {
                        if ((p != &gPlayers[gStageData.playerIndex]) || (gStageData.timer & 2)) {
                            display = FALSE;
                        }
                    }
                }
                if (gStageData.unk4 == 5) {
                    display = TRUE;
                }
            }
        }
    }

    if (display) {
        DisplaySprite(s);
    }

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if ((((playerId == gStageData.playerIndex)) && (gStageData.zone != 8)) || ((gStageData.zone == 8) && (playerId == 0))) {
            Player_8019858(p);
        }
    }
}

void Player_RollingAnimateAndDisplayLimbs(s16 playerID)
{
    Player *p;
    Sprite *s;
    u16 state;
    s16 camX, camY;
    SpriteTransform *tf;
    u16 anim2;
    s32 state1;
    u8 theta;

    p = &gPlayers[playerID];
    s = (Sprite *)&p->spriteInfoLimbs->s;
    tf = &p->spriteInfoLimbs->tf;
    camX = gCamera.x;
    camY = gCamera.y;
    if (!(p->charFlags.character == CREAM || p->charFlags.character == TAILS)) {
        return;
    }
    if (p->moveState & MOVESTATE_1000000) {
        return;
    }
    if (p->charFlags.unk2C_40) {
        p->charFlags.unk2C_40 = 0;
        return;
    }
    tf->x = I(p->qWorldX) - camX;
    tf->y = I(p->qWorldY) - camY;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    if (p->moveState & MOVESTATE_80) {
        s->animSpeed = 8;
    }
    anim2 = p->charFlags.anim;
    state = p->charFlags.animPattern;
    anim2 -= gPlayerCharacterIdleAnims[p->charFlags.character];
    if ((!(anim2 == 19 || anim2 == 20) || (state != 1)) && ((anim2 != 11) || (state != 0))) {
        if (anim2 != 0x83) {
            return;
        }
        if (state != 0) {
            return;
        }
    }

    if (p->charFlags.character == CREAM) { // Cream => two ears
        s32 qScaleX, qScaleY;
        theta = p->unk26;
        p->unk14C.arr_u8[0] = theta;
        tf->rotation = theta * 4;

        SPRITE_FLAG_CLEAR(s, ROT_SCALE);
        s->frameFlags |= SPRITE_FLAG(ROT_SCALE, 4) | SPRITE_FLAG_MASK_ROT_SCALE_ENABLE;

        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            tf->qScaleX = Q(-1);
        } else {
            tf->qScaleX = Q(+1);
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleX = -tf->qScaleX;
        }
        if (tf->qScaleX < Q(0)) {
            tf->x--;
        }
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleY = Q(1);
            tf->rotation = (-(tf->rotation + DEG_TO_SIN(90)) - DEG_TO_SIN(90));
            tf->rotation = CLAMP_SIN_PERIOD(tf->rotation);
        } else {
            tf->qScaleY = Q(1);
        }
        qScaleX = Q_MUL(tf->qScaleX, p->unkA0);
        qScaleY = Q_MUL(tf->qScaleY, p->unkA2);
        tf->qScaleX = qScaleX;
        tf->qScaleY = qScaleY;
        UpdateSpriteAnimation(s);
        TransformSprite(s, tf);

        if (!(p->moveState & MOVESTATE_DEAD)) {
            if (p->moveState & MOVESTATE_4000000) {
                return;
            }
            if ((p->framesInvulnerable != 0) && (gStageData.timer & 2)) {
                return;
            }
        }
        DisplaySprite(s);
    } else if (p->charFlags.character == TAILS) { // Tails => two tails
        s32 qScaleX, qScaleY;
        s32 qSpeedAirX, qSpeedAirY;
        qSpeedAirX = p->qSpeedAirX;
        qSpeedAirY = p->qSpeedAirY;
        if ((qSpeedAirX != 0) || (qSpeedAirY != 0)) {
            theta = (ArcTan2(qSpeedAirX, qSpeedAirY) >> 8) + (DEG_TO_SIN(90) / 4);
        } else {
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                theta = DEG_TO_SIN(-90) / 4;
            } else {
                theta = DEG_TO_SIN(+90) / 4;
            }
        }
        p->unk148.arr_u8[1] = theta;
        tf->rotation = theta * 4;
        SPRITE_FLAG_CLEAR(s, ROT_SCALE);
        s->frameFlags |= SPRITE_FLAG(ROT_SCALE, 5) | SPRITE_FLAG_MASK_ROT_SCALE_ENABLE;
        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            tf->qScaleX = Q(-1);
        } else {
            tf->qScaleX = Q(+1);
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleX = -tf->qScaleX;
        }
        if (tf->qScaleX < Q(0)) {
            tf->x--;
        }
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            tf->qScaleY = Q(1);
            tf->rotation = (-(tf->rotation + DEG_TO_SIN(90)) - DEG_TO_SIN(90));
            tf->rotation = CLAMP_SIN_PERIOD(tf->rotation);
        } else {
            tf->qScaleY = Q(1);
        }
        qScaleX = Q_MUL(tf->qScaleX, p->unkA0);
        qScaleY = Q_MUL(tf->qScaleY, p->unkA2);
        tf->qScaleX = qScaleX;
        tf->qScaleY = qScaleY;
        UpdateSpriteAnimation(s);
        TransformSprite(s, tf);

        if (!(p->moveState & MOVESTATE_DEAD)) {
            if (p->moveState & MOVESTATE_4000000) {
                return;
            }
            if ((p->framesInvulnerable != 0) && (gStageData.timer & 2)) {
                return;
            }
        }
        DisplaySprite(s);
    }
}

extern const s16 gUnknown_080CE6A8[4][2]; // TODO: const data order
void SetPlayerSpawnPosition(s32 levelIndex, s32 pid)
{
    Player *p = &gPlayers[pid];
    u8 warpId = gStageData.warpId;

    if (GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE) || CURRENT_GAME_MODE == GAME_MODE_MP_STORY_COOP) {
        gStageData.respawnX = gRespawnPositions[levelIndex][warpId].x;
        gStageData.respawnY = gRespawnPositions[levelIndex][warpId].y;
    } else {
        if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
            gStageData.respawnX = gRespawnPositions[levelIndex][warpId].x;
            gStageData.respawnY = gRespawnPositions[levelIndex][warpId].y;
        } else {
            s16 sp00[4][2]; // TODO: const data order
            memcpy(sp00, gUnknown_080CE6A8, sizeof(sp00));
            if (gStageData.playerIndex == pid) {
                gStageData.respawnX = sp00[warpId][0];
                gStageData.respawnY = sp00[warpId][1];
            }
        }
    }
    gStageData.unk24 = 0;
    gStageData.unk20 = 0;
    p->qSpeedGround = 0;
    if ((CURRENT_GAME_MODE == GAME_MODE_CREDITS_DEMO) && (pid == 0)) {
        switch (levelIndex) {
            case 13:
            case 24:
            case 35:
            case 45:
            case 55:
                p->qSpeedGround = 0;
                break;
        }
    }
    p->qWorldX = -1;
    p->qWorldY = -1;
    p->spriteInfoBody = &gUnknown_03001B00[pid];
    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        switch (p->charFlags.character) {
            case TAILS:
                p->spriteInfoLimbs = &gUnknown_030010D0;
                break;
            case CREAM:
                p->spriteInfoLimbs = &gUnknown_0300110C;
                break;
            default:
                p->spriteInfoLimbs = NULL;
                break;
        }
    } else {
        p->spriteInfoLimbs = NULL;
    }
}

void sub_8013F4C(Player *p)
{
    s32 var_r2;
    s32 *var_r1_2;
    void (*callback)(Player *);

    p->qWorldX = Q(gStageData.respawnX);
    p->qWorldY = Q(gStageData.respawnY);

    if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) && (gStageData.zone == 8)) {
        if (p == &gPlayers[PLAYER_1]) {
            callback = Player_800F22C;
        } else {
            callback = Player_800F7C0;
        }
        p->callback = callback;
    } else {
        p->callback = Player_800522C;
    }
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->moveState = MOVESTATE_IGNORE_INPUT;

    // Since the entrances of the Chao Playground and the Zone Select, also known as "Sonic Factory" (coming from the Hub)
    // are on the right side of the map, make sure characters are facing left when entering from there.
    if (((CURRENT_LEVEL == LEVEL_INDEX(ZONE_2, ACT_CHAO_PLAYGROUND)) && (gStageData.warpId == WARPID_CHAOPG_ENTRANCE))
        || ((CURRENT_LEVEL == LEVEL_INDEX(ZONE_1, ACT_SONIC_FACTORY)) && (gStageData.warpId == WARPID_SONIC_FACTORY_EXIT))) {
        p->moveState |= MOVESTATE_FACING_LEFT;
    }

    p->spriteOffsetX = 6;
    p->spriteOffsetY = 14;
    p->layer = PLAYER_LAYER_BACK;
    p->unk88 = Q(9.5);
    p->unk8C = Q(7.5);
    p->unk90 = 8;
    p->unk94 = 0x40;
    p->charFlags.stateId = PAS__IDLE;
    p->charFlags.prevStateId = PAS__NONE;
    p->charFlags.anim = -1;
    p->charFlags.animPattern = -1;
    p->timeSinceTagActionDelay = 0;
    p->timeSinceTagActionCharge = 0;
    p->unk44 = 0;
    p->Spindash_Velocity = 0;
    p->unk48 = 0;
    p->framesInvulnerable = 0;
    p->framesInvincible = 0;
    p->unk4E = 0;
    p->idleAndCamCounter = TIME(0, 6);
    p->unk54 = 0;
    p->unk58 = 0x3C;
    p->unk59 = 0xA;
    p->unk56 = 0xE;
    p->unk57 = 0x3C;
    p->boostEffectCounter = 0;
    p->timerSpeedup = 0;
    p->unk5A = 0;
    p->unk5B = 0;
    p->unk5C = 0;
    p->unkA0 = 0x100;
    p->unkA2 = 0x100;

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        Player_SetRingSpeedFactor(p);
    }

#ifndef NON_MATCHING
    var_r1_2 = (s32 *)&p->unk78[0];
    var_r2 = sizeof(p->unk78) / sizeof(*var_r1_2);
    while (var_r2-- != 0) {
        *var_r1_2 = 0;
        var_r1_2++;
    }
#else
    memset(p->unk78, 0, sizeof(p->unk78));
#endif
    p->unk78[0] = 0x7F;
}

void Player_Shared_StopStateSpecificSfx(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    if ((p->charFlags.prevStateId == PAS__TAILS__ATK_NEUTRAL_B) && (p->charFlags.stateId != PAS__TAILS__ATK_NEUTRAL_B)) {
        Player_StopSong(p, SE_532);
    }

    if ((p->charFlags.prevStateId == PAS__HANGING)
        && ((p->charFlags.stateId != PAS__HANGING) || (partner->charFlags.stateId == PAS__TAILS__FLY_EXHAUSTED))) {
        Player_StopSong(p, SE_TAILS__FLYING);
    }

    if ((p->charFlags.prevStateId == PAS__TAILS__FLY || p->charFlags.prevStateId == PAS__TAILS__FLY_TURN)
        || ((p->charFlags.prevStateId == PAS__TAILS__UNNAMED_29)) || (p->charFlags.prevStateId == PAS__TAILS__UNNAMED_29_2)
        || (p->charFlags.prevStateId == PAS__TAILS__ATK_PIKO_PIKO_AIR) || (p->charFlags.prevStateId == PAS__TAILS__BOXING_GLOVES_AIR)) {
        if (!(p->charFlags.stateId == PAS__TAILS__FLY || p->charFlags.stateId == PAS__TAILS__FLY_TURN)) {
            if (p->charFlags.stateId != PAS__TAILS__UNNAMED_29) {
                if ((p->charFlags.stateId != PAS__TAILS__UNNAMED_29_2) && (p->charFlags.stateId != PAS__TAILS__ATK_PIKO_PIKO_AIR)
                    && (p->charFlags.stateId != PAS__TAILS__BOXING_GLOVES_AIR)) {
                    Player_StopSong(p, SE_TAILS__FLYING);
                }
            }
        }
    }

    if ((p->charFlags.prevStateId == PAS__GRINDING_NEUTRAL) || (p->charFlags.prevStateId == PAS__SONIC__GRINDING_2)
        || (p->charFlags.prevStateId == PAS__SONIC__GRINDING_2_2)) {
        if ((p->charFlags.stateId != PAS__GRINDING_NEUTRAL) && (p->charFlags.stateId != PAS__SONIC__GRINDING_2)
            && (p->charFlags.stateId != PAS__SONIC__GRINDING_2_2)) {
            Player_StopSong(p, SE_GRINDING);
        }
    }

    if ((p->charFlags.prevStateId == PAS__TAILS__SWIM || p->charFlags.prevStateId == PAS__TAILS__FLY_CHANGE_DIR)
        || (p->charFlags.prevStateId == PAS__TAILS__SWIM_DASH) || (p->charFlags.prevStateId == PAS__TAILS__SWIM_TURN)) {
        if (p->charFlags.stateId != PAS__TAILS__SWIM && p->charFlags.stateId != PAS__TAILS__FLY_CHANGE_DIR) {
            if (p->charFlags.stateId != PAS__TAILS__SWIM_DASH) {
                if (p->charFlags.stateId != PAS__TAILS__SWIM_TURN) {
                    Player_StopSong(p, SE_538);
                }
            }
        }
    }

    if ((p->charFlags.prevStateId == PAS__CREAM__FLY || p->charFlags.prevStateId == PAS__CREAM__FLY_2)
        && !(p->charFlags.stateId == PAS__CREAM__FLY || p->charFlags.stateId == PAS__CREAM__FLY_2)) {
        Player_StopSong(p, SE_CREAM__FLYING);
    }

    if ((p->charFlags.prevStateId == PAS__AMY__SPIN_DASH_CHARGE) && (p->charFlags.stateId != PAS__AMY__SPIN_DASH_CHARGE)) {
        Player_StopSong(p, SE_529);
    }
}

void EnablePartnerDependedActions(Player *p, eCharacter charIndexPlayer, eCharacter charIndexPartner)
{
    EPartnerDependendActions actions[NUM_CHARACTERS][NUM_CHARACTERS] = {
        [SONIC] = {
             [SONIC] = PDAS_SONIC_SONIC,   
             [CREAM] = PDAS_SONIC_CREAM,
             [TAILS] = PDAS_SONIC_TAILS,
             [KNUCKLES] = PDAS_SONIC_KNUCKLES,
             [AMY] = PDAS_SONIC_AMY,
        },
        [CREAM] = {
            [SONIC] = PDAS_CREAM_SONIC,
            [CREAM] = PDAS_CREAM_CREAM,
            [TAILS] = PDAS_CREAM_TAILS,
            [KNUCKLES] = PDAS_CREAM_KNUCKLES,
            [AMY] = PDAS_CREAM_AMY,
        },
        [TAILS] = {
            [SONIC] = PDAS_TAILS_SONIC,
            [CREAM] = PDAS_TAILS_CREAM,
            [TAILS] = PDAS_TAILS_TAILS,
            [KNUCKLES] = PDAS_TAILS_KNUCKLES,
            [AMY] = PDAS_TAILS_AMY,
        },
        [KNUCKLES] = {
            [SONIC] = PDAS_KNUCKLES_SONIC,
            [CREAM] = PDAS_KNUCKLES_CREAM,
            [TAILS] = PDAS_KNUCKLES_TAILS,
            [KNUCKLES] = PDAS_KNUCKLES_KNUCKLES,
            [AMY] = PDAS_KNUCKLES_AMY,
        },
        [AMY] =  {
            [SONIC] = PDAS_AMY_SONIC,
            [CREAM] = PDAS_AMY_CREAM,
            [TAILS] = PDAS_AMY_TAILS,
            [KNUCKLES] = PDAS_AMY_KNUCKLES,
            [AMY] = PDAS_AMY_AMY,
        }
    };

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        p->actions = actions[charIndexPlayer][charIndexPartner];
    } else {
        p->actions = PDAS_MP_SINGLEPAK;
    }
}

// TODO: const data order
const s16 gUnknown_080CE6A8[4][2] = {
    { 0x14A, 0x351 },
    { 0x640, 0x411 },
    { 0x0F0, 0x261 },
    { 0x4B8, 0x141 },
};

void sub_8014230(Player *p, Sprite2 *s)
{
    s32 speed;

    speed = p->qSpeedGround;
    speed = (speed >> 5) + (speed >> 6);
    speed = ABS(speed);
    if (speed >= 8) {
        if (speed > SPRITE_ANIM_SPEED(8)) {
            speed = SPRITE_ANIM_SPEED(8);
        }
    } else {
        speed = 8;
    }
    s->animSpeed = speed;
}

void Player_SetRingSpeedFactor(Player *p)
{
    u16 rings = gStageData.rings;

    if (p->actions & PDA_RING_SPEED_FACTOR) {
        if (rings >= 150) {
            p->charFlags.ringSpeedFactor = RSF_4;
        } else if (rings >= 100) {
            p->charFlags.ringSpeedFactor = RSF_3;
        } else if (rings >= 50) {
            p->charFlags.ringSpeedFactor = RSF_2;
        } else if (rings >= 11) {
            p->charFlags.ringSpeedFactor = RSF_1;
        } else {
            p->charFlags.ringSpeedFactor = RSF_0;
        }
    } else {
        p->charFlags.ringSpeedFactor = 0;
    }
}

void sub_80142CC(Player *p)
{
    u8 ringSpeedFactor = p->charFlags.ringSpeedFactor;

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (p->charFlags.boostIsActive && (p->actions & PDA_RING_SPEED_FACTOR) && !(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
            p->unk8C = Q(10);
            p->unk88 = Q(12);
        } else if (p->moveState & MOVESTATE_2) {
            p->unk8C = Q(10);
            p->unk88 = Q(12);
        } else {
            p->unk8C = Q(7.5);
            p->unk88 = Q(9.5);
        }

        p->unk90 = gUnknown_080CECB2[ringSpeedFactor][0];
        p->unk94 = gUnknown_080CECB2[ringSpeedFactor][1];

        if (p->timerSpeedup != 0) {
            p->unk90 *= 2;
            p->unk94 *= 2;
            return;
        }
        if ((CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) && (p->timerSlowItem != 0)) {
            p->unk8C >>= 2;
            p->unk88 >>= 2;
            p->unk90 >>= 1;
            p->unk94 >>= 1;
        }
    } else {
        p->unk8C = Q(7.5); // Lowest base values. TODO: macro!
        p->unk88 = Q(9.5); // Lowest base values. TODO: macro!
        p->unk90 = 0xC; // TODO: same as gUnknown_080CECB2[1][0]!
        p->unk94 = Q(0.25); // TODO: same as gUnknown_080CECB2[1][1]!
    }
}

void sub_80143E0(Player *p)
{
    if (p->actions & PDA_RING_SPEED_FACTOR) {
        if (p->charFlags.boostIsActive) {
            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                p->boostEffectCounter = gUnknown_080CECC6[p->charFlags.ringSpeedFactor];
                if (ABS(p->qSpeedGround) < Q(4.75)) {
                    Player_BoostModeDisengage(p);
                }
            }
        } else if (!(p->moveState & MOVESTATE_IN_AIR)) {
            if (ABS(p->qSpeedGround) >= p->unk8C) {
                s16 boostEffectCounter = p->boostEffectCounter;
                s16 newCounter = gUnknown_080CECC6[p->charFlags.ringSpeedFactor];
                if (boostEffectCounter >= newCounter) {
                    Player_BoostModeEngage(p);

                    if (p->charFlags.someIndex == 1) {
                        gCamera.SA2_LABEL(qUnk8) = Q(4);
                        Player_PlaySong(p, SE_CHAR_BOOST);
                    }
                }
            } else {
                p->boostEffectCounter = 0;
            }
        } else {
            p->boostEffectCounter = 0;
        }
    }
}

void sub_80144B4(Player *p)
{
    s32 qSpeedGround = ABS(p->qSpeedGround);

    if (qSpeedGround <= Q(1.25)) {
        p->charFlags.runPattern = 0;
    } else if (qSpeedGround <= Q(2.5)) {
        p->charFlags.runPattern = 1;
    } else if (qSpeedGround <= Q(4)) {
        p->charFlags.runPattern = 2;
    } else if ((qSpeedGround <= Q(7)) || (p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
        p->charFlags.runPattern = 3;
    } else if (qSpeedGround <= Q(9)) {
        p->charFlags.runPattern = 4;
    } else {
        p->charFlags.runPattern = 5;
    }
}

void Player_8014550(Player *p)
{
    u16 rings;

    if (!(gStageData.unk4 == 5 || gStageData.unk4 == 6) && ((p->framesInvulnerable <= 0)) && (p->framesInvincible <= 0)) {
        if (p->moveState & MOVESTATE_GRINDING) {
            p->layer = PLAYER_LAYER_BACK;
            Player_StopSong(p, SE_GRINDING);
            p->moveState &= ~MOVESTATE_GRINDING;
        }

        p->qCamOffsetY = 0;

        if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
            Player_BoostModeDisengage(p);

            if ((p->charFlags.someIndex != 2) && (gStageData.act != ACT_SPECIAL && gStageData.act != ACT_OVERWORLD)
                && (gStageData.act != ACT_BONUS_CAPSULE) && (gStageData.act != ACT_BONUS_ENEMIES)) {
                if (0x30 & p->unk13C) {
                    p->unk13C &= 0xCF;
                } else if (gStageData.rings == 0) {
                    Player_HitWithoutRingsUpdate(p);
                    return;
                } else if (p->charFlags.someIndex == 1) {
                    rings = gStageData.rings;
                    gStageData.rings = 0;
                    sub_802AE64(p, rings);
                    if ((GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) && (p->charFlags.someIndex == 1)) {
                        sub_80274AC(rings, gStageData.rings);
                    }
                }
            }
        }

        p->moveState &= ~MOVESTATE_COLLIDING_ENT;
        p->sprColliding = NULL;
        SetPlayerCallback(p, Player_8008CD0);
        p->framesInvulnerable = 120;
    }
}

void sub_8014670(Player *p)
{
    if (gStageData.unk4 == 3) {
        if (p->charFlags.stateId != PAS__HIT) {
            if (p->framesInvulnerable > 0) {
                p->framesInvulnerable--;
            }
        }

        if (p->framesInvincible > 0) {
            if (--p->framesInvincible == 0) {
                p->unk13C &= 0xBF;
            }
        }

        if (p->timerSpeedup > 0) {
            p->timerSpeedup--;
        }

        if (p->timerSlowItem > 0) {
            p->timerSlowItem--;
        }

        if (p->unk62 > 0) {
            p->unk62--;
        }

        if (p->unk66 > 0) {
            p->unk66--;
        }
    }
}

void sub_8014710(Player *p)
{
    u8 temp_r0;

    if (p->charFlags.someIndex == 1) {
        bool32 var_r5 = FALSE;
        // asm("mov r5, #0" : "=r"(var_r5));

        if ((gStageData.unk4 == 3) && !(p->actions & MOVESTATE_40000) && !(p->moveState & MOVESTATE_DEAD)) {
            if ((p->unk57 == 0) || (--p->unk57 == 0)) {
                if (p->unk56 == 0) {
                    var_r5 = TRUE;
                    goto yeet;
                } else {
                    p->unk56 -= 1;
                    p->unk57 = 120;
                    sub_801782C(p, p->unk56);
                }
            }

            if (var_r5) {
            yeet:
                asm("" ::"r"(var_r5));
                Player_PlaySong(p, SE_157);
                Player_HitWithoutRings(p);
            }
        }
    }
}

void Player_801479C(Player *p)
{
    u8 *pUnk26;
    u8 unk26;
    s32 unk88;
    u8 temp_r3_2;
    s32 *pUnk88 = &p->unk88;
    s32 qSpeed;

    if (p->qSpeedGround > (s16)p->unk88) {
        p->qSpeedGround = +p->unk88;
    } else if (p->qSpeedGround < -(s16)p->unk88) {
        p->qSpeedGround = -p->unk88;
    }

    qSpeed = p->qSpeedGround;
    pUnk26 = &p->unk26;

    p->qSpeedAirX = Q_MUL(COS_24_8((unk26 = *pUnk26) * 4), qSpeed);

    if (!(p->moveState & MOVESTATE_IN_AIR)) {
        p->qSpeedAirY = 0;
    }

    p->qSpeedAirY += Q_MUL(SIN_24_8(unk26 * 4), qSpeed);
}

s16 sub_801480C(Player *p)
{
    u8 var_r5 = p->unk26;

    if (p->keyInput2 & gStageData.buttonConfig.jump) {
        u8 temp_r6 = sub_8031BAC(p);
        if (temp_r6 != 2) {
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r5 = ((u32)(0 - ((var_r5 + 0x40) << 0x18)) >> 0x18);
                var_r5 = var_r5 - 0x40;
            }
            if (sub_8012E54((u8)(var_r5 + 0x80), p) > 3) {
                if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
                    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                        if (temp_r6 != 0) {
                            p->qWorldY -= Q(2);
                        }
                        SetPlayerCallback(p, Player_8007EAC);
                    } else {
                        if (p->actions & PDA_SPIN_JUMP) {
                            if (temp_r6 != 0) {
                                p->qWorldY -= Q(2);
                            }
                            SetPlayerCallback(p, Player_Shared_SpinJumpInit);
                        } else if (((p->actions & (PDA_2 | PDA_4)) == PDA_4) && (DPAD_DOWN & p->keyInput)) {
                            SetPlayerCallback(p, Player_Amy_LeapInit);
                        } else {
                            if (temp_r6 != 0) {
                                p->qWorldY -= Q(2);
                            }
                            SetPlayerCallback(p, Player_Shared_JumpInit);
                        }
                    }
                } else {
                    if (temp_r6 != 0) {
                        p->qWorldY -= Q(2);
                    }
                    SetPlayerCallback(p, Player_Shared_SpinJumpInit);
                }

                if (MOVESTATE_COLLIDING_ENT & p->moveState) {
                    p->moveState &= ~MOVESTATE_COLLIDING_ENT;
                    p->sprColliding = NULL;
                }
                return TRUE;
            }
        }
    }

    return FALSE;
}

void sub_8014940(Player *p)
{
    s32 forMatching;
    s32 temp_r5;
    s32 temp_r6;
    s16 qSpeed;

    forMatching = p->unk90 * 2;
    temp_r5 = forMatching;

    temp_r6 = p->unk8C;
    if (p->charFlags.stateId != PAS__HIT) {
        if (!(MOVESTATE_8 & p->moveState)) {
            qSpeed = p->qSpeedAirX;
            if (DPAD_LEFT & p->keyInput) {
                if (!(MOVESTATE_2000 & p->moveState)) {
                    p->moveState |= MOVESTATE_FACING_LEFT;
                }

                qSpeed -= temp_r5;
                if (qSpeed < -temp_r6) {
                    qSpeed += temp_r5;
                    if (qSpeed > -temp_r6) {
                        qSpeed = -temp_r6;
                    }
                }
            } else if (DPAD_RIGHT & p->keyInput) {
                if (!(MOVESTATE_2000 & p->moveState)) {
                    p->moveState &= ~MOVESTATE_FACING_LEFT;
                }
                qSpeed += temp_r5;
                if (qSpeed > temp_r6) {
                    qSpeed -= temp_r5;
                    if (qSpeed < temp_r6) {
                        qSpeed = temp_r6;
                    }
                }
            }
            p->qSpeedAirX = (s16)qSpeed;
        }
    }
}

void Player_80149E4(Player *p)
{
    s16 temp_r0;
    s16 temp_r2;
    u8 var_r1;

    temp_r2 = (u16)p->qSpeedAirY;
    var_r1 = (p->moveState & MOVESTATE_GRAVITY_SWITCHED) ? 0x80 : 0;
    temp_r0 = p->qSpeedAirX;
    if ((temp_r0 != 0) || (temp_r2 != 0)) {
        var_r1 = ArcTan2(temp_r0, (s16)temp_r2) >> 0x8;
    }
    var_r1 = ((var_r1 - 0x20) & ~0x3F);
    switch (var_r1 >> 6) {
        case 0:
            sub_8011D08(p);
            break;
        case 2:
            sub_8011E70(p);
            break;
        case 1:
            sub_8011FB8(p);
            break;
        case 3:
            sub_8012118(p);
            break;
    }
}

bool16 sub_8014A60(Player *p)
{
    if ((DPAD_ANY & p->keyInput) == DPAD_DOWN) {
        if ((p->qSpeedGround == 0) && !((p->unk26 + 0x20) & 0xC0) && !(p->moveState & (MOVESTATE_GRINDING | MOVESTATE_JUMPING))) {
            SetPlayerCallback(p, Player_8007FE8);
            return TRUE;
        }

        if (p->qSpeedGround <= -Q(0.5) || p->qSpeedGround >= +Q(0.5)) {
            if (!((MOVESTATE_GRINDING | MOVESTATE_JUMPING) & p->moveState) && ((p->actions & (PDA_2 | PDA_4)) == PDA_2)
                && !(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                SetPlayerCallback(p, Player_800891C);
                Player_PlaySong(p, SE_SPIN_ATTACK);

                return TRUE;
            }
        }
    }

    return FALSE;
}

bool32 sub_8014AF8(Player *p)
{
    PlayerUnkC4 *unkC4 = TASK_DATA(gCurTask);
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if ((p->qSpeedGround == 0) && !((p->unk26 + 0x20) & 0xC0) && !(p->keyInput & gStageData.buttonConfig.trick)
            && !(p->moveState
                 & (MOVESTATE_IGNORE_INPUT | MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_GRINDING | MOVESTATE_40 | MOVESTATE_JUMPING))) {
            u16 newAnim;
            if (p->idleAndCamCounter > 0) {
                p->idleAndCamCounter--;
            } else {
                if (unkC4->playerId == 0) {
                    p->charFlags.stateId = PAS__AWAIT_INPUT_A;
                } else if ((GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) && (p->charFlags.character == AMY)
                           && (partner->charFlags.character == SONIC)) {
                    p->charFlags.stateId = PAS__AMY__IDLE_2;
                } else {
                    p->charFlags.stateId = PAS__AWAIT_INPUT_B;
                }

                return TRUE;
            }
        } else {
            p->idleAndCamCounter = TIME(0, 6);
        }
    }

    return FALSE;
}

s16 sub_8014BC4(Player *p)
{
    if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {
        return FALSE;
    }
    if (CURRENT_LEVEL == 1) {
        return FALSE;
    }
    if (CURRENT_LEVEL == 11) {
        return FALSE;
    }

    if (p->keyInput & gStageData.buttonConfig.trick) {
        if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
            return TRUE;
        }

        if (p->timeSinceTagActionDelay < TAG_ACTION_DELAY) {
            p->timeSinceTagActionDelay++;
        } else {
            if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGING)) {
                Player_PlaySong(p, SE_TAG_ACTION_CHARGING);
            }
            p->moveState |= MOVESTATE_TAG_ACTION_CHARGING;

            if (p->timeSinceTagActionCharge == TAG_ACTION_CHARGING_TIME) {
                Player_BoostModeDisengage(p);
                sub_80193A4(p);

                if ((p->moveState & (MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR)) == MOVESTATE_IN_AIR) {
                    SetPlayerCallback(p, sub_800E150);
                } else {
                    SetPlayerCallback(p, Player_80077CC);
                }

                Player_StopSong(p, SE_TAG_ACTION_CHARGING);
                Player_PlaySong(p, SE_TAG_ACTION_CHARGED);
                p->moveState &= ~(MOVESTATE_TAG_ACTION_CHARGING | MOVESTATE_8 | MOVESTATE_2);
                p->moveState |= MOVESTATE_TAG_ACTION_CHARGED;
                p->timeSinceTagActionCharge = 0;
                return TRUE;
            }
        }
    } else {
        if ((p->actions & PDA_800000) && (p->charFlags.unk2C_04) && (p->timeSinceTagActionDelay != 0)
            && (p->timeSinceTagActionDelay < TAG_ACTION_DELAY)) {
            p->charFlags.unk2C_04 = 0;
            p->timeSinceTagActionDelay = 0;
            Player_InitTrick(p);
        } else {
            p->timeSinceTagActionDelay = 0;

            if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
                Player *partner = GET_SP_PLAYER_V1(PLAYER_2);
                sub_800BF78(p);
                partner->moveState &= ~(MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_1000000);
                p->moveState &= ~(MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_1000000);
                sub_80193CC(p);
                Player_StopSong(p, SE_TAG_ACTION_CHARGING);
            } else {
                if (p->timeSinceTagActionCharge != 0) {
                    Player_StopSong(p, SE_TAG_ACTION_CHARGING);
                }
                sub_80193A4(p);
                p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGING;
            }
            p->timeSinceTagActionCharge = 0;
        }
    }

    return FALSE;
}

bool16 sub_8014D70(Player *p)
{
    Player *partner;

    if ((p->moveState & MOVESTATE_TAG_ACTION_CHARGED) && ((p->unk26 + 0x20) & 0xC0)) {
        switch (p->charFlags.stateId) {
            case 8:
            case 9:
                p->charFlags.stateId = PAS__RUN;
                SetPlayerCallback(p, Player_8005380);
                break;
            case 18:
                p->charFlags.stateId = PAS__BRAKE;
                SetPlayerCallback(p, Player_8005380);
                break;
            case 0:
            case 3:
            case 14:
                p->charFlags.stateId = PAS__IDLE;
                SetPlayerCallback(p, Player_8005380);
                break;
            case 21:
                if (p->actions & PDA_SPIN_JUMP) {
                    p->charFlags.stateId = PAS__SPIN_JUMP_B;
                } else {
                    p->charFlags.stateId = PAS__JUMP;
                }

                SetPlayerCallback(p, Player_800DAF4);
                break;
        }
        partner = GET_SP_PLAYER_V1(PLAYER_2);
        partner->moveState &= ~(MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_1000000);
        p->moveState &= ~(MOVESTATE_TAG_ACTION_CHARGED | MOVESTATE_1000000);
    }

    return 0;
}

void sub_8014E70(Player *p)
{
    s32 temp_r1;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r8;
    s8 var_r2;
    u8 var_r4;
    s16 i;

    var_r8 = 0;
    for (i = 0; i < 2; i++) {
        var_r2 = 0x40;
        if (p->qSpeedGround != 0) {
            if (p->qSpeedGround > 0) {
                var_r2 = 0xC0;
            }
        } else if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            var_r2 = -0x40;
        }

        if (i != 0) {
            if (ABS(p->qSpeedGround) <= Q(3)) {
                var_r2 += 0x80;
            } else {
                continue;
            }
        }

        var_r4 = p->unk26;
        var_r4 += var_r2;
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r4 += 0x40;
            var_r4 = ((-(var_r4 << 0x18)) >> 0x18);
            var_r4 -= 0x40;
        }
        temp_r2 = Q(sub_8011BFC(var_r4, p));

        if (temp_r2 <= 0) {
            var_r8 = 1;
            temp_r1 = (s32)((var_r4 + 0x20) & 0xC0) >> 6;
            switch (temp_r1) {
                case 0:
                    p->qWorldY += temp_r2;
                    p->unk26 = (u8)temp_r1;
                    if (i == 0) {
                        p->qSpeedAirY = 0;
                        p->qSpeedGround = 0;
                    }
                    break;
                case 1:
                    var_r0 = p->qWorldX - temp_r2;
                    goto block_28;
                case 2:
                    p->qWorldY -= temp_r2;
                    p->unk26 = 0;
                    if (i == 0) {
                        p->qSpeedAirY = 0;
                        p->qSpeedAirX = 0;
                        p->qSpeedGround = 0;
                    }
                    p->moveState |= MOVESTATE_IN_AIR;
                    break;
                case 3:
                    var_r0 = p->qWorldX + temp_r2;
                block_28:
                    p->qWorldX = var_r0;
                    if (i == 0) {
                        if (!(p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
                            p->moveState |= MOVESTATE_40;
                        }
                        p->qSpeedAirX = 0;
                        p->qSpeedGround = 0;
                    }
                    break;
            }
        }
    }

    if (var_r8 != 0) {
        p->unk99 = 0;
        p->unk9A = 0;
    }
}

void sub_8014FA4(Player *p)
{
    u8 sp00[2];
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r2;
    struct _anonymous *temp_r4;
    u8 temp_r7;
    u8 *temp_r0_2;
    u8 *temp_r6;
    s32 qSpeedGround;
    s32 qSpeedX;
    s32 qSpeedY;

    var_r2 = 0x40;
    if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
        var_r2 = 0xC0;
    }
    temp_r7 = p->unk26 + var_r2;
    sp00[0] = p->charFlags.unk28;
    sp00[1] = p->charFlags.unk29;
    temp_r2 = Q(sub_8011BFC(temp_r7, p));
    p->charFlags.unk28 = sp00[0];
    p->charFlags.unk29 = sp00[1];
    if (temp_r2 <= 0) {
        temp_r0 = (s32)((temp_r7 + 0x20) & 0xC0) >> 6;
        switch (temp_r0) {
            case 0:
                p->qWorldY += temp_r2;
                qSpeedY = p->qSpeedAirY;
                p->qSpeedAirY = -qSpeedY;
                break;
            case 1:
                p->qWorldX -= temp_r2;
                qSpeedX = p->qSpeedAirX;
                p->qSpeedAirX = -qSpeedX;
                break;
            case 2:
                p->qWorldY -= temp_r2;
                qSpeedY = p->qSpeedAirY;
                p->qSpeedAirY = -qSpeedY;
                qSpeedX = p->qSpeedAirX;
                p->qSpeedAirX = -qSpeedX;
                break;
            case 3:
                p->qWorldX += temp_r2;
                qSpeedX = p->qSpeedAirX;
                p->qSpeedAirX = -qSpeedX;
                break;
        }
        qSpeedGround = p->qSpeedGround;
        p->qSpeedGround = -qSpeedGround;
        p->unk99 = 0;
        p->unk9A = 0;
    }
}

// (88.35%) https://decomp.me/scratch/Ao5NW
NONMATCH("asm/non_matching/game/stage/player__sub_8015064.inc", s16 sub_8015064(Player *p))
{
    s16 var_r0;
    s16 result;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 qWorldX;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 qWorldY;
    u32 temp_r0;
    s32 camUnk10, camUnk14;
    struct Camera *cam = &gCamera;

    qWorldX = p->qWorldX;
    qWorldY = p->qWorldY;
    result = 0;

    if (p->moveState & MOVESTATE_DEAD) {
        return TRUE;
    }

    if (sub_8016FA8(p)) {
        p->moveState |= MOVESTATE_DEAD;
        if (p->moveState & MOVESTATE_80) {
            p->qSpeedAirY = -0x2A0;
        } else {
            p->qSpeedAirY = -0x4E0;
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            qWorldY = Q(cam->minY);
        } else {
            qWorldY = Q(cam->maxY) - 1;
        }
        Player_HitWithoutRingsUpdate(p);
        result = 1;
    }

    camUnk10 = cam->minY;
    camUnk14 = cam->maxY;

    var_r0_2 = Q(cam->minX + 12);
    if (qWorldX >= var_r0_2) {
        temp_r1 = Q(cam->maxX) - Q(11) - 1;
        var_r0_2 = qWorldX;
        if (var_r0_2 > temp_r1) {
            var_r0_2 = temp_r1;
        }
    }

    var_r0_3 = Q(camUnk10);
    if (qWorldY >= var_r0_3) {
        temp_r1_2 = Q(camUnk14) - 1;
        var_r0_3 = qWorldY;
        if (var_r0_3 > temp_r1_2) {
            var_r0_3 = temp_r1_2;
        }
    }
    if (var_r0_2 != qWorldX) {
        p->qSpeedAirX = 0;
        p->qSpeedGround = 0;
    }
    if (var_r0_3 != qWorldY) {
        p->qSpeedAirY = 0;
        p->qSpeedGround = 0;
    }
    p->qWorldX = var_r0_2;
    p->qWorldY = var_r0_3;

    return result;
}
END_NONMATCH

void sub_8015144(Player *p)
{
    s32 sinValue;
    s32 var_r0;
    s32 qSpeed;

    var_r0 = (p->unk26 + 0x60) & 0xFF;
    if (var_r0 < (u8)-0x40) {
        if (!(p->moveState & 2)) {
            qSpeed = (SIN_24_8(p->unk26 * 4) * 3) >> 5;
            if (p->qSpeedGround != 0) {
                p->qSpeedGround += qSpeed;
            }
        } else {
            if (p->qSpeedGround != 0) {
                sinValue = SIN_24_8(p->unk26 * 4) * 60;
                qSpeed = I(sinValue);

                if (p->qSpeedGround > 0) {
                    if (qSpeed <= 0) {
                        qSpeed = I(sinValue) >> 2;
                    }
                } else if (qSpeed >= 0) {
                    qSpeed = I(sinValue) >> 2;
                }

                p->qSpeedGround += qSpeed;
            }
        }
    }
}

void sub_80151C4(Player *p)
{
    p->qSpeedGround += ((SIN_24_8(p->unk26 * 4) * 5) >> 5);

    if (DPAD_LEFT & p->keyInput) {
        if (p->qSpeedGround < 0 || p->qSpeedGround > Q(1)) {
            p->qSpeedGround -= Q(8. / 256.);
        }
    } else if (DPAD_RIGHT & p->keyInput) {
        if ((p->qSpeedGround + Q(1)) < Q(0) || (p->qSpeedGround + Q(1)) > Q(1)) {
            p->qSpeedGround += Q(8. / 256.);
        }
    }
}

void sub_8015228(Player *p)
{
    u8 sp8, sp9;
    s16 var_r0;
    s32 worldX;
    s32 worldY;
    s32 var_r0_2;
    s32 var_sl;
    s8 *temp_r4;
    s8 *temp_r4_2;
    s8 *temp_r7;
    u8 worldX_2;
    u8 temp_r4_3;
    u8 *temp_r3;
    u8 *var_r4;
    void (*var_r1)(Player *);

    worldX = I(p->qWorldX);
    worldY = I(p->qWorldY);
    if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {
        return;
    }

    if (ABS(p->qSpeedGround) >= Q(0.5)) {
        return;
    }

    if (SA2_LABEL(sub_801E4E4)(worldY + p->spriteOffsetY, worldX, p->layer, 8, NULL, SA2_LABEL(sub_801EE64)) < 9) {
        return;
    }
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        {
            s32 y = worldY - p->spriteOffsetY;
            s32 v = worldX - 2;
            var_sl = SA2_LABEL(sub_801E4E4)(y, v - p->spriteOffsetX, p->layer, -8, &sp8, SA2_LABEL(sub_801EE64));
        }
        {
            s32 y = worldY - p->spriteOffsetY;
            s32 v = worldX + 2;
            var_r0_2 = SA2_LABEL(sub_801E4E4)(y, v + p->spriteOffsetX, p->layer, -8, &sp9, SA2_LABEL(sub_801EE64));
        }
    } else {
        {
            s32 y = worldY + p->spriteOffsetY;
            s32 v = worldX - 2;
            var_sl = SA2_LABEL(sub_801E4E4)(y, v - p->spriteOffsetX, p->layer, 8, &sp8, SA2_LABEL(sub_801EE64));
        }
        {
            s32 y = worldY + p->spriteOffsetY;
            s32 v = worldX + 2;
            var_r0_2 = SA2_LABEL(sub_801E4E4)(y, v + p->spriteOffsetX, p->layer, 8, &sp9, SA2_LABEL(sub_801EE64));
        }
    }
    if ((var_sl > 8) && (var_r0_2 == 0) && ((sp9 == 0xFF) || (sp9 == 1) || (sp9 == 0x7F) || (sp9 == 0x81))) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            SetPlayerCallback(p, Player_StandOnEdgeForwardInit);
        } else {
            SetPlayerCallback(p, Player_StandOnEdgeBackwardInit);
        }
    } else if ((var_sl == 0) && (var_r0_2 > 8) && ((sp8 == 0xFF) || (sp8 == 1) || (sp8 == 0x7F) || (sp8 == 0x81))) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            SetPlayerCallback(p, Player_StandOnEdgeBackwardInit);
        } else {
            SetPlayerCallback(p, Player_StandOnEdgeForwardInit);
        }
    }
}

void sub_80153BC(Player *p)
{
    u16 param2;
    s32 var_r5;
    s8 *temp_r1_3;
    u32 temp_r1;
    u32 temp_r1_2;

    var_r5 = 0;
    if ((IsInWater(I(p->qWorldX), I(p->qWorldY), &param2) << 0x10) != 0) {
        if (!(p->moveState & MOVESTATE_80)) {
            var_r5 = 1;
            p->qSpeedAirX >>= 2;
            p->qSpeedAirY >>= 2;
        }
        p->moveState |= MOVESTATE_80;
    } else {
        if (MOVESTATE_80 & p->moveState) {
            var_r5 = 1;
        }
        p->moveState &= ~MOVESTATE_80;
        p->unk56 = 0xE;
        p->unk57 = 0x78;
    }
    if ((var_r5 != 0) && (gStageData.unk4 == 3) && !(p->moveState & MOVESTATE_DEAD)) {
        sub_80172F0(p, param2);
        Player_PlaySong(p, SE_156);
    }
    sub_8014710(p);
}

s32 sub_8015460(Player *p)
{
    s16 sp00;
    s32 temp_r1;
    s32 var_r5;
    u16 temp_r1_2;
    u16 var_r0;
    u16 var_r0_2;
    u32 temp_r1_3;
    u32 temp_r1_4;

    var_r5 = 0;
    IsInWater(I(p->qWorldX), I(p->qWorldY) + p->spriteOffsetY, &sp00);
    if ((p->qWorldY > Q(sp00)) || (p->qSpeedAirY > 0)) {
        p->qSpeedAirY -= Q(16. / 256.);
    } else {
        p->qWorldY = Q(sp00);
        p->qSpeedAirY = 0;
    }

    if (DPAD_RIGHT & p->keyInput) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
            var_r0 = 0;
            p->qSpeedAirX = var_r0;
            var_r5 = 3;
        } else if (p->qSpeedAirX < +Q(1)) {
            p->qSpeedAirX += 8;
            var_r5 = 1;
        } else {
            var_r5 = 1;
        }
    } else if (DPAD_LEFT & p->keyInput) {
        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            p->moveState |= MOVESTATE_FACING_LEFT;
            p->qSpeedAirX = 0;
            var_r5 = 3;
        } else {
            if (p->qSpeedAirX > -Q(1)) {
                p->qSpeedAirX -= Q(8. / 256.);
            }

            var_r5 = 1;
        }
    } else if (DPAD_UP & p->keyInput) {
        p->qSpeedAirX >>= 1;
        if (p->qSpeedAirY != 0) {
            p->qSpeedAirY -= Q(32. / 256.);
        }
        var_r5 = 2;
    } else if (DPAD_DOWN & p->keyInput) {
        var_r5 = 4;
    } else {
        p->qSpeedAirX >>= 1;
    }

    Player_80149E4(p);
    p->moveState &= ~MOVESTATE_40;
    return var_r5;
}

bool32 sub_8015568(Player *p)
{
    if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {
        return 0;
    }
    if ((s32)((p->unk26 + 0x40) << 0x18) <= 0) {
        return 0;
    }
    if (!(p->keyInput2 & gStageData.buttonConfig.attack)) {
        return 0;
    }

    switch (p->charFlags.character) {
        case SONIC: {
            sub_8015568__shared_inline(p);

            if (p->unk54 != 0) {
                SetPlayerCallback(p, sub_800C87C);
                sub_801EBC0(0xD, p);
                return 1;
            }

            switch (p->actions & (PDA_8 | PDA_10)) {
                case 0:
                    SetPlayerCallback(p, sub_8019FF8);
                    return 1;
                case PDA_8:
                    SetPlayerCallback(p, sub_801A05C);
                    return 1;
                case (PDA_8 | PDA_10):
                    SetPlayerCallback(p, Player_Shared_InitPikoPikoAttack);
                    return 1;
            }
        } break;

        case CREAM: {
            sub_8015568__shared_inline(p);

            switch (p->actions & (PDA_8 | PDA_10)) {
                case 0:
                    SetPlayerCallback(p, sub_801AA54);
                    return 1;
                case PDA_8:
                    SetPlayerCallback(p, sub_801AAEC);
                    return 1;
                case PDA_10:
                    SetPlayerCallback(p, sub_801AB10);
                    return 1;
                case (PDA_8 | PDA_10):
                    SetPlayerCallback(p, Player_Shared_InitPikoPikoAttack);
                    return 1;
            }
        } break;

        case TAILS: {
            sub_8015568__shared_inline(p);

            if (p->unk54 != 0) {
                SetPlayerCallback(p, sub_800C87C);
                sub_801EBC0(0xD, p);
                return 1;
            }

            switch (p->actions & (PDA_8 | PDA_10)) {
                case 0:
                    SetPlayerCallback(p, sub_801BCCC);
                    return 1;
                case PDA_8:
                    SetPlayerCallback(p, sub_801BD1C);
                    return 1;
                case (PDA_8 | PDA_10):
                    SetPlayerCallback(p, Player_Shared_InitPikoPikoAttack);
                    return 1;
            }
        } break;

        case KNUCKLES: {
            sub_8015568__shared_inline(p);

            if (p->unk54 == 0) {
                switch (p->actions & (PDA_8 | PDA_10)) {
                    case 0:
                        SetPlayerCallback(p, sub_801D7B0);
                        return 1;
                    case PDA_8:
                        SetPlayerCallback(p, sub_801D804);
                        return 1;
                    case (PDA_8 | PDA_10):
                        SetPlayerCallback(p, Player_Shared_InitPikoPikoAttack);
                        return 1;
                }
            } else {
                SetPlayerCallback(p, sub_800C87C);
                sub_801EBC0(0xD, p);
                return 1;
            }
        } break;

        case AMY: {
            if (p->unk54) {
                sub_8015568__shared_inline(p);

                SetPlayerCallback(p, sub_800C87C);
                sub_801EBC0(0xD, p);
                return 1;
            } else if (((DPAD_ANY & p->keyInput) == DPAD_DOWN) && (p->actions & PDA_20)) {
                sub_8015568__shared_inline(p);

                SetPlayerCallback(p, Player_Amy_HammerJumpInit);
                return 1;
            } else {
                sub_8015568__shared_inline(p);

                switch (p->actions & (PDA_8 | PDA_10)) {
                    case 0:
                        SetPlayerCallback(p, sub_801E69C);
                        return 1;
                    case (PDA_8 | PDA_10):
                        SetPlayerCallback(p, Player_Shared_InitPikoPikoAttack);
                        return 1;
                }
            }
        } break;
    }

    return 0;
}

// (90.11%) https://decomp.me/scratch/TR6YA
NONMATCH("asm/non_matching/game/stage/player__sub_8015A44.inc", void sub_8015A44(Player *p))
{
    s16 dx;
    s16 dy;
    s16 i;
    s32 param2;

#ifndef NON_MATCHING
    register Player *partner asm("sl") = GET_SP_PLAYER_V1(PLAYER_2);
#else
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);
#endif
    if ((p->charFlags.someIndex == 2) || (p->charFlags.someIndex == 5)) {
        return;
    }
    if (gStageData.unk4 != 3) {
        return;
    }
    if (p->framesInvulnerable != 0) {
        return;
    }
    if (p->moveState & MOVESTATE_1000000) {
        return;
    }

    for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
        Player *playerLoop = &gPlayers[i];
        if (playerLoop == p) {
            continue;
        }

        if (playerLoop->charFlags.someIndex == 5) {
            continue;
        }
        if (playerLoop->charFlags.someIndex == 2) {
            continue;
        }

        if (MOVESTATE_1000000 & playerLoop->moveState) {
            continue;
        }
        if (p->moveState & MOVESTATE_20000000) {
            continue;
        }
        if (playerLoop->moveState & MOVESTATE_20000000) {
            continue;
        }
        dx = I(p->qWorldX - playerLoop->qWorldX);
        dy = I(p->qWorldY - playerLoop->qWorldY);
        if (ABS(dx) > 0x40) {
            continue;
        }
        if (ABS(dy) > 0x40) {
            continue;
        }
        if ((param2 = sub_80210BC(playerLoop, 1, p, 1))) {
            if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
                sub_8015C90(p, param2);
                break;
            } else if (p->charFlags.stateId != PAS__SPIN_DASH) {
                if (playerLoop->charFlags.stateId == PAS__SPIN_DASH) {
                    sub_8015C90(p, param2);
                    playerLoop->framesInvulnerable = TIME(0, 2);

                    if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {

#if 01
                        goto line158;
#else
                        sub_80276A8(gStageData.playerIndex);
                        sub_80293E8(p);
#endif
                    } else {
                        break;
                    }
                } else {
                    sub_8015C90(p, param2);
                    break;
                }
            } else if (playerLoop->charFlags.stateId != PAS__SPIN_DASH) {
                Player_8014550(p);
                if ((gStageData.mpOpponentPlayerIndex == i) || (gStageData.mpOpponentPlayerIndex == gStageData.playerIndex)) {
                    sub_80276A8(i);
                    sub_80293E8(playerLoop);
                }
                break;
            line158:
                if ((gStageData.mpOpponentPlayerIndex == i) || (gStageData.mpOpponentPlayerIndex == gStageData.playerIndex)) {
                    sub_80276A8(gStageData.playerIndex);
                    sub_80293E8(p);
                }
                break;
            } else {
                sub_8015C90(p, param2);
                break;
            }
        } else if ((param2 = sub_80210BC(playerLoop, 1, p, 0))) {
            if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
                if (playerLoop != partner) {
                    Player_8014550(p);
                } else {
                    sub_8015C90(p, param2);
                }
            } else {
                Player_8014550(p);
                if ((gStageData.mpOpponentPlayerIndex == i) || (gStageData.mpOpponentPlayerIndex == gStageData.playerIndex)) {
                    sub_80276A8(i);
                    sub_80293E8(playerLoop);
                }
            }

            break;
        } else if ((param2 = sub_80210BC(playerLoop, 0, p, 1))) {
            sub_8015C90(p, param2);
            playerLoop->framesInvulnerable = 120;
            if (CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) {
                if ((gStageData.mpOpponentPlayerIndex == i) || (gStageData.mpOpponentPlayerIndex == gStageData.playerIndex)) {
                blk:
                    sub_80276A8(gStageData.playerIndex);
                    sub_80293E8(p);
                }
            }

            break;
        } else if ((param2 = sub_80210BC(playerLoop, 0, p, 0))) {
            sub_8015C90(p, param2);
            break;
        }
    }
}
END_NONMATCH

const s16 gUnknown_080CE6B8[NUM_CHARACTERS][2] = {
    [SONIC] = { 0x0160, 0x02C0 },    [CREAM] = { 0x01C0, 0x0380 }, [TAILS] = { 0x01A0, 0x0340 },
    [KNUCKLES] = { 0x0140, 0x0280 }, [AMY] = { 0x0180, 0x0300 },
};

// (96.29%) https://decomp.me/scratch/Hbq4u
NONMATCH("asm/non_matching/game/stage/player__sub_8015C90.inc", void sub_8015C90(Player *p, u32 param2))
{
    s16 temp_r0;
    s16 temp_r0_2;
    s16 *temp_r1;
    s32 temp_r1_2;
    u16 var_r0;
    u8 *var_r5;

    temp_r1 = &p->framesInvulnerable;
    p->framesInvulnerable = 4;
    if (0xC0000 & param2) {
        if (0x40000 & param2) {
            p->qSpeedAirX = +gUnknown_080CE6B8[p->charFlags.character][0];
        } else {
            p->qSpeedAirX = -gUnknown_080CE6B8[p->charFlags.character][0];
        }
    }
    if (!(0x20000 & param2)) {
        p->qSpeedAirY = -gUnknown_080CE6B8[p->charFlags.character][1];
    } else {
        p->qSpeedAirY = 0;
    }
    if (p->moveState & MOVESTATE_GRINDING) {
        p->layer = 1;
        Player_StopSong(p, SE_GRINDING);
        p->moveState &= ~MOVESTATE_GRINDING;
    }

    if (p->charFlags.character == KNUCKLES) {
        temp_r0 = p->charFlags.stateId;
        if ((temp_r0 < 0xF3)) {
            if (temp_r0 >= 0xF0) {
                p->charFlags.stateId = PAS__FALL;
            } else {
                if (p->charFlags.stateId == PAS__POLE_DANCE) {
                    p->charFlags.stateId = PAS__FALL;
                }
            }
        } else {
            goto block_17;
        }
    } else if ((p->charFlags.character != CREAM) || ((p->charFlags.stateId > PAS__CREAM__SWIM_FLOAT_MOVE))
               || (p->charFlags.stateId < PAS__CREAM__SWIM_FLOAT)) {
    block_17:
        if (p->charFlags.stateId == PAS__POLE_DANCE) {
            p->charFlags.stateId = PAS__FALL;
        }
    } else {
        p->charFlags.stateId = PAS__FALL;
    }
    SetPlayerCallback(p, Player_800DAF4);
}
END_NONMATCH

s32 Player_8015D7C(Player *p)
{
    s16 i;

    if ((CURRENT_GAME_MODE != GAME_MODE_MP_MULTI_PACK) || (gStageData.unk4 != 3)
        || (p->moveState & (MOVESTATE_40000000 | MOVESTATE_10000000 | MOVESTATE_IGNORE_INPUT | MOVESTATE_1000000 | MOVESTATE_200))
        || (gCamera.maxX != gCameraMaxCoords[CURRENT_LEVEL][0]) || (gCamera.maxY != gCameraMaxCoords[CURRENT_LEVEL][1])) {
        return FALSE;
    } else {
        PlayerCallback callbacks[] = { Player_8005BD4,
                                       Player_8005CB8,
                                       Player_8005DAC,
                                       Player_800D8DC,
                                       Player_8005E80,
                                       Player_800D944,
                                       Player_800613C,
                                       Player_80061D8,
                                       Player_800A168,
                                       Player_800DF9C,
                                       Player_HitWithoutRingsUpdate,
                                       Player_800913C,
                                       Player_8009518,
                                       Player_80095E8,
                                       Player_800AAC0,
                                       Player_800AB48,
                                       Player_800E348,
                                       Player_800E370,
                                       Player_800E398,
                                       Player_800E3C4,
                                       Player_800AF98,
                                       Player_800E3EC,
                                       Player_800B004,
                                       Player_800E468,
                                       Player_800E490,
                                       Player_800E4B8,
                                       Player_800E4E0,
                                       Player_800B128,
                                       Player_800E564,
                                       Player_800ED14,
                                       Player_800ED34,
                                       Player_800ED4C,
                                       Player_800DD0C,
                                       Player_800DD28,
                                       Player_800B5A4,
                                       Player_800DD44,
                                       Player_800DDB4,
                                       Player_800B628,
                                       Player_800DDD0,
                                       Player_800DE48,
                                       Player_800B6C4,
                                       Player_800B748,
                                       Player_IceLauncherLaunch,
                                       Player_800B920,
                                       Player_800DEC4,
                                       Player_CollideGroundAfterIceLauncher,
                                       Player_AtopUfoPlatformUpdate,
                                       Player_nullsub_800EAA8,
                                       Player_800E604,
                                       Player_800DB7C,
                                       Player_800DCB4,
                                       Player_800DBE8,
                                       Player_800DC50,
                                       NULL };

        for (i = 0; callbacks[i] != NULL; i++) {
            if (p->callback == callbacks[i]) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

bool32 sub_8015E0C(Player *p)
{
    Player *partner;

    if (p->keyInput2 & gStageData.buttonConfig.attack) {
        switch (p->charFlags.character) {
            case SONIC: {
                if (p->unk54 != 0) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, sub_800C910);
                    sub_801EBC0(0xD, p);
                    return 1;
                }

                switch (DPAD_ANY & p->keyInput) {
                    case DPAD_UP:
                        if (p->actions & PDA_10000) {
                            sub_8015568__shared_inline(p);
                            SetPlayerCallback(p, Player_Sonic_TrickUp);
                            return 1;
                        }
                        break;
                    case DPAD_DOWN:
                        if (p->actions & PDA_20000) {
                            sub_8015568__shared_inline(p);
                            SetPlayerCallback(p, Player_Sonic_BoundAttackInit);
                            return 1;
                        }
                        break;
                }

                switch (p->actions & (PDA_4000 | PDA_8000)) {
                    case PDA_4000:
                        if (!(p->moveState & MOVESTATE_2)) {
                            sub_8015568__shared_inline(p);
                            SetPlayerCallback(p, Player_8006424);
                            return 1;
                        } else {
                            return 0;
                        }
                    case PDA_8000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, Player_Sonic_InstaShieldInit);
                        return 1;
                }

            } break;

            case CREAM: {
                if (((DPAD_ANY & p->keyInput) == DPAD_DOWN) && (p->actions & PDA_20000)) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, Player_Flyer_DownTrickInit);
                    return 1;
                }

                switch (p->actions & (PDA_4000 | PDA_8000)) {
                    case PDA_4000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, sub_801AB34);
                        return 1;
                    case PDA_8000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, sub_801AB58);
                        return 1;
                    case (PDA_4000 | PDA_8000):
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, sub_801AB7C);
                        return 1;
                }
            } break;

            case TAILS: {
                if (p->unk54 != 0) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, sub_800C910);
                    sub_801EBC0(0xD, p);
                    return 1;
                }

                switch (p->actions & (PDA_4000 | PDA_8000)) {
                    case PDA_4000:
                        if (p->moveState & MOVESTATE_2) {
                            return 0;
                        }
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, Player_8006424);
                        return 1;
                    case PDA_8000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, sub_801BD84);
                        return 1;
                }
            } break;

            case KNUCKLES: {
                if (p->unk54 != 0) {
                    sub_8015568__shared_inline(p);

                    SetPlayerCallback(p, sub_800C910);
                    sub_801EBC0(0xD, p);
                    return 1;
                }
                if (((DPAD_ANY & p->keyInput) == DPAD_DOWN) && (p->actions & PDA_20000)) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, sub_801D84C);
                    return 1;
                }
                if ((p->actions & (PDA_4000 | PDA_8000)) != PDA_4000) {
                    return 0;
                }

                if (!(p->moveState & MOVESTATE_2)) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, Player_8006424);
                    return 1;
                } else {
                    return 0;
                }
            } break;

            case AMY: {
                if (p->unk54) {
                    sub_8015568__shared_inline(p);

                    SetPlayerCallback(p, sub_800C910);
                    sub_801EBC0(0xD, p);
                    return 1;
                }

                if (((DPAD_ANY & p->keyInput) == DPAD_DOWN) && (p->actions & PDA_20000)) {
                    sub_8015568__shared_inline(p);
                    SetPlayerCallback(p, Player_Amy_HammerSwirlInit);
                    return 1;
                }

                switch ((PDA_4000 | PDA_8000) & p->actions) {
                    case PDA_4000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, Player_Amy_MidAirHammerAttackInit);
                        return 1;
                    case PDA_8000:
                        sub_8015568__shared_inline(p);
                        SetPlayerCallback(p, Player_Amy_MidAirHammerJumpInit);
                        return 1;
                }
            } break;
        }
    }

    return 0;
}

bool32 sub_80167A4(Player *p)
{
    Player *partner;

    if (!(p->keyInput2 & gStageData.buttonConfig.jump)) {
        return 0;
    }
    switch (p->charFlags.character) {
        case SONIC: {
            if ((p->actions & (PDA_80 | PDA_100)) != PDA_100) {
                return 0;
            }
            sub_8015568__shared_inline(p);

            if (p->unkB8 != -1U) {
                SetPlayerCallback(p, Player_8007620);
                Player_8007620(p);
            } else {
                SetPlayerCallback(p, sub_8019B4C);
                sub_8019B4C(p);
            }

            return 1;
        } break;

        case CREAM: {
            sub_8015568__shared_inline(p);

            switch (p->actions & (PDA_80 | PDA_100)) {
                case PDA_80:
                    SetPlayerCallback(p, sub_801A9EC);
                    return 1;
                case PDA_100:
                    if (p->moveState & MOVESTATE_80) {
                        return 0;
                    }
                    SetPlayerCallback(p, sub_801ABA0);
                    return 1;
                case (PDA_80 | PDA_100):
                    if (p->moveState & MOVESTATE_80) {
                        return 0;
                    }
                    SetPlayerCallback(p, sub_801ABA0);
                    return 1;
            }
        } break;

        case TAILS: {
            if (p->moveState & MOVESTATE_80) {
                if (p->actions & PDA_200000) {
                    sub_8015568__shared_inline(p);

                    SetPlayerCallback(p, sub_801BF6C);
                    return 1;
                } else if (!(p->actions & PDA_400000)) {
                    return 0;
                }
                sub_8015568__shared_inline(p);
                SetPlayerCallback(p, sub_801AE70);
                return 1;
            } else {
                sub_8015568__shared_inline(p);

                switch (p->actions & (PDA_80 | PDA_100)) {
                    case 0x0:
                        SetPlayerCallback(p, sub_801BDD8);
                        return 1;
                    case PDA_80:
                        SetPlayerCallback(p, sub_801ADF4);
                        return 1;
                    case PDA_100:
                        if (p->unkB8 != -1U) {
                            SetPlayerCallback(p, Player_8007620);
                            Player_8007620(p);
                        } else {
                            SetPlayerCallback(p, sub_801BEA0);
                            sub_801BEA0(p);
                        }
                        return 1;
                    case (PDA_80 | PDA_100):
                        SetPlayerCallback(p, sub_801BF08);
                        return 1;
                }
            }
        } break;

        case KNUCKLES: {
            sub_8015568__shared_inline(p);
            if (p->moveState & MOVESTATE_80) {
                SetPlayerCallback(p, sub_801D950);
                return 1;
            }

            switch (p->actions & (PDA_80 | PDA_100)) {
                case PDA_80:
                    SetPlayerCallback(p, sub_801D8A8);
                    return 1;
                case PDA_100:
                    SetPlayerCallback(p, sub_801C348);
                    return 1;
                case (PDA_80 | PDA_100):
                    SetPlayerCallback(p, sub_801C2D8);
                    return 1;
            }
        } break;

        case AMY: {
            sub_8015568__shared_inline(p);

            switch (p->actions & (PDA_80 | PDA_100)) {
                case PDA_80:
                    SetPlayerCallback(p, Player_Amy_UnusedDoubleJump);
                    return 1;
                case PDA_100:
                    SetPlayerCallback(p, Player_Amy_801E038);
                    return 1;
                case (PDA_80 | PDA_100):
                    SetPlayerCallback(p, Player_Amy_InitFloatingFall);
                    return 1;
            }
        } break;
    }

    return 0;
}

void Player_DoBreathe(Player *p)
{
    SetPlayerCallback(p, Player_Shared_BreatheInit);
    Player_PlaySong(p, SE_AIR_BUBBLE);
    p->unk56 = 14;
    p->unk57 = 120;
}

void sub_8016D30(Player *p)
{
    p->qWorldX += p->qSpeedAirX;

    if ((p->moveState ^ p->prevMoveState) & MOVESTATE_GRAVITY_SWITCHED) {
        p->qSpeedAirY = -p->qSpeedAirY;
    }

    // TODO/BUG(Jace):
    // From what I understand, this check only properly works
    // if p->qSpeedAirY is positive, because the check was not done on an absolute value.
    p->qSpeedAirY = MIN(p->qSpeedAirY, Q(15));

    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        p->qWorldY -= p->qSpeedAirY;
    } else {
        p->qWorldY += p->qSpeedAirY;
    }
}

bool16 sub_8016D88(Player *p)
{
    if ((p->charFlags.stateId != PAS__LOOK_DOWN) || !(p->keyInput2 & gStageData.buttonConfig.jump)) {
        return FALSE;
    }

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        switch (p->actions & (PDA_2 | PDA_4)) {
            case PDA_2:
                SetPlayerCallback(p, Player_800872C);
                break;
            case PDA_4:
                SetPlayerCallback(p, Player_Amy_LeapInit);
                break;
            case (PDA_2 | PDA_4):
                SetPlayerCallback(p, Player_Amy_SpinDashInit);
                break;
            default:
                return FALSE;
        }
    } else {
        SetPlayerCallback(p, Player_800872C);
    }

    return TRUE;
}

void sub_8016E00(Player *p)
{
    if (p->unk4E != 0) {
        p->unk4E--;
    } else if ((p->unk26 + 0x20) & 0xC0) {
        if (ABS(p->qSpeedGround) < Q(1.875)) {
            SetPlayerCallback(p, Player_800DAF4);
            p->unk4E = 30;
        }
    }
}

void sub_8016E50(Player *p)
{
    if (p->moveState & MOVESTATE_80) {
        p->qSpeedAirY += Q(0.046875);
    } else {
        p->qSpeedAirY += Q(0.1640625);
    }
}

void sub_8016E70(Player *arg0)
{
    if (arg0->qSpeedAirY >= 0) {
        sub_8012C34(arg0);
        sub_8012CF8(arg0);
    } else {
        sub_8012CF8(arg0);
        sub_8012C34(arg0);
    }

    if (!(4 & arg0->moveState)) {
        arg0->moveState = arg0->moveState & 0xFFF7FFFF;
    }
}

void sub_8016EB0(Player *p)
{
    s32 unk26;

    unk26 = (s8)p->unk26;
    if (unk26 < 0) {
        unk26 += 2;
        if (unk26 > 0) {
            unk26 = 0;
        }
    } else if (unk26 > 0) {
        unk26 -= 2;
        if (unk26 < 0) {
            unk26 = 0;
        }
    }
    p->unk26 = unk26;
}

bool16 sub_8016EDC(Player *arg0)
{
    if ((DPAD_ANY & arg0->keyInput) == DPAD_UP) {
        if ((arg0->qSpeedGround == 0) && !((arg0->unk26 + 0x20) & 0xC0) && !(arg0->moveState & 0x20006)) {
            SetPlayerCallback(arg0, Player_80082BC);
            return 1;
        }
    }
    return 0;
}

// TODO: Implementation of sub_8015568__shared_inline() ?
//       Unlikely, because it's called a lot, instead of not getting called ever.
void sub_8016F28(Player *p)
{
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    sub_80193A4(p);
    Player_StopSong(p, SE_TAG_ACTION_CHARGING);

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGING) {
        p->timeSinceTagActionCharge = 0;
        p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGING;
    }

    if (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) {
        p->moveState &= ~MOVESTATE_TAG_ACTION_CHARGED;
        partner->qWorldX = p->qWorldX;
        partner->qWorldY = p->qWorldY;
        partner->moveState &= ~MOVESTATE_1000000;
    }
}

bool16 sub_8016FA8(Player *p)
{
    struct Camera *cam = &gCamera;
    s32 qWorldY = p->qWorldY;

    if ((p == &gPlayers[gStageData.playerIndex]) || (gStageData.unk4 != 1)) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            if (qWorldY <= Q(cam->minY)) {
                return TRUE;
            } else {
                return FALSE;
            }
        }
        if (qWorldY < (Q(cam->maxY) - 1)) {
            return FALSE;
        } else {
            return TRUE;
        }
    }

    return FALSE;
}

void sub_8017004(Player *p)
{
    if (((MOVESTATE_COLLIDING_ENT | MOVESTATE_IN_AIR) & p->moveState) == MOVESTATE_COLLIDING_ENT) {
        if ((CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) && (p->moveState & MOVESTATE_TAG_ACTION_CHARGED)) {
            SetPlayerCallback(p, Player_80077CC);
        } else {
            SetPlayerCallback(p, Player_8005380);
        }
        p->qSpeedGround = p->qSpeedAirX;
        p->unk26 = 0;
    }
}

bool32 sub_8017058(Player *p)
{
    s32 moveState;

    if ((CURRENT_GAME_MODE == GAME_MODE_MP_SINGLE_PACK) || (moveState = p->moveState, (p->moveState & MOVESTATE_8000))
        || (p->moveState & MOVESTATE_TAG_ACTION_CHARGED) || (!sub_8015E0C(p) && !sub_80167A4(p))) {
        return 0;
    }
    return 1;
}

void sub_80170A0(Player *p)
{
    Strc_PlayerStrc30 *strc;
    Sprite *s;

    strc = TASK_DATA(TaskCreate(Task_8018238_30, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, TaskDestructor_8019318));
    strc->p = p;
    s = &strc->s;
    s->tiles = VramMalloc(0x14);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
        s->frameFlags |= 0x400;
        SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
    }
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        SPRITE_FLAG_SET(s, Y_FLIP);
    }
    s->anim = 0x533;
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
}

void sub_8017134(Player *p)
{
    s16 var_r0;
    Strc_PlayerStrc2C *strc;
    Sprite *s;

    strc = TASK_DATA(TaskCreate(Task_801952C_2C, sizeof(Strc_PlayerStrc2C), 0x3100U, 0U, TaskDestructor_801932C));
    s = &strc->s;
    s->tiles = VramMalloc(4);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = 0x534;
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;

    strc->unk28 = I(p->qWorldX);
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        strc->unk2A = I(p->qWorldY) - 14;
    } else {
        strc->unk2A = I(p->qWorldY) + 14;
    }
}

void sub_80171C0(Player *p)
{
    Strc_PlayerStrc2C *strc;
    Sprite *s;
    Sprite2 *s2;

    strc = TASK_DATA(TaskCreate(Task_801952C_2C, sizeof(Strc_PlayerStrc2C), 0x3100U, 0U, TaskDestructor_8019340));
    s = &strc->s;
    s->tiles = VramMalloc(20);
    s->frameFlags = p->spriteInfoBody->s.frameFlags & 0x3000;
    if (p->qSpeedGround > 0) {
        s->frameFlags |= 0x400;
    }
    s->anim = ANIM__ID(SA3, GRINDING);
    s->x = 0;
    s->y = 0;
    s->oamFlags = p->spriteInfoBody->s.oamFlags + 0x40;
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;

    strc->unk28 = I(p->qWorldX);
    strc->unk2A = I(p->qWorldY) + 14;
}

void sub_8017258(Player *p)
{
    Strc_PlayerStrc2C *strc;
    Sprite *s;
    Sprite2 *s2;

    strc = TASK_DATA(TaskCreate(Task_801952C_2C, sizeof(Strc_PlayerStrc2C), 0x3100U, 0U, TaskDestructor_8019340));
    s = &strc->s;
    s->tiles = VramMalloc(25);
    s->frameFlags = p->spriteInfoBody->s.frameFlags & 0x3000;
    if (p->qSpeedGround > 0) {
        s->frameFlags |= 0x400;
    }
    s->anim = ANIM__ID(SA3, ANIM_1347);
    s->x = 0;
    s->y = 0;
    s->oamFlags = p->spriteInfoBody->s.oamFlags + 0x40;
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;

    strc->unk28 = I(p->qWorldX);
    strc->unk2A = I(p->qWorldY) + 14;
}

void sub_80172F0(Player *p, s16 newY)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(TaskCreate(sub_801957C, sizeof(Strc_PlayerStrc2C), 0x3100U, 0U, TaskDestructor_8019354));
    Sprite *s = &strc->s;
    s->tiles = VramMalloc(12);
    s->frameFlags = 0x0000;
    s->anim = ANIM_WATER_ENTER_OR_LEAVE;
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;

    strc->unk28 = I(p->qWorldX);
    strc->unk2A = newY;
}

void Player_8017364(Player *p)
{
    Strc_PlayerStrc30 *strc;
    Sprite *s;

    if (p->unkD8 == 0) {
        p->unkD8 = TaskCreate(Task_80182D4, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, TaskDestructor_8019368);
        strc = TASK_DATA(p->unkD8);
        strc->p = p;
        strc->someY = I(p->qWorldY);
        s = &strc->s;
        s->tiles = VramMalloc(12);
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
            s->frameFlags |= 0x400;
            SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
        }
        s->anim = ANIM_WATER_RUNNING_PARTICLES;
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
    }
}

void sub_80173F0(Player *p)
{
    Sprite *s;
    s16 temp_r3_2;
    s16 var_r2;
    s32 temp_r2;
    s32 temp_r4;
    u16 temp_r3;
    Strc_PlayerUnkE0 *strc;
    u16 theta;
    void *vram;
    void **temp_r7;

    strc = TASK_DATA(TaskCreate(Task_801839C_E0, sizeof(Strc_PlayerUnkE0), 0x3100U, 0U, TaskDestructor_8019318));
    vram = VramMalloc(0xD);
    strc->vram = vram;
    strc->unk7C = I(p->qWorldX);
    strc->unk7E = I(p->qWorldY);
    s = &strc->s;
    s->tiles = vram;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = ANIM_FACTORY_RING;
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = 0xFFFF;
    s->variant = 1;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
    UpdateSpriteAnimation(s);
    strc->unk80[0][0] = 0;
    strc->unk80[0][1] = 0;
    strc->unkB0[0][0] = 0;
    strc->unkB0[0][1] = 0;
    s = &strc->s2;
    s->tiles = (vram + 0x120);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = ANIM_FACTORY_RING;
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 2;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
    UpdateSpriteAnimation(s);
    theta = SA2_LABEL(sub_8004418)(p->qSpeedAirY >> 6, p->qSpeedAirX >> 6);

    for (var_r2 = 1; var_r2 < (s32)ARRAY_COUNT(strc->unk80); var_r2++) {
        var_r2 = var_r2;
        strc->unk80[var_r2][0] = 0;
        strc->unk80[var_r2][1] = 0;
        strc->unkB0[var_r2][0] = COS(theta) >> ((var_r2 >> 2) + 8);
        strc->unkB0[var_r2][1] = SIN(theta) >> ((var_r2 >> 2) + 8);
        theta = (theta + 0xE0) % 1024u & 0x3FF; // NOTE/TODO: Match without double "% 1024u & 0x3FF" expr.
    }
}

void Player_InitializeShieldSprite(Player *p)
{
    Sprite *s;

    if ((gStageData.act != 7) && (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE))) {
        if (p == gPlayers) {
            p->sprShield.tiles = OBJ_VRAM0 + (320 * TILE_SIZE_4BPP);
        } else {
            p->sprShield.tiles = OBJ_VRAM0 + (384 * TILE_SIZE_4BPP);
        }

        s = &p->sprShield;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = sTileInfoShields[0].anim;
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->variant = sTileInfoShields[0].variant;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;

        p->unk13C = 0;
        p->unk13D = 0;
    }
}

// TODO: Match without gotos!
void sub_8017618(Player *p)
{
    PlayerSpriteInfo **temp_r2;
    u8 temp_r7;
    bool32 shouldRender;
    u8 var_r5;
    Sprite *s;

    shouldRender = FALSE;
    if (GAME_MODE_IS_MULTI_PLAYER_NO_COOP(CURRENT_GAME_MODE)) {
        return;
    }
    if (gStageData.unk4 == 5 || gStageData.unk4 == 6) {
        return;
    }
    if (gStageData.unk85) {
        p->unk13D = 0;
        return;
    }
    if (gStageData.act == 7) {
        return;
    }

    var_r5 = 0x40 & p->unk13C;
    if (var_r5 == 0) {
        var_r5 = 0x20 & p->unk13C;
        if (var_r5 == 0) {
            var_r5 = 0x10 & p->unk13C;
            if ((var_r5 == 0) && (p->actions & PDA_40000) && (p->moveState & MOVESTATE_80) && !(p->moveState & MOVESTATE_DEAD)) {
                var_r5 = 0x80;
            }
        }
    }

    temp_r7 = (0xF & p->unk13C);
    temp_r7++;
    p->unk13C = (0xF0 & p->unk13C) | (temp_r7 & 0xF);

    if (var_r5 == 0) {
        p->unk13C = 0;
        p->unk13D = 0;
        return;
    }

    s = &p->sprShield;
    if (p->unk13D != var_r5) {
        switch (var_r5) {
            case 0x40:
                s->anim = sTileInfoShields[2].anim;
                s->variant = sTileInfoShields[2].variant;
#ifndef NON_MATCHING
                goto lbl;
#endif
                s->prevAnim = -1;
                s->prevVariant = -1;
                p->unk13D = var_r5;
                break;
            case 0x20:
                s->anim = sTileInfoShields[1].anim;
                s->variant = sTileInfoShields[1].variant;
#ifndef NON_MATCHING
                goto lbl_10;
#endif
                Player_PlaySong(p, SE_SHIELD_ACTIVATE);
                s->prevAnim = -1;
                s->prevVariant = -1;
                p->unk13D = var_r5;
                break;
            case 0x10:
                s->anim = sTileInfoShields[0].anim;
                s->variant = sTileInfoShields[0].variant;
#ifndef NON_MATCHING
            lbl_10:
#endif
                Player_PlaySong(p, SE_SHIELD_ACTIVATE);
#ifndef NON_MATCHING
                goto lbl;
#endif
                s->prevAnim = -1;
                s->prevVariant = -1;
                p->unk13D = var_r5;
                break;
            case 0x80:
                s->anim = sTileInfoShields[3].anim;
                s->variant = sTileInfoShields[3].variant;
                Player_PlaySong(p, SE_SHIELD_ACTIVATE);
#ifndef NON_MATCHING
            lbl:
#endif
                s->prevAnim = -1;
                s->prevVariant = -1;
                p->unk13D = var_r5;
                break;
            default:
                return;
        }
    }
    {
        s->x = I(p->qWorldX) - gCamera.x;
        s->y = I(p->qWorldY) - gCamera.y;
        s->oamFlags = ((u16)p->spriteInfoBody->s.oamFlags - 0x40);
        s->frameFlags = (s->frameFlags & 0xFFFFCFFF);
        s->frameFlags = (p->spriteInfoBody->s.frameFlags & 0x3000);
        UpdateSpriteAnimation((Sprite *)s);
        if (p == gPlayers) {
            if (temp_r7 & 2) {
                shouldRender = TRUE;
            }
        } else if (!(temp_r7 & 2)) {
            shouldRender = TRUE;
        }
        if (gStageData.unk4 == 1) {
            if (gStageData.unkBC & 1) {
                s->frameFlags |= 0x80;
            } else {
                s->frameFlags &= ~0x80;
            }
            if (!(MOVESTATE_2 & gStageData.unkBC)) {
                goto shouldRenderCheck;
            } else {
                return;
            }
        } else {
            s->frameFlags &= ~0x80;
        }
    shouldRenderCheck:

        if (shouldRender != 0) {
            DisplaySprite(s);
        }
    }
}

void sub_801782C(Player *p, s16 arg1)
{
    Sprite *s;
    Strc_PlayerStrc30_2 *strc;

    if (arg1 < 6) {
        if ((arg1 == 5) && (&gPlayers[gStageData.playerIndex] == p)) {
            gMusicManagerState.unk4 = 0x10;
        }
        strc = TASK_DATA(TaskCreate(Task_80184F8, sizeof(Strc_PlayerStrc30_2), 0x3100U, 0U, TaskDestructor_80193EC));
        strc->p = p;
        strc->someY = 0;
        s = &strc->s;
        s->tiles = VramMalloc(gUnknown_08E2EAD0[arg1][2]);
        s->frameFlags = 0;
        s->anim = gUnknown_08E2EAD0[arg1][0];
        s->variant = gUnknown_08E2EAD0[arg1][1];
        s->x = I(p->qWorldX) - gCamera.x;
        s->y = I(p->qWorldY) - gCamera.y - 16;
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        UpdateSpriteAnimation(s);
    }
}

void sub_8017914(Player *p)
{
    s16 var_r0;
    Strc_PlayerStrc30 *temp_r0;
    Sprite *s;

    temp_r0 = TASK_DATA(TaskCreate(Task_8019698, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, TaskDestructor_8019400));
    temp_r0->p = p;
    s = &temp_r0->s;
    if (gStageData.zone == 6) {
        s->tiles = VramMalloc(0xF);
        s->anim = 1000;
        s->variant = 0;
    } else {
        s->tiles = VramMalloc(0xF);
        s->anim = 970;
        s->variant = 0;
    }
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        s->frameFlags = 0x400;
        SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
    }
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
    Player_PlaySong(p, SE_282);
}

void sub_80179BC(Player *p)
{
    Task *temp_r0;
    s32 temp_r1;
    Strc_PlayerStrc30 *temp_r1_2;
    Sprite *s;

    if ((p->charFlags.someIndex != 0) && (p->charFlags.someIndex != 5)) {
        if (p->unkDC == NULL) {
            p->unkDC = TaskCreate(Task_80191C8, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, TaskDestructor_8019390);
            temp_r1_2 = TASK_DATA(p->unkDC);
            temp_r1_2->p = p;
            s = &temp_r1_2->s;
            s->tiles = VramMalloc(8);
            s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
                SPRITE_FLAG_SET_VALUE(s, PRIORITY, 1);
            }
            s->anim = ANIM__ID(SA3, STATUS_CONFUSION);
            s->x = 0;
            s->y = 0;
            s->oamFlags = SPRITE_OAM_ORDER(0);
            s->qAnimDelay = 0;
            s->prevAnim = -1;
            s->variant = 0;
            s->prevVariant = -1;
            s->animSpeed = SPRITE_ANIM_SPEED(1.0);
            s->palId = 0;
            s->hitboxes[0].index = -1;
        }
    }
}

void sub_8017A58(Player *p)
{
    Strc_PlayerStrc30 *strc;
    Sprite *s;

    if ((p->charFlags.someIndex != 0) && (p->charFlags.someIndex != 5)) {
        strc = TASK_DATA(TaskCreate(Task_8019240, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, NULL));
        strc->p = p;
        strc->someY = 30;
        s = &strc->s;
        if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
            s->tiles = OBJ_VRAM0 + (524 * TILE_SIZE_4BPP);
        } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
            s->tiles = OBJ_VRAM0 + (525 * TILE_SIZE_4BPP);
        }
        s->oamFlags = SPRITE_OAM_ORDER(10);
        s->anim = ANIM__ID(SA3, RING);
        s->variant = 0;
        s->animCursor = 0;
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->frameFlags = 0xC1200;
        s->hitboxes[0].index = -1;
    }
}

void sub_8017AF4(Player *p)
{
    s16 var_r0;
    Strc_PlayerStrc2C *strc;
    Sprite *s;

    strc = TASK_DATA(TaskCreate(Task_801952C_2C, sizeof(Strc_PlayerStrc2C), 0x3100U, 0U, TaskDestructor_8019428));
    s = &strc->s;
    s->tiles = VramMalloc(4);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = ANIM__ID(SA3, SMALL_DUST_PARTICLE);
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(0.5);
    s->palId = 0;
    s->hitboxes[0].index = -1;

    strc->unk28 = I(p->qWorldX);
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        strc->unk2A = I(p->qWorldY) - 14;
    } else {
        strc->unk2A = I(p->qWorldY) + 14;
    }
}

void Task_80195CC(void);
void TaskDestructor_8019464(struct Task *t);

void sub_8017B80(Player *p)
{
    s16 var_r0;
    Strc_PlayerStrc2C_2 *strc;
    Sprite *s;

    strc = TASK_DATA(TaskCreate(Task_80195CC, sizeof(Strc_PlayerStrc2C_2), 0x3100U, 0U, TaskDestructor_8019464));
    strc->p = p;
    s = &strc->s;
    s->tiles = VramMalloc(16);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
        SPRITE_FLAG_SET(s, X_FLIP);
    }
    s->anim = ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_AIR);
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(0);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 1;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
}

void sub_8017BFC(Player *p)
{
    struct Task *t;
    Strc_PlayerStrc50 *strc;
    Sprite *s;
    s16 i;

    t = TaskCreate(Task_8018550, sizeof(Strc_PlayerStrc50), 0x3100U, 0U, TaskDestructor_801948C);
    strc = TASK_DATA(t);
    strc->p = p;
    strc->s.tiles = VramMalloc(16);
    strc->s.frameFlags = SPRITE_FLAG(PRIORITY, 1);
    strc->s.anim = CHAR_ANIM(SA3, TRICK_DOWN);
    strc->s.x = 0;
    strc->s.y = 0;
    strc->s.oamFlags = SPRITE_OAM_ORDER(24);
    strc->s.qAnimDelay = 0;
    strc->s.prevAnim = 0xFFFF;
    strc->s.variant = 3;
    strc->s.prevVariant = -1;
    strc->s.animSpeed = 0x10;
    strc->s.palId = 0;
    strc->s.hitboxes[0].index = -1;
    strc->unk2C = 0;
    strc->unk2D = 0;

    for (i = 0; i < (s32)ARRAY_COUNT(strc->unk2E); i++) {
        strc->unk2E[i][0] = I(p->qWorldX);
        strc->unk2E[i][1] = I(p->qWorldY);
    }
}

void sub_8017CA8(Player *p)
{
    s16 var_r0;
    Strc_PlayerStrc2C_2 *strc;
    Sprite *s;

    strc = TASK_DATA(TaskCreate(sub_801862C, sizeof(Strc_PlayerStrc2C_2), 0x3100U, 0U, TaskDestructor_80194A0));
    strc->p = p;
    s = &strc->s;
    s->tiles = VramMalloc(8);
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = ANIM__ID(SA3, ANIM_1343);
    s->x = 0;
    s->y = 0;
    s->oamFlags = SPRITE_OAM_ORDER(15);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
}

void Player_8017D18(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(Task_80186A0_CC, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, TaskDestructor_80194B4));
    strc->p = p;
    strc->unk4 = 0;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < 4; i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = 0xFFFF;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void sub_8017DB4(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(sub_8018984, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, TaskDestructor_8019504));
    strc->p = p;
    strc->unk4 = 0;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < 4; i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = 0xFFFF;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void Player_8017E50(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(Task_8018AF8, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, TaskDestructor_80194C8));
    strc->p = p;
    strc->unk4 = 0;
    strc->unk6 = p->moveState & MOVESTATE_FACING_LEFT;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < 4; i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = 0xFFFF;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void sub_8017EF4(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(sub_8018C6C, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, sub_80194DC));
    strc->p = p;
    strc->unk4 = 0;
    strc->unk6 = p->moveState & MOVESTATE_FACING_LEFT;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < 4; i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = 0xFFFF;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void sub_8017F98(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(sub_8018814, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, TaskDestructor_80194B4));
    strc->p = p;
    strc->unk4 = 0;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void sub_8018034(Player *p)
{
    Strc_PlayerStrcCC *strc;
    void *tiles;
    Sprite *s;
    s16 i;

    strc = TASK_DATA(TaskCreate(Task_Amy_8018DDC, sizeof(Strc_PlayerStrcCC), 0x3100U, 0U, sub_80194DC));
    strc->p = p;
    strc->unk4 = 0;
    strc->unk6 = p->moveState & MOVESTATE_FACING_LEFT;

    strc->vram = VramMalloc(0x10);
    tiles = strc->vram;

    for (i = 0; i < 4; i++) {
        strc->sprites[i].unk28 = 0;

        s = &strc->sprites[i].s;
        s->tiles = tiles;
        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, HEART);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(20);
        s->qAnimDelay = 0;
        s->prevAnim = 0xFFFF;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
        tiles += 0x80;
    }
}

void Player_InitializeTagAction(Player *p)
{
    Task *temp_r0;
    s32 var_r0;
    Strc_PlayerStrc30 *strc;
    Sprite *s;

    if (p->taskTagAction == NULL) {
        p->taskTagAction = TaskCreate(Task_TagActionInit, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, TaskDestructor_TagAction);
        strc = TASK_DATA(p->taskTagAction);
        strc->p = p;
        s = &strc->s;
        if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
            s->tiles = OBJ_VRAM0 + (556 * TILE_SIZE_4BPP);
        } else {
            s->tiles = OBJ_VRAM0 + (557 * TILE_SIZE_4BPP);
        }

        s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
        s->anim = ANIM__ID(SA3, TAG_ACTION_CHARGE);
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(15);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->variant = 0;
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = 0;
        s->hitboxes[0].index = -1;
    }
}

void sub_801816C(Player *p)
{
    Strc_PlayerStrc30 *strc;
    Sprite *s;
    s16 i;

    if (p->unkD4 == NULL) {
        for (i = 0; i < (s32)ARRAY_COUNT(gPlayers); i++) {
            if (p == &gPlayers[i]) {
                break;
            }
        }

        p->unkD4 = TaskCreate(Task_TagActionInit, sizeof(Strc_PlayerStrc30), 0x3100U, 0U, NULL);
        strc = TASK_DATA(p->unkD4);
        s = &strc->s;
        strc->p = p;
        s->tiles = NULL;
        s->frameFlags = SPRITE_FLAG_MASK_19;
        s->anim = gUnknown_08E2EB04[p->charFlags.character][0];
        s->x = 0;
        s->y = 0;
        s->oamFlags = SPRITE_OAM_ORDER(0);
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->variant = gUnknown_08E2EB04[p->charFlags.character][1];
        s->prevVariant = -1;
        s->animSpeed = SPRITE_ANIM_SPEED(1.0);
        s->palId = i;
        s->hitboxes[0].index = -1;

        p->unkD4->main = Task_8019628;
    }
}

void Task_8018238_30(void)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Player *p = strc->p;

    if (((p->charFlags.stateId != PAS__SPIN_DASH) && (p->charFlags.stateId != PAS__AMY__SPIN_DASH_CHARGE))
        || (p->moveState & MOVESTATE_200)) {
        TaskDestroy(gCurTask);
        return;
    } else {
        if (p->Spindash_Velocity < Q(1)) {
            strc->s.anim = ANIM__ID(SA3, SPINDASH_DUST_EFFECT);
            strc->s.variant = 0;
        } else {
            strc->s.anim = ANIM__ID(SA3, SPINDASH_DUST_EFFECT_BIG);
            strc->s.variant = 0;
        }

        strc->s.x = I(p->qWorldX) - gCamera.x;
        strc->s.y = I(p->qWorldY) - gCamera.y;

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            strc->s.y -= 9;
        } else {
            strc->s.y += 9;
        }

        UpdateSpriteAnimation(&strc->s);
        DisplaySprite(&strc->s);
    }
}

void Task_80182D4(void)
{
    Player *p;
    Sprite *s;
    struct Task **t = &gCurTask;
    Strc_PlayerStrc30 *strc = TASK_DATA(*t);

    s = &strc->s;
    ;
    p = strc->p;
    if ((((MOVESTATE_1000000 | MOVESTATE_40000 | MOVESTATE_1000) & p->moveState) != MOVESTATE_1000)
        || ((s16)I(p->qWorldY) < (strc->someY - 8)) || ((s16)I(p->qWorldY) > (strc->someY + 8))) {
        Player_StopSong(p, SE_281);
        p->unkD8 = NULL;
        TaskDestroy(*t);
        return;
    }

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        s->x = I(p->qWorldX) - gCamera.x;
        SPRITE_FLAG_SET(s, X_FLIP);
    } else {
        s->x = I(p->qWorldX) - gCamera.x;
        SPRITE_FLAG_CLEAR(s, X_FLIP);
    }

    s->y = I(p->qWorldY) - gCamera.y + p->spriteOffsetY + 2;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_801839C_E0(void)
{
    Sprite *s;
    s16 i;
    Strc_PlayerUnkE0 *strc = TASK_DATA(gCurTask);

    for (i = 0; i < (s32)ARRAY_COUNT(strc->unk80); i++) {
        strc->unk80[i][0] += strc->unkB0[i][0];
        strc->unk80[i][1] += strc->unkB0[i][1];
    }

    s = &strc->s;
    s->x = (strc->unk7C - gCamera.x) + (strc->unk80[0][0] >> 4);
    s->y = (strc->unk7E - gCamera.y) + (strc->unk80[0][1] >> 4);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    s = &strc->s2;
    s->x = (strc->unk7C - gCamera.x) + (strc->unk80[1][0] >> 4);
    s->y = (strc->unk7E - gCamera.y) + (strc->unk80[1][1] >> 4);
    UpdateSpriteAnimation(s);
    DisplaySprite(s);

    for (i = 0; i < (s32)ARRAY_COUNT(strc->unk54); i++) {
        Vec2_16 *pos = &strc->unk54[i];
        s16 i2 = i;
        i2 += 2;
        pos->x = (strc->unk7C - gCamera.x) + (strc->unk80[i2][0] >> 4);
        pos->y = (strc->unk7E - gCamera.y) + (strc->unk80[i2][1] >> 4);
    }

    DisplaySprites(s, strc->unk54, ARRAY_COUNT(strc->unk54));
}

void Task_80184F8(void)
{
    Strc_PlayerStrc30_2 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (++strc->someY > 0x27) {
        TaskDestroy(gCurTask);
        return;
    }

    s->x = I(p->qWorldX) - gCamera.x;
    s->y = I(p->qWorldY) - gCamera.y - 16 - (strc->someY >> 1);
    DisplaySprite(s);
}

void Task_8018550(void)
{
    u8 sp[] = { 7, 3, 5, 1 };
    s32 index, index0;
    Strc_PlayerStrc50 *strc;
    Sprite *s;
    Player *p;

    strc = TASK_DATA(gCurTask);
    s = &strc->s;
    p = strc->p;
    strc->unk2C = (u8)((strc->unk2C + 1) & 3);

    if ((p->charFlags.stateId != PAS__SONIC__TRICK_DOWN) || !(p->charFlags.animPattern == 0 || p->charFlags.animPattern == 1)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk2D = (u8)((strc->unk2D + 1) & 7);
    strc->unk2E[strc->unk2D][0] = I(p->qWorldX);
    strc->unk2E[strc->unk2D][1] = I(p->qWorldY);

    if ((p->charFlags.animPattern == 1) && (p->qSpeedAirY >= 0)) {
        index0 = sp[strc->unk2C] - 8;
        index = ((u8)strc->unk2D - index0) & 7;
        s->x = strc->unk2E[index][0] - gCamera.x;
        s->y = strc->unk2E[index][1] - gCamera.y;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void sub_801862C(void)
{
    Strc_PlayerStrc2C_2 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (p->charFlags.stateId != (ANIM_CREAM_IDLE + 77) && p->charFlags.stateId != (ANIM_CREAM_IDLE + 78)
        && p->charFlags.stateId != (ANIM_CREAM_IDLE + 79) && p->charFlags.stateId != (ANIM_CREAM_IDLE + 80)) {
        TaskDestroy(gCurTask);
        return;
    }

    s->x = I(p->qWorldX) - gCamera.x;
    s->y = I(p->qWorldY) - gCamera.y;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        s->frameFlags &= ~0x400;
    } else {
        s->frameFlags |= 0x400;
    }

    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

// TODO: const data order
const s8 gUnknown_080CE7A8[][2] = { { +18, -20 }, { +00, -24 }, { -16, -14 }, { -24, +00 } };
const s8 gUnknown_080CE7B0[][2] = { { -19, +21 }, { -23, +12 }, { -23, +05 }, { -23, -05 } };
const s8 gUnknown_080CE7B8[][2] = { { -16, -14 }, { -22, +00 }, { -16, +14 }, { +00, +22 } };
const s8 gUnknown_080CE7C0[][2] = { { -26, -02 }, { -02, +8 }, { +25, -2 }, { +16, -6 } };
const s8 gUnknown_080CE7C8[][2] = { { +5, +0 }, { -5, +0 }, { +0, +5 }, { +0, -5 }, { +4, +4 }, { +4, -4 }, { -4, +4 }, { -4, -4 } };

void Task_80186A0_CC()
{
    Player *p;
    PlayerStrcCC_Sprite *temp_r2;
    PlayerStrcCC_Sprite *temp_r4_2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);

    p = strc->p;
    temp_r1 = p->charFlags.stateId;
    if ((temp_r1 != PAS__AMY__ATK_PIKO_PIKO) && (temp_r1 != PAS__AMY__ATK_PIKO_PIKO_2)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if ((strc->unk4 >= 9 && strc->unk4 < 16) && (strc->unk4 & 1)) {
        spriteIndex = (strc->unk4 - 9) >> 1;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (p->moveState & MOVESTATE_FACING_LEFT) {
            temp_r2->worldX += gUnknown_080CE7A8[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7A8[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7A8[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7A8[spriteIndex][1];
        }
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                s->frameFlags &= ~0x800;
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void sub_8018814()
{
    Player *p;
    PlayerStrcCC_Sprite *temp_r2;
    PlayerStrcCC_Sprite *temp_r4_2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);

    p = strc->p;
    temp_r1 = p->charFlags.stateId;
    if ((temp_r1 != 0x102)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if ((strc->unk4 >= 3 && strc->unk4 < 10) && (strc->unk4 & 1)) {
        spriteIndex = (strc->unk4 - 3) >> 1;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (p->moveState & MOVESTATE_FACING_LEFT) {
            temp_r2->worldX += gUnknown_080CE7A8[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7A8[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7A8[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7A8[spriteIndex][1];
        }
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                s->frameFlags &= ~0x800;
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void sub_8018984()
{
    Player *p;
    PlayerStrcCC_Sprite *temp_r2;
    PlayerStrcCC_Sprite *temp_r4_2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);

    p = strc->p;
    if (p->charFlags.stateId != PAS__AMY__HAMMER_SPRING) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if ((strc->unk4 >= 17 && strc->unk4 < 24) && (strc->unk4 & 1)) {
        spriteIndex = (strc->unk4 - 17) >> 1;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (p->moveState & MOVESTATE_FACING_LEFT) {
            temp_r2->worldX += gUnknown_080CE7B0[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7B0[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7B0[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7B0[spriteIndex][1];
        }
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                s->frameFlags &= ~0x800;
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void Task_8018AF8()
{
    PlayerStrcCC_Sprite *temp_r2;
    PlayerStrcCC_Sprite *temp_r4_2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);
    Player *p = strc->p;

    if ((p->charFlags.stateId != PAS__AMY__MIDAIR_HAMMER_JUMP)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if ((strc->unk4 >= 9 && strc->unk4 < 16) && (strc->unk4 & 1)) {
        spriteIndex = (strc->unk4 - 9) >> 1;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (strc->unk6) {
            temp_r2->worldX += gUnknown_080CE7B8[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7B8[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7B8[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7B8[spriteIndex][1];
        }
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                SPRITE_FLAG_CLEAR(s, Y_FLIP);
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void sub_8018C6C()
{
    PlayerStrcCC_Sprite *temp_r2;
    PlayerStrcCC_Sprite *temp_r4_2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);
    Player *p = strc->p;

    if ((p->charFlags.stateId != PAS__AMY__HAMMER_JUMP)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if ((strc->unk4 >= 13 && strc->unk4 < 20) && (strc->unk4 & 1)) {
        spriteIndex = (strc->unk4 - 13) >> 1;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (strc->unk6) {
            temp_r2->worldX += gUnknown_080CE7B8[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7B8[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7B8[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7B8[spriteIndex][1];
        }
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                s->frameFlags &= ~0x800;
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void Task_Amy_8018DDC()
{
    PlayerStrcCC_Sprite *temp_r2;
    s16 spriteIndex;
    s16 temp_r1;
    s16 i;
    u32 oldUnk4;
    Strc_PlayerStrcCC *strc = TASK_DATA(gCurTask);
    Player *p = strc->p;
    PlayerSpriteInfo *psiBody = p->spriteInfoBody;

    if ((psiBody->s.anim == ANIM_GROUP__ID(SA3, CHARACTERS, AMY, TRICK_DOWN) && psiBody->s.variant == 2)) {
        TaskDestroy(gCurTask);
        return;
    }

    if ((p->charFlags.stateId != PAS__AMY__TRICK_DOWN && p->charFlags.stateId != PAS__AMY__TRICK_SIDE)) {
        TaskDestroy(gCurTask);
        return;
    }

    strc->unk4++;
    if (strc->unk4 > 9 && (strc->unk4 & 4)) {
        s16 spriteIndex = ((u32)(strc->unk4 - 10) & 0xF) >> 2;
        temp_r2 = &strc->sprites[spriteIndex];
        temp_r2->unk28 = 1;
        temp_r2->worldX = I(p->qWorldX);
        temp_r2->worldY = I(p->qWorldY);

        if (strc->unk6) {
            temp_r2->worldX += gUnknown_080CE7C0[spriteIndex][0];
        } else {
            temp_r2->worldX -= gUnknown_080CE7C0[spriteIndex][0];
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            temp_r2->worldY -= gUnknown_080CE7C0[spriteIndex][1];
        } else {
            temp_r2->worldY += gUnknown_080CE7C0[spriteIndex][1];
        }

        temp_r2->s.prevAnim = -1;
        temp_r2->s.prevVariant = -1;
        SPRITE_FLAG_CLEAR(&temp_r2->s, ANIM_OVER);
    }

    for (i = 0; i < (s32)ARRAY_COUNT(strc->sprites); i++) {
        PlayerStrcCC_Sprite *temp_r4_2 = &strc->sprites[i];
        if (temp_r4_2->unk28 != 0) {
            Sprite *s = &temp_r4_2->s;

            s->x = temp_r4_2->worldX - gCamera.x;
            s->y = temp_r4_2->worldY - gCamera.y;

            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                SPRITE_FLAG_SET(s, Y_FLIP);
            } else {
                SPRITE_FLAG_CLEAR(s, Y_FLIP);
            }

            UpdateSpriteAnimation(s);
            DisplaySprite(s);

            if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
                temp_r4_2->unk28 = 0;
            }
        }
    }
}

void Task_TagActionInit(void)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (p->moveState & MOVESTATE_DEAD) {
        AdvanceVariant(p);
        return;
    }

    if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
        gCurTask->main = Task_80190C8;

        {
            Player *partner = GET_SP_PLAYER_V1(PLAYER_2);
            s16 partnerChar = partner->charFlags.character;

            if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
                s->tiles = OBJ_VRAM0 + (556 * TILE_SIZE_4BPP);
            } else {
                s->tiles = OBJ_VRAM0 + (557 * TILE_SIZE_4BPP);
            }

            s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
            s->x = 0;
            s->y = 0;
            s->oamFlags = SPRITE_OAM_ORDER(24);
            s->qAnimDelay = 0;
            s->prevAnim = -1;
            s->prevVariant = -1;
            s->animSpeed = SPRITE_ANIM_SPEED(1.0);
            s->palId = 0;
            s->hitboxes[0].index = -1;

            if ((partnerChar == SONIC) || (partnerChar == KNUCKLES) || (partnerChar == AMY)) {
                s->anim = ANIM__ID(SA3, UNUSED_TAG_ACTION_CHARGE);
                s->variant = 0;
            } else {
                s->anim = ANIM__ID(SA3, UNUSED_TAG_ACTION_CHARGE);
                s->variant = 1;
            }
        }
    } else {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            SPRITE_FLAG_CLEAR(s, X_FLIP);
        } else {
            SPRITE_FLAG_SET(s, X_FLIP);
        }

        s->x = I(p->qWorldX) - gCamera.x;
        s->y = I(p->qWorldY) - gCamera.y;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void Task_80190C8(void)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;
    Player *partner = GET_SP_PLAYER_V1(PLAYER_2);

    if (p->moveState & MOVESTATE_DEAD) {
        AdvanceVariant(p);
    } else {
        s->x = I(partner->qWorldX) - gCamera.x;
        s->y = I(partner->qWorldY) - gCamera.y;
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void sub_8019150(void)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
        TaskDestroy(p->taskTagAction);
        p->taskTagAction = NULL;
        return;
    }
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        SPRITE_FLAG_CLEAR(s, X_FLIP);
    } else {
        SPRITE_FLAG_SET(s, X_FLIP);
    }

    s->x = I(p->qWorldX) - gCamera.x;
    s->y = I(p->qWorldY) - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_80191C8(void)
{
    Sprite *s;
    s32 temp_r1;
    u32 var_r0;
    Player *p;
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);

    s = &strc->s;
    p = strc->p;

    if (p->timerSlowItem == 0 && p->unk62 == 0) {
        p->unkDC = NULL;
        TaskDestroy(gCurTask);
        return;
    }

    s->x = I(p->qWorldX) - gCamera.x;
    s->y = I(p->qWorldY) - gCamera.y;
    if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        SPRITE_FLAG_SET(s, Y_FLIP);
    } else {
        s->frameFlags &= ~0x800;
    }
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

// (68.24%) https://decomp.me/scratch/ukmtA
NONMATCH("asm/non_matching/game/stage/player__Task_8019240.inc", void Task_8019240(void))
{
    s8 sp[2][4];
    Player *p;
    Sprite *s;
    s16 temp_r4_3;
    s16 temp_r6;
    s16 i;
    s32 temp_r1;
    u16 temp_r0;
    u16 temp_r4;
    u16 temp_r4_2;
    Strc_PlayerStrc30 *strc;

    memcpy(sp, gUnknown_080CE7C8, sizeof(sp));
    strc = TASK_DATA(gCurTask);
    s = &strc->s;
    p = strc->p;
    if (--strc->someY == 0) {
        sub_8003DF0(SE_RING_OLD_2);
        TaskDestroy(gCurTask);
        return;
    }
    temp_r4 = strc->someY;
    UpdateSpriteAnimation(s);

    for (i = 0; i < 4; i++) {
        struct Camera *cam = &gCamera;
        s8 v = (temp_r4 * sp[1 & temp_r4][i]) >> 2;

        s->x = v + (I(p->qWorldX) - cam->x);
        s->y = v + (I(p->qWorldY) - cam->y) + 8;
        DisplaySprite(s);
    }
}
END_NONMATCH

void TaskDestructor_8019318(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_801932C(Task *t)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(t);
    VramFree(strc->s.tiles);
}

void TaskDestructor_8019340(Task *t)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(t);
    VramFree(strc->s.tiles);
}

void TaskDestructor_8019354(Task *t)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(t);
    VramFree(strc->s.tiles);
}

void TaskDestructor_8019368(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_801937C(Task *t)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(t);
    VramFree(strc->s.tiles);
}

void TaskDestructor_8019390(Task *t)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(t);
    VramFree(strc->s.tiles);
}

void sub_80193A4(Player *p) { AdvanceVariant(p); }

void sub_80193CC(Player *p)
{
    if (p->taskTagAction != NULL) {
        TaskDestroy(p->taskTagAction);
        p->taskTagAction = NULL;
    }
}

void TaskDestructor_TagAction(Task *t) { }

void TaskDestructor_80193EC(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_8019400(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_8019414(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_8019428(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_801943C(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_8019450(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_8019464(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_8019478(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_801948C(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_80194A0(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_80194B4(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_80194C8(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_80194DC(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_80194F0(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void TaskDestructor_8019504(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void sub_8019518(Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

void Task_801952C_2C(void)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;

    if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
        TaskDestroy(gCurTask);
        return;
    }
    s->x = strc->unk28 - gCamera.x;
    s->y = strc->unk2A - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void sub_801957C(void)
{
    Strc_PlayerStrc2C *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;

    if (SPRITE_FLAG_GET(s, ANIM_OVER)) {
        TaskDestroy(gCurTask);
        return;
    }
    s->x = strc->unk28 - gCamera.x;
    s->y = strc->unk2A - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_80195CC(void)
{
    Strc_PlayerStrc2C_2 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (SPRITE_FLAG_GET(s, ANIM_OVER) || (p->charFlags.stateId != PAS__SONIC__ATK_AIR)) {
        TaskDestroy(gCurTask);
        return;
    }
    s->x = I(p->qWorldX) - gCamera.x;
    s->y = I(p->qWorldY) - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_8019628(void)
{
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;
    Player *p = strc->p;

    if (MOVESTATE_DEAD & p->moveState) {
        AdvanceVariant(p);
    } else {
        if (!(MOVESTATE_1000000 & p->moveState)) {
            TaskDestroy(p->unkD4);
            p->unkD4 = NULL;
            return;
        }
        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void Task_8019698(void)
{
    Player *temp_r4;
    Strc_PlayerStrc30 *strc = TASK_DATA(gCurTask);
    Sprite *s = &strc->s;

    temp_r4 = strc->p;
    if (temp_r4->callback != Player_800BD88) {
        Player_StopSong(temp_r4, SE_282);
        TaskDestroy(gCurTask);
        return;
    }
    Player_PlayOrContinueSong(temp_r4, SE_282);
    s->x = ((s32)temp_r4->qWorldX >> 8) - gCamera.x;
    s->y = ((s32)temp_r4->qWorldY >> 8) - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void TaskDestructor_8019704(struct Task *t)
{
    Strc_PlayerUnkE0 *strc = TASK_DATA(t);
    VramFree(strc->vram);
}

// TODO: const data order
const s16 gPlayerCharacterIdleAnims[NUM_CHARACTERS] = {
    [SONIC] = ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, IDLE), [CREAM] = ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, IDLE),
    [TAILS] = ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, IDLE), [KNUCKLES] = ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, IDLE),
    [AMY] = ANIM_GROUP__ID(SA3, CHARACTERS, AMY, IDLE),
};
const u16 gUnknown_080CE7E2[PAS_COUNT][2] = {
    // Shared anims/states
    [PAS__IDLE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, IDLE), 0 },
    [PAS__LOOK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, LOOK_UP), 0 },
    [PAS__LOOK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, LOOK_DOWN), 0 },
    [PAS__TAG_ACTION_HOLD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TAG_ACTION_HOLD), 0 },
    [PAS__TAG_ACTION_HOLD_LOOK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TAG_ACTION_HOLD_LOOK_UP), 0 },
    [PAS__TAG_ACTION_HOLD_LOOK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TAG_ACTION_HOLD_LOOK_DOWN), 0 },
    [PAS__AWAIT_INPUT_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AWAIT_INPUT_A), 0 },
    [PAS__AWAIT_INPUT_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AWAIT_INPUT_B), 0 },
    [PAS__RUN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, RUN), 0 },
    [PAS__TAG_ACTION_RUN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TAG_ACTION_RUN), 0 },
    [PAS__SPIN_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_DASH), 0 },
    [PAS__SPIN_NEUTRAL] = { ANIM_GROUP__ID_PATTERN(SA3, CHARACTERS, SONIC, SPIN_NEUTRAL, BALL) },
    [PAS__TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TURN), 0 },
    [PAS__PLY_013] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, PLY_013), 0 },
    [PAS__PLY_014] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, PLY_014), 0 },
    [PAS__PLY_015] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, PLY_015), 0 },
    [PAS__BRAKE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BRAKE), 0 },
    [PAS__BRAKE_SLIDING] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BRAKE_SLIDING), 0 },
    [PAS__BRAKE_TAG_ACTION] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BRAKE_TAG_ACTION), 0 },
    [PAS__SPIN_JUMP_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_JUMP_A), 0 },
    [PAS__SPIN_JUMP_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_JUMP_B), 0 },
    [PAS__JUMP_TAG_ACTION] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, JUMP_TAG_ACTION), 0 },
    [PAS__LANDING] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, LANDING), 0 },
    [PAS__LANDING_TAG_ACTION] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, LANDING_TAG_ACTION), 0 },
    [PAS__FALL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, FALL), 0 },
    [PAS__JUMP_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, JUMP_DASH), 0 },
    [PAS__UNUSED__FLY_EXHAUSTED] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED__FLY_EXHAUSTED), 0 },
    [PAS__UNUSED__FLY_CANCEL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED__FLY_CANCEL), 0 },
    [PAS__NULL_28] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_28), 0 },
    [PAS__UNNAMED_29] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNNAMED_29), 0 },
    [PAS__NULL_30] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_30), 0 },
    [PAS__NULL_31] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_31), 0 },
    [PAS__NULL_32] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_32), 0 },
    [PAS__PUSH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, PUSH), 0 },
    [PAS__EDGE_FORWARD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, EDGE_FORWARD), 0 },
    [PAS__EDGE_BACKWARD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, EDGE_BACKWARD), 0 },
    [PAS__BREATHE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BREATHE), 0 },
    [PAS__ATK_NEUTRAL_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_NEUTRAL_A), 0 },
    [PAS__ATK_NEUTRAL_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_NEUTRAL_B), 0 },
    [PAS__NULL_39] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_39), 0 },
    [PAS__NULL_40] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_40), 0 },
    [PAS__NULL_41] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_41), 0 },
    [PAS__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_PIKO_PIKO), 0 },
    [PAS__ATK_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_AIR), 0 },
    [PAS__ATK_PIKO_PIKO_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_PIKO_PIKO_AIR), 0 },
    [PAS__NULL_45] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_45), 0 },
    [PAS__NULL_46] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_46), 0 },
    [PAS__ATK_AIR_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_AIR_2), 0 },
    [PAS__AWAIT_INPUT_AMY_HEARTS] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AWAIT_INPUT_AMY_HEARTS), 0 },
    [PAS__RUN_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, RUN_2), 0 },
    [PAS__IDLE_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, IDLE_2), 0 },
    [PAS__NULL_51] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_51), 0 },
    [PAS__UNUSED__LEAP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED__LEAP), 0 },
    [PAS__CURL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, CURL), 0 },
    [PAS__WALL_SPIN_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, WALL_SPIN_DASH), 0 },
    [PAS__EDGE_HOLD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, EDGE_HOLD), 0 },
    [PAS__SPIN_ATTACK_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_ATTACK_2), 0 },
    [PAS__SPIN_ATTACK_2_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_ATTACK_2), 0 },
    [PAS__NULL_58] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_58), 0 },
    [PAS__NULL_59] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_59), 0 },
    [PAS__NULL_60] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_60), 0 },
    [PAS__NULL_61] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_61), 0 },
    [PAS__NULL_62] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_62), 0 },
    [PAS__NULL_63] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_63), 0 },
    [PAS__NULL_64] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_64), 0 },
    [PAS__NULL_65] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_65), 0 },
    [PAS__NULL_66] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_66), 0 },
    [PAS__SWIM] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM), 0 },
    [PAS__FLY_CHANGE_DIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, FLY_CHANGE_DIR), 0 },
    [PAS__FLY_EXHAUSTED_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, FLY_EXHAUSTED_2), 0 },
    [PAS__SWIM_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_DASH), 0 },
    [PAS__SWIM_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_TURN), 0 },
    [PAS__NULL_72] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_72), 0 },
    [PAS__HEAD_SLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HEAD_SLIDE), 0 },
    [PAS__NULL_74] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_74), 0 },
    [PAS__SWIM_FLOAT] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_FLOAT), 0 },
    [PAS__SWIM_FLOAT_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_FLOAT_TURN), 0 },
    [PAS__SWIM_FLOAT_LOOK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_FLOAT_LOOK_UP), 0 },
    [PAS__SWIM_FLOAT_MOVE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SWIM_FLOAT_MOVE), 0 },
    [PAS__NULL_79] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_79), 0 },
    [PAS__UPPER_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UPPER_DASH), 0 },
    [PAS__BOUNCE_ATTACK] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BOUNCE_ATTACK), 0 },
    [PAS__NULL_82] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_82), 0 },
    [PAS__NULL_83] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_83), 0 },
    [PAS__NULL_84] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_84), 0 },
    [PAS__NULL_85] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_85), 0 },
    [PAS__NULL_86] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_86), 0 },
    [PAS__NULL_87] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_87), 0 },
    [PAS__NULL_88] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_88), 0 },
    [PAS__AIR_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AIR_DASH), 0 },
    [PAS__NULL_90] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_90), 0 },
    [PAS__PIGGY_BACK] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, PIGGY_BACK), 0 },
    [PAS__HANGING] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HANGING), 0 },
    [PAS__HANGING_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HANGING_TURN), 0 },
    [PAS__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GLIDE), 0 },
    [PAS__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GLIDE_TURN), 0 },
    [PAS__THROW] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, THROW), 0 },
    [PAS__NULL_97] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_97), 0 },
    [PAS__COMMAND_CHEESE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, COMMAND_CHEESE), 0 },
    [PAS__COMMAND_CHEESE_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, COMMAND_CHEESE_AIR), 0 },
    [PAS__COMMAND_CHEESE_AIR_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, COMMAND_CHEESE_AIR_2), 0 },
    [PAS__UPPER_SPIN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UPPER_SPIN), 0 },
    [PAS__HIT] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HIT), 0 },
    [PAS__DIED] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, DIED), 0 },
    [PAS__TRICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_UP), 0 },
    [PAS__TRICK_SIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_SIDE), 0 },
    [PAS__TRICK_NEUTRAL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_NEUTRAL), 0 },
    [PAS__TRICK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_DOWN), 0 },
    [PAS__JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, JUMP), 0 },
    [PAS__CORKSCREW_RUN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, CORKSCREW_RUN), 0 },
    [PAS__AIR_DASH_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AIR_DASH), 0 },
    [PAS__GRINDING_NEUTRAL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_NEUTRAL), 0 },
    [PAS__CORKSCREW_RUN_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, CORKSCREW_RUN), 0 },
    [PAS__GRINDING_BAIL_JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_BAIL_JUMP), 0 },
    [PAS__NULL_114] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_114), 0 },
    [PAS__GRINDING_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2), 0 },
    [PAS__GRINDING_2_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2_DASH), 0 },
    [PAS__GRINDING_2_SPIN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2_SPIN), 0 },
    [PAS__NULL_118] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, NULL_118), 0 },
    [PAS__AIR_STREAM] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, AIR_STREAM), 0 },
    [PAS__ROTATING_HANDLE_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ROTATING_HANDLE_A), 0 },
    [PAS__ROTATING_HANDLE_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ROTATING_HANDLE_B), 0 },
    [PAS__HANDLE_HANGING] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HANDLE_HANGING), 0 },
    [PAS__UNUSED_123] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_123), 0 },
    [PAS__UNUSED_124] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_124), 0 },
    [PAS__HANDLE_GROUND] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HANDLE_GROUND), 0 },
    [PAS__UNUSED_126] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_126), 0 },
    [PAS__BOUNCE_CAPSULE_TOP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BOUNCE_CAPSULE_TOP), 0 },
    [PAS__UNUSED_128] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_128), 0 },
    [PAS__CORKSCREW_RUN_3] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, CORKSCREW_RUN_2), 0 },
    [PAS__CORKSCREW_RUN_Y_AXIS] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, CORKSCREW_RUN_Y_AXIS), 0 },
    [PAS__SPIN_ATTACK_3] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SPIN_ATTACK_3), 0 },
    [PAS__UNUSED_132] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_132), 0 },
    [PAS__POLE_DANCE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, POLE_DANCE), 0 },
    [PAS__UNUSED_134] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_134), 0 },
    [PAS__UNUSED_135] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNUSED_135), 0 },
    [PAS__ICE_SLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ICE_SLIDE), 0 },
    [PAS__UNKNOWN_137] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_137), 0 },
    [PAS__FALL_GRIP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, FALL_GRIP), 0 },
    [PAS__HIT_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HIT_2), 0 },
    [PAS__HANGING_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, HANGING_2), 0 },
    [PAS__IDLE_3] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, IDLE_3), 0 },
    [PAS__BARREL_HANG] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BARREL_HANG), 0 },
    [PAS__FROZEN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, FROZEN), 0 },
    [PAS__SP_STAGE_PILOT] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_PILOT), 0 },
    [PAS__UNKNOWN_145] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_145), 0 },
    [PAS__SP_STAGE_IDLE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_IDLE), 0 },
    [PAS__SP_STAGE_TRIPPING] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_TRIPPING), 0 },
    [PAS__SP_STAGE_WALK] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_WALK), 0 },
    [PAS__SP_STAGE_JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_JUMP), 0 },
    [PAS__SP_STAGE_TRIPPING_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_TRIPPING_2), 0 },
    [PAS__SP_STAGE_LAP_1_SUCCESS] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_LAP_1_SUCCESS), 0 },
    [PAS__UNKNOWN_152] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_152), 0 },
    [PAS__SP_STAGE_LAP_2_SUCCESS] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_LAP_2_SUCCESS), 0 },
    [PAS__SP_STAGE_CHAOS_EMERALD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_CHAOS_EMERALD), 0 },
    [PAS__UNKNOWN_155] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_155), 0 },
    [PAS__SP_STAGE_FAILURE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SP_STAGE_FAILURE), 0 },
    [PAS__STAGE_CLEAR_NEUTRAL] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, STAGE_CLEAR_NEUTRAL), 0 },
    [PAS__STAGE_CLEAR_GOLD] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, STAGE_CLEAR_GOLD), 0 },
    [PAS__UNKNOWN_159] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_159), 0 },
    [PAS__UNKNOWN_160] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UNKNOWN_160), 0 },
    [PAS__BOSS_CLEAR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, BOSS_CLEAR), 0 },
    [PAS__SNAP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, SNAP), 0 },
    [PAS__OMOCHAO_PICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, OMOCHAO_PICK_UP), 0 },
    [PAS__OMOCHAO_PICK_SIT_DOWN] = { CHAR_ANIM(SA3, OMOCHAO_PICK_UP), 1 },

    // SONIC
    [PAS__SONIC__SOMERSAULT] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_NEUTRAL_A), 0 },
    [PAS__SONIC__ATK_NEUTRAL_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_NEUTRAL_B), 0 },
    [PAS__SONIC__ATK_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_AIR), 0 },
    [PAS__SONIC__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, ATK_PIKO_PIKO), 0 },
    [PAS__SONIC__TRICK_SIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_SIDE), 0 },
    [PAS__SONIC__TRICK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_DOWN), 0 },
    [PAS__SONIC__JUMP_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, JUMP_DASH), 0 },
    [PAS__SONIC__UPPER_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, UPPER_DASH), 0 },
    [PAS__SONIC__TRICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, TRICK_UP), 0 },
    [PAS__SONIC__THROW] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, THROW), 0 },
    [PAS__SONIC__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GLIDE), 0 },
    [PAS__SONIC__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GLIDE_TURN), -1 },
    [PAS__SONIC__GRINDING_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2), 0 },
    [PAS__SONIC__GRINDING_2_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2), 1 },
    [PAS__SONIC__GRINDING_2_SPIN] = { ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, GRINDING_2_SPIN), 0 },

    // CREAM
    [PAS__CREAM__ATK_NEUTRAL_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, ATK_NEUTRAL_A), 0 },
    [PAS__CREAM__ATK_NEUTRAL_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, ATK_NEUTRAL_B), 0 },
    [PAS__CREAM__NULL_40] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, NULL_40), 0 },
    [PAS__CREAM__NULL_41] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, NULL_41), 0 },
    [PAS__CREAM__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, ATK_PIKO_PIKO), 0 },
    [PAS__CREAM__ATK_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, ATK_AIR), 0 },
    [PAS__CREAM__ATK_AIR_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, ATK_AIR_2), 0 },
    [PAS__CREAM__GROUND_POUND] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, GROUND_POUND), 0 },
    [PAS__CREAM__FLY] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, FLY), 0 },
    [PAS__CREAM__FLY_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, FLY), 1 },
    [PAS__CREAM__FLY_EXHAUSTED] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, FLY_EXHAUSTED), 0 },
    [PAS__CREAM__FLY_CANCEL] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, FLY_CANCEL), 0 },
    [PAS__CREAM__UMBRELLA_GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, UMBRELLA_GLIDE), 0 },
    [PAS__CREAM__SWIM_FLOAT] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, SWIM_FLOAT), 0 },
    [PAS__CREAM__SWIM_FLOAT_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, SWIM_FLOAT_TURN), 0 },
    [PAS__CREAM__SWIM_FLOAT_LOOK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, SWIM_FLOAT_LOOK_UP), 0 },
    [PAS__CREAM__SWIM_FLOAT_MOVE] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, SWIM_FLOAT_MOVE), 0 },
    [PAS__CREAM__TRICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, TRICK_UP), 0 },
    [PAS__CREAM__TRICK_SIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, TRICK_SIDE), 0 },
    [PAS__CREAM__THROW] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, THROW), 0 },
    [PAS__CREAM__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, GLIDE), 0 },
    [PAS__CREAM__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, CREAM, GLIDE_TURN), -1 },

    // TAILS
    [PAS__TAILS__ATK_NEUTRAL_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, ATK_NEUTRAL_A), 0 },
    [PAS__TAILS__ATK_NEUTRAL_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, ATK_NEUTRAL_B), 0 },
    [PAS__TAILS__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, ATK_PIKO_PIKO), 0 },
    [PAS__TAILS__ATK_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, ATK_AIR), 0 },
    [PAS__TAILS__FLY] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY), 0 },
    [PAS__TAILS__FLY_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_TURN), 0 },
    [PAS__TAILS__FLY_EXHAUSTED] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_EXHAUSTED), 0 },
    [PAS__TAILS__UNNAMED_29] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, UNNAMED_29), 0 },
    [PAS__TAILS__UNNAMED_29_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, UNNAMED_29), 1 },
    [PAS__TAILS__NULL_30] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, NULL_30), 0 },
    [PAS__TAILS__BOXING_GLOVES_AIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, BOXING_GLOVES_AIR), 0 },
    [PAS__TAILS__ATK_PIKO_PIKO_AIR] = { ANIM_GROUP__ID_PATTERN(SA3, CHARACTERS, TAILS, ATK_PIKO_PIKO_AIR, IDLE) },
    [PAS__TAILS__SWIM] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, SWIM), 0 },
    [PAS__TAILS__FLY_CHANGE_DIR] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_CHANGE_DIR), 0 },
    [PAS__TAILS__FLY_EXHAUSTED_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, FLY_EXHAUSTED_2), 0 },
    [PAS__TAILS__SWIM_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, SWIM_DASH), 0 },
    [PAS__TAILS__SWIM_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, SWIM_TURN), 0 },
    [PAS__TAILS__TRICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, TRICK_UP), 0 },
    [PAS__TAILS__TRICK_SIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, TRICK_SIDE), 0 },
    [PAS__TAILS__TRICK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, TRICK_DOWN), 0 },
    [PAS__TAILS__NULL_85] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, NULL_85), 0 },
    [PAS__TAILS__THROW] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, THROW), 0 },
    [PAS__TAILS__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, GLIDE), 0 },
    [PAS__TAILS__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, TAILS, GLIDE_TURN), -1 },

    // KNUCKLES
    [PAS__KNUCKLES__ATK_NEUTRAL_A] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, ATK_NEUTRAL_A), 0 },
    [PAS__KNUCKLES__ATK_NEUTRAL_B] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, ATK_NEUTRAL_B), 0 },
    [PAS__KNUCKLES__SPIRAL_UPPER] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SPIRAL_UPPER), 0 },
    [PAS__KNUCKLES__DRILL_CLAW] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, DRILL_CLAW), 0 },
    [PAS__KNUCKLES__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, ATK_PIKO_PIKO), 0 },
    [PAS__KNUCKLES__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE), 0 },
    [PAS__KNUCKLES__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_TURN), -1 },
    [PAS__KNUCKLES__GLIDE_LAND] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_LAND), 0 },
    [PAS__KNUCKLES__GLIDE_GROUND_SLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_GROUND_SLIDE), 0 },
    [PAS__KNUCKLES__ATK_AIR_PUNCH] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, ATK_AIR_PUNCH), 1 },
    [PAS__KNUCKLES__ATK_AIR_PUNCH_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, ATK_AIR_PUNCH), 0 },
    [PAS__KNUCKLES__KNUCKLEHEAD] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, KNUCKLEHEAD), 0 },
    [PAS__KNUCKLES__WALL_ATTACH] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_ATTACH), 0 },
    [PAS__KNUCKLES__WALL_CLIMB] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_CLIMB), 2 },
    [PAS__KNUCKLES__SWIM_FLOAT] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SWIM_FLOAT), 0 },
    [PAS__KNUCKLES__SWIM_FLOAT_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SWIM_FLOAT_TURN), 0 },
    [PAS__KNUCKLES__SWIM_FLOAT_LOOK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SWIM_FLOAT_LOOK_UP), 0 },
    [PAS__KNUCKLES__SWIM_MOVE] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SWIM_MOVE), 0 },
    [PAS__KNUCKLES__WALL_SPIN_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_SPIN_DASH), 0 },
    [PAS__KNUCKLES__WALL_CLIMB_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_CLIMB), 3 },
    [PAS__KNUCKLES__OUTLIER_SPIN] = { ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, OUTLIER_SPIN), 0 },

    // AMY
    [PAS__AMY__SPIN_DASH_CHARGE] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, SPIN_DASH_CHARGE), 0 },
    [PAS__AMY__LEAP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, LEAP), 0 },
    [PAS__AMY__AWAIT_INPUT_AMY_HEARTS] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, AWAIT_INPUT_AMY_HEARTS), 0 },
    [PAS__AMY__RUN_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, RUN_2), 0 },
    [PAS__AMY__IDLE_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, IDLE_2), 0 },
    [PAS__AMY__JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, JUMP), 0 },
    [PAS__AMY__AIR_DASH] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, AIR_DASH), 0 },
    [PAS__AMY__ATK_PIKO_PIKO] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, ATK_PIKO_PIKO), 0 },
    [PAS__AMY__BIG_HAMMER_ATTACK] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, BIG_HAMMER_ATTACK), 0 },
    [PAS__AMY__TRICK_DOWN] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, TRICK_DOWN), 0 },
    [PAS__AMY__HEAD_SLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, HEAD_SLIDE), 0 },
    [PAS__AMY__FRONT_FLIP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, FRONT_FLIP), 0 },
    [PAS__AMY__MIDAIR_HAMMER_JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, MIDAIR_HAMMER_JUMP), 0 },
    [PAS__AMY__HAMMER_JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, HAMMER_JUMP), 0 },
    [PAS__AMY__UNUSED_JUMP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, UNUSED_JUMP), 0 },
    [PAS__AMY__FLOATING_FALL] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, FLOATING_FALL), 0 },
    [PAS__AMY__TRICK_UP] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, TRICK_UP), 0 },
    [PAS__AMY__TRICK_SIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, TRICK_SIDE), 0 },
    [PAS__AMY__THROW] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, THROW), 0 },
    [PAS__AMY__GLIDE] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, GLIDE), 0 },
    [PAS__AMY__GLIDE_TURN] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, GLIDE_TURN), -1 },
    [PAS__AMY__ATK_PIKO_PIKO_2] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, ATK_PIKO_PIKO), 0 },
    [PAS__AMY__HAMMER_SPRING] = { ANIM_GROUP__ID(SA3, CHARACTERS, AMY, HAMMER_SPRING), 0 },

    // Super Sonic
    [PAS__SUPER_SONIC__MOVE_0] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 2 },
    [PAS__SUPER_SONIC__MOVE_1] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 1 },
    [PAS__SUPER_SONIC__MOVE_2] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 3 },
    [PAS__SUPER_SONIC__MOVE_3] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 0 },
    [PAS__SUPER_SONIC__MOVE_4] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 6 },
    [PAS__SUPER_SONIC__MOVE_5] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 14 },
    [PAS__SUPER_SONIC__MOVE_6] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 18 },
    [PAS__SUPER_SONIC__MOVE_7] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 10 },
    [PAS__SUPER_SONIC__MOVE_8] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 4 },
    [PAS__SUPER_SONIC__MOVE_9] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 8 },
    [PAS__SUPER_SONIC__MOVE_10] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 16 },
    [PAS__SUPER_SONIC__MOVE_11] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 12 },
    [PAS__SUPER_SONIC__MOVE_12] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 7 },
    [PAS__SUPER_SONIC__MOVE_13] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 15 },
    [PAS__SUPER_SONIC__MOVE_14] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 19 },
    [PAS__SUPER_SONIC__MOVE_15] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 11 },
    [PAS__SUPER_SONIC__MOVE_16] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 5 },
    [PAS__SUPER_SONIC__MOVE_17] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 9 },
    [PAS__SUPER_SONIC__MOVE_18] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 17 },
    [PAS__SUPER_SONIC__MOVE_19] = { ANIM__ID(SA3, SUPER_SONIC_MOVES), 13 },
    [PAS__SUPER_SONIC__TAG_ACTION_0] = { ANIM__ID(SA3, SUPER_SONIC_TAG_ACTION_HOLD), 0 },
    [PAS__SUPER_SONIC__TAG_ACTION_1] = { ANIM__ID(SA3, SUPER_SONIC_TAG_ACTION_HOLD), 1 },
    [PAS__SUPER_SONIC__PARALYSED] = { ANIM__ID(SA3, SUPER_SONIC_PARALYSED), 0 },
    [PAS__SUPER_SONIC__TRANSFORMATION_0] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 0 },
    [PAS__SUPER_SONIC__TRANSFORMATION_1] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 1 },
    [PAS__SUPER_SONIC__TRANSFORMATION_2] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 2 },
    [PAS__SUPER_SONIC__TRANSFORMATION_3] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 3 },
    [PAS__SUPER_SONIC__TRANSFORMATION_4] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 4 },
    [PAS__SUPER_SONIC__TRANSFORMATION_5] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 5 },
    [PAS__SUPER_SONIC__TRANSFORMATION_6] = { ANIM__ID(SA3, SONIC_TO_SUPER_SONIC), 6 },
    [PAS__NEO_EGGMOBILE__A] = { ANIM_NEO_EGGMOBILE, 0 },
    [PAS__NEO_EGGMOBILE__B] = { ANIM_NEO_EGGMOBILE, 2 },
    [PAS__NEO_EGGMOBILE__C] = { ANIM_NEO_EGGMOBILE, 3 },
    [PAS__NEO_EGGMOBILE__D] = { ANIM_NEO_EGGMOBILE, 1 },
    [PAS__NEO_EGGMOBILE__E] = { ANIM_NEO_EGGMOBILE, 4 },
    [PAS__NEO_EGGMOBILE__F] = { ANIM_NEO_EGGMOBILE, 0 },
    [PAS__NEO_EGGMOBILE__G] = { ANIM_NEO_EGGMOBILE, 5 },
    [PAS__NEO_EGGMOBILE__H] = { ANIM_NEO_EGGMOBILE, 0 },
};
const s16 gUnknown_080CECB2[RSF_COUNT][2] = {
    { 8, Q(0.25) }, { 12, Q(0.25) }, { 14, Q(0.25) }, { 16, Q(0.25) }, { 18, Q(0.25) },
};
const s16 gUnknown_080CECC6[RSF_COUNT] = {
    Q(8.00), Q(7.96875), Q(6.5625), Q(5.625), Q(4.21875),
};

void Player_InitializeAfterImagesTask(Player *p)
{
    AfterImages *strc;
    u32 temp_r0;
    Sprite2 *s;
    SpriteTransform *tf;

    if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
        gStageData.taskAfterImages = NULL;
    } else if (((gStageData.zone == ZONE_EXTRA) || (&gPlayers[gStageData.playerIndex] == p))) {
        if ((gStageData.zone != ZONE_EXTRA) || (p == &gPlayers[PLAYER_1])) {
            if (gStageData.taskAfterImages == NULL) {
                gStageData.taskAfterImages = TaskCreate(Task_AfterImages, sizeof(AfterImages), 0x4000U, 0U, TaskDestructor_AfterImages);
                strc = TASK_DATA(gStageData.taskAfterImages);
                s = &strc->s;
                if ((GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE))) {
                    s->tiles = OBJ_VRAM0 + (256 * TILE_SIZE_4BPP);
                } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
                    s->tiles = OBJ_VRAM0 + (256 * TILE_SIZE_4BPP);
                }
                s->frameFlags = 0x2000;
                s->anim = ANIM_GROUP__ID(SA3, CHARACTERS, SONIC, IDLE); // probably gets overwritten
                s->x = 0;
                s->y = 0;
                s->oamFlags = SPRITE_OAM_ORDER(18);
                s->qAnimDelay = 0;
                s->prevAnim = -1;
                s->variant = 0;
                s->prevVariant = -1;
                s->animSpeed = SPRITE_ANIM_SPEED(1.0);
                s->palId = 2;
                s->hitboxes[0].index = -1;
                s->hitboxes[1].index = -1;
                tf = &strc->tf;
                tf->rotation = 0;
                tf->qScaleX = Q(1);
                tf->qScaleY = Q(1);
                tf->x = 0;
                tf->y = 0;
                strc->unk3C = 2;

                if (gStageData.zone != ZONE_EXTRA) {
                    RetrieveInitialAnimationPalette((gUnknown_080CE7E2[135][0] + gPlayerCharacterIdleAnims[p->charFlags.character]), 0x10);
                } else {
                    RetrieveInitialAnimationPalette(ANIM__ID(SA3, PALETTE_SUPER_SONIC_AFTER_IMAGE), 0x10);
                }

                gUnknown_03001BF0.unkC0 = p;
                gUnknown_03001BF0.index = 0;
                sub_8019A7C();
            }
        }
    }
}

void Player_8019858(Player *p)
{
    SomeSubStruct_3001BF0 *temp_r3 = &gUnknown_03001BF0.unk0[gUnknown_03001BF0.index];
    PlayerSpriteInfo *psiBody = p->spriteInfoBody;
    SpriteTransform *tf = &psiBody->tf;
    Sprite2 *s = &psiBody->s;

    gUnknown_03001BF0.index = (gUnknown_03001BF0.index + 1) % ARRAY_COUNT(gUnknown_03001BF0.unk0);
    temp_r3->qWorldX = p->qWorldX;
    temp_r3->qWorldY = p->qWorldY;
    temp_r3->frameFlags = s->frameFlags;
    temp_r3->moveState = p->moveState;
    temp_r3->anim2 = p->charFlags.anim;
    temp_r3->rotation = tf->rotation;
    temp_r3->state1 = p->charFlags.animPattern;
    temp_r3->animSpeed = s->animSpeed;
}

void Task_AfterImages(void)
{
    SomeSubStruct_3001BF0 *subStrc;
    AfterImages *afterImgs = TASK_DATA(gCurTask);
    Sprite *s;
    bool32 drawSprite;

    if (!gUnknown_03001BF0.unkC0->charFlags.boostIsActive) {
        return;
    }
    if (gStageData.unk85) {
        return;
    }
    if ((gStageData.zone == ZONE_EXTRA) && (gPlayers[PLAYER_1].moveState & MOVESTATE_DEAD)) {
        return;
    }

    subStrc = &gUnknown_03001BF0.unk0[(gUnknown_03001BF0.index + 8 - afterImgs->unk3C) % ARRAY_COUNT(gUnknown_03001BF0.unk0) & 6];
    if (afterImgs->unk3C == 6) {
        afterImgs->unk3C = 2;
    } else {
        afterImgs->unk3C += 2;
    }

    s = (Sprite *)&afterImgs->s;
    s->anim = subStrc->anim2;
    s->variant = subStrc->state1;
    s->animSpeed = subStrc->animSpeed;
    s->frameFlags = subStrc->frameFlags | 0x40000;
    s->x = I(subStrc->qWorldX) - gCamera.x;
    s->y = I(subStrc->qWorldY) - gCamera.y;
    afterImgs->tf.rotation = subStrc->rotation;
    afterImgs->tf.x = s->x;
    afterImgs->tf.y = s->y;
    UpdateSpriteAnimation(s);

    if (0x20 & s->frameFlags) {
        s->frameFlags = s->frameFlags & ~0x1F;
        s->frameFlags |= (u8)(gNextFreeAffineIndex++ | 0x20);
        if (subStrc->moveState & 1) {
            afterImgs->tf.qScaleX = +Q(1);
        } else {
            afterImgs->tf.qScaleX = -Q(1);
        }

        if (subStrc->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            afterImgs->tf.qScaleX = -afterImgs->tf.qScaleX;
        }
        TransformSprite(s, &afterImgs->tf);
    } else {
        s->frameFlags &= ~0x3F;
        if (subStrc->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            SPRITE_FLAG_SET(s, Y_FLIP);
        } else {
            SPRITE_FLAG_CLEAR(s, Y_FLIP);
        }
    }

    if (gStageData.unk4 == 1) {
        if (gStageData.unkBC & 1) {
            s->frameFlags |= 0x80;
        } else {
            s->frameFlags &= ~0x80;
        }

        if (gStageData.unkBC & 2) {
            drawSprite = 0;
        }
    } else {
        s->frameFlags &= ~0x80;
        drawSprite = 1;
    }

    if (drawSprite) {
        DisplaySprite(s);
    }
}

void Player_BoostModeEngage(Player *p) { p->charFlags.boostIsActive = TRUE; }

void Player_BoostModeDisengage(Player *p)
{
    p->charFlags.boostIsActive = FALSE;
    p->boostEffectCounter = 0;
}

void TaskDestructor_AfterImages(struct Task *t) { }

void sub_8019A7C(void)
{
    SomeSubStruct_3001BF0 *var_r1 = &gUnknown_03001BF0.unk0[0];
    s16 i;

    for (i = 0; i < (s32)ARRAY_COUNT(gUnknown_03001BF0.unk0); i++, var_r1++) {
        var_r1->qWorldX = 0;
        var_r1->qWorldY = 0;
        var_r1->frameFlags = 0;
        var_r1->moveState = 0;
        var_r1->anim2 = 0;
        var_r1->rotation = 0;
        var_r1->state1 = 0;
        var_r1->animSpeed = 0x10;
    }
}

#ifndef NON_MATCHING
void RetrieveInitialAnimationPalette(u16 animId, u16 insertOffset)
{
    s32 palId;
    u16 destOffset;
    u32 numColors;
    const s32 *cmd;
    u32 cmdId;
#ifndef NON_MATCHING
    // NOTE: This #ifdef is a bit unnecessary,
    //       since other platforms use the ACmd implementation, but we'll keep it for now.
    register u32 flags asm("r3");
#else
    u32 flags;
#endif

    cmd = (s32 *)*gAnimations[animId];
    cmdId = *cmd, cmd++;
    if (cmdId == ANIM_CMD__PALETTE) {
        palId = *cmd, cmd++;
        numColors = *cmd;
        destOffset = (numColors >> 16);
        destOffset += insertOffset;
        numColors &= 0xFF;
        flags = gFlags;
        if (FLAGS_20000 & flags) {
            CopyObjPaletteMasked(&gRefSpriteTables->palettes[palId * 16], destOffset, numColors);
            return;
        }

        DmaCopy16(3, &gRefSpriteTables->palettes[palId * 16], &gObjPalette[destOffset], numColors << 1);

        flags |= FLAGS_UPDATE_SPRITE_PALETTES;
        gFlags = flags;
    }
}
#else
// This should be kept for Big Endian platforms...
void RetrieveInitialAnimationPalette(u16 animId, u16 insertOffset)
{
    s32 palId;
    u16 destOffset;
    u32 numColors;
    const ACmd *cmd;
    u32 cmdId;

    cmd = *gAnimations[animId];
    if (cmd->pal.cmdId == ANIM_CMD__PALETTE) {
        palId = cmd->pal.palId;
        numColors = cmd->pal.numColors;
        destOffset = cmd->pal.insertOffset + insertOffset;
        if (FLAGS_20000 & gFlags) {
            CopyObjPaletteMasked(&gRefSpriteTables->palettes[palId * 16], destOffset, numColors);
            return;
        }

        DmaCopy16(3, &gRefSpriteTables->palettes[palId * 16], &gObjPalette[destOffset], numColors << 1);

        gFlags |= FLAGS_UPDATE_SPRITE_PALETTES;
    }
}
#endif

void sub_8019B4C(Player *p)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState |= (MOVESTATE_IN_AIR | MOVESTATE_2);
    Player_8012FF0(p);
    p->charFlags.stateId = PAS__SONIC__JUMP_DASH;
    p->charFlags.animPattern = 0;
    p->unk26 = 0;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        if (p->qSpeedAirX > -Q(4)) {
            p->qSpeedAirX -= Q(4);

            if (p->qSpeedAirX < -Q(6)) {
                p->qSpeedAirX = -Q(6);
            } else if (p->qSpeedAirX > -Q(4)) {
                p->qSpeedAirX = -Q(4);
            }
        }
    } else {
        if (p->qSpeedAirX < +Q(4)) {
            p->qSpeedAirX += Q(4);

            if (p->qSpeedAirX > +Q(6)) {
                p->qSpeedAirX = +Q(6);
            } else if (p->qSpeedAirX < +Q(4)) {
                p->qSpeedAirX = +Q(4);
            }
        }
    }
    p->qSpeedAirY = -Q(1.5);
    p->idleAndCamCounter = 4;
    Player_PlaySong(p, SE_112);
    SetPlayerCallback(p, sub_8019CF0);
    sub_8019CF0(p);
}

void Player_Speed_SideTrickInit(Player *p)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    Player_8012FE0(p);
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        if (p->qSpeedAirX > -Q(3)) {
            p->qSpeedAirX -= Q(3);
            if (p->qSpeedAirX < -Q(5)) {
                p->qSpeedAirX = -Q(5);
            }
        }
    } else {
        if (p->qSpeedAirX < Q(3)) {
            p->qSpeedAirX += Q(3);
            if (p->qSpeedAirX > +Q(5)) {
                p->qSpeedAirX = +Q(5);
            }
        }
    }
    p->qSpeedAirY = -Q(1);
    p->moveState |= (MOVESTATE_8000 | MOVESTATE_IN_AIR);

    switch (p->charFlags.character) {
        case SONIC:
            p->charFlags.stateId = PAS__SONIC__TRICK_SIDE;
            break;
        case AMY:
            p->charFlags.stateId = PAS__AMY__TRICK_SIDE;
            sub_8018034(p);
            break;
    }

    SetPlayerCallback(p, Player_Speed_SideTrickUpdate);
    Player_Speed_SideTrickUpdate(p);
}

void sub_8019CF0(Player *p)
{
    if (p->charFlags.animPattern != 0) {
        if (p->charFlags.animPattern == 1) {
            if (--p->idleAndCamCounter == 0) {
                p->charFlags.animPattern += 1;
                Player_8012FE0(p);
                p->moveState &= ~MOVESTATE_2;
                SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
                SetPlayerCallback(p, Player_800DAF4);
                return;
            }
        }
    } else {
        if (--p->idleAndCamCounter == 0) {
            p->charFlags.animPattern += 1;
            p->idleAndCamCounter = 20;
        }
    }

    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_8019DA0(Player *p)
{
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedGround += 14;
        if (p->qSpeedGround > 0) {
            p->qSpeedGround = 0;
        }
    } else {
        p->qSpeedGround -= 14;
        if (p->qSpeedGround < 0) {
            p->qSpeedGround = 0;
        }
    }

    if ((SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) || ((s16)p->qSpeedGround == 0)) {
        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, sub_8019E94);

        if ((s8)p->unk5A == -1) {
            Player_PlaySong(p, SE_531);
            p->idleAndCamCounter = 64;
        } else {
            Player_PlaySong(p, SE_GROUND_SLIDE);
            p->idleAndCamCounter = 32;
        }
    }
    if (sub_8015064(p) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);

        if (p->moveState & MOVESTATE_IN_AIR) {
            SetPlayerCallback(p, Player_800DB30);
            Player_StopSong(p, SE_531);
            Player_StopSong(p, SE_GROUND_SLIDE);
        }
    }
}

void sub_8019E94(Player *p)
{
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedGround += 14;
        if (p->qSpeedGround > 0) {
            p->qSpeedGround = 0;
        }
    } else {
        p->qSpeedGround -= 14;
        if (p->qSpeedGround < 0) {
            p->qSpeedGround = 0;
        }
    }

    if (p->idleAndCamCounter-- == 0) {
        p->charFlags.animPattern = 2;
        p->charFlags.someFlag1 = 1;
        p->qSpeedGround = 0;
        SetPlayerCallback(p, sub_801A1D4);
    }

    if (sub_8015064(p) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (p->moveState & MOVESTATE_IN_AIR) {
            SetPlayerCallback(p, Player_800DB30);
            Player_StopSong(p, SE_531);
            Player_StopSong(p, SE_GROUND_SLIDE);
        }

        if (((s8)p->unk5A != -1) && !(p->actions & (PDA_8 | PDA_10))) {
            p->unk5A = (p->unk5A + 1) & 0xF;
            if ((p->unk5A & 0x7) == 7) {
                sub_8017AF4(p);
            }
        }
    }
}

void sub_8019F80(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->charFlags.animPattern == 0) {
            p->charFlags.animPattern++;
        }
    }

    sub_801350C(p);

    if (sub_8015064(p) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (p->qSpeedAirY > 0) {
            p->charFlags.animPattern = 2;
            p->moveState &= 0xFFFF7FFD;
            SetPlayerCallback(p, Player_800DAF4);
        }
    }
}

void sub_8019FF8(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 var_r0;
    u32 temp_r1;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);

    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__SONIC__SOMERSAULT;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedGround = -Q(3);
    } else {
        p->qSpeedGround = +Q(3);
    }
    p->unk5A = 0;
    SetPlayerCallback(p, sub_8019DA0);
    sub_8019DA0(p);
}

void sub_801A05C(Player *p)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__SONIC__ATK_NEUTRAL_B;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedGround = -Q(5);
    } else {
        p->qSpeedGround = +Q(5);
    }

    p->unk5A = -1;
    SetPlayerCallback(p, sub_8019DA0);
    sub_8019DA0(p);
}

void Player_Sonic_InstaShieldInit(Player *p)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FC0(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_JUMPING;
    p->charFlags.stateId = PAS__SONIC__ATK_AIR;
    p->idleAndCamCounter = 16;
    Player_PlaySong(p, SE_113);
    sub_8017B80(p);
    SetPlayerCallback(p, Player_Sonic_InstaShieldUpdate);
    Player_Sonic_InstaShieldUpdate(p);
}

void Player_Sonic_TrickUp(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FC0(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_JUMPING;
    p->charFlags.stateId = PAS__SONIC__UPPER_DASH;
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = -Q(5);
    Player_PlaySong(p, SE_112);
    SetPlayerCallback(p, sub_8019F80);
    sub_8019F80(p);
}

void Player_Sonic_BoundAttackInit(Player *p)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FC0(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__SONIC__TRICK_DOWN;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    sub_8017BFC(p);
    SetPlayerCallback(p, Player_Sonic_BoundAttackUpdate);
    Player_Sonic_BoundAttackUpdate(p);
}

void sub_801A1D4(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        SetPlayerCallback(p, Player_8005380);
    }

    if (sub_8015064(p) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void Player_Speed_SideTrickUpdate(Player *p)
{
    if ((SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) && (p->charFlags.animPattern == 0)) {
        p->charFlags.animPattern = 1;
    }
    sub_801350C(p);
    sub_8014940(p);
    if (sub_8015064(p) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_Sonic_InstaShieldUpdate(Player *p)
{
    sub_801350C(p);
    sub_8014940(p);

    if (sub_8015064(p) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (--p->idleAndCamCounter == 0) {
            SetPlayerCallback(p, sub_800DF10);
        }
    }
}

void Player_Sonic_BoundAttackUpdate(Player *p)
{
    if (sub_8015064(p) == 0) {
        Player_80149E4(p);
        sub_8017004(p);

        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            if (p->charFlags.animPattern == 0) {
                p->charFlags.animPattern++;
                p->qSpeedAirX = Q(0);
                p->qSpeedAirY = Q(3);
                SetPlayerCallback(p, sub_801A330);
            }
        }
    }
}

void sub_801A330(Player *p)
{
    if (sub_8015064(p) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            p->qSpeedAirX = +Q(0);
            p->qSpeedAirY = -Q(4.5);
            SetPlayerCallback(p, sub_801A38C);
            Player_PlaySong(p, SE_223);
        }
    }
}

void sub_801A38C(Player *p)
{
    if (sub_8015064(p) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (p->qSpeedAirY > 0) {
            p->charFlags.animPattern = 2;
            Player_8012FE0(p);
            SetPlayerCallback(p, Player_800DAF4);
        }
    }
}

void Player_Flyer_UpTrickInit(Player *p)
{
    Player_800D880(p);

    if (p->moveState & MOVESTATE_2) {
        p->moveState &= ~MOVESTATE_2;
        sub_8012FA0(p);
    }
    sub_8016F28(p);
    switch (p->charFlags.character) {
        case CREAM:
            p->charFlags.stateId = PAS__CREAM__TRICK_UP;
            break;
        case TAILS:
            p->charFlags.stateId = PAS__TAILS__TRICK_UP;
    }
    p->charFlags.animPattern = 0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    Player_BoostModeDisengage(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState |= MOVESTATE_40000 | MOVESTATE_IN_AIR;
    SetPlayerCallback(p, Player_Flyer_UpTrickUpdate);
    Player_Flyer_UpTrickUpdate(p);
}

void Player_Flyer_DownTrickInit(Player *p)
{
    Player_800D880(p);

    if (p->moveState & MOVESTATE_2) {
        p->moveState &= ~MOVESTATE_2;
        sub_8012FA0(p);
    }
    sub_8016F28(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    switch (p->charFlags.character) {
        case CREAM:
            p->charFlags.stateId = PAS__CREAM__GROUND_POUND;
            Player_PlaySong(p, SE_AIR_TRICK_SA2);
            break;
        case TAILS:
            p->charFlags.stateId = PAS__TAILS__TRICK_DOWN;
            break;
    }

    p->charFlags.SA2_LABEL(unk61) = 1;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    Player_BoostModeDisengage(p);
    p->moveState |= MOVESTATE_40000 | MOVESTATE_IN_AIR;
    SetPlayerCallback(p, Player_Flyer_DownTrickUpdate);
    Player_Flyer_DownTrickUpdate(p);
}

void sub_801A504(Player *p)
{
    s16 sp;
    p->moveState &= ~MOVESTATE_2;
    sub_8012FA0(p);
    sub_8016F28(p);
    p->moveState &= ~MOVESTATE_IN_AIR;
    p->moveState |= MOVESTATE_40000;
    IsInWater(I(p->qWorldX), I(p->qWorldY), &sp);
    p->charFlags.stateId = PAS__CREAM__SWIM_FLOAT;
    if (p->qSpeedAirY < Q(1)) {
        p->qSpeedAirY = Q(1);
    }
    p->qWorldY = Q(sp) + p->qSpeedAirY;
    p->qSpeedAirY >>= 2;
    p->qSpeedGround = 0;
    p->unk26 = 0;
    p->charFlags.unk2D_0 = 0;
    SetPlayerCallback(p, sub_801A87C);
    sub_801A87C(p);
}

void sub_801A5A0(Player *p)
{
    if (!(p->keyInput & gStageData.buttonConfig.jump)) {
        p->charFlags.animPattern = 2;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, sub_801AC04);
        return;
    }
    if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
    }
    sub_8014940(p);
    p->qSpeedAirX = (p->qSpeedAirX * 15) >> 4;
    if (p->qSpeedAirY < Q(0.5)) {
        p->qSpeedAirY += Q(16. / 256.);
    }
    if (!sub_8015064(p)) {
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_Flyer_UpTrickUpdate(Player *p)
{
    s32 var_r2;
    u16 temp_r0;

    if (p->moveState & MOVESTATE_80) {
        var_r2 = 0x2A0;
    } else {
        var_r2 = 0x4E0;
    }
    if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
        p->charFlags.animPattern = 1;
        p->qSpeedAirY = ((-var_r2 * 5) >> 2);
    }

    if ((p->charFlags.animPattern == 1) && (p->qSpeedAirY >= 0)) {
        p->charFlags.animPattern = 2;
        SetPlayerCallback(p, sub_800DF10);
        return;
    }

    if (p->charFlags.animPattern != 0) {
        sub_8014940(p);
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void sub_801A6E0(Player *p)
{
    if (p->unk148.arr_s16[0] != 0) {
        p->unk148.arr_s16[0]--;

        if (p->keyInput & gStageData.buttonConfig.attack) {
            p->charFlags.stateId = PAS__CREAM__FLY_CANCEL;
            SetPlayerCallback(p, Player_800DAF4);
            Player_StopSong(p, SE_CREAM__FLYING);
            return;
        }
    }
    if ((u8)p->charFlags.SA2_LABEL(unk61) != 1) {
        if (p->qSpeedAirY >= -Q(0.75)) {
            p->qSpeedAirY = p->qSpeedAirY - 24;

            if ((u8)++p->charFlags.SA2_LABEL(unk61) == 0x20)
                p->charFlags.SA2_LABEL(unk61) = 1U;
        } else {
            p->charFlags.SA2_LABEL(unk61) = 1U;
        }

    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && ((s32)p->qSpeedAirY >= -0xC0) && (p->unk148.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2U;
        }
        p->qSpeedAirY = (u16)p->qSpeedAirY + 8;
    }
    sub_801A7FC(p);

    if (ABS(p->qSpeedAirX) > Q(8)) {
        if (p->qSpeedAirX > 0) {
            p->qSpeedAirX -= (p->unk90 * 2);
        } else {
            p->qSpeedAirX += (p->unk90 * 2);
        }
    }
    sub_800E04C(p);
    if (!sub_8015064(p) && !(p->moveState & MOVESTATE_IN_AIR)) {
        Player_StopSong(p, SE_CREAM__FLYING);
        SetPlayerCallback(p, Player_8005380);
    }
}

void sub_801A7FC(Player *p)
{
    if (p->unk148.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__CREAM__FLY_EXHAUSTED;
        Player_StopSong(p, SE_CREAM__FLYING);
        sub_801EBC0(5, p);
        return;
    }

    if (((DPAD_LEFT & p->keyInput) && !(p->moveState & MOVESTATE_FACING_LEFT))
        || ((DPAD_RIGHT & p->keyInput) && (p->moveState & MOVESTATE_FACING_LEFT))) {
        p->charFlags.stateId = PAS__CREAM__FLY_2;
    } else if ((p->charFlags.stateId != PAS__CREAM__FLY_2) || (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
        p->charFlags.stateId = PAS__CREAM__FLY;
    }
    Player_PlayOrContinueSong(p, SE_CREAM__FLYING);
}

void sub_801A87C(Player *p)
{
    s16 temp_r0;
    s16 temp_r0_2;

    if ((sub_801480C(p) << 0x10) != 0) {
        p->qCamOffsetY = 0;
        return;
    }
    temp_r0 = sub_8015460(p);
    p->qWorldX += p->qSpeedAirX;
    p->qWorldY += p->qSpeedAirY;
    temp_r0_2 = temp_r0;
    switch (temp_r0_2) {
        case 0:
            p->charFlags.stateId = PAS__CREAM__SWIM_FLOAT;
            goto def;
            break;
        case 1:
            p->charFlags.stateId = PAS__CREAM__SWIM_FLOAT_MOVE;
            goto def;
            break;
        case 2:
            sub_801ADC0(p);
            break;
        case 3:
            p->charFlags.stateId = PAS__CREAM__SWIM_FLOAT_TURN;
            goto def;
            break;
        case 4:
            p->moveState |= MOVESTATE_IN_AIR;
            p->moveState &= 0xFFFBFFFF;
            p->qSpeedGround = 0;
            p->qSpeedAirX = 0;
            p->qSpeedAirY = 0;
            p->charFlags.stateId = PAS__FALL;
            Player_800DAF4(p);
            break;
        default:
        def:
            if (!sub_8015064(p)) {
                sub_8017004(p);
            }
            break;
    }
}

void sub_801A930(Player *p)
{

    if (sub_801480C(p)) {
        p->qCamOffsetY = 0;
        return;
    } else {
        s16 res = sub_8015460(p);
        p->qWorldX += p->qSpeedAirX;
        p->qWorldY += p->qSpeedAirY;
        if (res != 2) {
            SetPlayerCallback(p, sub_801A87C);
            sub_801A87C(p);
            p->qCamOffsetY = 0;
        } else {
            if (p->idleAndCamCounter > 0) {
                p->idleAndCamCounter--;
            } else {
                if (p->qCamOffsetY > -1104) {
                    p->qCamOffsetY -= Q(32. / 256.);
                }
            }

            if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
                p->charFlags.animPattern++;
            }
            if ((sub_8015064(p) << 0x10) == 0) {
                sub_8017004(p);
            }
        }
    }
}

void sub_801A9EC(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8016F28(p);
    sub_8012FA0(p);
    p->qSpeedAirY = -0x1D4;
    p->charFlags.stateId = PAS__CREAM__UMBRELLA_GLIDE;
    p->charFlags.SA2_LABEL(unk61) = 1;
    Player_BoostModeDisengage(p);
    p->moveState |= 0x40004;
    SetPlayerCallback(p, sub_801A5A0);
    sub_801A5A0(p);
}

void sub_801AA54(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(9, p);
    }
    sub_801AC58(p, 0);
}

void sub_801AA78(Player *p)
{
    sub_8005B04(p);
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            SetPlayerCallback(p, Player_8005380);
        }
        if (p->moveState & MOVESTATE_IN_AIR) {
            SetPlayerCallback(p, Player_800DB30);
        }
    }
}

void sub_801AAEC(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(0xA, p);
    }
    sub_801AC58(p, 1);
}

void sub_801AB10(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(9, p);
    }
    sub_801AC58(p, 2);
}

void sub_801AB34(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(9, p);
    }
    sub_801ACBC(p, 0);
}

void sub_801AB58(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(0xA, p);
    }
    sub_801ACBC(p, 1);
}

void sub_801AB7C(Player *p)
{
    if (p->unk54 == 0) {
        sub_801EBC0(9, p);
    }
    sub_801ACBC(p, 2);
}

void sub_801ABA0(Player *p)
{
    Player_800D880(p);
    if (2 & p->moveState) {
        p->moveState &= ~MOVESTATE_2;
        sub_8012FA0(p);
    }
    p->unk148.arr_s16[0] = 0xF0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    sub_8016F28(p);
    Player_BoostModeDisengage(p);
    p->moveState |= 0x40004;
    SetPlayerCallback(p, sub_801A6E0);
    sub_801A6E0(p);
}

void sub_801AC04(Player *p)
{
    sub_8014940(p);
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            p->charFlags.stateId = PAS__CREAM__FLY_CANCEL;
            SetPlayerCallback(p, Player_800DAF4);
        }
    }
}

void sub_801AC58(Player *p, u16 arg1)
{
    PlayerSpriteInfo *temp_r2;
    s16 var_r0;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);

    if (arg1 == 1) {
        if (p->qSpeedGround == 0) {
            p->charFlags.stateId = PAS__CREAM__NULL_40;
        } else {
            p->charFlags.stateId = PAS__CREAM__NULL_41;
        }
    } else if (p->qSpeedGround == 0) {
        p->charFlags.stateId = PAS__CREAM__ATK_NEUTRAL_A;
    } else {
        p->charFlags.stateId = PAS__CREAM__ATK_NEUTRAL_B;
    }

    SetPlayerCallback(p, sub_801AA78);
    sub_801AA78(p);
}

void sub_801ACBC(Player *p, u16 arg1)
{
    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_IN_AIR;

    if (arg1 == 1) {
        p->charFlags.stateId = PAS__CREAM__ATK_AIR_2;
    } else {
        p->charFlags.stateId = PAS__CREAM__ATK_AIR;
    }

    SetPlayerCallback(p, Player_800DAF4);
    Player_800DAF4(p);
}

void Player_Flyer_DownTrickUpdate(Player *p)
{
    u16 temp_r2;

    if ((sub_8015064(p) << 0x10) == 0) {
        Player_80149E4(p);
        sub_8017004(p);
        if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            p->charFlags.animPattern++;
            p->qSpeedAirX = Q(0);
            p->qSpeedAirY = Q(1);
            SetPlayerCallback(p, sub_801AD64);
        }
    }
}

void sub_801AD64(Player *p)
{
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (p->qSpeedAirY < -Q(0.5)) {
            p->qSpeedAirY -= Q(8. / 256.);
        }
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_801ADC0(Player *p)
{
    p->charFlags.stateId = PAS__CREAM__SWIM_FLOAT_LOOK_UP;
    p->qSpeedGround = 0;
    p->qCamOffsetY = 0;
    p->idleAndCamCounter = 0x28;
    SetPlayerCallback(p, sub_801A930);
    sub_801A930(p);
}

void sub_801ADF4(Player *p)
{
    s16 var_r0;
    u32 temp_r1;

    Player_800D880(p);

    if (2 & p->moveState) {
        p->moveState &= ~MOVESTATE_2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 120;
    p->charFlags.SA2_LABEL(unk61) = 1;
    Player_BoostModeDisengage(p);

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedAirX = -Q(1);
    } else {
        p->qSpeedAirX = +Q(1);
    }
    p->qSpeedAirY = -Q(0.5);

    p->moveState |= 0x40004;
    SetPlayerCallback(p, sub_801B608);
    sub_801B608(p);
}

void sub_801AE70(Player *p)
{
    s16 temp_r0;
    s16 temp_r0_2;
    u32 temp_r1;
    u32 temp_r1_2;
    u8 *temp_r6;

    Player_800D880(p);
    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->qSpeedAirY += Q(1.5);
    if (p->qSpeedAirY < 0) {
        p->qSpeedAirY = 0;
    }
    p->qSpeedGround = Q(1);
    if (p->moveState & MOVESTATE_80) {
        p->qSpeedGround = Q(0.5);
    }
    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedAirX = p->qSpeedGround = -p->qSpeedGround;
        p->unk148.arr_u8[0] = 0x80;
    } else {
        p->qSpeedAirX = p->qSpeedGround;
        p->unk148.arr_u8[0] = 0;
    }
    p->unk14C.arr_s16[0] = 0xF0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->charFlags.stateId = PAS__TAILS__SWIM_DASH;
    Player_BoostModeDisengage(p);
    p->unk26 = 0;
    p->unk148.arr_u8[2] = 0;
    p->unk148.arr_u8[3] = 0;
    Player_BoostModeDisengage(p);
    p->unk148.arr_u8[2] |= 4;
    p->moveState = (p->moveState | 0x40004) & ~8;
    SetPlayerCallback(p, sub_801BA2C);
    sub_801BA2C(p);
}

void sub_801AF50(Player *p)
{
    bool32 speedIsNegative;
    s16 qSpeed;

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        SetPlayerCallback(p, Player_8005380);
    }

    speedIsNegative = (p->qSpeedGround < 0) ? 1 : 0;
    qSpeed = ABS(p->qSpeedGround);
    qSpeed -= Q(32. / 256.);
    if (qSpeed < 0) {
        p->qSpeedGround = Q(0);
    } else {
        if (speedIsNegative) {
            p->qSpeedGround = -qSpeed;
        } else {
            p->qSpeedGround = +qSpeed;
        }
    }
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);

        if (p->moveState & MOVESTATE_IN_AIR) {
            SetPlayerCallback(p, Player_800DB30);
        }
    }
}

void sub_801AFEC(Player *p)
{
    s16 qSpeed;
    bool32 speedIsNegative;

    p->unk14C.arr_s16[1] -= 1;
    p->unk14C.arr_s16[0]++;
    if (p->unk14C.arr_s16[1] == 0) {
        p->charFlags.animPattern = 2;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, sub_801B11C);
        p->unk14C.arr_s16[0] = 0;
        Player_StopSong(p, SE_532);
        return;
    }
    if (p->unk14C.arr_s16[0] > 0xB3) {
        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
        Player_StopSong(p, SE_532);
        SetPlayerCallback(p, sub_801B1B0);
        p->unk14C.arr_s16[1] = 120;
        return;
    }
    if (p->keyInput2 & gStageData.buttonConfig.attack) {
        p->unk14C.arr_s16[1] = 0x1E;
    }

    speedIsNegative = (p->qSpeedGround < 0) ? 1 : 0;
    qSpeed = ABS(p->qSpeedGround);

    if (qSpeed < Q(4)) {
        qSpeed -= Q(16. / 256.);
    } else {
        qSpeed -= Q(64. / 256.);
    }

    if (qSpeed < Q(0)) {
        p->qSpeedGround = Q(0);
    } else {
        if (speedIsNegative) {
            p->qSpeedGround = -qSpeed;
        } else {
            p->qSpeedGround = +qSpeed;
        }
    }

    if (DPAD_SIDEWAYS & p->keyInput) {
        if (DPAD_LEFT & p->keyInput) {
            p->qSpeedGround -= Q(16. / 256.);
        } else {
            p->qSpeedGround += Q(16. / 256.);
        }
    }
    sub_8015144(p);
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void sub_801B11C(Player *p)
{
    s16 qSpeed;
    bool32 speedIsNegative;

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        SetPlayerCallback(p, Player_8005380);
    }

    speedIsNegative = (p->qSpeedGround < 0) ? 1 : 0;
    qSpeed = ABS(p->qSpeedGround);

    if (qSpeed < Q(4)) {
        qSpeed -= Q(32. / 256.);
    } else {
        qSpeed -= Q(128. / 256.);
    }

    if (qSpeed < Q(0)) {
        p->qSpeedGround = Q(0);
    } else {
        if (speedIsNegative) {
            p->qSpeedGround = -qSpeed;
        } else {
            p->qSpeedGround = +qSpeed;
        }
    }
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void sub_801B1B0(Player *p)
{
    s16 qSpeed;
    bool32 speedIsNegative;

    if (--p->unk14C.arr_s16[1] == 0) {
        p->charFlags.animPattern = 3;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, sub_801B11C);
        return;
    }

    speedIsNegative = (p->qSpeedGround < 0) ? 1 : 0;
    qSpeed = ABS(p->qSpeedGround);

    if (qSpeed < Q(4)) {
        qSpeed -= Q(32. / 256.);
    } else {
        qSpeed -= Q(128. / 256.);
    }

    if (qSpeed < Q(0)) {
        p->qSpeedGround = Q(0);
    } else {
        if (speedIsNegative) {
            p->qSpeedGround = -qSpeed;
        } else {
            p->qSpeedGround = +qSpeed;
        }
    }
    if (!sub_8015064(p)) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

void sub_801B258(Player *p)
{
    sub_8014940(p);

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (0x4000 & p->spriteInfoBody->s.frameFlags) {
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
            p->charFlags.stateId = PAS__SPIN_JUMP_B;
            p->charFlags.anim = gPlayerCharacterIdleAnims[p->charFlags.character] + 0x13;
            p->charFlags.animPattern = 1;
            sub_8012FC0(p);
            SetPlayerCallback(p, sub_800DF5C);
        }
    }
}

void sub_801B2E4(Player *p)
{
    Player *partner;
    s32 var_r6;
    u16 temp_r3_2;
    u32 temp_r1;
    u32 temp_r1_2;
    u8 temp_r0;
    u8 temp_r3;

    var_r6 = 0;
    if (p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0]--;
    }
    if ((u8)p->charFlags.SA2_LABEL(unk61) != 1) {
        if ((p->qSpeedAirY < -Q(0.75)) || (p->qSpeedAirY -= 0x18, (u8)++p->charFlags.SA2_LABEL(unk61) == 0x20)) {
            p->charFlags.SA2_LABEL(unk61) = 1U;
        }
    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && (p->qSpeedAirY >= -Q(0.75)) && (p->unk14C.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2U;
        }
        p->qSpeedAirY += 8;
    }
    if (!sub_8015064(p) && (sub_801B458(p), sub_800E04C(p), temp_r1 = p->moveState, ((0x100 & temp_r1) == 0))) {
        if (!(4 & temp_r1)) {
            SetPlayerCallback(p, Player_8005380);
            Player_StopSong(p, SE_TAILS__FLYING);
            return;
        }
        if (temp_r1 & 0x02000000) {
            partner = GET_SP_PLAYER_V1(PLAYER_2);
            if ((GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) || ((p->charFlags.someIndex) == 2)
                || ((partner->charFlags.someIndex) == 2)) {
                if ((partner->charFlags.stateId != PAS__HANGING) && (partner->charFlags.stateId != PAS__HANGING_TURN)) {
                    var_r6 = 1;
                }
            } else {
                temp_r3_2 = partner->charFlags.anim;
                if ((partner->charFlags.anim != (gPlayerCharacterIdleAnims[partner->charFlags.character] + 0x5C))
                    && (partner->charFlags.anim != (gPlayerCharacterIdleAnims[partner->charFlags.character] + 0x5D))) {
                    var_r6 = 1;
                }
            }
        block_24:
            if (var_r6 != 0) {
            block_25:
#ifndef NON_MATCHING
                // TODO: Make the jump without this assembly hack
                asm("" ::"r"(var_r6));
#endif
                p->moveState &= 0xDDFBFFFF;
                Player_8012FE0(p);
                p->charFlags.stateId = PAS__FALL;
                Player_800DAF4(p);
            }
        } else {
            sub_801C1D4(p);
        }
    }
}

void sub_801B458(Player *p)
{
    s16 var_r0;
    u16 temp_r3;

    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED;
        Player_StopSong(p, SE_TAILS__FLYING);
        return;
    }

    if (((DPAD_LEFT & p->keyInput) && !(p->moveState & MOVESTATE_FACING_LEFT))
        || ((DPAD_RIGHT & p->keyInput) && (p->moveState & MOVESTATE_FACING_LEFT))) {
        p->charFlags.stateId = PAS__TAILS__FLY_TURN;
    } else if ((p->charFlags.stateId != PAS__TAILS__FLY_TURN) || (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
        p->charFlags.stateId = PAS__TAILS__FLY;
    }

    Player_PlayOrContinueSong(p, SE_TAILS__FLYING);
}

void sub_801B4CC(Player *p)
{
    u8 temp_r0;

    if ((s16)p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0] = (u16)(p->unk14C.arr_s16[0] - 1);
    }
    if (p->charFlags.SA2_LABEL(unk61) != 1) {
        if ((p->qSpeedAirY < -Q(1.5)) || (p->qSpeedAirY -= 0x30, ++p->charFlags.SA2_LABEL(unk61) == 0x20)) {
            p->charFlags.SA2_LABEL(unk61) = 1U;
        }
    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && (p->qSpeedAirY >= -Q(1.5)) && (p->unk14C.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2U;
        }
        p->qSpeedAirY += 8;
    }
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_801B58C(p);
        sub_801C00C(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
            Player_StopSong(p, SE_TAILS__FLYING);
            return;
        }
        sub_801C1D4(p);
    }
}

void sub_801B58C(Player *p)
{
    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED;
        p->qSpeedAirY += Q(16. / 256.);
        Player_StopSong(p, SE_TAILS__FLYING);
        return;
    }

    if (((DPAD_LEFT & p->keyInput) && !(p->moveState & MOVESTATE_FACING_LEFT))
        || ((DPAD_RIGHT & p->keyInput) && (p->moveState & MOVESTATE_FACING_LEFT))) {
        p->charFlags.stateId = PAS__TAILS__UNNAMED_29_2;
    } else if ((p->charFlags.stateId != PAS__TAILS__FLY_TURN) || (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
        p->charFlags.stateId = PAS__TAILS__UNNAMED_29;
    }
    Player_PlayOrContinueSong(p, SE_TAILS__FLYING);
}

void sub_801B608(Player *p)
{
    s16 temp_r0;
    u32 var_r0;
    void (*var_r1)(Player *);

    if (!(p->keyInput & gStageData.buttonConfig.jump)) {
        p->charFlags.stateId = PAS__TAILS__NULL_30;
        SetPlayerCallback(p, sub_801BFD4);
        Player_StopSong(p, SE_TAILS__FLYING);
        return;
    } else {
        p->qSpeedAirY += 8;
        sub_801B6A8(p);
        sub_8014940(p);

        if (p->qSpeedAirX < 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else if (p->qSpeedAirX > 0) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
        if ((sub_8015064(p) << 0x10) == 0) {
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                SetPlayerCallback(p, Player_8005380);
                Player_StopSong(p, SE_TAILS__FLYING);
                return;
            }
            sub_801C1D4(p);
        }
    }
}

void sub_801B6A8(Player *p)
{
    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED;
        Player_StopSong(p, SE_TAILS__FLYING);
        return;
    }

    if (((DPAD_LEFT & p->keyInput) && !(p->moveState & MOVESTATE_FACING_LEFT))
        || ((DPAD_RIGHT & p->keyInput) && (p->moveState & MOVESTATE_FACING_LEFT))
        || (p->charFlags.stateId != PAS__TAILS__BOXING_GLOVES_AIR)) {
        p->charFlags.stateId = PAS__TAILS__BOXING_GLOVES_AIR;
    } else if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->charFlags.stateId = PAS__TAILS__BOXING_GLOVES_AIR;
    }
    Player_PlayOrContinueSong(p, SE_TAILS__FLYING);
}

void sub_801B71C(Player *p)
{
    u32 temp_r1;
    u8 temp_r0;
    u8 *temp_r2;
    void (*var_r1)(Player *);

    if (p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0]--;
    }
    if (p->charFlags.SA2_LABEL(unk61) != 1) {
        if (((s32)p->qSpeedAirY < -Q(1.5)) || (p->qSpeedAirY -= 0x30, ++p->charFlags.SA2_LABEL(unk61) == 0x20)) {
            p->charFlags.SA2_LABEL(unk61) = 1U;
        }
    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && ((s32)p->qSpeedAirY >= -Q(1.5)) && (p->unk14C.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2U;
        }
        p->qSpeedAirY = (u16)p->qSpeedAirY + 8;
    }
    if ((p->charFlags.stateId != PAS__TAILS__FLY_EXHAUSTED) && (p->unk14C.arr_s16[0] <= 0xEE)
        && (p->keyInput2 & gStageData.buttonConfig.attack)) {
        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, sub_801B824);
    } else if (!sub_8015064(p) && (sub_801C068(p), sub_800E04C(p), !(MOVESTATE_DEAD & p->moveState))) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            Player_StopSong(p, SE_TAILS__FLYING);
            SetPlayerCallback(p, Player_8005380);
        } else {
            sub_801C1D4(p);
        }
    }
}

void sub_801B824(Player *p)
{
    if (p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0]--;
    }
    if (p->charFlags.SA2_LABEL(unk61) != 1) {
        if (p->qSpeedAirY < -Q(1.5)) {
            p->charFlags.SA2_LABEL(unk61) = 1;
        } else {
            p->qSpeedAirY -= Q(0.1875);

            if (++p->charFlags.SA2_LABEL(unk61) == 0x20) {
                p->charFlags.SA2_LABEL(unk61) = 1;
            }
        }
    } else {
        p->qSpeedAirY += Q(0.03125);
    }

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->charFlags.animPattern = 0;
        SetPlayerCallback(p, sub_801B71C);
        return;
    }

    if (!sub_8015064(p)) {
        sub_800E04C(p);

        if (!(MOVESTATE_DEAD & p->moveState)) {
            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                Player_StopSong(p, SE_TAILS__FLYING);
                SetPlayerCallback(p, Player_8005380);
            }
        }
    }
}

void sub_801B8DC(Player *p)
{
    if (p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0] = (u16)(p->unk14C.arr_s16[0] - 1);
    }
    if (p->charFlags.SA2_LABEL(unk61) != 1) {
        if ((p->qSpeedAirY < -Q(0.75))) {
            p->charFlags.SA2_LABEL(unk61) = 1;
        } else {
            p->qSpeedAirY -= 0x18;
            if (++p->charFlags.SA2_LABEL(unk61) == 0x20) {
                p->charFlags.SA2_LABEL(unk61) = 1;
            }
        }
    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && ((s32)(s16)p->qSpeedAirY >= -Q(0.75)) && ((s16)p->unk14C.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2;
        }
        p->qSpeedAirY += 8;
    }
    if (!sub_8015064(p) && (sub_801B9A8(p), sub_800E04C(p), !(MOVESTATE_DEAD & p->moveState))) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
            return;
        } else {
            Player_PlayOrContinueSong(p, SE_538);
            sub_801C14C(p);
        }
    }
}

void sub_801B9A8(Player *p)
{
    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED_2;
        Player_StopSong(p, SE_538);
        return;
    }

    if (((DPAD_LEFT & p->keyInput) && !(p->moveState & MOVESTATE_FACING_LEFT))
        || ((DPAD_RIGHT & p->keyInput) && (p->moveState & MOVESTATE_FACING_LEFT))) {
        p->charFlags.stateId = PAS__TAILS__FLY_CHANGE_DIR;
        return;
    }
    if (p->charFlags.stateId != PAS__TAILS__FLY_TURN) {
        p->charFlags.stateId = PAS__TAILS__SWIM;
        return;
    }
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->charFlags.stateId = PAS__TAILS__SWIM;
        Player_PlayOrContinueSong(p, SE_538);
    }
}

void sub_801BA2C(Player *p)
{
    u8 temp_r0 = p->unk148.arr_u8[3];

    if (temp_r0 == 0) {
        Player_Tails_UpdateSwimming(p);
    } else {
        if (--p->unk148.arr_u8[3] == 0) {
            p->charFlags.animPattern = 0;
        }
    }
    if (p->unk14C.arr_s16[0] != 0) {
        p->unk14C.arr_s16[0]--;
    }
    if ((u8)p->charFlags.SA2_LABEL(unk61) != 1) {
        if ((p->qSpeedAirY < -Q(1)) || (p->qSpeedAirY -= Q(32. / 256.), ++p->charFlags.SA2_LABEL(unk61) == 0x20)) {
            p->charFlags.SA2_LABEL(unk61) = 1U;
        }
    } else {
        if ((p->keyInput2 & gStageData.buttonConfig.jump) && (p->qSpeedAirY >= -Q(1)) && (p->unk14C.arr_s16[0] != 0)) {
            p->charFlags.SA2_LABEL(unk61) = 2U;
        }
        p->qSpeedAirY += Q(8. / 256.);
    }
    sub_801BC48(p);

    if (!sub_8015064(p)) {
        sub_8016D30(p);
        sub_801C098(p);
        sub_801C14C(p);
    }
}

void Player_Tails_UpdateSwimming(Player *p)
{
    if (p->charFlags.stateId == PAS__TAILS__SWIM_TURN) {
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                p->moveState &= ~MOVESTATE_FACING_LEFT;
            } else {
                p->moveState |= MOVESTATE_FACING_LEFT;
            }
            p->charFlags.stateId = PAS__TAILS__SWIM_DASH;
        }
    } else {
        if (DPAD_LEFT & p->keyInput) {
            if (!(p->moveState & MOVESTATE_FACING_LEFT)) {
                p->charFlags.stateId = PAS__TAILS__SWIM_TURN;
            }
            p->qSpeedAirX -= Q(0.125);
        } else if (DPAD_RIGHT & p->keyInput) {
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                p->charFlags.stateId = PAS__TAILS__SWIM_TURN;
            }
            p->qSpeedAirX += Q(0.125);
        }
    }
    if (ABS(p->qSpeedAirX) < 8) {
        p->qSpeedAirX = 0;
    } else if (ABS(p->qSpeedAirX) > Q(3)) {
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX = -Q(3);
        } else {
            p->qSpeedAirX = +Q(3);
        }
    } else {
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX += 8;
        } else {
            p->qSpeedAirX -= 8;
        }
    }
    if ((p->unk14C.arr_s16[0] != 0) && (p->keyInput2 & gStageData.buttonConfig.attack)) {
        p->unk148.arr_u8[3] = 0x3C;
        p->charFlags.stateId = PAS__TAILS__SWIM_DASH;
        p->charFlags.anim = 0x18C;
        p->charFlags.animPattern = 1;
        Player_PlaySong(p, SE_538);
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->qSpeedAirX = -Q(3);
        } else {
            p->qSpeedAirX = +Q(3);
        }
    }

    if (p->qSpeedAirY < Q(0.5)) {
        p->qSpeedAirY += 24;
    } else {
        p->qSpeedAirY -= 24;
    }

    if (gCamera.unk40 > 0) {
        gCamera.unk40 -= 2;
    } else if (gCamera.unk40 < 0) {
        gCamera.unk40 += 4;
    }
}

void sub_801BC48(Player *p)
{
    u16 temp_r1;

    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED_2;
        Player_StopSong(p, SE_538);

        if (DPAD_LEFT & p->keyInput) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else if (DPAD_RIGHT & p->keyInput) {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
    } else {
        if (p->unk148.arr_u8[3] != 0) {
            p->charFlags.stateId = PAS__TAILS__SWIM_DASH;
            p->charFlags.anim = 0x18C;
            p->charFlags.animPattern = 1;
            if ((s32)p->qSpeedAirX < 0) {
                p->moveState |= MOVESTATE_FACING_LEFT;
                return;
            } else {
                p->moveState &= ~MOVESTATE_FACING_LEFT;
            }
        } else {
            Player_PlayOrContinueSong(p, 0x21A);
        }
    }
}

void sub_801BCCC(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__TAILS__ATK_NEUTRAL_A;
    Player_PlaySong(p, SE_TAILS__TAIL_HIT);
    SetPlayerCallback(p, sub_801AF50);
    sub_801AF50(p);
}

void sub_801BD1C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__TAILS__ATK_NEUTRAL_B;
    p->unk14C.arr_s16[0] = 0;
    p->unk14C.arr_s16[1] = 30;
    Player_PlaySong(p, SE_532);
    SetPlayerCallback(p, sub_801AFEC);
    sub_801AFEC(p);
}

void sub_801BD84(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    p->moveState |= 0x8006;
    sub_8012FC0(p);
    p->charFlags.stateId = PAS__TAILS__ATK_AIR;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    Player_PlaySong(p, SE_113);
    SetPlayerCallback(p, sub_801B258);
    sub_801B258(p);
}

void sub_801BDD8(Player *p)
{
    u32 temp_r1;

    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 0xF0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->qSpeedAirY = 0;
    p->charFlags.stateId = PAS__TAILS__FLY;
    Player_BoostModeDisengage(p);
    p->moveState = (p->moveState | 0x40004) & ~8;
    SetPlayerCallback(p, sub_801B2E4);
    sub_801B2E4(p);
}

void sub_801BE40(Player *p)
{
    u32 temp_r1;

    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 0x186;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->qSpeedAirY = 0;
    p->charFlags.stateId = PAS__TAILS__FLY;
    Player_BoostModeDisengage(p);
    p->moveState = (p->moveState | 0x20040004) & ~8;
    SetPlayerCallback(p, sub_801B2E4);
}

void sub_801BEA0(Player *p)
{
    u32 temp_r1;

    Player_800D880(p);
    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 0x78;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->qSpeedAirY = -0x200;
    p->qSpeedAirX = 0;
    Player_BoostModeDisengage(p);
    p->moveState |= 0x40004;
    SetPlayerCallback(p, sub_801B4CC);
    sub_801B4CC(p);
}

void sub_801BF08(Player *p)
{
    u32 temp_r1;

    Player_800D880(p);
    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 0xF0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->charFlags.stateId = PAS__TAILS__ATK_PIKO_PIKO_AIR;
    Player_BoostModeDisengage(p);
    p->moveState |= 0x40004;
    SetPlayerCallback(p, sub_801B71C);
    sub_801B71C(p);
}

void sub_801BF6C(Player *p)
{
    u32 temp_r1;

    Player_800D880(p);
    temp_r1 = p->moveState;
    if (2 & temp_r1) {
        p->moveState = temp_r1 & ~2;
        Player_8012FE0(p);
    }
    p->unk14C.arr_s16[0] = 0xF0;
    p->charFlags.SA2_LABEL(unk61) = 1;
    p->charFlags.stateId = PAS__TAILS__SWIM;
    Player_BoostModeDisengage(p);
    p->moveState = (p->moveState | 0x40004) & ~8;
    SetPlayerCallback(p, sub_801B8DC);
    sub_801B8DC(p);
}

void sub_801BFD4(Player *p)
{
    p->qSpeedAirY += 0x2A;
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_801C00C(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_801C00C(Player *p)
{
    s16 temp_r1;
    s16 var_r0;

    p->unk90 = (s32)p->unk90 >> 1;
    sub_8014940(p);
    temp_r1 = p->qSpeedAirX;
    if ((s32)temp_r1 < -0x80) {
        var_r0 = -0x80;
        goto block_4;
    }
    if ((s32)temp_r1 > 0x80) {
        var_r0 = 0x80;
    block_4:
        p->qSpeedAirX = var_r0;
    }
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_801C068(Player *p)
{
    if (p->unk14C.arr_s16[0] == 0) {
        p->charFlags.stateId = PAS__TAILS__FLY_EXHAUSTED;
        Player_StopSong(p, SE_TAILS__FLYING);
        return;
    }
    p->charFlags.stateId = PAS__TAILS__ATK_PIKO_PIKO_AIR;
    Player_PlayOrContinueSong(p, 0x78);
}

void sub_801C098(Player *p)
{
    u32 var_r0;
    u32 var_r0_2;

    sub_8012634(p);
    if (!(4 & p->unk148.arr_u8[2])) {
        if (p->qSpeedAirX <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        if ((s32)((p->unk148.arr_u8[0] + 0x40) << 0x18) <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        p->qSpeedAirY = 0;
        SetPlayerCallback(p, Player_8005380);
        Player_StopSong(p, SE_538);
    }
}

void sub_801C110(Player *p)
{
    s16 sp0;
    s16 qWorldX = I(p->qWorldX);
    s16 qWorldY = I(p->qWorldY);
    IsInWater(qWorldX, qWorldY, &sp0);
    if ((p->qWorldY + p->qSpeedAirY) <= Q(sp0 + 4)) {
        p->qSpeedAirY = 0;
    }
}

void sub_801C14C(Player *p)
{
    if (!(p->moveState & MOVESTATE_80) && (p->unk14C.arr_s16[0] != 0)) {
        switch (p->actions & (PDA_80 | PDA_100)) {
            case 0x0:
                SetPlayerCallback(p, sub_801B2E4);
                break;
            case PDA_80:
                SetPlayerCallback(p, sub_801B608);
                break;
            case PDA_100:
                SetPlayerCallback(p, sub_801B4CC);
                break;
            case (PDA_80 | PDA_100):
                SetPlayerCallback(p, sub_801B71C);
                break;
        }
        Player_StopSong(p, SE_538);
        Player_PlayOrContinueSong(p, SE_TAILS__FLYING);
    }
}

void sub_801C1D4(Player *p)
{
    if ((p->moveState & MOVESTATE_80) && (p->unk14C.arr_s16[0] != 0)) {
        if (p->actions & PDA_200000) {
            SetPlayerCallback(p, sub_801B8DC);
            p->charFlags.stateId = PAS__TAILS__SWIM;
        } else if (p->actions & PDA_400000) {
            SetPlayerCallback(p, sub_801BA2C);
            p->charFlags.stateId = PAS__TAILS__SWIM_DASH;
        }
        Player_StopSong(p, SE_TAILS__FLYING);
    }
}

void sub_801C234(Player *p)
{
    s16 qOutY;
    p->moveState &= ~MOVESTATE_2;
    sub_8012FA0(p);
    p->moveState = (p->moveState & ~MOVESTATE_IN_AIR) | MOVESTATE_40000;
    IsInWater(I(p->qWorldX), I(p->qWorldY), &qOutY);
    p->charFlags.stateId = PAS__KNUCKLES__SWIM_FLOAT;
    if (p->qSpeedAirY < +Q(1)) {
        p->qSpeedAirY = +Q(1);
    }
    p->qWorldY = Q(qOutY) + p->qSpeedAirY;
    p->qSpeedAirY >>= 2;
    p->qSpeedGround = 0;
    p->unk26 = 0;
    sub_8016F28(p);
    sub_8017CA8(p);
    p->charFlags.unk2D_0 = 0;
    SetPlayerCallback(p, sub_801CB68);
    sub_801CB68(p);
}

void sub_801C2D8(Player *p)
{
    p->moveState &= ~MOVESTATE_2;
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = -Q(3);
    p->charFlags.stateId = PAS__KNUCKLES__ATK_AIR_PUNCH;
    p->unk26 = 0;
    p->unk148.arr_u8[2] = 0;
    p->idleAndCamCounter = 0xF;
    Player_BoostModeDisengage(p);
    p->unk148.arr_u8[2] |= 4;
    p->moveState |= MOVESTATE_40000 | MOVESTATE_IN_AIR;
    Player_PlaySong(p, SE_JUMP);
    SetPlayerCallback(p, sub_801CFFC);
    sub_801CFFC(p);
}

void sub_801C348(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r1;
    s16 var_r0;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState |= 6;
    Player_8012FF0(p);
    p->charFlags.stateId = PAS__KNUCKLES__KNUCKLEHEAD;
    p->charFlags.animPattern = 0;
    p->unk26 = 0;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        if (p->qSpeedAirX > -Q(4)) {
            p->qSpeedAirX -= Q(4);
            if (p->qSpeedAirX < -Q(6)) {
                p->qSpeedAirX = -Q(6);
            } else if (p->qSpeedAirX > -Q(4)) {
                p->qSpeedAirX = -Q(4);
            }
        }
    } else {
        if (p->qSpeedAirX < +Q(4)) {
            p->qSpeedAirX += Q(4);
            if (p->qSpeedAirX > +Q(6)) {
                p->qSpeedAirX = +Q(6);
            } else if (p->qSpeedAirX < +Q(4)) {
                p->qSpeedAirX = +Q(4);
            }
        }
    }

    p->qSpeedAirY = 0;
    p->idleAndCamCounter = 0x10;
    SetPlayerCallback(p, sub_801D5CC);
    sub_801D5CC(p);
}

void sub_801C414(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY += Q(3);
        } else {
            p->qWorldY -= Q(3);
        }
        p->qSpeedAirY = -Q(3);
        p->charFlags.animPattern += 1;
        Player_PlaySong(p, SE_533);
        p->sprColliding = NULL;
        p->moveState = (p->moveState & ~MOVESTATE_COLLIDING_ENT);
        p->moveState |= MOVESTATE_IN_AIR;
        SetPlayerCallback(p, sub_801DAD8);
        return;
    }

    if (!sub_8015064(p)) {
        sub_8012EB8(p);
        sub_8016E00(p);
    }
}

// TODO: Fix gotos.
void sub_801C4A0(Player *p)
{
    u8 sp0;
    s32 sp4;
    s32 var_r0;
    s32 var_r0_3;
    s32 var_r4;
    s32 var_r6;
    s32 var_r6_2;

    if ((s8)p->unk148.arr_u8[1] >= 0) {
        if (0x20 & p->moveState) {
            goto block_52;
        }
        p->qSpeedGround = 0;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        if (p->charFlags.stateId != PAS__KNUCKLES__WALL_ATTACH) {
            p->charFlags.stateId = PAS__KNUCKLES__WALL_CLIMB;
        }

        if ((DPAD_UP & p->keyInput) && (p->charFlags.anim == 0x23C)) {
            p->moveState &= ~MOVESTATE_20000000;
            p->unk5B = (p->unk5B + 1) & 0xF;
            var_r6_2 = (s8)(u8)p->spriteOffsetY << 8;
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r6_2 = -var_r6_2;
            }
            p->qWorldY -= var_r6_2;
            sp4 = (s32)0;
            var_r4 = sub_801C884(p);
            p->qWorldY += var_r6_2;
            if (var_r4 > 2) {
                sub_801DE1C(p);
                return;
            }
            if (var_r4 > 0) {
                p->unk26 = sp0;
                p->qSpeedGround = 0;
                p->qSpeedAirX = 0;
                p->qSpeedAirY = 0;
                p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
                Player_8012FE0(p);
                p->qWorldY -= Q(5);
                var_r0 = p->moveState | 4;
                p->moveState = var_r0 & ~MOVESTATE_20000000;
                SetPlayerCallback(p, sub_801D9D0);
                sub_801D9D0(p);
                return;
            }
            p->charFlags.stateId = PAS__KNUCKLES__WALL_CLIMB;
            p->charFlags.animPattern = (u16)0;
            if (p->unk5B == 1) {
                Player_StopSong(p, SE_KNUCKLES__WALL_CLIMBING);
                Player_PlaySong(p, SE_KNUCKLES__WALL_CLIMBING);
            }
            if (var_r4 < 0) {
                return;
            }
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                p->qWorldY += Q(9);
                var_r4 = sub_8011024(3, p, &sp0, NULL);
                p->qWorldY -= Q(9);
            } else {
                p->qWorldY -= Q(9);
                var_r4 = sub_8011024(2, p, &sp0, NULL);
                p->qWorldY += Q(9);
            }
            if (var_r4 < 0) {
                if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                    p->qWorldY += (var_r4 + 1) << 8;
                } else {
                    p->qWorldY -= (var_r4 + 1) << 8;
                }
                var_r4 = 0;
            } else {
                s32 qSpeedAirY;
                if (p->moveState & MOVESTATE_80) {
                    qSpeedAirY = Q(0.50);
                } else {
                    qSpeedAirY = Q(0.75);
                }
                p->qSpeedAirY = -qSpeedAirY;
                var_r4 = 0;
            }
        } else if ((p->keyInput & DPAD_DOWN) && (p->charFlags.anim == 0x23C)) {
            p->moveState &= ~MOVESTATE_20000000;
            p->unk5B = (p->unk5B + 1) & 0xF;
            var_r6_2 = Q(p->spriteOffsetY);
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r6_2 = -var_r6_2;
            }
            p->qWorldY += var_r6_2;
            var_r4 = sub_801C884(p);
            p->qWorldY -= var_r6_2;
            if (var_r4 > 0) {
                p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
                Player_8012FE0(p);
                p->qWorldY -= Q(5);
                p->moveState |= MOVESTATE_IN_AIR;

                p->moveState &= ~MOVESTATE_20000000;
                SetPlayerCallback(p, sub_801D9D0);
                sub_801D9D0(p);
                return;
            } else {
                if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                    var_r4 = sub_8011024(2, p, &sp0, NULL);
                } else {
                    var_r4 = sub_8011024(3, p, &sp0, NULL);
                }

                if (var_r4 < 0) {
                    if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
                        goto block_50;
                    } else {
                        var_r0_3 = p->qWorldY - Q(var_r4);
                        goto block_51;
                    }
                } else {
                    p->charFlags.stateId = PAS__KNUCKLES__WALL_CLIMB;
                    p->charFlags.animPattern = 1;
                    {
                        s32 qSpeedAirY;
                        if (p->moveState & MOVESTATE_80) {
                            qSpeedAirY = Q(0.50);
                        } else {
                            qSpeedAirY = Q(0.75);
                        }
                        p->qSpeedAirY = +qSpeedAirY;

                        if (p->unk5B == 1) {
                            Player_StopSong(p, SE_KNUCKLES__WALL_CLIMBING);
                            Player_PlaySong(p, SE_KNUCKLES__WALL_CLIMBING);
                        }
                        goto block_47;
                    }
                }
            }
            var_r4 = 1;
        } else {
            p->unk5B = 0;
            var_r4 = sub_801C884(p);
        }

        if (var_r4 <= 0) {
        block_47:
            if (!(p->keyInput & DPAD_VERTICAL) || (p->charFlags.anim == ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_ATTACH))) {
                var_r4 = sub_8011024(3, p, &sp0, NULL);
                if (var_r4 < 0) {
                block_50:
                    var_r0_3 = p->qWorldY + Q(var_r4);
                block_51:
                    p->qWorldY = var_r0_3;
                    p->unk26 = sp0;
                    p->qSpeedGround = 0;
                    p->qSpeedAirX = 0;
                    p->qSpeedAirY = 0;
                block_52:
                    p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
                    Player_8012FE0(p);
                    p->qWorldY -= Q(5);
                    var_r0 = p->moveState | MOVESTATE_IN_AIR;

                    p->moveState = var_r0 & ~MOVESTATE_20000000;
                    SetPlayerCallback(p, sub_801D9D0);
                    sub_801D9D0(p);
                    return;
                }
                if ((p->charFlags.anim != ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, WALL_ATTACH))
                    || SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
                    p->charFlags.stateId = PAS__KNUCKLES__WALL_CLIMB;
                    p->charFlags.prevStateId = PAS__NONE;
                }
            }
        } else {
            goto block_52;
        }

        if (p->keyInput2 & gStageData.buttonConfig.jump) {
            if (!(p->actions & PDA_800) && (p->actions & PDA_1000)) {
                if (p->moveState & MOVESTATE_FACING_LEFT) {
                    if (DPAD_LEFT & p->keyInput) {
                        SetPlayerCallback(p, sub_801DE94);
                    } else {
                        SetPlayerCallback(p, Player_800657C);
                    }
                } else if (DPAD_RIGHT & p->keyInput) {
                    SetPlayerCallback(p, sub_801DE94);
                } else {
                    SetPlayerCallback(p, Player_800657C);
                }
            } else {
                SetPlayerCallback(p, Player_800657C);
            }
        }
    } else {
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
        Player_8012FE0(p);
        p->qWorldY -= Q(5);
        p->moveState = (p->moveState | MOVESTATE_IN_AIR) & ~MOVESTATE_20000000;
        SetPlayerCallback(p, sub_801D9D0);
        sub_801D9D0(p);
    }
}

s32 sub_801C884(Player *p)
{
    u8 rotation;
    s32 res;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        s32 qWorldX = I(p->qWorldX) - 2;
        res = SA2_LABEL(sub_801E4E4)(qWorldX - p->spriteOffsetX, I(p->qWorldY), p->layer, -8, &rotation, SA2_LABEL(sub_801ED24));
        if (1 & rotation) {
            p->unk26 = +0x40;
        } else {
            p->unk26 = rotation;
        }
    } else {
        s32 qWorldX = I(p->qWorldX) + 2;
        res = SA2_LABEL(sub_801E4E4)(qWorldX + p->spriteOffsetX, I(p->qWorldY), p->layer, +8, &rotation, SA2_LABEL(sub_801ED24));
        if (!(1 & rotation)) {
            p->unk26 = rotation;
        } else {
            p->unk26 = -0x40;
        }
    }
    return res;
}

void sub_801C934(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        p->unk26 = 0;

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            p->qWorldY = p->qWorldY + Q(p->spriteOffsetY);
        } else {
            p->qWorldY = p->qWorldY - Q(p->spriteOffsetY);
        }

        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->qWorldX += -Q(16);
        } else {
            p->qWorldX += +Q(16);
        }

        Player_8005380(p);
    } else if (p->moveState & MOVESTATE_COLLIDING_ENT) {
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
        Player_8012FE0(p);
        p->qWorldY -= Q(5);
        p->moveState = (p->moveState | MOVESTATE_IN_AIR) & ~MOVESTATE_20000000;
        SetPlayerCallback(p, sub_801D9D0);
        sub_801D9D0(p);
    } else if (!sub_8015064(p)) {
        sub_8016D30(p);
    }
}

// TODO: Fake-match!
void sub_801CA00(Player *p)
{
    s16 temp_r1_3;
    s32 qSpeedGround;
    s16 *temp_r0_2;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r1_2;
    u16 temp_r0_3;
    s16 var_r4;
    u32 temp_r2;
    u32 temp_r4;
    u32 var_r2;
    u32 var_r2_2;

#ifndef NON_MATCHING
    register s32 var_r3 asm("r3") = 0;
#else
    s32 var_r3 = 0;
#endif

    if (p->moveState & 0x20) {
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
        Player_8012FE0(p);
        p->qWorldY -= Q(5);
        p->moveState = (p->moveState | MOVESTATE_IN_AIR) & ~MOVESTATE_20000000;
        SetPlayerCallback(p, sub_801D9D0);
        sub_801D9D0(p);
        return;
    } else {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            if (DPAD_LEFT & p->keyInput) {
                var_r3 = 1;
            }
        } else {
            if (DPAD_RIGHT & p->keyInput) {
                var_r3 = 1;
            }
        }

        if (var_r3 == 0) {
            p->moveState &= ~MOVESTATE_10;

            var_r4 = I(p->Spindash_Velocity);
            if (var_r4 > 8) {
                var_r4 = 8;
            }
            qSpeedGround = gUnknown_080CE5B8[var_r4];
            if (p->moveState & MOVESTATE_FACING_LEFT) {
                qSpeedGround = -qSpeedGround;
            }
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                if (p->moveState & MOVESTATE_FACING_LEFT) {
                    p->moveState &= ~MOVESTATE_FACING_LEFT;
                } else {
                    p->moveState |= MOVESTATE_FACING_LEFT;
                }
            }
            p->qSpeedGround = qSpeedGround;
            Player_800891C(p);
            Player_PlaySong(p, SE_SPIN_RELEASE);
            return;
        } else {
#ifndef NON_MATCHING
            asm("" ::"r"(var_r3));
#endif
            var_r4 = p->Spindash_Velocity;
            temp_r1_3 = var_r4;
            if (temp_r1_3 != 0) {
                var_r4 = temp_r1_3 - (p->Spindash_Velocity >> 5);
                if (var_r4 <= 0) {
                    var_r4 = 0;
                }
            }
            if (p->keyInput2 & gStageData.buttonConfig.jump) {
                s32 q8;
                var_r4 += 0x0200;

#ifndef NON_MATCHING
                asm("mov %0, %1" : "=r"(temp_r1_3) : "r"(var_r4));
#else
                temp_r1_3 = var_r4;
#endif
                if (var_r4 < (q8 = Q(8))) {
                    temp_r1_3 = q8;
                }
#ifndef NON_MATCHING
                asm("mov %0, %1" : "=r"(var_r4) : "r"(temp_r1_3));
#else
                var_r4 = temp_r1_3;
#endif
                Player_PlaySong(p, SE_SPIN_ATTACK);
            }
            p->Spindash_Velocity = (s16)var_r4;
            if (!sub_8015064(p)) {
                sub_8012EB8(p);
                if ((p->moveState & 0x104) == 4) {
                    Player_8012FE0(p);
                    p->charFlags.stateId = PAS__FALL;
                    Player_800DAF4(p);
                }
            }
        }
    }
}

// TODO: Fix gotos!
void sub_801CB68(Player *p)
{
    s16 temp_r0;
    s16 temp_r0_2;

    if ((sub_801480C(p) << 0x10) != 0) {
        p->qCamOffsetY = 0;
        return;
    }
    temp_r0 = sub_8015460(p);
    p->qWorldX += p->qSpeedAirX;
    p->qWorldY += p->qSpeedAirY;
    temp_r0_2 = temp_r0;
    switch (temp_r0_2) {
        case 0:
        case 1:
            p->charFlags.stateId = PAS__KNUCKLES__SWIM_FLOAT;

            break;
        case 2:
            sub_801DEE4(p);
            return;
        case 3:
            p->charFlags.stateId = PAS__KNUCKLES__SWIM_FLOAT_TURN;
            break;
        case 4:
            p->moveState = (p->moveState | MOVESTATE_IN_AIR) & 0xFFFBFFFF;
            p->qSpeedGround = 0;
            p->qSpeedAirX = 0;
            p->qSpeedAirY = 0;
            p->charFlags.stateId = PAS__FALL;
            Player_800DAF4(p);
            return;
    }
    if (!sub_8015064(p)) {
        sub_8017004(p);
    }
}

void sub_801CC14(Player *p)
{
    s16 temp_r0;
    s32 temp_r6;
    s16 *temp_r1;
    s16 *temp_r2;

    temp_r6 = sub_801480C(p);
    if (temp_r6 != 0) {
        p->qCamOffsetY = 0;
        return;
    }
    temp_r0 = sub_8015460(p);
    p->qWorldX += p->qSpeedAirX;
    p->qWorldY += p->qSpeedAirY;
    if (temp_r0 != 2) {
        SetPlayerCallback(p, sub_801CB68);
        sub_801CB68(p);
        p->qCamOffsetY = temp_r6;
        return;
    }

    if (p->idleAndCamCounter > 0) {
        p->idleAndCamCounter--;
    } else {
        if (p->qCamOffsetY > -1104) {
            p->qCamOffsetY -= 0x20;
        }
    }
    if (!sub_8015064(p)) {
        sub_8017004(p);
    }
}

void sub_801CCB4(Player *p)
{
    s16 temp_r0;
    s16 temp_r0_2;
    u32 temp_r1;
    u8 *temp_r5;

    p->moveState &= ~MOVESTATE_2;
    sub_8012F94(p, 6, 6);
    p->qSpeedAirY += Q(1.5);
    if (p->qSpeedAirY < 0) {
        p->qSpeedAirY = 0;
    }
    p->qSpeedGround = 0x300;
    temp_r1 = p->moveState;
    if (temp_r1 & 0x80) {
        p->qSpeedGround >>= 1;
    }
    if (temp_r1 & 1) {
        p->qSpeedAirX = p->qSpeedGround = -p->qSpeedGround;
        p->unk148.arr_u8[0] = 0x80;
    } else {
        p->qSpeedAirX = (s16)(u16)p->qSpeedGround;
        p->unk148.arr_u8[0] = 0;
    }
    p->unk26 = 0;
    p->unk148.arr_u8[2] = 0;
    Player_BoostModeDisengage(p);
    p->unk148.arr_u8[2] |= 4;
    p->moveState |= 0x40004;
}

// TODO: Fake-match!
void sub_801CD50(Player *p)
{
    s32 var_r7 = 0;
    u16 sp00[NUM_CHARACTERS][2] = {
        [SONIC] = { 0x00AF, 0x00B0 },    [CREAM] = { 0x00C8, 0x00C9 }, [TAILS] = { 0x00E0, 0x00E1 },
        [KNUCKLES] = { 0x0000, 0x0000 }, [AMY] = { 0x010A, 0x010B },
    };
    u16 sp14[NUM_CHARACTERS][2] = {
        [SONIC] = { 0x005E, 0x005F },    [CREAM] = { 0x0101, 0x0102 }, [TAILS] = { 0x01A4, 0x01A5 },
        [KNUCKLES] = { 0x0000, 0x0000 }, [AMY] = { 0x02EA, 0x02EB },
    };
    Player *partner;

    Player_801D1D0(p);
    if (!sub_801D2FC(p)) {
        sub_801CE94(p);
    }

    if (MOVESTATE_2000000 & p->moveState) {
        partner = GET_SP_PLAYER_V1(PLAYER_2);
        if ((GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE)) || ((p->charFlags.someIndex) == 2) || ((partner->charFlags.someIndex) == 2)) {
            if ((partner->charFlags.stateId != sp00[partner->charFlags.character][0])
                && (partner->charFlags.stateId != sp00[partner->charFlags.character][1])) {
                var_r7 = 1;
            }
        } else {
            if ((partner->charFlags.anim != sp14[partner->charFlags.character][0])
                && (partner->charFlags.anim != sp14[partner->charFlags.character][1])) {
                var_r7 = 1;
            }
        }

        if (var_r7 != 0) {
#ifndef NON_MATCHING
            asm("" ::"r"(var_r7));
#endif

            p->moveState &= 0xDDFBFFFF;
            Player_8012FE0(p);
            p->charFlags.stateId = PAS__FALL;
            Player_800DAF4(p);
            return;
        }
    } else if ((p->actions & PDA_400) && (p->unkB8 != -1) && (p->keyInput & gStageData.buttonConfig.attack)) {
        Player_8007620(p);
        return;
    }
block_18:
    sub_8016D30(p);
    sub_8015064(p);
}

void sub_801CE94(Player *p)
{
    Player *temp_r5;
    u32 var_r0;
    u32 var_r3;

    temp_r5 = GET_SP_PLAYER_V1(PLAYER_2);
    var_r3 = 0;
    if (p->keyInput2 & gStageData.buttonConfig.jump) {
        var_r3 = (u32)(0 - (p->moveState & MOVESTATE_2000000)) >> 0x1F;
    }
    if (!(p->keyInput & gStageData.buttonConfig.jump) && !(p->moveState & MOVESTATE_2000000)) {
        var_r3 = 1;
    }
    if (var_r3 != 0) {
        if (p->qSpeedAirX <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        p->qSpeedAirX >>= 2;
        SetPlayerCallback(p, sub_801DF80);
        return;
    }
    sub_801CF4C(p);
    if (p->moveState & MOVESTATE_2000000) {
        temp_r5->qWorldX = p->qWorldX + p->qSpeedAirX;
        temp_r5->qWorldY = p->qWorldY + p->qSpeedAirY;
    }
}

void sub_801CF4C(Player *p)
{
    s8 temp_r1;
    u32 temp_r2;
    u8 var_r4;

    var_r4 = p->unk148.arr_u8[0];
    temp_r2 = p->moveState & ~0x41;
    p->moveState = temp_r2;
    temp_r1 = (s8)var_r4;
    if (!(temp_r1 & 0x7F)) {
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE;
        if ((u8)temp_r1 == 0x80) {
            p->moveState = temp_r2 | 1;
        }
    } else {
        if ((s32)temp_r1 < 0) {
            var_r4 = 0 - temp_r1;
        }
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_TURN;
        p->charFlags.anim = 0x203;
        p->charFlags.animPattern = (u16)((u32)(var_r4 & 0x7F) >> 5);
    }
}

void sub_801CFA4(Player *p)
{
    s32 temp_r2;
    s8 temp_r1;
    s8 var_r4;

    var_r4 = p->unk148.arr_u8[0];
    p->moveState &= ~0x41;
    if (!(var_r4 & 0x7F)) {
        p->charFlags.stateId = PAS__KNUCKLES__SWIM_MOVE;

        if ((u8)var_r4 == 0x80) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        }
    } else {
        if (var_r4 < 0) {
            var_r4 = -var_r4;
        }
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_TURN;
        p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_TURN);
        p->charFlags.animPattern = (s16)((u32)(var_r4 & 0x7F) >> 5);
    }
}

void sub_801CFFC(Player *p)
{
    s16 temp_r0;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r2;
    s16 *temp_r1;
    s8 *temp_r0_2;
    u32 temp_r1_2;
    u8 *temp_r5;

    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & 0x100)) {
            if (--p->idleAndCamCounter == 0) {
                p->idleAndCamCounter = 0xE;
                p->moveState &= ~MOVESTATE_2;
                p->spriteOffsetX = 6;
                p->spriteOffsetY = 6;
                p->qSpeedAirY += Q(1.5);
                if (p->qSpeedAirY < 0) {
                    p->qSpeedAirY = 0;
                }
                p->qSpeedGround = Q(3);
                temp_r1_2 = p->moveState;
                if (temp_r1_2 & 0x80) {
                    p->qSpeedGround >>= 1;
                }
                if (temp_r1_2 & 1) {
                    p->qSpeedAirX = p->qSpeedGround = -p->qSpeedGround;
                    p->unk148.arr_u8[0] = 0x80;
                } else {
                    p->qSpeedAirX = p->qSpeedGround;
                    p->unk148.arr_u8[0] = 0;
                }
                p->charFlags.stateId = PAS__KNUCKLES__ATK_AIR_PUNCH_2;
                p->unk26 = 0;
                p->unk148.arr_u8[2] = 0;
                Player_BoostModeDisengage(p);
                p->unk148.arr_u8[2] |= 4;
                p->moveState |= 0x40004;
                SetPlayerCallback(p, sub_801DCDC);
            }
        }
    }
}

void sub_801D0E8(Player *p)
{
    u32 var_r5;

    var_r5 = 0;
    if (p->keyInput2 & gStageData.buttonConfig.jump) {
        var_r5 = (u32)(0 - (p->moveState & 0x02000000)) >> 0x1F;
    }

    if (!(p->keyInput & gStageData.buttonConfig.jump) && !(0x02000000 & p->moveState)) {
        var_r5 = 1;
    }
    if (0x80 & p->moveState) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        if (p->qSpeedAirX <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
        p->qSpeedAirX >>= 2;
        SetPlayerCallback(p, sub_801DF80);
        return;
    }
    sub_801D16C(p);
}

void sub_801D16C(Player *p)
{
    u32 temp_r2;
    s8 var_r4;

    var_r4 = p->unk148.arr_u8[0];
    p->moveState &= ~0x41;
    if (!(var_r4 & 0x7F)) {
        p->charFlags.stateId = PAS__KNUCKLES__ATK_AIR_PUNCH_2;

        if ((u8)var_r4 == 0x80) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        }
    } else {
        if (var_r4 < 0) {
            var_r4 = 0 - var_r4;
        }
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_TURN;
        p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, GLIDE_TURN);
        p->charFlags.animPattern = (u16)((u32)(var_r4 & 0x7F) >> 5);
        SetPlayerCallback(p, sub_801CD50);
    }
}

// (98.60%) https://decomp.me/scratch/DkLi0
NONMATCH("asm/non_matching/game/stage/player__Player_801D1D0.inc", void Player_801D1D0(Player *p))
{
    u32 var_r0;
    s8 var_r2;
    s32 max;
    s32 qVariant;
#ifndef NON_MATCHING
    register s32 qSpeedGround asm("r3");
#else
    s32 qSpeedGround;
#endif

    qSpeedGround = ABS(p->qSpeedGround);

    var_r2 = p->unk148.arr_u8[0];
    if (qSpeedGround < Q(3)) {
        qSpeedGround += 6;
    } else if ((qSpeedGround < Q(15)) && !(0x7F & var_r2)) {
        qSpeedGround += 3;
    }

    if (p->moveState & MOVESTATE_80) {
        max = Q(3);
        if (qSpeedGround > max) {
            qSpeedGround -= 9;
            if (qSpeedGround < max) {
                qSpeedGround = max;
            }
        }
    }
    if (((p->unk148.arr_u8[0] + 0x40) << 0x18) <= 0) {
        p->qSpeedGround = -qSpeedGround;
    } else {
        p->qSpeedGround = +qSpeedGround;
    }

    if (DPAD_LEFT & p->keyInput) {
        if ((u8)var_r2 != 0x80) {
            if (var_r2 < 0) {
                var_r2 = -var_r2;
            }
            var_r2 += 2;
        }
    } else if (DPAD_RIGHT & p->keyInput) {
        if (var_r2 != 0) {
            if (var_r2 > 0) {
                var_r2 = -var_r2;
            }
            var_r2 += 2;
        }
    } else {
        if (0x7F & var_r2) {
            var_r2 += 2;
        }
    }
    p->unk148.arr_u8[0] = var_r2;

    var_r0 = (u8)var_r2;
    qVariant = COS_24_8((var_r0)*4);
    p->qSpeedAirX = Q_MUL(qVariant, qSpeedGround);

    if (p->qSpeedAirY < Q(0.5)) {
        p->qSpeedAirY += 24;
    } else {
        p->qSpeedAirY -= 24;
    }

    if (gCamera.unk40 > 0) {
        gCamera.unk40 -= 2;
    } else if (gCamera.unk40 < 0) {
        gCamera.unk40 += 4;
    }
}
END_NONMATCH

bool16 sub_801D2FC(Player *p)
{
    sub_8012634(p);
    if (!(4 & p->unk148.arr_u8[2])) {
        if (p->qSpeedAirX <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }
        if ((((u8)((p->unk26 + 0x20) & (~0x3F)))) != 0) {
            if (((s8)(p->unk148.arr_u8[0] + 0x40)) <= 0) {
                p->moveState |= MOVESTATE_FACING_LEFT;
            } else {
                p->moveState &= ~MOVESTATE_FACING_LEFT;
            }
            p->qSpeedAirY = 0;
            sub_8012BA4(p);
            SetPlayerCallback(p, Player_8005380);
        } else {
            SetPlayerCallback(p, sub_801DD2C);
            p->charFlags.stateId = PAS__KNUCKLES__GLIDE_GROUND_SLIDE;
            p->moveState &= ~MOVESTATE_IN_AIR;
            sub_8012F74(p, 6, 6);
            Player_PlaySong(p, SE_GROUND_SLIDE);
        }

        return TRUE;
    } else if (0x40 & p->unk148.arr_u8[2]) {
        if (((s8)p->unk148.arr_u8[1]) >= 0) {
            sub_801D3F0(p);
            p->qSpeedGround = 0;
            p->qSpeedAirX = 0;
            p->qSpeedAirY = 0;
            SetPlayerCallback(p, sub_801D8E8);
        }
        return TRUE;
    }
    return FALSE;
}

void sub_801D3F0(Player *p)
{
    u32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 qWorldX, qWorldY;

    if ((s32)((p->unk148.arr_u8[0] + 0x40) << 0x18) <= 0) {
        p->moveState |= MOVESTATE_FACING_LEFT;
        temp_r0 = sub_8011024(0, p, NULL, &sp8);
        if (temp_r0 != sp8) {
            SetPlayerCallback(p, sub_801DF80);
            return;
        }
        if (temp_r0 == 0) {
            return;
        }

        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            qWorldY = I(p->qWorldY);
            qWorldY -= 1;
            qWorldY -= p->spriteOffsetY;
            qWorldX = I(p->qWorldX);
            qWorldX -= 1;
            qWorldX -= p->spriteOffsetX;
            if (SA2_LABEL(sub_801E4E4)(qWorldY, qWorldX, p->layer, -8, NULL, SA2_LABEL(sub_801EE64)) >= 0) {
                goto blk0;
                // p->qWorldX -= Q(temp_r0);
            } else {
                goto blk;
                // SetPlayerCallback(p, sub_801DF80);
            }
        } else {
            s32 qWorldX, qWorldY;
            qWorldY = I(p->qWorldY);
            qWorldY += 1;
            qWorldY += p->spriteOffsetY;
            qWorldX = I(p->qWorldX);
            qWorldX -= 1;
            qWorldX -= p->spriteOffsetX;
            if (SA2_LABEL(sub_801E4E4)(qWorldY, qWorldX, p->layer, 8, NULL, SA2_LABEL(sub_801EE64)) >= 0) {
            blk0:
                p->qWorldX -= Q(temp_r0);
            } else {
                goto blk;
                // SetPlayerCallback(p, sub_801DF80);
            }
        }
    } else {
        p->moveState &= ~MOVESTATE_FACING_LEFT;

        temp_r0 = sub_8011024(1, p, NULL, &sp8);
        if (temp_r0 == sp8) {
            if (temp_r0 != 0) {
                if (!(p->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
                    s32 qWorldX, qWorldY;
                    qWorldY = I(p->qWorldY);
                    qWorldY += 1;
                    qWorldY += p->spriteOffsetY;
                    qWorldX = I(p->qWorldX);
                    qWorldX += 1;
                    qWorldX += p->spriteOffsetX;
                    if (SA2_LABEL(sub_801E4E4)(qWorldY, qWorldX, p->layer, 8, NULL, SA2_LABEL(sub_801EE64)) < 0) {
                    blk:
                        SetPlayerCallback(p, sub_801DF80);
                    } else {
                        p->qWorldX += Q(temp_r0);
                    }
                } else {
                    p->qWorldX += Q(temp_r0);
                }
            }
        } else {
            goto blk;
            // SetPlayerCallback(p, sub_801DF80);
        }
    }
}

void sub_801D550(Player *p)
{
    s16 temp_r1_2;
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r1;

    temp_r1 = p->qSpeedAirX;
    if ((s32)(s16)p->qSpeedAirX <= 0) {
        p->qSpeedAirX += 24;
        if (p->qSpeedAirX < 0) {
            sub_801DD68(p);
            return;
        }
    } else {
        p->qSpeedAirX -= 24;
        if (p->qSpeedAirX > 0) {
            sub_801DD68(p);
            return;
        }
    }

    if (p->moveState & MOVESTATE_IN_AIR) {
        SetPlayerCallback(p, sub_801DF80);
    } else {
        p->qSpeedGround = 0;
        p->qSpeedAirX = 0;
        p->qSpeedAirY = 0;
        sub_8012BA4(p);
        p->unk4E = 0xF;
        Player_8005380(p);
        sub_8012EA8(p);
        SetPlayerCallback(p, Player_8005380);
    }
}

void sub_801D5CC(Player *p)
{
    u16 temp_r0;
    u32 temp_r1;
    u32 temp_r1_2;

    if ((s16)p->idleAndCamCounter != 0) {
        if (--p->idleAndCamCounter == 0) {
            p->qSpeedAirY = -Q(1.5);
            Player_PlaySong(p, SE_112);
        }
        sub_8017004(p);
        if ((0x24 & p->moveState) != 4) {
            p->moveState |= 2;
            sub_8012FC0(p);
            p->charFlags.animPattern = 1;
            SetPlayerCallback(p, sub_801D684);
        }
    } else if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);

        if (!(0x100 & p->moveState) && ((0x24 & p->moveState) != 4)) {
            p->moveState |= 2;
            sub_8012FC0(p);
            p->charFlags.animPattern = 1;
            SetPlayerCallback(p, sub_801D684);
        }
    }
}

void sub_801D684(Player *p)
{
    s16 temp_r1;
    s16 var_r0;
    u16 temp_r0;

    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        SetPlayerCallback(p, Player_800891C);
        return;
    }

    if (p->qSpeedGround > 0) {
        p->qSpeedGround -= 8;
    } else if (p->qSpeedGround < 0) {
        p->qSpeedGround += 8;
    }
    if ((u32)(u16)((u16)p->qSpeedGround + 0x7F) <= 0xFEU) {
        p->qSpeedGround = 0;
    }

    if (p->qSpeedGround == 0) {
        Player_8005380(p);
        sub_8012EA8(p);
    } else {
        sub_8015144(p);

        if (!sub_8015064(p)) {
            Player_801479C(p);
            sub_8016D30(p);
            sub_8014E70(p);

            if (!sub_801480C(p)) {
                sub_8012EB8(p);
                sub_8016E00(p);

                if (p->moveState & MOVESTATE_IN_AIR) {
                    SetPlayerCallback(p, Player_800DB30);
                }
            }
        }
    }
}

void Player_801D73C(Player *p)
{
    if (--p->idleAndCamCounter == 0) {
        Player *partner = GET_SP_PLAYER_V1(PLAYER_2);
        if (partner->moveState & 1) {
            p->qSpeedAirX = -Q(7);
        } else {
            p->qSpeedAirX = +Q(7);
        }

        p->qSpeedAirY = -0x200;
        p->moveState |= MOVESTATE_IN_AIR;
        p->charFlags.stateId = PAS__SPIN_JUMP_B;
        p->charFlags.anim = ANIM_GROUP__ID(SA3, CHARACTERS, KNUCKLES, SPIN_JUMP_A);
        p->charFlags.animPattern = 1;
        SetPlayerCallback(p, Player_801DF18);
    }
}

void sub_801D7B0(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__KNUCKLES__ATK_NEUTRAL_A;
    Player_PlaySong(p, SE_126);
    p->qSpeedGround = 0;
    SetPlayerCallback(p, sub_801DA04);
    sub_801DA04(p);
}

void sub_801D804(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__KNUCKLES__ATK_NEUTRAL_B;
    SetPlayerCallback(p, sub_801C414);
    sub_801C414(p);
}

void sub_801D84C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__KNUCKLES__DRILL_CLAW;
    p->qSpeedAirX = +Q(0);
    p->qSpeedAirY = +Q(1);
    Player_PlaySong(p, SE_226);
    SetPlayerCallback(p, sub_801DB20);
    sub_801DB20(p);
}

void sub_801D8A8(Player *p)
{
    sub_801CCB4(p);
    p->charFlags.stateId = PAS__KNUCKLES__GLIDE;

    if (p->qSpeedAirY > +Q(3)) {
        p->qSpeedAirY = +Q(3);
    } else if (p->qSpeedAirY < -Q(3)) {
        p->qSpeedAirY = -Q(3);
    }

    SetPlayerCallback(p, sub_801CD50);
    sub_801CD50(p);
}

void sub_801D8E8(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    p->unk148.arr_u8[0] = 3;
    p->charFlags.stateId = PAS__KNUCKLES__WALL_ATTACH;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->moveState = (p->moveState & ~0xE) | 0x40000;
    sub_8012F94(p, 6, 0xA);
    p->charFlags.unk2D_0 = 0;
    SetPlayerCallback(p, sub_801DDF4);
    sub_801DDF4(p);
}

void sub_801D950(Player *p)
{
    sub_801CCB4(p);
    p->charFlags.stateId = PAS__KNUCKLES__SWIM_MOVE;
    SetPlayerCallback(p, sub_801DC34);
    sub_801DC34(p);
}

void sub_801D978(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FC0(p);
    p->moveState |= 0x20008004;
    p->charFlags.stateId = PAS__KNUCKLES__OUTLIER_SPIN;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->idleAndCamCounter = 0x14;
    SetPlayerCallback(p, Player_801D73C);
    Player_801D73C(p);
}

void sub_801D9D0(Player *p)
{
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_801DA04(Player *p)
{
    sub_8015144(p);
    if ((sub_8015064(p) << 0x10) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (!(p->moveState & 0x100) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            Player_PlaySong(p, SE_126);
            p->charFlags.animPattern += 1;
            SetPlayerCallback(p, sub_801DA74);
        }
    }
}

void sub_801DA74(Player *p)
{
    sub_8015144(p);
    if ((sub_8015064(p) << 0x10) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (!(p->moveState & 0x100) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_801DAD8(Player *p)
{
    if ((s32)p->qSpeedAirY > 0) {
        SetPlayerCallback(p, Player_800DAF4);
        return;
    }
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void sub_801DB20(Player *p)
{
    if ((sub_8015064(p) << 0x10) == 0) {
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & 0x100) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            p->charFlags.animPattern += 1;
            SetPlayerCallback(p, sub_801DB70);
        }
    }
}

void sub_801DB70(Player *p)
{
    void (*temp_r1)(Player *);

    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & 0x100)) {
            if ((p->callback == Player_8005380) || (p->callback == Player_80077CC)) {
                p->charFlags.animPattern += 1;
                SetPlayerCallback(p, sub_801DBD0);
            }
        }
    }
}

void sub_801DBD0(Player *p)
{
    sub_8015144(p);
    if ((sub_8015064(p) << 0x10) == 0) {
        Player_801479C(p);
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8012EB8(p);
        sub_8016E00(p);
        if (!(p->moveState & 0x100) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_801DC34(Player *p)
{
    Player_801D1D0(p);
    if (!sub_801D2FC(p)) {
        sub_801DC60(p);
    }
    sub_8016D30(p);
    sub_8015064(p);
}

void sub_801DC60(Player *p)
{
    u32 var_r0;
    u32 var_r4;

    var_r4 = 0;
    if (p->keyInput2 & gStageData.buttonConfig.jump) {
        var_r4 = (u32)(0 - (p->moveState & 0x02000000)) >> 0x1F;
    }
    if (!(p->keyInput & gStageData.buttonConfig.jump) && !(p->moveState & 0x02000000)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        if (p->qSpeedAirX <= 0) {
            p->moveState |= MOVESTATE_FACING_LEFT;
        } else {
            p->moveState &= ~MOVESTATE_FACING_LEFT;
        }

        p->qSpeedAirX >>= 2;
        SetPlayerCallback(p, sub_801DF80);
        return;
    }
    sub_801CFA4(p);
}

void sub_801DCDC(Player *p)
{
    s16 temp_r0;
    s16 *temp_r1;

    if (--p->idleAndCamCounter == 0) {
        SetPlayerCallback(p, sub_801DD00);
    }
}

void sub_801DD00(Player *p)
{
    Player_801D1D0(p);
    if (!sub_801D2FC(p)) {
        sub_801D0E8(p);
    }
    sub_8016D30(p);
    sub_8015064(p);
}

void sub_801DD2C(Player *p)
{
    sub_801D550(p);
    if (p->moveState & MOVESTATE_IN_AIR) {
        sub_8016E50(p);
    }
    if (!sub_8015064(p)) {
        sub_8016D30(p);
        sub_8014E70(p);
        sub_8016E00(p);
    }
}

void sub_801DD68(Player *p)
{
    u8 sp;
    s32 var_r2;

    sub_8012634(p);
    var_r2 = sub_8012E18(1, p, &sp, NULL);
    if (var_r2 <= 0xB) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            var_r2 = 0 - var_r2;
        }
        p->qWorldY += var_r2 << 8;
        p->unk26 = sp;
        return;
    }
    if (!(p->moveState & 0x20)) {
        p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
        Player_8012FE0(p);
        p->qWorldY -= Q(5);
        p->moveState = (p->moveState | MOVESTATE_IN_AIR) & ~MOVESTATE_20000000;
        SetPlayerCallback(p, sub_801D9D0);
        sub_801D9D0(p);
    }
}

void sub_801DDF4(Player *p)
{
    sub_801C4A0(p);
    if ((sub_8015064(p) << 0x10) == 0) {
        sub_8016D30(p);
        sub_8017004(p);
    }
}

void sub_801DE1C(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    s32 var_r0;
    u32 temp_r0;

    p->charFlags.stateId = PAS__KNUCKLES__WALL_CLIMB_2;
    temp_r0 = p->moveState & ~MOVESTATE_20000000;
    p->moveState = temp_r0;
    if (temp_r0 & 0x10000) {
        p->qWorldY += Q(p->spriteOffsetY);
    } else {
        p->qWorldY -= Q(p->spriteOffsetY);
    }
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    p->unk148.arr_u8[0] = 0;
    SetPlayerCallback(p, sub_801C934);
    sub_801C934(p);
}

void sub_801DE94(Player *p)
{
    Player_800D880(p);
    p->moveState |= 0x12;
    p->charFlags.stateId = PAS__KNUCKLES__WALL_SPIN_DASH;
    sub_8012FC0(p);
    p->Spindash_Velocity = 0x200;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->qSpeedGround = 0;
    Player_PlaySong(p, SE_SPIN_ATTACK);
    SetPlayerCallback(p, sub_801CA00);
    sub_801CA00(p);
}

void sub_801DEE4(Player *p)
{
    p->charFlags.stateId = PAS__KNUCKLES__SWIM_FLOAT_LOOK_UP;
    p->qSpeedGround = 0;
    p->qCamOffsetY = 0;
    p->idleAndCamCounter = 0x28;
    SetPlayerCallback(p, sub_801CC14);
    sub_801CC14(p);
}

void Player_801DF18(Player *p)
{
    u32 temp_r2;

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (p->charFlags.animPattern != 1) {
            p->charFlags.animPattern = 1;
        }
        temp_r2 = p->moveState;
        if (!(4 & temp_r2) || (p->callback != Player_801DF18)) {
            p->moveState = temp_r2 & 0xDDFFFFFF;
            SetPlayerCallback(p, Player_800891C);
        }
    }
}

void sub_801DF80(Player *p)
{
    p->charFlags.stateId = PAS__KNUCKLES__GLIDE_LAND;
    Player_8012FE0(p);
    p->qWorldY -= Q(5);
    p->moveState = (p->moveState | MOVESTATE_IN_AIR) & ~MOVESTATE_20000000;
    SetPlayerCallback(p, sub_801D9D0);
    sub_801D9D0(p);
}

void Player_Amy_LeapInit(Player *p)
{
    Player_800D880(p);
    p->moveState |= MOVESTATE_IN_AIR;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__AMY__LEAP;

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedAirX = -Q(4);
    } else {
        p->qSpeedAirX = +Q(4);
    }

    p->qSpeedAirY = -Q(2);
    Player_PlaySong(p, SE_530);
    sub_8016F28(p);
    SetPlayerCallback(p, sub_801E92C);
    sub_801E92C(p);
}

void Player_Amy_801E038(Player *p)
{
    Player_800D880(p);
    p->moveState |= MOVESTATE_IN_AIR;
    sub_8012FA0(p);
    p->charFlags.stateId = PAS__AMY__AIR_DASH;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);

    if (p->moveState & MOVESTATE_FACING_LEFT) {
        p->qSpeedAirX = -Q(3);
    } else {
        p->qSpeedAirX = +Q(3);
    }

    p->qSpeedAirY = 0;
    p->unk148.arr_s16[0] = 0x14;
    Player_PlaySong(p, SE_112);
    SetPlayerCallback(p, sub_801EAF4);
    sub_801EAF4(p);
}

void sub_801E0AC(Player *p)
{
    s32 qDiff;
    sub_8012FC0(p);

    qDiff = Q(4);
    if (p->qSpeedAirX >= -Q(4) && p->qSpeedAirX <= +Q(4)) {
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->qSpeedAirX = -Q(4);
        } else {
            p->qSpeedAirX = +Q(4);
        }
    }

    p->qSpeedAirY = 0;
    p->qSpeedGround = 0;
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__AMY__HEAD_SLIDE;
    Player_PlaySong(p, SE_GROUND_SLIDE);
    sub_8016F28(p);
    SetPlayerCallback(p, sub_801E4C0);
    sub_801E4C0(p);
}

void Player_Amy_SpinDashUpdate(Player *p)
{
    s16 temp_r0;
    s32 var_r2;
    s16 qSpindashVelocity;

    if (!(DPAD_DOWN & p->keyInput)) {
        temp_r0 = I(p->Spindash_Velocity);
        qSpindashVelocity = temp_r0;
        if (temp_r0 > 8) {
            qSpindashVelocity = 8;
        }
        var_r2 = gUnknown_080CE5B8[qSpindashVelocity];
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            var_r2 = -var_r2;
        }
        p->qSpeedGround = var_r2;
        SetPlayerCallback(p, Player_8005380);
        Player_PlaySong(p, SE_SPIN_RELEASE);
    } else {
        qSpindashVelocity = p->Spindash_Velocity;
        if (p->Spindash_Velocity != 0) {
            qSpindashVelocity = qSpindashVelocity - (qSpindashVelocity >> 5);

            if (qSpindashVelocity <= 0) {
                qSpindashVelocity = 0;
            }
        }

        if (p->keyInput2 & gStageData.buttonConfig.jump) {
            qSpindashVelocity += Q(2);
            qSpindashVelocity = MAX(qSpindashVelocity, Q(8));
            p->charFlags.someFlag1 = 1;
            Player_PlaySong(p, SE_529);
        }
        p->Spindash_Velocity = qSpindashVelocity;
    }
    if (p->moveState & MOVESTATE_IN_AIR) {
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8014E70(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    } else {
        sub_8015144(p);
        if (!sub_8015064(p)) {
            Player_801479C(p);
            sub_8016D30(p);
            sub_8014E70(p);
            sub_8012EB8(p);
            sub_8016E00(p);
        }
    }
}

void sub_801E250(Player *p)
{
    void (*temp_r1)(Player *);

    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
        if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            p->charFlags.animPattern = 1;
        }

        if ((p->callback == Player_8005380) || (p->callback == Player_80077CC) || ((p->moveState & 0x4024) != 4)) {
            p->qSpeedAirY = -Q(4);
            SetPlayerCallback(p, sub_801EA44);
            if (!(p->moveState & MOVESTATE_4000)) {
                Player_PlaySong(p, SE_223);
            }
        }
    }
}

void Player_Amy_MidAirHammerAttackUpdate(Player *p)
{
    if (--p->unk148.arr_s16[0] == 0) {
        p->moveState &= ~0x8000;
        SetPlayerCallback(p, Player_800DAF4);
    }
    if (p->unk5B != 0) {
        if (--p->unk5B == 0) {
            Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL_AIR);
        }
    }
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_Amy_MidAirHammerJumpUpdate(Player *p)
{
    u16 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 *temp_r1;

    if (--p->unk148.arr_s16[0] == 0) {
        p->qSpeedAirY = -0x400;
        p->moveState &= ~0x8000;
        SetPlayerCallback(p, Player_800DAF4);
    } else {
        if (p->unk5B != 0) {
            if (--p->unk5B == 0) {
                Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL_AIR);
            }
        }
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            Player_80149E4(p);
            sub_8017004(p);
        }
    }
}

void sub_801E3D8(Player *p)
{
    s16 temp_r1;
    s16 var_r0;
    s16 var_r0_2;
    u16 temp_r0;

    if (--p->unk148.arr_s16[0] == 0) {
        if (p->moveState & MOVESTATE_80) {
            p->qSpeedAirY = -504;
        } else {
            p->qSpeedAirY = -936;
        }

        if (p->qSpeedAirX < -Q(3)) {
            p->qSpeedAirX = -0x300;
        } else if (p->qSpeedAirX > 0x300) {
            p->qSpeedAirX = 0x300;
        }

        SetPlayerCallback(p, sub_801EA9C);
        return;
    }
    Player_80149E4(p);
    sub_8017004(p);
}

void Player_Amy_HammerJumpUpdate(Player *p)
{
    s16 var_r0;
    u16 temp_r0;

    if (--p->unk148.arr_s16[0] == 1) {
        Player_PlaySong(p, SE_AMY__PIKO_PIKO_NEUTRAL);
    }

    if (p->unk148.arr_s16[0] == 0) {
        p->qSpeedAirY = -0x5B0;
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            p->qSpeedAirX = -Q(2);
        } else {
            p->qSpeedAirX = +Q(2);
        }
        SetPlayerCallback(p, Player_800DAF4);
    } else if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
    }
}

void sub_801E4C0(Player *p)
{
    PlayerSpriteInfo *temp_r2;
    PlayerSpriteInfo *temp_r2_2;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r1;
    s16 temp_r1_3;
    u16 temp_r0;
    u32 temp_r1_2;
    u32 var_r0;

    if (p->qSpeedAirX < 0) {
        p->qSpeedAirX += 0x10;
        if (p->qSpeedAirX > 0) {
            p->qSpeedAirX = 0;
        }
    } else if (p->qSpeedAirX > 0) {
        p->qSpeedAirX -= 0x10;
        if (p->qSpeedAirX < 0) {
            p->qSpeedAirX = 0;
        }
    }
    if (p->charFlags.animPattern == 0) {
        temp_r2 = p->spriteInfoBody;
        if (0x4000 & p->spriteInfoBody->s.frameFlags) {
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
            p->charFlags.animPattern = 1;
        }
    }
    if (p->qSpeedAirX == 0) {
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            p->qSpeedAirY = 0;
            p->qSpeedAirX = 0;
            p->qSpeedGround = 0;
            SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
            p->charFlags.animPattern = 2;
            SetPlayerCallback(p, sub_801EB94);
            return;
        }
    }
    if (p->moveState & MOVESTATE_IN_AIR) {
        if (!sub_8015064(p)) {
            sub_8016E50(p);
            sub_8016D30(p);
            sub_8016EB0(p);
            Player_80149E4(p);
            sub_8017004(p);
            if (!(p->moveState & MOVESTATE_IN_AIR)) {
                Player_8012FF0(p);
                p->charFlags.stateId = PAS__AMY__HEAD_SLIDE;
                SetPlayerCallback(p, sub_801E4C0);
                return;
            }
        }
    } else if (!sub_8015064(p)) {
        sub_8016D30(p);
        if (sub_8012EA8(p)) {
            p->moveState |= MOVESTATE_IN_AIR;
        } else {
            p->moveState &= ~MOVESTATE_IN_AIR;
        }

        sub_8016E00(p);
        sub_8014E70(p);
    }
}

void Player_Amy_FloatingFall(Player *p)
{
    if (!(p->keyInput & gStageData.buttonConfig.jump)) {
        p->charFlags.animPattern = 1;
        p->charFlags.someFlag1 = 1;
        SetPlayerCallback(p, Player_800DAF4);
        return;
    }
    sub_8014940(p);
    p->qSpeedAirX = (s16)((s32)(p->qSpeedAirX * 15) >> 4);
    if (p->qSpeedAirY < Q(0.5)) {
        p->qSpeedAirY = (u16)p->qSpeedAirY + 0x10;
    }
    if (!sub_8015064(p)) {
        sub_8016D30(p);
        Player_80149E4(p);
        sub_8017004(p);
    }
}

void Player_Amy_SpinDashInit(Player *p)
{
    sub_8012FC0(p);
    p->charFlags.stateId = PAS__AMY__SPIN_DASH_CHARGE;
    sub_8016F28(p);
    sub_80170A0(p);
    Player_PlaySong(p, SE_529);
    SetPlayerCallback(p, Player_Amy_SpinDashUpdate);
    Player_Amy_SpinDashUpdate(p);
}

void sub_801E69C(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->qSpeedGround = 0;
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0;
    p->unk5B = 0x1E;
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__AMY__BIG_HAMMER_ATTACK;
    SetPlayerCallback(p, sub_801E980);
    sub_801E980(p);
}

void Player_Amy_MidAirHammerAttackInit(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_IN_AIR | MOVESTATE_8000;
    p->charFlags.stateId = PAS__AMY__MIDAIR_HAMMER_JUMP;
    p->unk148.arr_s16[0] = 0x10;
    p->unk5B = 0xA;
    Player_8017E50(p);
    SetPlayerCallback(p, Player_Amy_MidAirHammerAttackUpdate);
    Player_Amy_MidAirHammerAttackUpdate(p);
}

// With Tails as Partner: Jump + Attack-Button
void Player_Amy_MidAirHammerJumpInit(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_IN_AIR;
    p->charFlags.stateId = PAS__AMY__HAMMER_JUMP;
    p->unk148.arr_s16[0] = 0x10;
    p->unk5B = 0xA;
    sub_8017EF4(p);
    SetPlayerCallback(p, Player_Amy_MidAirHammerJumpUpdate);
    Player_Amy_MidAirHammerJumpUpdate(p);
}

void Player_Amy_HammerSwirlInit(Player *p)
{
    PlayerSpriteInfo *temp_r2;

    Player_800D880(p);
    p->moveState |= MOVESTATE_8000 | MOVESTATE_IN_AIR;
    temp_r2 = p->spriteInfoBody;
    SPRITE_FLAG_CLEAR(&p->spriteInfoBody->s, ANIM_OVER);
    sub_8012FA0(p);
    p->qSpeedAirX = 0;
    p->qSpeedAirY = 0x100;
    p->unk148.arr_s16[0] = 0xA;
    p->moveState |= MOVESTATE_8000;
    p->charFlags.stateId = PAS__AMY__TRICK_DOWN;
    sub_8018034(p);
    SetPlayerCallback(p, Player_Amy_HammerSwirlUpdate);
    Player_Amy_HammerSwirlUpdate(p);
}

void Player_Amy_UnusedDoubleJump(Player *p)
{
    Player_800D880(p);
    sub_8012FA0(p);
    p->qSpeedAirY = 0;
    p->qSpeedAirX = 0;
    p->unk26 = 0;
    p->charFlags.stateId = PAS__AMY__UNUSED_JUMP;
    p->charFlags.SA2_LABEL(unk61) = 1;
    Player_BoostModeDisengage(p);
    p->unk148.arr_s16[0] = 0x14;
    p->moveState |= MOVESTATE_IN_AIR;
    SetPlayerCallback(p, sub_801E3D8);
    sub_801E3D8(p);
}

void Player_Amy_HammerJumpInit(Player *p)
{
    Player_800D880(p);
    p->moveState |= MOVESTATE_IN_AIR;
    sub_8012FA0(p);
    p->qSpeedAirY = 0;
    p->charFlags.stateId = PAS__AMY__FRONT_FLIP;
    p->charFlags.SA2_LABEL(unk61) = 1;
    Player_BoostModeDisengage(p);
    p->unk148.arr_s16[0] = 4;
    sub_8017F98(p);
    SetPlayerCallback(p, Player_Amy_HammerJumpUpdate);
    Player_Amy_HammerJumpUpdate(p);
}

void Player_Amy_InitFloatingFall(Player *p)
{
    Player_800D880(p);
    sub_8012FA0(p);
    p->qSpeedAirY = 0;
    p->charFlags.stateId = PAS__AMY__FLOATING_FALL;
    p->charFlags.SA2_LABEL(unk61) = 1;
    Player_BoostModeDisengage(p);
    p->moveState |= MOVESTATE_40000 | MOVESTATE_IN_AIR;
    SetPlayerCallback(p, Player_Amy_FloatingFall);
    Player_Amy_FloatingFall(p);
}

void sub_801E92C(Player *arg0)
{
    if (arg0->keyInput2 & gStageData.buttonConfig.attack) {
        SetPlayerCallback(arg0, sub_801E0AC);
        return;
    }

    if (!sub_8015064(arg0)) {
        sub_8016E50(arg0);
        sub_8016D30(arg0);
        sub_8016EB0(arg0);
        Player_80149E4(arg0);
        sub_8017004(arg0);
    }
}

void sub_801E980(Player *p)
{
    u8 temp_r0;
    u8 temp_r0_2;
    u8 *temp_r1;

    if (p->unk5B != 0) {
        if (--p->unk5B == 0) {
            Player_PlaySong(p, SE_534);
        }
    }
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8014E70(p);
        if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void Player_Amy_HammerSwirlUpdate(Player *p)
{
    union _anonymous *temp_r0;

    p->unk148.arr_s16[0]--;
    if (!sub_8015064(p)) {
        sub_8014E70(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if ((p->charFlags.animPattern == 0) && (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER))) {
            p->charFlags.animPattern = 1;
            SetPlayerCallback(p, sub_801E250);
        }
    }
}

void sub_801EA44(Player *arg0)
{
    if ((s32)arg0->qSpeedAirY > 0) {
        arg0->charFlags.animPattern = 2;
        arg0->moveState &= 0xFFFF7FFF;
        SetPlayerCallback(arg0, Player_800DAF4);
        return;
    }
    if (!sub_8015064(arg0)) {
        sub_8016E50(arg0);
        sub_8016D30(arg0);
        Player_80149E4(arg0);
        sub_8017004(arg0);
    }
}

void sub_801EA9C(Player *arg0)
{
    if ((sub_8014BC4(arg0) << 0x10) == 0) {
        if ((arg0->charFlags.animPattern == 0) && ((s32)arg0->qSpeedAirY >= 0)) {
            arg0->charFlags.animPattern = 1;
        }
        sub_8014940(arg0);
        if (!sub_8015064(arg0)) {
            sub_8016E50(arg0);
            sub_8016D30(arg0);
            sub_8016EB0(arg0);
            Player_80149E4(arg0);
            sub_8017004(arg0);
        }
    }
}

void sub_801EAF4(Player *arg0)
{
    arg0->unk148.arr_s16[0] -= 1;
    if (!sub_8015064(arg0)) {
        sub_8016D30(arg0);
        sub_8016EB0(arg0);
        Player_80149E4(arg0);
        sub_8017004(arg0);
        if ((s32)arg0->unk148.arr_s16[0] <= 0) {
            SetPlayerCallback(arg0, sub_801EB44);
        }
    }
}

void sub_801EB44(Player *p)
{
    sub_8014940(p);
    if (!sub_8015064(p)) {
        sub_8016E50(p);
        sub_8016D30(p);
        sub_8016EB0(p);
        Player_80149E4(p);
        sub_8017004(p);
        if (!(p->moveState & MOVESTATE_IN_AIR)) {
            SetPlayerCallback(p, Player_8005380);
        }
    }
}

void sub_801EB94(Player *p)
{
    if (SPRITE_FLAG_GET(&p->spriteInfoBody->s, ANIM_OVER)) {
        SetPlayerCallback(p, Player_8005380);
    }

    sub_8014E70(p);
}

void sub_801EBC0(s16 arg0, Player *p)
{
    Cheese *stage;
    s8 temp_r0_3;
    Cheese *temp_r5;

    if ((gStageData.taskCheese != NULL) && (p != NULL)) {
        temp_r5 = TASK_DATA(gStageData.taskCheese);
        switch (arg0) {
            case 6:
                temp_r5->player = p;
                temp_r5->unk54 = 0;
                sub_8020544(p);
                break;

            case 7:
                temp_r5->player = p;
                temp_r5->unk54 = 0;
                sub_8020558(p);
                break;

            default:
                if (temp_r5->player != p) {
                    sub_801ECAC(p);
                    return;
                }

                if ((temp_r5->unk18 != arg0) && (temp_r5->unk18 != 0xF)) {
                    switch (arg0) {
                        case 0:
                        case 1:
                        case 12:
                            sub_8020444(p);
                            break;
                        case 9:
                        case 10:
                        case 13:
                            sub_8020488(p);
                            break;
                        case 4:
                            sub_802051C(p);
                            break;
                        case 5:
                            sub_8020530(p);
                            break;
                    }
                    temp_r5->player = p;
                    temp_r5->unk18 = arg0;
                    temp_r0_3 = p->moveState & MOVESTATE_FACING_LEFT;
                    if (temp_r0_3 != 0) {
                        temp_r5->unk1C = 1;
                    } else {
                        temp_r5->unk1C = temp_r0_3;
                    }
                    temp_r5->unk1D = (u8)p->unk26;
                }
                break;
        }
    }
}

void sub_801ECAC(Player *p)
{
    Player *refPlayer;
    Task *t;
    s32 var_r1;
    s32 var_r1_2;
    u8 i;
    Cheese *temp_r3;

    t = gStageData.taskCheese;
    temp_r3 = TASK_DATA(t);
    refPlayer = temp_r3->player;
    if ((refPlayer != p) && (p != NULL)) {
        if (p->charFlags.character == 1) {
            if (temp_r3->unk54 != NULL) {
                refPlayer->unk54 = 0;
            }
            temp_r3->unk54 = NULL;
            temp_r3->player = p;
        } else {
            temp_r3->unk54 = refPlayer;
            temp_r3->player = p;
        }

        if ((temp_r3->unk54 != NULL) && (temp_r3->unk54->charFlags.someIndex == 5)) {
            Player *temp_r0_2 = temp_r3->player;
            if (temp_r0_2->moveState & 1) {
                temp_r3->qWorldX = (temp_r3->player->qWorldX + Q(24));
            } else {
                temp_r3->qWorldX = (temp_r3->player->qWorldX - Q(24));
            }

            if (temp_r3->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                temp_r3->qWorldY = temp_r3->player->qWorldY + Q(24);
            } else {
                temp_r3->qWorldY = temp_r3->player->qWorldY - Q(24);
            }
        }
        temp_r3->unk18 = 0xF;
        if (p->moveState & MOVESTATE_FACING_LEFT) {
            temp_r3->unk1C = 1;
        } else {
            temp_r3->unk1C = 0;
        }
        temp_r3->unk1D = p->unk26;
        if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE)) {
            for (i = 0; i < 4; i++) {
                if (&gPlayers[i] == p) {
                    break;
                }
            }
            if (i == gStageData.playerIndex) {
                sub_80276A8(i);
            }
        }

        t->main = Task_801F064;
    }
}

void Task_CheeseInit(void)
{
    Cheese *cheese;
    Sprite2 *s;

    cheese = TASK_DATA(gCurTask);
    cheese->qWorldX2 = (s32)(cheese->qWorldX + Q(24));
    cheese->qWorldY2 = (s32)(cheese->qWorldY - Q(24));
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->unk14 = 0x100;
    cheese->moveState = 0;
    cheese->unk1A = 0x3C;
    cheese->unk1B = 0;
    cheese->unk19 = 0;
    s = &cheese->s;
    if (GAME_MODE_IS_SINGLE_PLAYER_OR_COOP(CURRENT_GAME_MODE)) {
        s->tiles = VRAM_RESERVED_CHEESE;
    } else if (CURRENT_GAME_MODE == GAME_MODE_MP_MULTI_PACK) {
        s->tiles = VRAM_RESERVED_CHEESE_GAME_MODE_6;
    }
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = gCheeseTileInfo[0][0];
    s->x = I(cheese->player->qWorldX);
    s->y = I(cheese->player->qWorldY);
    s->oamFlags = SPRITE_OAM_ORDER(21);
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->variant = gCheeseTileInfo[0][1];
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_802056C;
}

void Task_801EE74(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;
    cheese->qWorldX2 = cheese->qWorldX;
    cheese->qWorldY2 = cheese->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->moveState = (u16)(0xFFF9 & cheese->moveState);
    cheese->unk18 = 0;
    cheese->unk19 = 0;
    cheese->unk1A = 0;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[0][0];
    s->variant = gCheeseTileInfo[0][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = sub_801EEE8;
    sub_801EEE8();
}

void sub_801EEE8(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = (s32)(cheese->player->qWorldX + Q(24));
    } else {
        cheese->qWorldX2 = (s32)(cheese->player->qWorldX - Q(24));
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = (s32)(cheese->player->qWorldY + Q(24));
    } else {
        cheese->qWorldY2 = (s32)(cheese->player->qWorldY - Q(24));
    }

    if (cheese->player->qWorldX < (s32)cheese->qWorldX) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(1);
    sub_8020284();
}

void sub_801EF6C(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;

    cheese->qWorldX2 = cheese->qWorldX;
    cheese->qWorldY2 = cheese->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->moveState = (u16)((0xFFFB & cheese->moveState) | 2);
    cheese->unk18 = 1;
    cheese->unk19 = 4;
    cheese->unk1A = 0;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[4][0];
    s->variant = gCheeseTileInfo[4][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = sub_801EFE8;
    sub_801EFE8();
}

void sub_801EFE8(void)
{
    u32 theta;
    s32 v, v2;
    Player *player;
    Cheese *cheese;
    s32 qX;

    cheese = TASK_DATA(gCurTask);
    cheese->unk1B = (cheese->unk1B + 1) % 64u;
    theta = cheese->unk1B;
    player = cheese->player;

    cheese->qWorldX2 = (player->qWorldX + ((v = COS(theta *= 16)) >> 1));
    cheese->qWorldY2 = (player->qWorldY + ((v2 = SIN(theta)) >> 1));

    if (player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }
    sub_8020130(4);
    sub_8020284();
}

void Task_801F064(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;

    cheese->qWorldX2 = cheese->qWorldX;
    cheese->qWorldY2 = cheese->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->moveState = (u16)((0xFFFD & cheese->moveState) | 4);
    cheese->unk18 = 15;
    cheese->unk19 = 12;
    cheese->unk1A = 30;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[12][0];
    s->variant = gCheeseTileInfo[12][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_80205F4;
}

void Task_801F0DC(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    s32 temp_r1_2;
    s16 temp_r6;
    Sprite2 *s;
    Player *player;
    u16 anim;
    u16 variant;

    player = cheese->player;
    temp_r6 = 15 + (player->charFlags.character * 4);
    anim = gCheeseTileInfo[temp_r6][0];
    variant = gCheeseTileInfo[temp_r6][1];
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->unk18 = 4;
    if ((player->charFlags.character) != 1) {
        cheese->unk19 = temp_r6;
    } else {
        cheese->unk19 = 6;
    }
    cheese->moveState &= ~CMS_2;
    cheese->unk1A = 0x3C;
    s = &cheese->s;
    s->frameFlags = (s32)((s->frameFlags & 0x400) | 0x1000);
    s->anim = anim;
    s->variant = variant;
    s->qAnimDelay = 0;
    s->prevAnim = 0xFFFF;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_801F184;
}

void Task_801F184(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = cheese->player->qWorldX + Q(24);
    } else {
        cheese->qWorldX2 = cheese->player->qWorldX - Q(24);
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = cheese->player->qWorldY + Q(24);
    } else {
        cheese->qWorldY2 = cheese->player->qWorldY - Q(24);
    }

    sub_8020130(1);
    sub_8020284();
    if (--cheese->unk1A == 0) {
        if (cheese->player->charFlags.character != CREAM) {
            gCurTask->main = Task_801FC2C;
        } else if (cheese->player->moveState & MOVESTATE_DEAD) {
            cheese->unk1A = 60;
        } else if (!(cheese->player->actions & PDA_8) && (cheese->player->actions & PDA_10)) {
            gCurTask->main = sub_801EF6C;
        } else {
            gCurTask->main = Task_801EE74;
        }
    }
}

void sub_801F258()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;
    u32 frameFlags;

    frameFlags = 0;
    cheese->qWorldX2 = cheese->player->qWorldX;
    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = cheese->player->qWorldY + Q(16);
    } else {
        cheese->qWorldY2 = cheese->player->qWorldY - Q(16);
    }
    cheese->unk1A = 0x18;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->unk18 = 5;
    cheese->unk19 = 7;
    cheese->moveState &= ~(CMS_2 | CMS_4);
    s = &cheese->s;
    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        frameFlags = 0x400;
    }
    s->frameFlags = frameFlags;
    s->anim = gCheeseTileInfo[0][0];
    s->variant = (u8)gCheeseTileInfo[0][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_801F2FC;
}

void Task_801F2FC()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;

    cheese->qWorldX2 = player->qWorldX;
    if (player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = player->qWorldY + Q(12);
    } else {
        cheese->qWorldY2 = player->qWorldY - Q(12);
    }
    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    if (cheese->unk1A != 0) {
        cheese->unk1A--;
        sub_8020130(4);
    } else {
        sub_8020130(6);
    }

    sub_8020284();

    if ((ABS(cheese->qWorldX2 - cheese->qWorldX) < (Q(4) - 1)) && (ABS(cheese->qWorldY2 - cheese->qWorldY) < (Q(5) - 1))) {
        cheese->s.anim = gCheeseTileInfo[7][0];
        cheese->s.variant = gCheeseTileInfo[7][1];
        gCurTask->main = Task_801F418;
    }

    if (cheese->player->charFlags.stateId != PAS__CREAM__FLY_EXHAUSTED) {
        if (!(cheese->player->actions & PDA_8) && (cheese->player->actions & PDA_10)) {
            gCurTask->main = sub_801EF6C;
        } else {
            gCurTask->main = Task_801EE74;
        }
    }
}

void Task_801F418(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;

    cheese->qWorldX = player->qWorldX;

    if (player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY = player->qWorldY + Q(12);
    } else {
        cheese->qWorldY = player->qWorldY - Q(12);
    }

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020284();
    if (cheese->player->charFlags.stateId != PAS__CREAM__FLY_EXHAUSTED) {
        if (!(cheese->player->actions & PDA_8) && (cheese->player->actions & PDA_10)) {
            gCurTask->main = sub_801EF6C;
        } else {
            gCurTask->main = Task_801EE74;
        }
    }
}

void Task_801F4B4(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;
    Sprite2 *s;

    cheese->qWorldX2 = player->qWorldX;
    cheese->qWorldY2 = player->qWorldY;
    cheese->qWorldX = player->qWorldX;
    cheese->qWorldY = player->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->unk18 = 4;
    cheese->unk19 = 9;
    cheese->moveState &= ~(CMS_2 | CMS_4);

    s = &cheese->s;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = gCheeseTileInfo[9][0];
    s->variant = gCheeseTileInfo[9][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_8020660;
}

void Task_801F534()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;
    Sprite2 *s;

    cheese->qWorldX2 = player->qWorldX;
    cheese->qWorldY2 = player->qWorldY;
    cheese->qWorldX = player->qWorldX;
    cheese->qWorldY = player->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->unk18 = 4;
    cheese->unk19 = 0xA;
    cheese->moveState &= ~(CMS_2 | CMS_4);

    s = &cheese->s;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    s->anim = gCheeseTileInfo[10][0];
    s->variant = gCheeseTileInfo[10][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_80206B0;
}

void Task_801F5B4()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;
    Sprite2 *s;

    cheese->qWorldX2 = (s32)player->unkB0;
    cheese->qWorldY2 = (s32)player->unkB4;
    cheese->moveState |= CMS_2;
    cheese->unk18 = 9;
    cheese->unk19 = 2;
    cheese->unk1A = 0x1E;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[2][0];
    s->variant = gCheeseTileInfo[2][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    Player_PlaySong(cheese->player, SE_CREAM__CHEESE_ATTACK);
    gCurTask->main = Task_801F630;
}

void Task_801F630()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;

    if (player->unkBC != -1U) {
        cheese->qWorldX2 = player->unkB0;
        cheese->qWorldY2 = player->unkB4;
    }
    if (cheese->qWorldX2 < cheese->qWorldX) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(2);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        cheese->moveState &= ~CMS_2;
        if (!(cheese->player->actions & PDA_8) && (cheese->player->actions & PDA_10)) {
            gCurTask->main = sub_801EF6C;
        } else {
            gCurTask->main = Task_801EE74;
        }
    }
}

void Task_801F6D8()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;

    cheese->moveState &= ~CMS_2;
    cheese->unk18 = 0xB;
    cheese->unk19 = 3;
    cheese->unk1A = 0x1E;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[3][0];
    s->variant = gCheeseTileInfo[3][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_801F740;
}

void Task_801F740()
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = cheese->player->qWorldX + Q(24);
    } else {
        cheese->qWorldX2 = cheese->player->qWorldX - Q(24);
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = cheese->player->qWorldY + Q(24);
    } else {
        cheese->qWorldY2 = cheese->player->qWorldY - Q(24);
    }

    if (cheese->player->qWorldX < cheese->qWorldX) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(1);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        gCurTask->main = Task_801EE74;
    }
}

void Task_801F7E0(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;

    cheese->moveState &= ~CMS_2;
    cheese->unk18 = 0xB;
    cheese->unk19 = 3;
    cheese->unk1A = 0x1E;

    s = &cheese->s;
    s->anim = gCheeseTileInfo[3][0];
    s->variant = gCheeseTileInfo[3][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_801F848;
}

void Task_801F848(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player;
    s32 v, v2;
    u32 theta;
    s32 qX;

    //    cheese->unk1B = (cheese->unk1B + 1) % 64u;
    theta = cheese->unk1B;
    player = cheese->player;

    cheese->qWorldX2 = (player->qWorldX + ((v = COS(theta *= 16)) >> 1));
    cheese->qWorldY2 = (player->qWorldY + ((v2 = SIN(theta)) >> 1));

    if (player->moveState & 1) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }
    sub_8020130(1);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        gCurTask->main = sub_801EF6C;
    }
}

void Task_801F8D8(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;
    Sprite2 *temp_r1;
    s32 var_r1;

    if (player->moveState & 1) {
        cheese->qWorldX2 = player->qWorldX - Q(24);
    } else {
        cheese->qWorldX2 = player->qWorldX + Q(24);
    }

    cheese->qWorldY2 = cheese->player->qWorldY;
    cheese->moveState |= MOVESTATE_2;
    cheese->unk18 = 9;
    cheese->unk19 = 8;
    cheese->unk1A = 0xA;

    temp_r1 = &cheese->s;
    temp_r1->anim = gCheeseTileInfo[8][0];
    temp_r1->variant = (u8)gCheeseTileInfo[8][1];
    temp_r1->qAnimDelay = 0;
    temp_r1->prevAnim = -1;
    temp_r1->prevVariant = -1;
    temp_r1->hitboxes[0].index = -1;
    temp_r1->hitboxes[1].index = -1;
    Player_PlaySong(cheese->player, SE_CREAM__CHEESE_ATTACK);
    gCurTask->main = Task_801F970;
}

void Task_801F970()
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(2);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        cheese->unk1A = 0xF;
        gCurTask->main = Task_801F9D4;
    }
}

void Task_801F9D4(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    s32 var_r0_2;
    u16 var_r0;

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(0);
    cheese->unk1A -= 1;
    if (cheese->unk1C != 0) {
        cheese->qWorldX = cheese->player->qWorldX - ((0xF - cheese->unk1A) * 0x600);
    } else {
        cheese->qWorldX = cheese->player->qWorldX + ((0xF - cheese->unk1A) * 0x600);
    }

    sub_8020284();
    if (cheese->unk1A == 0) {
        gCurTask->main = Task_801EE74;
    }
}

void Task_801FA64(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = cheese->player->qWorldX - Q(24);
    } else {
        cheese->qWorldX2 = cheese->player->qWorldX + Q(24);
    }

    cheese->qWorldY2 = cheese->player->qWorldY;
    cheese->moveState |= MOVESTATE_2;
    cheese->unk18 = 9;
    cheese->unk19 = 8;
    cheese->unk1A = 0xA;
    s = &cheese->s;
    s->anim = gCheeseTileInfo[8][0];
    s->variant = (u8)gCheeseTileInfo[8][1];
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    Player_PlaySong(cheese->player, SE_CREAM__CHEESE_ATTACK);
    gCurTask->main = Task_801FAFC;
}

void Task_801FAFC()
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(2);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        cheese->qWorldX2 = (((COS(cheese->unk1D * 4)) * 2) / 5) >> 2;
        cheese->qWorldY2 = (((SIN(cheese->unk1D * 4)) * 2) / 5) >> 2;
        if (cheese->unk1C != 0) {
            cheese->qWorldX2 = -cheese->qWorldX2;
            cheese->qWorldY2 = -cheese->qWorldY2;
        }
        cheese->unk1A = 0xF;
        gCurTask->main = Task_801FBA8;
    }
}

void Task_801FBA8(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(0);
    cheese->unk1A -= 1;
    cheese->qWorldX = cheese->player->qWorldX + (cheese->qWorldX2 * (15 - cheese->unk1A));
    cheese->qWorldY = cheese->player->qWorldY + (cheese->qWorldY2 * (15 - cheese->unk1A));
    sub_8020284();
    if (cheese->unk1A == 0) {
        gCurTask->main = Task_801EE74;
    }
}

void Task_801FC2C(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Sprite2 *s;
    u16 charIndex;
    u16 anim;
    u16 variant;

    charIndex = (cheese->player->charFlags.character * 4 + 0xD);
    anim = gCheeseTileInfo[charIndex][0];
    variant = gCheeseTileInfo[charIndex][1];

    cheese->qWorldX2 = cheese->qWorldX;
    cheese->qWorldY2 = cheese->qWorldY;
    cheese->unk10 = 0;
    cheese->unk12 = 0;
    cheese->moveState = (0xFFFD & cheese->moveState) | 4;
    cheese->unk18 = 0;
    cheese->unk19 = (u8)charIndex;
    cheese->unk1A = 0;

    s = &cheese->s;
    s->anim = anim;
    s->variant = variant;
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_801FCD8;
}

void Task_801FCD8()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    s16 *temp_r1;
    s16 *temp_r1_2;
    s16 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    u16 var_r0_3;

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = cheese->player->qWorldX + Q(24);
    } else {
        cheese->qWorldX2 = cheese->player->qWorldX - Q(24);
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = cheese->player->qWorldY + Q(24);
    } else {
        cheese->qWorldY2 = cheese->player->qWorldY - Q(24);
    }

    if (cheese->player->qWorldX < cheese->qWorldX) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(1);
    sub_8020284();

    if (cheese->player->unk54 != 0) {
        cheese->player->unk54--;
    }

    if (cheese->unk54->unk54 != 0) {
        cheese->unk54->unk54--;
    }

    if (cheese->player->unk54 == 0) {
        cheese->unk54->unk54 = 0;
        cheese->moveState &= 0xFFFB;
        sub_801ECAC(cheese->unk54);
    }
}

void Task_801FDAC()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    AnimId anim;
    u16 variant;
    Sprite2 *s;
    s16 charIndex;

    if (cheese->player->unkBC == -1U) {
        charIndex = (cheese->player->charFlags.character * 4 + 16);
        anim = gCheeseTileInfo[charIndex][0];
        variant = gCheeseTileInfo[charIndex][1];
        cheese->moveState &= ~CMS_2;
        cheese->unk18 = 0xB;
        cheese->unk19 = (u8)charIndex;
        cheese->unk1A = 0x1E;
        s = &cheese->s;
        s->anim = anim;
        s->variant = variant;
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->prevVariant = -1;
        s->hitboxes[0].index = -1;
        s->hitboxes[1].index = -1;
        gCurTask->main = Task_8020038;
    } else {
        charIndex = (cheese->player->charFlags.character * 4 + 14);
        anim = gCheeseTileInfo[charIndex][0];
        variant = gCheeseTileInfo[charIndex][1];
        cheese->qWorldX2 = cheese->player->unkB0;
        cheese->qWorldY2 = cheese->player->unkB4;
        cheese->moveState |= MOVESTATE_2;
        cheese->unk18 = 9;
        cheese->unk19 = (u8)charIndex;
        cheese->unk1A = 0x1E;
        s = &cheese->s;
        s->anim = anim;
        s->variant = variant;
        s->qAnimDelay = 0;
        s->prevAnim = -1;
        s->prevVariant = -1;
        s->hitboxes[0].index = -1;
        s->hitboxes[1].index = -1;
        Player_PlaySong(cheese->player, SE_CREAM__CHEESE_ATTACK);
        gCurTask->main = Task_801FED0;
    }
}

void Task_801FED0()
{
    Cheese *cheese = TASK_DATA(gCurTask);

    if (cheese->player->unkBC != -1U) {
        cheese->qWorldX2 = cheese->player->unkB0;
        cheese->qWorldY2 = cheese->player->unkB4;
    }
    if (cheese->qWorldX2 < cheese->qWorldX) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    sub_8020130(2);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        cheese->moveState &= ~CMS_2;
        gCurTask->main = (void (*)())Task_801FC2C;
        return;
    }

    if (cheese->player->unk54 != 0) {
        cheese->player->unk54--;
    }

    if (cheese->unk54->unk54 != 0) {
        cheese->unk54->unk54--;
    }

    if (cheese->player->unk54 == 0) {
        cheese->unk54->unk54 = 0;
        cheese->moveState &= 0xFFF9;
        sub_801ECAC(cheese->unk54);
    }
}

void Task_801FFA8(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    AnimId anim;
    u16 variant;
    Sprite2 *s;
    s16 charIndex;

    charIndex = (cheese->player->charFlags.character * 4 + 16);
    anim = gCheeseTileInfo[charIndex][0];
    variant = gCheeseTileInfo[charIndex][1];
    cheese->moveState &= ~2;
    cheese->unk18 = 11;
    cheese->unk19 = (u8)charIndex;
    cheese->unk1A = 0x1E;
    s = &cheese->s;
    s->anim = anim;
    s->variant = variant;
    s->qAnimDelay = 0;
    s->prevAnim = -1;
    s->prevVariant = -1;
    s->hitboxes[0].index = -1;
    s->hitboxes[1].index = -1;
    gCurTask->main = Task_8020038;
    Task_8020038();
}

void Task_8020038(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);

    sub_8020130(1);
    sub_8020284();

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = cheese->player->qWorldX + Q(24);
    } else {
        cheese->qWorldX2 = cheese->player->qWorldX - Q(24);
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        cheese->qWorldY2 = cheese->player->qWorldY + Q(24);
    } else {
        cheese->qWorldY2 = cheese->player->qWorldY - Q(24);
    }

    if (cheese->player->qWorldX < cheese->qWorldX) {
        cheese->moveState = 1 | cheese->moveState;
    } else {
        cheese->moveState = 0xFFFE & cheese->moveState;
    }

    if (--cheese->unk1A == 0) {
        gCurTask->main = Task_801FC2C;
        return;
    }

    if (cheese->player->unk54 != 0) {
        cheese->player->unk54--;
    }

    if (cheese->unk54->unk54 != 0) {
        cheese->unk54->unk54--;
    }

    if (cheese->player->unk54 == 0) {
        cheese->unk54->unk54 = 0;
        cheese->moveState &= 0xFFFB;
        sub_801ECAC(cheese->unk54);
    }
}

// TODO: Fake-match!
void sub_8020130(s16 param0)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    s32 var_r1_2;
    s16 rotation;
    s32 qWorldX2;
    s32 qWorldY2;
    s16 temp_r3;
    s16 temp_r1_2;

    s32 dx;
    s32 dy;
#ifndef NON_MATCHING
    register s32 v0 asm("r0");
#else
    s32 v0;
#endif

    qWorldX2 = cheese->qWorldX2;
    qWorldY2 = cheese->qWorldY2;
    rotation = 0;
    if ((gStageData.unk85) && (gStageData.act != ACT_BONUS_CAPSULE) && (gStageData.act != ACT_BONUS_ENEMIES) && (gStageData.unk4 != 9)) {
        return;
    }

    dx = I(qWorldX2 - cheese->qWorldX);
    dy = I(qWorldY2 - cheese->qWorldY);
    if ((dx != 0) || (dy != 0)) {
        rotation = (u16)SA2_LABEL(sub_8004418)(dy, dx);
    }

    if (ABS(dx) > ABS(dy)) {
        v0 = dx;
    } else {
        v0 = dy;
    }
    var_r1_2 = (ABS(v0) << 5) * param0;

    if (var_r1_2 > 0x7FFF) {
        var_r1_2 = 0x7FFF;
    } else {
        v0 = param0 << 7;
        var_r1_2 = MAX(v0, var_r1_2);
    }
    cheese->unk14 = var_r1_2;

    temp_r3 = Q_MUL(COS_24_8(rotation), cheese->unk14);
    cheese->qWorldX += temp_r3;
    temp_r1_2 = Q_MUL(SIN_24_8(rotation), cheese->unk14);
    cheese->qWorldY += (s32)temp_r1_2;
    if (temp_r3 < 0) {
        if (qWorldX2 > cheese->qWorldX) {
            cheese->qWorldX = qWorldX2;
        }
    } else {
        if (qWorldX2 < cheese->qWorldX) {
            cheese->qWorldX = qWorldX2;
        }
    }
    if (temp_r1_2 < 0) {
        if (qWorldY2 > (s32)cheese->qWorldY) {
            cheese->qWorldY = qWorldY2;
        }
    } else if (qWorldY2 < (s32)cheese->qWorldY) {
        cheese->qWorldY = qWorldY2;
    }

    if (cheese->player->moveState & 0x100) {
        if (cheese->unk54 != NULL) {
            sub_801EBC0(0, cheese->unk54);
            return;
        }
        sub_801EBC0(4, cheese->player);
    }
}

void sub_8020284()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;
    Sprite2 *s = &cheese->s;
    s16 screenX, screenY;

    if (player->charFlags.someIndex == 0x5) {
        return;
    }

    screenX = I(cheese->qWorldX) - gCamera.x;
    screenY = I(cheese->qWorldY) - gCamera.y;

    s->x = screenX + cheese->unk10;
    s->y = screenY + cheese->unk12;
    s->oamFlags = player->spriteInfoBody->s.oamFlags + SPRITE_OAM_ORDER(1);

    s->frameFlags &= ~0x3000;
    s->frameFlags |= (player->spriteInfoBody->s.frameFlags & 0x3000);

    if (cheese->unk19 > 0xCU) {
        s->palId = player->spriteInfoBody->s.palId;
        s->frameFlags |= MOVESTATE_40000;
    } else {
        s->palId = 0;
        s->frameFlags &= ~MOVESTATE_40000;
    }

    if (cheese->moveState & 1) {
        SPRITE_FLAG_CLEAR(s, X_FLIP);
    } else {
        SPRITE_FLAG_SET(s, X_FLIP);
    }

    if (cheese->player->moveState & MOVESTATE_GRAVITY_SWITCHED) {
        SPRITE_FLAG_SET(s, Y_FLIP);
    } else {
        SPRITE_FLAG_CLEAR(s, Y_FLIP);
    }

    UpdateSpriteAnimation((Sprite *)s);

    if ((cheese->player->callback == sub_800EAEC) || (cheese->player->callback == Player_800EAAC)
        || ((gPlayers[cheese->player->charFlags.partnerIndex].callback == sub_800EAEC))
        || (gPlayers[cheese->player->charFlags.partnerIndex].callback == Player_800EAAC)) {
        cheese->moveState |= 8;
    }
    if (!(cheese->moveState & CMS_INVISIBLE)) {
        DisplaySprite((Sprite *)s);
    }
}

void CreateCheeseIfPlayerIsCream(Player *p)
{
    Cheese *cheese;

    if ((gStageData.taskCheese == NULL) && (p->charFlags.character == CREAM)) {
        gStageData.taskCheese = TaskCreate(Task_CheeseInit, sizeof(Cheese), 0x3010U, 0U, TaskDestructor_Cheese);
        cheese = TASK_DATA(gStageData.taskCheese);
        cheese->qWorldX = p->qWorldX;
        cheese->qWorldY = p->qWorldY;
        cheese->player = p;
        cheese->unk54 = NULL;
    }
}

void TaskDestructor_Cheese(Task *t) { gStageData.taskCheese = NULL; }

void sub_8020444(Player *p)
{
    struct Task *t = gStageData.taskCheese;

    if (p->charFlags.character == CREAM) {
        if ((p->actions & (PDA_8 | PDA_10)) != 0x10) {
            t->main = Task_801EE74;
        } else {
            t->main = sub_801EF6C;
        }
    } else {
        t->main = Task_801FC2C;
    }
}

void sub_8020488(Player *p)
{
    struct Task *t = gStageData.taskCheese;

    if (p->charFlags.character == CREAM) {
        if ((p->actions & (PDA_8 | PDA_10)) != PDA_8) {
            if (p->unkBC == -1U) {
                if ((p->actions & (PDA_8 | PDA_10)) != PDA_10) {
                    t->main = Task_801F6D8;
                } else {
                    t->main = Task_801F7E0;
                }
            } else {
                t->main = Task_801F5B4;
            }
        } else if (p->moveState & CMS_4) {
            t->main = Task_801F8D8;
        } else {
            t->main = Task_801FA64;
        }
    } else if (p->unkBC == -1U) {
        t->main = Task_801FFA8;
    } else {
        t->main = Task_801FDAC;
    }
}

void sub_802051C(Player *p) { gStageData.taskCheese->main = Task_801F0DC; }

void sub_8020530(Player *p) { gStageData.taskCheese->main = sub_801F258; }

void sub_8020544(Player *p) { gStageData.taskCheese->main = Task_801F4B4; }

void sub_8020558(Player *p) { gStageData.taskCheese->main = Task_801F534; }

void Task_802056C(void)
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player = cheese->player;

    if (player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->qWorldX2 = player->qWorldX + Q(24);
    } else {
        cheese->qWorldX2 = player->qWorldX - Q(24);
    }
    cheese->qWorldY2 = cheese->player->qWorldY - Q(24);
    sub_8020130(1);
    sub_8020284();

    if (--cheese->unk1A == 0) {
        if ((cheese->player->actions & (PDA_8 | PDA_10)) == PDA_10) {
            gCurTask->main = sub_801EF6C;
        } else {
            gCurTask->main = Task_801EE74;
        }
    }
}

void Task_80205F4()
{
    Cheese *cheese = TASK_DATA(gCurTask);

    sub_8020130(0);

    if (--cheese->unk1A == 0) {
        Player *player = cheese->player;
        struct Task *taskCheese = gStageData.taskCheese;

        if (player->charFlags.character == CREAM) {
            if ((player->actions & (PDA_8 | PDA_10)) != PDA_10) {
                taskCheese->main = Task_801EE74;
            } else {
                taskCheese->main = sub_801EF6C;
            }
        } else {
            taskCheese->main = Task_801FC2C;
        }
    }

    sub_8020284();
}

void Task_8020660()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player;

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    player = cheese->player;
    cheese->qWorldX2 = player->qWorldX;
    cheese->qWorldY2 = player->qWorldY;
    cheese->qWorldX = player->qWorldX;
    cheese->qWorldY = player->qWorldY;
    sub_8020284();
}

void Task_80206B0()
{
    Cheese *cheese = TASK_DATA(gCurTask);
    Player *player;

    if (cheese->player->moveState & MOVESTATE_FACING_LEFT) {
        cheese->moveState |= CMS_FACING_LEFT;
    } else {
        cheese->moveState &= ~CMS_FACING_LEFT;
    }

    player = cheese->player;
    cheese->qWorldX2 = player->qWorldX;
    cheese->qWorldY2 = player->qWorldY;
    cheese->qWorldX = player->qWorldX;
    cheese->qWorldY = player->qWorldY;
    sub_8020284();
}

bool32 sub_8020700(Sprite *s, s32 worldX, s32 worldY, s16 hbIndex, Player *p, s16 p5)
{
    u8 sp00[4];
    PlayerSpriteInfo *temp_r3;
    Sprite2 *sprPlayer;
    s32 playerWorldX, playerWorldY;

    temp_r3 = p->spriteInfoBody;
    sprPlayer = &temp_r3->s;
    if (p->moveState & 0x100) {
        return 0U;
    }

    if (s->hitboxes[hbIndex].index == -1) {
        return 0U;
    }

    if (temp_r3->s.hitboxes[p5].index == -1) {
        return 0U;
    }

    if (p5 == 0) {
        sp00[0] = -p->spriteOffsetX;
        sp00[1] = -p->spriteOffsetY;
        sp00[2] = +p->spriteOffsetX;
        sp00[3] = +p->spriteOffsetY;
    } else {
        sp00[0] = sprPlayer->hitboxes[p5].b.left;
        sp00[1] = sprPlayer->hitboxes[p5].b.top;
        sp00[2] = sprPlayer->hitboxes[p5].b.right;
        sp00[3] = sprPlayer->hitboxes[p5].b.bottom;
    }

    playerWorldX = I(p->qWorldX);
    playerWorldY = I(p->qWorldY);

    if (p->charFlags.stateId == PAS__HANGING || p->charFlags.stateId == PAS__HANGING_TURN) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            playerWorldY -= 32;
        } else {
            playerWorldY += 32;
        }
    }

    if (HB_COLLISION(worldX, worldY, s->hitboxes[hbIndex].b, playerWorldX, playerWorldY,
                     ((Rect8) { sp00[0], sp00[1], sp00[2], sp00[3] }))) {
        return TRUE;
    }

    return FALSE;
}

u32 sub_8020874(Sprite *s, s32 worldX, s32 worldY, s16 p3, Player *p, s16 p5, u8 p6)
{
    u8 spC[4];
    Sprite2 *temp_r6 = &p->spriteInfoBody->s;

    if ((p->moveState & 0x100) || (s->hitboxes[p3].index == -1) || (p->spriteInfoBody->s.hitboxes[p5].index == -1)) {
        return 0U;
    }

    if (p5 == 0) {
        spC[0] = -p->spriteOffsetX;
        spC[1] = -p->spriteOffsetY;
        spC[2] = +p->spriteOffsetX;
        spC[3] = +p->spriteOffsetY;
    } else {
        spC[0] = temp_r6->hitboxes[p5].b.left;
        spC[1] = temp_r6->hitboxes[p5].b.top;
        spC[2] = temp_r6->hitboxes[p5].b.right;
        spC[3] = temp_r6->hitboxes[p5].b.bottom;
    }

    return sub_8020A58(s, p3, worldX, worldY, (Rect8 *)&spC, p, p6);
}

u32 sub_8020950(Sprite *s, s32 worldX, s32 worldY, Player *p, u8 param4)
{
    u8 spC[4] = { -p->spriteOffsetX, -p->spriteOffsetY, +p->spriteOffsetX, +p->spriteOffsetY };
    s8 sp10;
    s32 var_r4;
    u32 temp_r0;
    u32 temp_r1;

    var_r4 = 0;
    if ((s->hitboxes[0].index == -1) || (MOVESTATE_DEAD & p->moveState)) {
        return 0U;
    }
    if ((MOVESTATE_COLLIDING_ENT & p->moveState) && (p->sprColliding == s)) {
        var_r4 = 1;
        p->moveState &= ~MOVESTATE_COLLIDING_ENT;
        p->moveState |= MOVESTATE_IN_AIR;
    }

    if (p->charFlags.stateId == PAS__TAILS__FLY || p->charFlags.stateId == PAS__TAILS__FLY_TURN
        || p->charFlags.stateId == PAS__TAILS__FLY_EXHAUSTED || (p->charFlags.stateId == PAS__CREAM__FLY)
        || (p->charFlags.stateId == PAS__CREAM__FLY_2) || (p->charFlags.stateId == PAS__CREAM__FLY_EXHAUSTED)) {
        param4 = 1;
    }

    temp_r0 = sub_8020A58(s, 0, worldX, worldY, (Rect8 *)&spC, p, param4);
    if (temp_r0 != 0) {
        if (0x10000 & temp_r0) {
            p->moveState |= MOVESTATE_COLLIDING_ENT;
            p->moveState &= ~MOVESTATE_IN_AIR;
            p->sprColliding = s;

            if ((var_r4 == 0) && (s == NULL)) {
                p->qSpeedGround = p->qSpeedAirX;
            }
        }
    } else if (var_r4 != 0) {
        if (!(MOVESTATE_COLLIDING_ENT & p->moveState)) {
            p->moveState &= ~MOVESTATE_40;
            p->moveState |= MOVESTATE_IN_AIR;
            p->sprColliding = NULL;
        }
    }
    return temp_r0;
}

u32 sub_8020A58(Sprite *s, s16 hbIndex, s32 worldX, s32 worldY, Rect8 *playerBox, Player *p, u8 param6)
{
    s32 var_r1;
    s32 var_r5;
    s32 midX;
    s32 midY;
    s32 playerX = I(p->qWorldX);
    s32 playerY = I(p->qWorldY);
    u32 var_r6 = 0;
    if ((p->charFlags.stateId == PAS__HANGING) || (p->charFlags.stateId == PAS__HANGING_TURN)) {
        if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
            playerY -= 32;
        } else {
            playerY += 32;
        }
    }
    if (HB_COLLISION(worldX, worldY, s->hitboxes[hbIndex].b, playerX, playerY, (*playerBox))) {
        midX = worldX + ((s->hitboxes[hbIndex].b.left + s->hitboxes[hbIndex].b.right) >> 1);
        midY = worldY + ((s->hitboxes[hbIndex].b.top + s->hitboxes[hbIndex].b.bottom) >> 1);
        if (midX <= playerX) {
            var_r5 = (worldX + s->hitboxes[hbIndex].b.right) - (playerBox->left + playerX);
            var_r6 |= 0x40000;
        } else {
            var_r5 = (worldX + s->hitboxes[hbIndex].b.left) - (playerBox->right + playerX);
            var_r6 |= 0x80000;
        }
        if (midY > playerY) {
            midY = (worldY + s->hitboxes[hbIndex].b.top) - (playerY + playerBox->bottom);
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r1 = MIN(midY - 2, 0);
                var_r6 |= 0x20000;
            } else {
                var_r1 = MIN(midY + 5, 0);
                var_r6 |= 0x10000;
            }
        } else {
            midY = (worldY + s->hitboxes[hbIndex].b.bottom) - (playerY + playerBox->top);
            if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                var_r1 = MAX(midY - 5, 0);
                var_r6 |= 0x10000;
            } else {
                var_r1 = MAX(midY + 2, 0);
                var_r6 |= 0x20000;
            }
        }
        if (ABS(var_r5) < ABS(var_r1)) {
            var_r6 &= 0xC0000;
        } else {
            var_r6 &= 0x30000;
            if (var_r6 & 0x10000) {
                if ((p->qSpeedAirY < 0) && (param6 == 0)) {
                    return 0;
                }
                if ((!(p->moveState & MOVESTATE_IN_AIR)) && ((p->unk26 + 0x20) & 0x40)) {
                    p->qSpeedGround = 0;
                }
            }
        }
        var_r6 |= ((var_r5 << 8) & 0xFF00) | (midY & 0xFF);
        if (var_r6 & 0xC0000) {
            if (!(var_r6 & 0xFF00)) {
                var_r6 &= 0xFFF300FF;
            }
        } else {
            var_r6 &= 0xFFFF00FF;
        }
        if (!(var_r6 & 0x30000)) {
            var_r6 &= 0xFFFFFF00;
        }
    }

    return var_r6;
}

bool32 sub_8020CE0(Sprite *s, s32 worldX, s32 worldY, s16 hbIndex, Player *p)
{
    PlayerSpriteInfo *psiBody = p->spriteInfoBody;
    Sprite2 *sprBody = &psiBody->s;
    s8 sp00[4] = { -p->spriteOffsetX, -p->spriteOffsetY, +p->spriteOffsetX, +p->spriteOffsetY };
    s16 playerWorldX;
    s16 playerWorldY;

    if (sub_802C080(p) == 0) {
        if ((s->hitboxes[hbIndex].index != -1) && (sprBody->hitboxes[0].index != -1)) {
            playerWorldX = I(p->qWorldX);
            playerWorldY = I(p->qWorldY);
            if (p->charFlags.stateId == PAS__HANGING || p->charFlags.stateId == PAS__HANGING_TURN) {
                if (p->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                    playerWorldY -= 32;
                } else {
                    playerWorldY += 32;
                }
            }

            if (HB_COLLISION(worldX, worldY, s->hitboxes[hbIndex].b, playerWorldX, playerWorldY,
                             ((Rect8) { sp00[0], sp00[1], sp00[2], sp00[3] }))) {
                Player_8014550(p);
                return 1U;
            }
        }
    }

    return FALSE;
}

bool32 sub_8020E3C(Sprite *s, s32 worldX, s32 worldY, s16 hbIndex, Player *p)
{
    PlayerSpriteInfo *psiBody = p->spriteInfoBody;
    Sprite2 *sprBody = &psiBody->s;
    s32 playerWorldX;
    s32 playerWorldY;

    if (!(p->moveState & MOVESTATE_DEAD)) {
        if ((s->hitboxes[hbIndex].index != -1) && (sprBody->hitboxes[1].index != -1)) {
            if (HB_COLLISION(worldX, worldY, s->hitboxes[hbIndex].b, I(p->qWorldX), I(p->qWorldY), sprBody->hitboxes[1].b)) {
                return 1U;
            }
        }
    }

    return FALSE;
}

bool32 sub_8020F30(Player *playerA, s16 hbIndexA, Player *playerB, s16 hbIndexB)
{
    u8 sp0[4];
    u8 sp4[4];
    PlayerSpriteInfo *temp_r3;
    PlayerSpriteInfo *temp_r4;
    Sprite2 *temp_r0;
    Sprite2 *sprBodyB;

    temp_r4 = playerB->spriteInfoBody;
    sprBodyB = &temp_r4->s;
    temp_r3 = playerA->spriteInfoBody;
    temp_r0 = &temp_r3->s;
    if (playerB->moveState & 0x100) {
        return FALSE;
    }
    if (temp_r0->hitboxes[hbIndexA].index == -1) {
        return FALSE;
    }

    if (temp_r4->s.hitboxes[hbIndexB].index == -1) {
        return FALSE;
    }

    if (hbIndexB == 0) {
        sp0[0] = -playerB->spriteOffsetX;
        sp0[1] = -playerB->spriteOffsetY;
        sp0[2] = +playerB->spriteOffsetX;
        sp0[3] = +playerB->spriteOffsetY;
    } else {
        sp0[0] = sprBodyB->hitboxes[hbIndexB].b.left;
        sp0[1] = sprBodyB->hitboxes[hbIndexB].b.top;
        sp0[2] = sprBodyB->hitboxes[hbIndexB].b.right;
        sp0[3] = sprBodyB->hitboxes[hbIndexB].b.bottom;
    }

    if (hbIndexA == 0) {
        sp4[0] = -playerA->spriteOffsetX;
        sp4[1] = -playerA->spriteOffsetY;
        sp4[2] = +playerA->spriteOffsetX;
        sp4[3] = +playerA->spriteOffsetY;
    } else {
        sp4[0] = temp_r0->hitboxes[hbIndexA].b.left;
        sp4[1] = temp_r0->hitboxes[hbIndexA].b.top;
        sp4[2] = temp_r0->hitboxes[hbIndexA].b.right;
        sp4[3] = temp_r0->hitboxes[hbIndexA].b.bottom;
    }

    if (HB_COLLISION(I(playerA->qWorldX), I(playerA->qWorldY), ((Rect8) { sp4[0], sp4[1], sp4[2], sp4[3] }), I(playerB->qWorldX),
                     I(playerB->qWorldY), ((Rect8) { sp0[0], sp0[1], sp0[2], sp0[3] }))) {
        return TRUE;
    }

    return FALSE;
}

s32 sub_80210BC(Player *playerA, s16 hbIndexA, Player *playerB, s16 hbIndexB)
{
    s8 rectB[4];
    s8 rectA[4];
    Sprite2 *sprBodyA;
    Sprite2 *sprBodyB;
    s32 playerAWorldX;
    s32 playerBWorldX;
    s32 playerAWorldY;
    s32 playerBWorldY;
    s32 var_r0;
    s32 dy;
    s32 dx;
    s32 result;
    s32 byteMaskFF00;

    sprBodyB = &playerB->spriteInfoBody->s;
    sprBodyA = &playerA->spriteInfoBody->s;
    result = 0;

    if (playerB->moveState & 0x100) {
        return result;
    }
    if (sprBodyA->hitboxes[hbIndexA].index == -1) {
        return result;
    }

    if (sprBodyB->hitboxes[hbIndexB].index == -1) {
        return result;
    }

    if (CURRENT_GAME_MODE != GAME_MODE_MP_SINGLE_PACK) {
        if (hbIndexB == 0) {
            rectB[0] = -playerB->spriteOffsetX;
            rectB[1] = -playerB->spriteOffsetY;
            rectB[2] = +playerB->spriteOffsetX;
            rectB[3] = +playerB->spriteOffsetY;
        } else {
            rectB[0] = sprBodyB->hitboxes[hbIndexB].b.left;
            rectB[1] = sprBodyB->hitboxes[hbIndexB].b.top;
            rectB[2] = sprBodyB->hitboxes[hbIndexB].b.right;
            rectB[3] = sprBodyB->hitboxes[hbIndexB].b.bottom;
        }

        if (hbIndexA != 0) {
            rectA[0] = sprBodyA->hitboxes[hbIndexA].b.left;
            rectA[1] = sprBodyA->hitboxes[hbIndexA].b.top;
            rectA[2] = sprBodyA->hitboxes[hbIndexA].b.right;
            rectA[3] = sprBodyA->hitboxes[hbIndexA].b.bottom;
        } else {
            rectA[0] = -playerA->spriteOffsetX;
            rectA[1] = -playerA->spriteOffsetY;
            rectA[2] = +playerA->spriteOffsetX;
            rectA[3] = +playerA->spriteOffsetY;
        }
    } else {
        rectB[0] = -playerB->spriteOffsetX;
        rectB[1] = -playerB->spriteOffsetY;
        rectB[2] = +playerB->spriteOffsetX;
        rectB[3] = +playerB->spriteOffsetY;

        rectA[0] = -playerA->spriteOffsetX;
        rectA[1] = -playerA->spriteOffsetY;
        rectA[2] = +playerA->spriteOffsetX;
        rectA[3] = +playerA->spriteOffsetY;
    }

    playerBWorldX = I(playerB->qWorldX);
    playerBWorldY = I(playerB->qWorldY);
    playerAWorldX = I(playerA->qWorldX);
    playerAWorldY = I(playerA->qWorldY);

    if (HB_COLLISION(playerAWorldX, playerAWorldY, ((Rect8) { rectA[0], rectA[1], rectA[2], rectA[3] }), playerBWorldX, playerBWorldY,
                     ((Rect8) { rectB[0], rectB[1], rectB[2], rectB[3] }))) {
        s32 middleX = playerAWorldX + ((rectA[0] + rectA[2]) >> 1);
        s32 middleY = playerAWorldY + ((rectA[1] + rectA[3]) >> 1);
        if ((middleX) <= playerBWorldX) {
            dx = (playerAWorldX + rectA[2]) - (playerBWorldX + rectB[0]);
            var_r0 = 0x40000;
        } else {
            dx = (playerAWorldX + rectA[0]) - (playerBWorldX + rectB[2]);
            var_r0 = 0x80000;
        }
        result |= var_r0;

        if (middleY > playerBWorldY) {
            dy = (rectA[1] + playerAWorldY) - (rectB[3] + playerBWorldY);
            if ((playerB->moveState & MOVESTATE_GRAVITY_SWITCHED)) {
                result = result | 0x20000;
            } else {
                result = result | 0x10000;
            }
        } else {
            dy = (rectA[3] + playerAWorldY) - (rectB[1] + playerBWorldY);
            if (playerB->moveState & MOVESTATE_GRAVITY_SWITCHED) {
                result = result | 0x10000;
            } else {
                result = result | 0x20000;
            }
        }

        if (ABS(dx) < ABS(dy)) {
            result = (result & 0xC0000) | (((dx << 8) & (byteMaskFF00 = 0xFF00)) | (dy & 0xFF));
        } else {
            result = (result & 0x30000) | (((dx << 8) & (byteMaskFF00 = 0xFF00)) | (dy & 0xFF));
        }

        if (0xC0000 & result) {
#ifndef NON_MATCHING
            register s32 var_r0 asm("r0") = result;
#else
            var_r0 = result;
#endif
            var_r0 &= byteMaskFF00;
            if (!(var_r0)) {
                result &= 0xFFF300FF;
            }
        } else {
            result &= 0xFFFF00FF;
        }
        if (0x30000 & result) {
            if (!(0xFF & result)) {
                result &= 0xFFFCFF00;
            }
        } else {
            result &= 0xFFFFFF00;
        }
    }
    return result;
}

void ResolvePlayerSpriteCollision(Sprite *s, Player *p)
{
    if (s->hitboxes[0].index != HITBOX_STATE_INACTIVE) {
        if (!(MOVESTATE_DEAD & p->moveState)) {
            if ((MOVESTATE_COLLIDING_ENT & p->moveState) && (p->sprColliding == s)) {
                p->moveState &= ~MOVESTATE_COLLIDING_ENT;
                p->moveState |= MOVESTATE_IN_AIR;
                p->sprColliding = NULL;
            }
        }
    }
}

void Call__Player_8014550(Player *p) { Player_8014550(p); }
