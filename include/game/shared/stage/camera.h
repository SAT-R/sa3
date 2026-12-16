#ifndef GUARD_SAKIT_CAMERA_H
#define GUARD_SAKIT_CAMERA_H

#include "core.h" // struct Collision
//#include "tilemap.h"
#include "constants/zones.h"

#if (GAME == GAME_SA1) && !defined(NON_MATCHING)
typedef s16 CamCoord;
#else
typedef s32 CamCoord;
#endif

// TODO: Move TILE_WIDTH into "include/tilemap.h"
#define TILE_WIDTH              8
#define CAM_REGION_WIDTH        256
#define TILES_PER_METATILE_AXIS 12

#define TO_WORLD_POS(pos, region) ((pos)*TILE_WIDTH + (region)*CAM_REGION_WIDTH)

// Some entities (e.g. Enemy GaoGao) set the region-internal position
// on initialization, including the ((pos) * TILE_WIDTH) multiplication.
// That's why we need a separate macro for those cases.
#define TO_WORLD_POS_RAW(rawPos, region) ((rawPos) + (region)*CAM_REGION_WIDTH)

#define CAM_BOUND_X ((DISPLAY_WIDTH) + (CAM_REGION_WIDTH))
#define CAM_BOUND_Y ((DISPLAY_HEIGHT) + ((CAM_REGION_WIDTH) / 2))

typedef void (*BgUpdate)(s32, s32);

#define CAM_MODE_SPECTATOR 4

// TODO: struct Camera is mostly from SA2!
//       So, many members are likely wrong!
struct Camera {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s16 shiftX;
    /* 0x0A */ s16 shiftY;
    /* 0x0C */ s16 shakeOffsetX;
    /* 0x0E */ s16 shakeOffsetY;
    /* 0x10 */ s32 minY;
    /* 0x14 */ s32 maxY;
    /* 0x18 */ s32 minX;
    /* 0x1C */ s32 maxX;
    /* 0x20 */ s32 SA2_LABEL(qUnk8);
    /* 0x24 */ s32 SA2_LABEL(unkC);

    /* 0x28 */ CamCoord SA2_LABEL(unk10); // some x
    /* 0x2c */ CamCoord SA2_LABEL(unk14); // some y
    /* 0x30 */ s32 dx;
    /* 0x34 */ s32 dy;

    /* 0x38 */ s32 SA2_LABEL(unk44);
    /* 0x3c */ s32 SA2_LABEL(unk48);
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ struct Task *task48;
    /* 0x4C */ struct Task *task4C;
    /* 0x50 */ struct Task *task50;
    /* 0x54 */ struct Task *taskWater;

    // 0x4 = spectator
    // mode
    /* 0x58 */ s16 SA2_LABEL(unk56);
    /* 0x5A */ s16 SA2_LABEL(unk40);
    /* 0x5C */ u16 SA2_LABEL(unk50);
    /* 0x5C */ u8 padding5E[2];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62; // some x, is this a 2nd shakeOffset vector?
    /* 0x64 */ s16 unk64; // some y, is this a 2nd shakeOffset vector?
    //    /* 0x66 */ u8 spectatorTarget;
    /* 0x66 */ s16 SA2_LABEL(unk64);
    /* 0x68 */ u8 unk68;
    /* 0x69 */ u8 unk69;
    /* 0x6A */ s16 unk6A;
}; /* size (SA3): 0x6C */

extern struct Camera gCamera;

// TODO: Merge all these into one!
#define IS_OUT_OF_RANGE_2(x, y, radiusX, radiusY)                                                                                          \
    ((x < -(radiusX)) || (x > DISPLAY_WIDTH + (radiusX)) || (y < -(radiusY)) || (y > DISPLAY_HEIGHT + (radiusY)))

// No idea on this one
#define IS_OUT_OF_RANGE_3(x, y, radiusX, radiusY)                                                                                          \
    ((x < -(radiusX)) || (x > DISPLAY_WIDTH + (radiusX)) || ((y) + (radiusY) < 0) || (y > DISPLAY_HEIGHT + (radiusY)))

// TODO: Merge all these into one!
#define IS_OUT_OF_RANGE_(UNUSED, x, y, radius) IS_OUT_OF_RANGE_2(x, y, radius, radius)

#define IS_OUT_OF_RANGE_OLD(castType, x, y, dim)                                                                                           \
    (((castType)(x + (dim / 2)) > DISPLAY_WIDTH + dim) || (y + (dim / 2) < 0) || (y > DISPLAY_HEIGHT + (dim / 2)))

#define IS_OUT_OF_RANGE IS_OUT_OF_RANGE_OLD

// @NOTE/INVESTIGATE: Some places match with u16, some with u32,
// but u16 is more common, so it's the default.
#define IS_OUT_OF_CAM_RANGE(_x, _y)                 IS_OUT_OF_RANGE(u16, _x, _y, CAM_REGION_WIDTH)
#define IS_OUT_OF_CAM_RANGE_TYPED(castType, _x, _y) IS_OUT_OF_RANGE(castType, _x, _y, CAM_REGION_WIDTH)

#define IS_OUT_OF_DISPLAY_RANGE(_x, _y)                                                                                                    \
    ((_x) > gCamera.x + (DISPLAY_WIDTH + (CAM_REGION_WIDTH / 2)) || (_x) < gCamera.x - (CAM_REGION_WIDTH / 2)                              \
     || (_y) > gCamera.y + CAM_BOUND_Y || (_y) < gCamera.y - (CAM_REGION_WIDTH / 2))

// TODO: Remove macro and replace calls of it with 'IS_OUT_OF_RANGE' once rewritten.
#define IS_OUT_OF_GRAV_TRIGGER_RANGE(x, y) IS_OUT_OF_RANGE_(u16, x, y, (CAM_REGION_WIDTH / 2))

#define IS_OUT_OF_LOOP_TRIGGER_RANGE(x, y) IS_OUT_OF_RANGE_3(x, y, (CAM_REGION_WIDTH / 2), (CAM_REGION_WIDTH / 2))

bool32 IsWorldPtActive(s32 worldX, s32 worldY);
bool32 IsScreenPtActive128px(s32 screenX, s32 screenY);

extern const Collision *gRefCollision;
extern const Collision *const gCollisionTable[NUM_LEVEL_IDS];

#endif // GUARD_SAKIT_CAMERA_H
