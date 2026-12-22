#include "global.h"
#include "core.h"
#include "sprite.h"
#include "trig.h"
#include "malloc_vram.h"
#include "lib/m4a/m4a.h"
#include "game/shared/stage/camera.h"
#include "game/shared/stage/entity.h"
#include "game/shared/stage/player.h"
#include "game/shared/stage/player_callbacks.h"
#include "game/sa3/stage/stage.h"

#include "constants/animations.h"
#include "constants/anim_sizes.h"
#include "constants/move_states.h"
#include "constants/songs.h"
#include "constants/zones.h"

typedef struct {
    /* 0x00 */ SpriteBase4 base;
    /* 0x10 */ Sprite s;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 unk3D;
    /* 0x40 */ Player *player;
} RotatingHandle;

void Task_RotatingHandleInit(void);
void sub_8032410(s16 param0);
void Task_80326D8(void);
void Task_8032A8C(void);
void sub_8032B18(Sprite *s);
void TaskDestructor_RotatingHandle(struct Task *t);

void CreateEntity_RotatingHandle(MapEntity *me, u16 regionX, u16 regionY, u8 id)
{
    struct Task *t = TaskCreate(Task_RotatingHandleInit, sizeof(RotatingHandle), 0x2100, 0, TaskDestructor_RotatingHandle);
    RotatingHandle *handle = TASK_DATA(t);
    Sprite *s = &handle->s;

    handle->base.regionX = regionX;
    handle->base.regionY = regionY;
    handle->base.me = me;
    handle->base.meX = me->x;
    handle->base.id = id;

    handle->unk38 = 0;
    handle->unk3A = 0;
    handle->unk3C = 0;
    handle->unk3D = 0;
    handle->player = NULL;
    handle->base.qSpeedAirX = 0;
    handle->base.qSpeedAirY = 0;

    // NOTE: Sprite.x|y should be screen pos, not world pos!
    s->x = TO_WORLD_POS(me->x, regionX);
    s->y = TO_WORLD_POS(me->y, regionY);

    SET_MAP_ENTITY_INITIALIZED(me);

    sub_8032B18(s);
}

void sub_8032410(s16 param0)
{
    RotatingHandle *handle = TASK_DATA(gCurTask);
    Sprite *s = &handle->s;
    MapEntity *me = handle->base.me;
    s16 worldX, worldY;

    worldX = TO_WORLD_POS(handle->base.meX, handle->base.regionX);
    worldY = TO_WORLD_POS(me->y, handle->base.regionY);

    if (!param0 && !IsWorldPtActive(worldX, worldY)) {
        SET_MAP_ENTITY_NOT_INITIALIZED(me, handle->base.meX);
        TaskDestroy(gCurTask);
        return;
    }

    s->x = worldX - gCamera.x;
    s->y = worldY - gCamera.y;
    UpdateSpriteAnimation(s);
    DisplaySprite(s);
}

