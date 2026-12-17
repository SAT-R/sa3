#include "global.h"
#include "malloc_vram.h"
#include "game/game_over.h"
#include "sprite.h"
#include "game/enemy_unknown.h"
#include "game/shared/entities_manager.h"
#include "game/shared/stage/camera.h"
#include "game/save.h"
#include "game/sa3/stage/stage.h"

#include "constants/animations.h"
#include "constants/anim_sizes.h"
#include "constants/songs.h"

typedef struct {
    /* 0x00 */ SpriteBase base;
    /* 0x0C */ Sprite s;
    /* 0x34 */ s16 worldX;
    /* 0x36 */ s16 worldY;
    /* 0x38 */ u8 unk38;
} SpecialKey; /* size: 0x3C */

void Task_SpecialKey(void);
void Task_804E934(void);
void sub_804E8AC(void);
void TaskDestructor_SpecialKey(struct Task *);

static void InitSprite(Sprite *s);

void CreateEntity_SpecialKey(MapEntity *me, u16 regionX, u16 regionY, u8 id)
{

    u8 bits = me->d.uData[4];

    bits = GetSoleSetBitIndex(bits, 8);

    if ((CURRENT_GAME_MODE == GAME_MODE_SINGLE_PLAYER) && (gStageData.flagSpKey == 0)) {
        if (LOADED_SAVE->chaoCount[gStageData.zone] == CHAO_COLLECTED_ALL) {
            if ((bits & 1) == (gStageData.unk86 & 1)) {
                struct Task *t = TaskCreate(Task_SpecialKey, sizeof(SpecialKey), 0x2100, 0, TaskDestructor_SpecialKey);
                SpecialKey *key = TASK_DATA(t);
                Sprite *s;

                key->base.regionX = regionX;
                key->base.regionY = regionY;
                key->base.me = me;
                key->base.meX = me->x;
                key->base.id = id;

                key->worldX = TO_WORLD_POS(me->x, regionX);
                key->worldY = TO_WORLD_POS(me->y, regionY);
                key->unk38 = bits;

                s = &key->s;
                s->x = key->worldX - gCamera.x;
                s->y = key->worldY - gCamera.y;
                InitSprite(s);
            }
        }
    }

    SET_MAP_ENTITY_INITIALIZED(me);
}

void Task_SpecialKey(void)
{
    Sprite *s;
    Player *p;
    s16 worldX, worldY;
    SpecialKey *key = TASK_DATA(gCurTask);
#ifndef BUG_FIX
    Cheese *cheese = TASK_DATA(gStageData.taskCheese);
#else
    Cheese *cheese = (gStageData.taskCheese) ? TASK_DATA(gStageData.taskCheese) : NULL;
#endif

    worldX = key->worldX;
    worldY = key->worldY;
    s = &key->s;

    p = &gPlayers[gStageData.playerIndex];

#ifdef BUG_FIX
    if (cheese) {
        if (cheese->moveState & 0x4) {
            sub_8004DD8(Q(worldX), Q(worldY));
        }

        if (sub_8020700(s, worldX, worldY, 0, p, 0)) {
            s->anim = ANIM__ID(SA3, RING_COLLECT_EFFECT);
            s->variant = 0;
            gCurTask->main = Task_804E934;
            gStageData.flagSpKey = 1;
            sub_8003DF0(SE_SPECIAL_KEY);
        } else {
            Player *p2 = cheese->player;
            if (((p2->charFlags.someIndex == 1) || (p2->charFlags.someIndex == 4)) && ((cheese->moveState & 0x6) == 0x6)
                && (sub_805C510(s) == TRUE)) {
                TaskDestroy(gCurTask);
                gStageData.flagSpKey = 1;
                sub_8003DF0(SE_SPECIAL_KEY);
                return;
            } else {
                sub_804E8AC();
            }
        }
    } else {
        if (sub_8020700(s, worldX, worldY, 0, p, 0)) {
            s->anim = ANIM__ID(SA3, RING_COLLECT_EFFECT);
            s->variant = 0;
            gCurTask->main = Task_804E934;
            gStageData.flagSpKey = 1;
            sub_8003DF0(SE_SPECIAL_KEY);
        } else {
            sub_804E8AC();
        }
    }
#else
    /* Matching code in the original game */
    if (cheese->moveState & CMS_4) {
        sub_8004DD8(Q(worldX), Q(worldY));
    }

    if (sub_8020700(s, worldX, worldY, 0, p, 0)) {
        s->anim = ANIM__ID(SA3, RING_COLLECT_EFFECT);
        s->variant = 0;
        gCurTask->main = Task_804E934;
        gStageData.flagSpKey = 1;
        sub_8003DF0(SE_SPECIAL_KEY);
    } else {
        Player *p2 = cheese->player;
        if (((p2->charFlags.someIndex == 1) || (p2->charFlags.someIndex == 4)) && ((cheese->moveState & (CMS_4 | CMS_2)) == (CMS_4 | CMS_2))
            && (sub_805C510(s) == TRUE)) {
            TaskDestroy(gCurTask);
            gStageData.flagSpKey = 1;
            sub_8003DF0(SE_SPECIAL_KEY);
            return;
        } else {
            sub_804E8AC();
        }
    }
#endif
}

void sub_804E8AC(void)
{
    SpecialKey *key = TASK_DATA(gCurTask);
    Sprite *s = &key->s;
    MapEntity *me = key->base.me;
    s16 worldX, worldY;

    worldX = key->worldX;
    worldY = key->worldY;

    if (!IsWorldPtActive(worldX, worldY)) {
        me->x = key->base.meX;
        TaskDestroy(gCurTask);
        return;
    } else {
        s->x = worldX - gCamera.x;
        s->y = worldY - gCamera.y;

        UpdateSpriteAnimation(s);
        DisplaySprite(s);
    }
}

void TaskDestructor_SpecialKey(struct Task *t)
{
    SpecialKey *key = TASK_DATA(t);
    VramFree(key->s.tiles);
}

void Task_804E934(void)
{
    SpecialKey *key = TASK_DATA(gCurTask);
    Sprite *s = &key->s;
    s16 worldX, worldY;

    worldX = key->worldX;
    worldY = key->worldY;

    s->x = worldX - gCamera.x;
    s->y = worldY - gCamera.y;

    if (UpdateSpriteAnimation(s) == ACMD_RESULT__ENDED) {
        TaskDestroy(gCurTask);
        return;
    } else {
        DisplaySprite(s);
    }
}

static void InitSprite(Sprite *s)
{
    s->tiles = ALLOC_TILES(ANIM_SPECIAL_KEY);
    s->anim = ANIM__ID(SA3, SPECIAL_KEY);
    s->variant = 0;
    s->oamFlags = SPRITE_OAM_ORDER(24);
    s->animCursor = 0;
    s->qAnimDelay = 0;
    s->prevVariant = -1;
    s->animSpeed = SPRITE_ANIM_SPEED(1.0);
    s->palId = 0;
    s->hitboxes[0].index = HITBOX_STATE_INACTIVE;
    s->frameFlags = SPRITE_FLAG(PRIORITY, 1);
    UpdateSpriteAnimation(s);
}