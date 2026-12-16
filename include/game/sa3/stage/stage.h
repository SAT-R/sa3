#ifndef GUARD_SA3_GAME_STAGE_H
#define GUARD_SA3_GAME_STAGE_H

#include "global.h" // for BitValue()
#include "game/shared/stage/player.h" // for Player type
#include "game/player_controls.h"

// CMS: "Cheese Move State"
#define CMS_FACING_LEFT BitValue(0)
#define CMS_2           BitValue(1)
#define CMS_4           BitValue(2)
#define CMS_INVISIBLE   BitValue(3)
// Initialized in CreateCheeseIfPlayerIsCream()
typedef struct {
    /* 0x00 */ s32 qWorldX;
    /* 0x04 */ s32 qWorldY;
    /* 0x08 */ s32 qWorldX2;
    /* 0x0C */ s32 qWorldY2;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 moveState; // see CMS values above!
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 filler1E[0x2];
    /* 0x20 */ Sprite2 s;
    /* 0x50 */ Player *player;
    /* 0x54 */ Player *unk54;
} Cheese; /* size: 0x58 */

// NOTE: If you want to change this value to something greater than 8,
//       make sure that Entities like ButtonPlatform retrieve the Timer ID
//       through the whole byte, not by the first set bit in me->d.uData[4].
#define TIMER_ID_COUNT 8

// TODO: u16 might not be enough for custom stages?
//       The data would naturally have to be output by a map editor
//       to make use of a bigger-than-u16 range.
// See remarks at player.c::IsInWater() function.
typedef struct WaterRange {
    u16 minX, minY;
    u16 maxX, maxY;
} WaterRange;

// The various Color Setting modes selectable in the Title Screen via pressing the R-Button repeatedly.
// Used by StageData.colorSetting
typedef enum {
    CS_GBA = 0,
    CS_GBA_SP = 1,
    CS_GB_PLAYER = 2,
} EColorSetting;

// TODO: These need to be stored in a different format and generated for each map.
typedef enum {
    // Some people call the SA3 version "Chao Garden", but officially it's known as "Chao Playground".
    // It does not have minigames, after all, so it cannot be a Chao Garden.
    //
    // TODO: Probably this comment should go somewhere else? It's good to navigate the code via grep though, to have "Chao Garden" here,
    // since people would probably look for that...
    WARPID_CHAOPG_ENTRANCE = 0,
    WARPID_CHAOPG_SELECT_MENU,
    WARPID_CHAOPG_COUNT,

    WARPID_SONIC_FACTORY_CHAR_SELECT = 0,
    WARPID_SONIC_FACTORY_EXIT,
    WARPID_SONIC_FACTORY_CHAO_PG,
    WARPID_SONIC_FACTORY_COUNT,

} EWarpIDs;

/*                0x030008A0                */
typedef struct {
    /* 0x00 */ u8 language; // @NOTE: unk0 and unk1 referenced as single u16 before; union?
    /* 0x01 */ u8 difficulty;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 gameMode; // (0x0: normal, 0x1: Demo, 0x2: ???, 0x3: Time Attack,
                            // x7: multiplayer?)
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5; // This appears to be flag with layout 0b01010101 (see IA goal_ring)
    /* 0x06 */ u8 playerIndex; // Index of the controlled Player in gPlayers[] | 0x2B
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 colorSetting; // TODO: Use enum type with -fshort-enums ?
    /* 0x09 */ u8 zone; // Currently visited Zone
    /* 0x0A */ u8 act; // Currently visited Act
    /* 0x0B */ u8 warpId; // Map entrance number index
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u16 currentLevel; // Map player's currently on
    /* 0x10 */ u16 unk10; // seems to be a REG_DISPCNT copy?

    /* 0x12 */ u16 nextMapIndex; // Map targeted by teleport (apparently only works with
                                 // level warps?)

    /* 0x14 */ ButtonConfig buttonConfig;

    /* 0x1C */ u32 timer;

    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 filler22[2];
    /* 0x24 */ u32 unk24;

    // Coordinates for start-position and
    // respawn after losing a life
    /* 0x28 */ u16 respawnX;
    /* 0x2A */ u16 respawnY;

    /* Timers
        The indices for the arrays (which are the bit number for each EnableBits value)
        are retrieved by finding the first bit set in me->d.uData[4].
    */
    /* 0x2C */ u8 platformTimerEnableBits;
    /* 0x2D */ u8 springTimerEnableBits;
    /* 0x2E */ u16 platformTimers[TIMER_ID_COUNT];
    /* 0x3E */ u16 springTimers[TIMER_ID_COUNT]; // TODO: Check name accuracy
    /* 0x4E */ s16 unk4E[TIMER_ID_COUNT];
    /* 0x5E */ s16 unk5E[TIMER_ID_COUNT];
    /* 0x6E */ s16 unk6E[TIMER_ID_COUNT];
    /* 0x80 */ WaterRange *waterRanges; // Pointer to rects containing Water in the current stage
    /* 0x84 */ u8 waterRangesCount;
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86;
    /* 0x87 */ u8 flagSpKey; // SP-key-flag of current act | 0x87
    /* 0x88 */ struct Task *taskBoss;
    /* 0x8C */ u16 unk8C;
    /* 0x8E */ u8 mpOpponentPlayerIndex;
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ struct Task *task90;
    /* 0x94 */ struct Task *taskEntitiesManager;
    /* 0x98 */ struct Task *taskCheese; // -> Cheese *, set to NULL in TaskDestructor | MPChao * in "Scramble for Chao" Singlepak mode!
    /* 0x9C */ struct Task *taskAfterImages; // -> AfterImages *
    /* 0xA0 */ struct Task *taskA0;
    /* 0xA4 */ struct Task *taskA4;
    /* 0xA8 */ struct Task *taskA8; // -> TaskA8 *
    /* 0xAC */ u16 rings;
    /* 0xAE */ u16 levelTimer; // Timer that constantly increases in a level
    /* 0xB0 */ u16 stageFlags;
    /* 0xB2 */ u16 unkB2;
    /* 0xB4 */ u8 lives;
    /* 0xB5 */ u8 unkB5;
    /* 0xB6 */ u8 unkB6;
    /* 0xB7 */ u8 unkB7;
    /* 0xB8 */ u8 unkB8;
    /* 0xB9 */ u8 unkB9;
    /* 0xBA */ u8 unkBA;
    /* 0xBB */ u8 unkBB;
    /* 0xBC */ u8 unkBC; // bitfield
    /* 0xBD */ u8 unkBD;
    /* 0xBE */ u8 unkBE[7];
    /* 0xC5 */ u8 unkC5;
} StageData; /* size: 0xD0 at max, but unclear at this point */

extern StageData gStageData;

typedef struct AfterImages {
    /* 0x00 */ SpriteTransform tf;
    /* 0x0C */ Sprite2 s;
    /* 0x3C */ u8 unk3C;
} AfterImages;

typedef struct TaskA8 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
} TaskA8;

typedef enum {
    ACT_TYPE_ACT_1 = 0x01,
    ACT_TYPE_ACT_2 = 0x02,
    ACT_TYPE_ACT_3 = 0x04,
    ACT_TYPE_BOSS = 0x08,
    ACT_TYPE_MINIGAME_CAPSULE = 0x10,
    ACT_TYPE_MINIGAME_ENEMIES = 0x20,
    ACT_TYPE_40 = 0x40,
    ACT_TYPE_80 = 0x80,
} eActType;

#endif // GUARD_SA3_GAME_STAGE_H