void Task_RotatingHandleInit(void)
{
    s32 sp08 = 0;
    RotatingHandle *handle = TASK_DATA(gCurTask);
    Sprite *s = &handle->s;
    MapEntity *me = handle->base.me;
    s32 worldX, worldY;
    u8 i;

    worldX = TO_WORLD_POS(handle->base.meX, handle->base.regionX);
    worldY = TO_WORLD_POS(me->y, handle->base.regionY);

    s->x = worldX - gCamera.x;
    s->y = worldY - gCamera.y;

    for (i = 0; i < NUM_SINGLE_PLAYER_CHARS; i++) {
        Player *p = GET_SP_PLAYER_V1(i);

        if ((p->charFlags.someIndex != 2) && (GAME_MODE_IS_SINGLE_PLAYER(CURRENT_GAME_MODE) || p->charFlags.someIndex != 3) && !sp08
            && !sub_802C0D4(p) && (sub_8020700(s, worldX, worldY, 0, p, 0) == 1)) {
            s32 speedSum;
            sp08 = 1;
            handle->player = p;
            handle->unk3D = i;
            handle->unk38 = 0;
            speedSum = ABS(p->qSpeedAirX);
            speedSum += ABS(p->qSpeedAirY);
            handle->unk3A = speedSum;

            CLAMP_INLINE_NO_ELSE(handle->unk3A, 0xE0, 0x180);

            if (p->qSpeedAirX > 0) {
                p->moveState &= ~MOVESTATE_FACING_LEFT;

                if (I(p->qWorldY) > worldY) {
                    SPRITE_FLAG_SET(s, X_FLIP);
                    p->charFlags.stateId = PAS__ROTATING_HANDLE_A;
                    handle->unk3C = 0;
                } else {
                    SPRITE_FLAG_CLEAR(s, X_FLIP);
                    p->charFlags.stateId = PAS__ROTATING_HANDLE_B;
                    handle->unk3C = sp08;
                }
            } else {
                p->moveState |= sp08;

                if (I(p->qWorldY) > worldY) {
                    SPRITE_FLAG_CLEAR(s, X_FLIP);
                    p->charFlags.stateId = PAS__ROTATING_HANDLE_A;
                    handle->unk3C = 2;
                } else {
                    SPRITE_FLAG_SET(s, X_FLIP);
                    p->charFlags.stateId = PAS__ROTATING_HANDLE_B;
                    handle->unk3C = 3;
                }
            }

            p->qWorldX = Q(worldX);
            p->qWorldY = Q(worldY);
            p->charFlags.animPattern = 0;

            p->charFlags.someFlag1 = 1;
            sub_8016F28(p);
            Player_PlaySong(p, SE_ROTATING_HANDLE);

            p->unk99 = 0;
            handle->base.qSpeedAirX = p->qSpeedAirX;
            handle->base.qSpeedAirY = p->qSpeedAirY;

            p->moveState |= MOVESTATE_20000000;
            p->moveState |= MOVESTATE_10000000;
            gCurTask->main = Task_80326D8;
        }
    }

    sub_8032410(0);
}

// (83.92%) https://decomp.me/scratch/g3Lbw
NONMATCH("asm/non_matching/game/interactables/rotating_handle__Task_80326D8.inc", void Task_80326D8(void))
{
    s32 worldX;
    u8 pid;
    Player *attachedPlayer;
    Player *temp_r2_2;
    Player *p;
    s16 *temp_r0_2;
    s16 temp_r4;
    s32 worldY;
    s32 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    u32 temp_r2_3;
    u32 temp_r6;
    u8 temp_r0_4;
    u8 pattern;
    RotatingHandle *handle = TASK_DATA(gCurTask);
    Sprite *s = &handle->s;
    MapEntity *me = handle->base.me;

    worldX = TO_WORLD_POS(handle->base.meX, handle->base.regionX);
    worldY = TO_WORLD_POS(me->y, handle->base.regionY);
    handle->unk38 = (handle->unk38 + handle->unk3A) & 0x3FF0;
    temp_r6 = handle->unk38 >> 4;
    s->x = worldX - gCamera.x;
    s->y = worldY - gCamera.y;
    for (pid = 0; pid < 2; pid++) {
        p = GET_SP_PLAYER_V1(pid);

        if (GAME_MODE_IS_MULTI_PLAYER(CURRENT_GAME_MODE) && (p->charFlags.someIndex == 3)) {
            continue;
        }
        if (handle->unk3D != pid) {
            if (p->moveState & (MOVESTATE_1000000 | MOVESTATE_DEAD)) {
                continue;
            }
            if (sub_8020700(&handle->s, worldX, worldY, 0, p, 0) != 1) {
                continue;
            }
            attachedPlayer = handle->player;
            if (attachedPlayer->charFlags.someIndex == 2) {
                attachedPlayer->keyInput2 |= gStageData.buttonConfig.jump;
                p->qSpeedAirX >>= 1;
                p->qSpeedAirY >>= 1;
                gCurTask->main = Task_8032A8C;
                continue;
            } else if ((attachedPlayer->charFlags.someIndex == 1) && (p->charFlags.someIndex == 2)) {
                sub_8032410(1);
                return;
            }
        } else {
            if (p->charFlags.stateId == PAS__HIT) {
                temp_r2_2 = handle->player;
                temp_r2_2->keyInput2 |= gStageData.buttonConfig.jump;
                p->qSpeedAirX >>= 1;
                p->qSpeedAirY >>= 1;
                gCurTask->main = Task_8032A8C;
                return;
            }
            if (!(p->charFlags.stateId == PAS__ROTATING_HANDLE_A || p->charFlags.stateId == PAS__ROTATING_HANDLE_B)) {
                gCurTask->main = Task_8032A8C;
                return;
            }
            p->qSpeedAirX = (s16)handle->base.qSpeedAirX;
            p->qSpeedAirY = (s16)handle->base.qSpeedAirY;
        }

        if ((0x01000100 & p->moveState) || (p->callback == Player_800D944)) {
            p->moveState &= ~MOVESTATE_10000000;
            gCurTask->main = Task_8032A8C;
            asm("");
        } else {
            if (gStageData.buttonConfig.jump & p->keyInput2) {
                p->charFlags.unk2C_04 = 1;
                SetPlayerCallback(p, Player_800DB30);
                p->moveState &= ~(MOVESTATE_10000000 | MOVESTATE_8);
                gCurTask->main = Task_8032A8C;
                Player_StopSong(p, SE_ROTATING_HANDLE);

                switch (handle->unk3C) {
                    case 0:
                        var_r4 = (0x20 - temp_r6) & 0x3FF;
                        p->qWorldX += (SIN(temp_r6) >> 1);
                        p->qWorldY += (COS(temp_r6) >> 1);
                        break;
                    case 1:
                        var_r4 = (temp_r6 + 0x20) & 0x3FF;
                        p->qWorldX -= (SIN(temp_r6) >> 1);
                        p->qWorldY -= (COS(temp_r6) >> 1);
                        break;
                    case 2:
                        var_r4 = (temp_r6 + 0x1E0) & 0x3FF;
                        p->qWorldX -= (SIN(temp_r6) >> 1);
                        p->qWorldY += (COS(temp_r6) >> 1);
                        break;
                    case 3:
                        var_r4 = (0x220 - temp_r6) & 0x3FF;
                        p->qWorldX -= (SIN(temp_r6) >> 1);
                        p->qWorldY -= (COS(temp_r6) >> 1);
                        break;
                    default:
                        var_r4 = 0;
                        break;
                }
                p->qSpeedAirX = (s16)Div(COS(var_r4) * 2, 17);
                p->qSpeedAirY = (s16)Div(SIN(var_r4) * 2, 17);
                p->charFlags.someFlag1 = 1;
            } else {
#ifndef NON_MATCHING
                s32 matchingVal = p->charFlags.stateId;
                asm("" ::"r"(matchingVal));
#endif
                pattern = (u8)Div(temp_r6, 86);
                if ((u32)pattern > 0xBU) {
                    pattern = 0xB;
                }
                s->anim = ANIM__ID(SA3, ROTATING_HANDLE);
                s->variant = pattern;
                s->prevVariant = -1;
                p->charFlags.animPattern = (u16)pattern;
                p->charFlags.someFlag1 = 1;
                p->qWorldX = Q(worldX);
                p->qWorldY = Q(worldY);
                p->qSpeedAirX = 0;
                p->qSpeedAirY = 0;
            }
        }
    }
    sub_8032410(1);
}
END_NONMATCH

void Task_8032A8C(void)
{
    RotatingHandle *handle = TASK_DATA(gCurTask);
    Sprite *s = &handle->s;
    u8 newVariant;

    if (--handle->unk3A < 0xE0) {
        handle->unk3A = 0xE0;
    }

    handle->unk38 = (handle->unk38 + handle->unk3A) & 0x3FF0;

    newVariant = Div(handle->unk38 >> 4, 85);

    if (newVariant > 11) {
        newVariant = 11;
    }

    s->anim = ANIM__ID(SA3, ROTATING_HANDLE);
    s->variant = newVariant;
    s->prevVariant = -1;

    if (newVariant == 0) {
        handle->unk38 = 0;
        handle->unk3A = 0;
        gCurTask->main = Task_RotatingHandleInit;
    }

    sub_8032410(0);
}

void TaskDestructor_RotatingHandle(struct Task *t)
{
    RotatingHandle *handle = TASK_DATA(t);
    VramFree(handle->s.tiles);
}

void sub_8032B18(Sprite *s)
{
    s->tiles = ALLOC_TILES(ANIM_ROTATING_HANDLE);
    s->anim = ANIM__ID(SA3, ROTATING_HANDLE);
    s->variant = 0;
    s->oamFlags = SPRITE_OAM_ORDER(24);
    s->animCursor = 0;
    s->qAnimDelay = Q(0);
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = HITBOX_STATE_INACTIVE;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    UpdateSpriteAnimation(s);
}