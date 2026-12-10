#ifndef GUARD_SA3_PLAYER_H
#define GUARD_SA3_PLAYER_H

#include "sprite.h"
#include "game/shared/stage/camera.h" // CamCoord
#include "game/shared/stage/entity.h" // SpriteBase

typedef enum {
    SONIC, // 0
#if (GAME > GAME_SA1)
    CREAM, // 1
#endif
    TAILS, // 2
    KNUCKLES, // 3
    AMY, // 4
    PLAYERCHAR_COUNT, // 5
    PLAYERCHAR_NONE = 0xFF,
} eCharacter;

#define NUM_SINGLE_PLAYER_CHARS 2
#define NUM_MULTI_PLAYER_CHARS  4
#define PLAYER_IS_ALIVE         (!(GET_SP_PLAYER_V0(PLAYER_1)->moveState & MOVESTATE_DEAD))

#define MAX_PLAYER_NAME_LENGTH 6

#define PLAYER_LAYER_FRONT 0
#define PLAYER_LAYER_BACK  1

// Declared beforehand because it's used inside Player struct
struct Player;
typedef struct Player Player;
typedef void (*PlayerCallback)(Player *p);

#define PLAYER_ITEM_EFFECT__NONE            0x00
#define PLAYER_ITEM_EFFECT__SHIELD_NORMAL   0x01
#define PLAYER_ITEM_EFFECT__INVINCIBILITY   0x02
#define PLAYER_ITEM_EFFECT__SPEED_UP        0x04
#define PLAYER_ITEM_EFFECT__SHIELD_MAGNETIC 0x08
#define PLAYER_ITEM_EFFECT__MP_SLOW_DOWN    0x10
#define PLAYER_ITEM_EFFECT__20              0x20
#define PLAYER_ITEM_EFFECT__CONFUSION       0x40
#define PLAYER_ITEM_EFFECT__TELEPORT        0x80 // The name doesn't seem right...

#define HAS_SHIELD(p) ((p)->itemEffect & (PLAYER_ITEM_EFFECT__SHIELD_MAGNETIC | PLAYER_ITEM_EFFECT__SHIELD_NORMAL))

// Confusion
#define PLAYER_ITEM_EFFECT__40 0x40

// Teleport in SA2... Grinding in SA1?
#define PLAYER_ITEM_EFFECT__80 0x80

#define PLAYER_LAYER__FRONT 0x00
#define PLAYER_LAYER__BACK  0x01
#define PLAYER_LAYER__MASK  0x01
#define PLAYER_LAYER__80    0x80

#define PLAYER_1 0
#define PLAYER_2 1
#define PLAYER_3 2
#define PLAYER_4 3

// TODO: Rename -> PLAYER_V0 and PLAYER
#define GET_SP_PLAYER_V0(index) ((index == PLAYER_1) ? &gPlayers[gStageData.playerIndex] : &gPlayers[p->charFlags.partnerIndex])
#define GET_SP_PLAYER_V1(index) ((index != PLAYER_1) ? &gPlayers[p->charFlags.partnerIndex] : &gPlayers[gStageData.playerIndex])

typedef enum {
    PAS__RESET = -1, // TODO: Better name?
    PAS__IDLE,
    PAS__LOOK_UP,
    PAS__LOOK_DOWN,
    PAS__TAG_ACTION_HOLD,
    PAS__TAG_ACTION_HOLD_LOOK_UP,
    PAS__TAG_ACTION_HOLD_LOOK_DOWN,
    PAS__AWAIT_INPUT_A,
    PAS__AWAIT_INPUT_B,
    PAS__RUN,
    PAS__TAG_ACTION_RUN,
    PAS__SPIN_DASH,
    PAS__SPIN_NEUTRAL,
    PAS__TURN,
    PAS__PLY_013,
    PAS__PLY_014,
    PAS__PLY_015,
    PAS__BRAKE,
    PAS__BRAKE_SLIDING,
    PAS__BRAKE_TAG_ACTION,
    PAS__SPIN_JUMP_A,
    PAS__SPIN_JUMP_B,
    PAS__JUMP_TAG_ACTION,
    PAS__LANDING,
    PAS__LANDING_TAG_ACTION,
    PAS__FALL,
    PAS__JUMP_DASH,
    PAS__UNUSED__FLY_EXHAUSTED,
    PAS__UNUSED__FLY_CANCEL,
    PAS__NULL_28,
    PAS__UNNAMED_29,
    PAS__NULL_30,
    PAS__NULL_31,
    PAS__NULL_32,
    PAS__PUSH,
    PAS__EDGE_FORWARD,
    PAS__EDGE_BACKWARD,
    PAS__BREATHE,
    PAS__ATK_NEUTRAL_A,
    PAS__ATK_NEUTRAL_B,
    PAS__NULL_39,
    PAS__NULL_40,
    PAS__NULL_41,
    PAS__ATK_PIKO_PIKO,
    PAS__ATK_AIR,
    PAS__ATK_PIKO_PIKO_AIR,
    PAS__NULL_45,
    PAS__NULL_46,
    PAS__ATK_AIR_2,
    PAS__AWAIT_INPUT_AMY_HEARTS,
    PAS__RUN_2,
    PAS__IDLE_2,
    PAS__NULL_51,
    PAS__UNUSED__LEAP,
    PAS__CURL,
    PAS__WALL_SPIN_DASH,
    PAS__EDGE_HOLD,
    PAS__SPIN_ATTACK_2,
    PAS__SPIN_ATTACK_2_2,
    PAS__NULL_58,
    PAS__NULL_59,
    PAS__NULL_60,
    PAS__NULL_61,
    PAS__NULL_62,
    PAS__NULL_63,
    PAS__NULL_64,
    PAS__NULL_65,
    PAS__NULL_66,
    PAS__SWIM,
    PAS__FLY_CHANGE_DIR,
    PAS__FLY_EXHAUSTED_2,
    PAS__SWIM_DASH,
    PAS__SWIM_TURN,
    PAS__NULL_72,
    PAS__HEAD_SLIDE,
    PAS__NULL_74,
    PAS__SWIM_FLOAT,
    PAS__SWIM_FLOAT_TURN,
    PAS__SWIM_FLOAT_LOOK_UP,
    PAS__SWIM_FLOAT_MOVE,
    PAS__NULL_79,
    PAS__UPPER_DASH,
    PAS__BOUNCE_ATTACK,
    PAS__NULL_82,
    PAS__NULL_83,
    PAS__NULL_84,
    PAS__NULL_85,
    PAS__NULL_86,
    PAS__NULL_87,
    PAS__NULL_88,
    PAS__AIR_DASH,
    PAS__NULL_90,
    PAS__PIGGY_BACK,
    PAS__HANGING,
    PAS__HANGING_TURN,
    PAS__GLIDING_ATOP,
    PAS__GLIDING_ATOP_TURN,
    PAS__THROW,
    PAS__NULL_97,
    PAS__COMMAND_CHEESE,
    PAS__COMMAND_CHEESE_AIR,
    PAS__COMMAND_CHEESE_AIR_2,
    PAS__UPPER_SPIN,
    PAS__HIT,
    PAS__DIED,
    PAS__TRICK_UP,
    PAS__TRICK_SIDE,
    PAS__TRICK_NEUTRAL,
    PAS__TRICK_DOWN,
    PAS__JUMP,
    PAS__CORKSCREW_RUN,
    PAS__AIR_DASH_2,
    PAS__GRINDING_NEUTRAL,
    PAS__CORKSCREW_RUN_2,
    PAS__GRINDING_BAIL_JUMP,
    PAS__NULL_114,
    PAS__GRINDING_2,
    PAS__GRINDING_2_DASH,
    PAS__GRINDING_2_SPIN,
    PAS__NULL_118,
    PAS__AIR_STREAM,
    PAS__ROTATING_HANDLE_A,
    PAS__ROTATING_HANDLE_B,
    PAS__HANDLE_HANGING,
    PAS__UNUSED_123,
    PAS__UNUSED_124,
    PAS__HANDLE_GROUND,
    PAS__UNUSED_126,
    PAS__BOUNCE_CAPSULE_TOP,
    PAS__UNUSED_128,
    PAS__CORKSCREW_RUN_3,
    PAS__CORKSCREW_RUN_Y_AXIS,
    PAS__SPIN_ATTACK_3,
    PAS__UNUSED_132,
    PAS__POLE_DANCE,
    PAS__UNUSED_134,
    PAS__UNUSED_135,
    PAS__ICE_SLIDE,
    PAS__UNKNOWN_137,
    PAS__FALL_GRIP,
    PAS__HIT_2,
    PAS__HANGING_2,
    PAS__IDLE_3,
    PAS__BARREL_HANG,
    PAS__FROZEN,
    PAS__SP_STAGE_PILOT,
    PAS__UNKNOWN_145,
    PAS__SP_STAGE_IDLE,
    PAS__SP_STAGE_TRIPPING,
    PAS__SP_STAGE_WALK,
    PAS__SP_STAGE_JUMP,
    PAS__SP_STAGE_TRIPPING_2,
    PAS__SP_STAGE_LAP_1_SUCCESS,
    PAS__UNKNOWN_152,
    PAS__SP_STAGE_LAP_2_SUCCESS,
    PAS__SP_STAGE_CHAOS_EMERALD,
    PAS__UNKNOWN_155,
    PAS__SP_STAGE_FAILURE,
    PAS__STAGE_CLEAR_NEUTRAL,
    PAS__STAGE_CLEAR_GOLD,
    PAS__UNKNOWN_159,
    PAS__UNKNOWN_160,
    PAS__BOSS_CLEAR,
    PAS__SNAP,
    PAS_SHARED_OMOCHAO_PICK_UP,
    PAS_SHARED_OMOCHAO_PICK_SIT_DOWN,
    PAS_SHARED_COUNT,

    PAS__SONIC__SOMERSAULT = PAS_SHARED_COUNT,
    PAS__SONIC__ATK_NEUTRAL_B,
    PAS__SONIC__ATK_AIR,
    PAS__SONIC__ATK_PIKO_PIKO,
    PAS__SONIC__TRICK_SIDE,
    PAS__SONIC__TRICK_DOWN,
    PAS__SONIC__JUMP_DASH,
    PAS__SONIC__UPPER_DASH,
    PAS__SONIC__TRICK_UP,
    PAS__SONIC__THROW,
    PAS__SONIC__GLIDING_ATOP,
    PAS__SONIC__GLIDING_ATOP_TURN,
    PAS__SONIC__GRINDING_2,
    PAS__SONIC__GRINDING_2_2,
    PAS__SONIC__GRINDING_2_SPIN,

    PAS__CREAM__ATK_NEUTRAL_A = 180,
    PAS__CREAM__ATK_NEUTRAL_B,
    PAS__CREAM__NULL_40,
    PAS__CREAM__NULL_41,
    PAS__CREAM__ATK_PIKO_PIKO,
    PAS__CREAM__ATK_AIR,
    PAS__CREAM__ATK_AIR_2,
    PAS__CREAM__GROUND_POUND,
    PAS__CREAM__FLY,
    PAS__CREAM__FLY_2,
    PAS__CREAM__FLY_EXHAUSTED,
    PAS__CREAM__FLY_CANCEL,
    PAS__CREAM__UMBRELLA_GLIDE,
    PAS__CREAM__SWIM_FLOAT,
    PAS__CREAM__SWIM_FLOAT_TURN,
    PAS__CREAM__SWIM_FLOAT_LOOK_UP,
    PAS__CREAM__SWIM_FLOAT_MOVE,
    PAS__CREAM__TRICK_UP,
    PAS__CREAM__TRICK_SIDE,
    PAS__CREAM__THROW,
    PAS__CREAM__GLIDING_ATOP,
    PAS__CREAM__GLIDING_ATOP_TURN,

    PAT__TAILS__ATK_NEUTRAL_A = 202,
    PAT__TAILS__ATK_NEUTRAL_B,
    PAT__TAILS__ATK_PIKO_PIKO,
    PAT__TAILS__ATK_AIR,
    PAT__TAILS__FLY,
    PAT__TAILS__FLY_TURN,
    PAT__TAILS__FLY_EXHAUSTED,
    PAT__TAILS__UNNAMED_29,
    PAT__TAILS__UNNAMED_29_2,
    PAT__TAILS__NULL_30,
    PAT__TAILS__NULL_31,
    PAT__TAILS__NULL_32,
    PAT__TAILS__SWIM,
    PAT__TAILS__FLY_CHANGE_DIR,
    PAT__TAILS__FLY_EXHAUSTED_2,
    PAT__TAILS__SWIM_DASH,
    PAT__TAILS__SWIM_TURN,
    PAT__TAILS__TRICK_UP,
    PAT__TAILS__TRICK_SIDE,
    PAT__TAILS__TRICK_DOWN,
    PAT__TAILS__NULL_85,
    PAT__TAILS__THROW,
    PAT__TAILS__GLIDING_ATOP,
    PAT__TAILS__GLIDING_ATOP_TURN,

    // Knuckles
    PAS__KNUCKLES__ATK_NEUTRAL_A = 226,
    PAS__KNUCKLES__ATK_NEUTRAL_B,
    PAS__KNUCKLES__SPIRAL_UPPER,
    PAS__KNUCKLES__DRILL_CLAW,
    PAS__KNUCKLES__ATK_PIKO_PIKO,
    PAS__KNUCKLES__GLIDE,
    PAS__KNUCKLES__GLIDE_TURN,
    PAS__KNUCKLES__GLIDE_LAND,
    PAS__KNUCKLES__GLIDE_GROUND_SLIDE,
    PAS__KNUCKLES__ATK_AIR_PUNCH,
    PAS__KNUCKLES__ATK_AIR_PUNCH_2,
    PAS__KNUCKLES__KNUCKLEHEAD,
    PAS__KNUCKLES__WALL_ATTACH,
    PAS__KNUCKLES__WALL_CLIMB,
    PAS__KNUCKLES__SWIM_FLOAT,
    PAS__KNUCKLES__SWIM_FLOAT_TURN,
    PAS__KNUCKLES__SWIM_FLOAT_LOOK_UP,
    PAS__KNUCKLES__SWIM_MOVE,
    PAS__KNUCKLES__WALL_SPIN_DASH,
    PAS__KNUCKLES__WALL_CLIMB_2,
    PAS__KNUCKLES__OUTLIER_SPIN,

    // Amy
    PAS__AMY__SPRING_DASH_CHARGE,
    PAS__AMY__LEAP,
    PAS__AMY__AWAIT_INPUT_AMY_HEARTS,
    PAS__AMY__RUN_2,
    PAS__AMY__IDLE_2,
    PAS__AMY__JUMP,
    PAS__AMY__AIR_DASH,
    PAS__AMY__ATK_PIKO_PIKO,
    PAS__AMY__BIG_HAMMER_ATTACK,
    PAS__AMY__TRICK_DOWN,
    PAS__AMY__HEAD_SLIDE,
    PAS__AMY__FRONT_FLIP,
    PAS__AMY__MIDAIR_HAMMER_JUMP,
    PAS__AMY__HAMMER_JUMP,
    PAS__AMY__UNUSED__681,
    PAS__AMY__FLOATING_FALL,
    PAS__AMY__TRICK_UP,
    PAS__AMY__TRICK_SIDE,
    PAS__AMY__THROW,
    PAS__AMY__GLIDE,
    PAS__AMY__GLIDE_TURN,
    PAS__AMY__ATK_PIKO_PIKO_2,
    PAS__AMY__HAMMER_SPRING,

    // Super Sonic
    PAS__SUPER_SONIC__MOVE_0,
    PAS__SUPER_SONIC__MOVE_1,
    PAS__SUPER_SONIC__MOVE_2,
    PAS__SUPER_SONIC__MOVE_3,
    PAS__SUPER_SONIC__MOVE_4,
    PAS__SUPER_SONIC__MOVE_5,
    PAS__SUPER_SONIC__MOVE_6,
    PAS__SUPER_SONIC__MOVE_7,
    PAS__SUPER_SONIC__MOVE_8,
    PAS__SUPER_SONIC__MOVE_9,
    PAS__SUPER_SONIC__MOVE_10,
    PAS__SUPER_SONIC__MOVE_11,
    PAS__SUPER_SONIC__MOVE_12,
    PAS__SUPER_SONIC__MOVE_13,
    PAS__SUPER_SONIC__MOVE_14,
    PAS__SUPER_SONIC__MOVE_15,
    PAS__SUPER_SONIC__MOVE_16,
    PAS__SUPER_SONIC__MOVE_17,
    PAS__SUPER_SONIC__MOVE_18,
    PAS__SUPER_SONIC__MOVE_19,
    PAS__SUPER_SONIC__TAG_ACTION_0,
    PAS__SUPER_SONIC__TAG_ACTION_1,
    PAS__SUPER_SONIC__PARALYSED,

    // Super Sonic Transfomation
    PAS__SUPER_SONIC__TRANSFORMATION_0,
    PAS__SUPER_SONIC__TRANSFORMATION_1,
    PAS__SUPER_SONIC__TRANSFORMATION_2,
    PAS__SUPER_SONIC__TRANSFORMATION_3,
    PAS__SUPER_SONIC__TRANSFORMATION_4,
    PAS__SUPER_SONIC__TRANSFORMATION_5,
    PAS__SUPER_SONIC__TRANSFORMATION_6,

    // Neo Eggmobile
    PAS__NEO_EGGMOBILE__A,
    PAS__NEO_EGGMOBILE__B,
    PAS__NEO_EGGMOBILE__C,
    PAS__NEO_EGGMOBILE__D,
    PAS__NEO_EGGMOBILE__E,
    PAS__NEO_EGGMOBILE__F,
    PAS__NEO_EGGMOBILE__G,
    PAS__NEO_EGGMOBILE__H,

    PAS_COUNT
} EPlayerAnimStatesSA3;

PACKED_UNION(StateNum, {
    u16 raw;

    // TODO: This is from old documentation.
    //       Double-check these!
    struct {
        u8 subCount : 4;
        u8 other : 3; // TODO: name
        u8 subHighBit : 1;
        s8 highValue : 8;
    } split;
});

// SA3
//
// Pointed to by Player::unkE0
typedef struct {
    /* 0x00 */ SpriteTransform tf;
    /* 0x0C */ Sprite2 s;
} PlayerSpriteInfo; /* size: 0xF0 ? */

typedef struct PlayerUnkC4 {
    u32 unk0;
    s16 playerId;
} PlayerUnkC4;

// TODO: Could these be the character flags in SA3?
typedef struct PlayerUnk148_A {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    s16 unkC;
} PlayerUnk148_A;
typedef struct PlayerUnk148_B {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s16 unkC;
} PlayerUnk148_B;
typedef struct PlayerUnk148_C {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 *tiles;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s16 unkC;
} PlayerUnk148_C;
typedef struct PlayerUnk148_D {
    u8 unk0[0x8];
    u16 unk8;
    s16 someAnim0;
    Sprite s;
} PlayerUnk148_D;
typedef union PlayerUnk148 {
    PlayerUnk148_A a;
    PlayerUnk148_B b;
    PlayerUnk148_C c;
    PlayerUnk148_D d;
} PlayerUnk148;

struct Player {
    // Code (Character Movement) to be executed
    PlayerCallback callback; // 0x00

    /* v4-values:
        0x00000001: Facing left
        0x00000004: In Air
        0x00000006: Jumping (-> 0x7 = Jumping & face left)
    */
    /* 0x04 */ u32 moveState;
    /* 0x08 */ u32 moveState2; // TODO: More specific name!

    u32 unkC; // Bitfield

    /* 0x10 */ s32 qWorldX;
    /* 0x14 */ s32 qWorldY;

    // Speed values.
    // Horizontal Speed has 2 values [Air/Ground]
    // (used for speeding up after hitting the ground)
    // Vertical speed only has one
    // (Since no acceleration happens after touching the ground or a platform)
    s16 qSpeedAirX; // 0x18
    s16 qSpeedAirY; // 0x1A
    s16 qSpeedGround; // 0x1C

    u16 keyInput; // 0x1E
    u16 keyInput2; // 0x20
    u16 unk22;

    /* 0x24 */ s8 spriteOffsetX;
    /* 0x25 */ s8 spriteOffsetY;
    /* 0x26 */ u8 unk26; // rotation? - old comment: maybe a bitfield (upper 2 bits is 1 value)
    /* 0x27 */ u8 layer;

    struct {
        u8 unk28;
        u8 unk29;
        /* 0x2A */ u8 character : 4; // CHARACTER_SONIC, ..., CHARACTER_AMY | 0x2A
        /* 0x2A */ u8 playerIndex : 4; // NOTE: Basically only set in Character Select and then completely unused. SA3 uses
                                       // gStageData.playerIndex instead everywhere.

        u8 partnerIndex : 2; // Index of the partner in gPlayers[] | 0x2B
        u8 someIndex : 3;
        u8 someFlag0 : 1;
        u8 someFlag1 : 1;
        u8 boostIsActive : 1;

        u8 unk2C_01 : 1; // 0x2C
        u8 unk2C_02 : 1; // 0x2C
        u8 unk2C_04 : 1;
        u8 unk2C_08 : 1;
        u8 unk2C_10 : 1;
        u8 unk2C_20 : 1;
        u8 unk2C_40 : 1; // 0x2C
        u8 unk2C_80 : 1; // 0x2C

        /* 0x2D */ u8 unk2D_0 : 4;
        /* 0x2D */ u8 ringSpeedFactor : 4; // The more rings to have, the faster you accelerate.

        // StateNum state0;    // 0x2E-0x2F
        u8 state0_subCount : 4;
        u8 state0_other : 3; // TODO: name
        u8 state0_subHighBit : 1;
        u8 SA2_LABEL(unk61) : 8;

        // NOTE: In rotating_handle.c:Task_80326D8 anim0 is divided by 86
        // TODO: Find meaning of that value!
        /* 0x30 */ EPlayerAnimStatesSA3 anim0; // Index in gUnknown_080CE7E2[charFlags.anim0][]
        /* 0x32 */ s16 anim1; // Previous value of anim0.
        /* 0x34 */ AnimId anim2; // 0x34 | Actually an animation index! | TODO: Rename anim2 -> anim

        // TODO: Rename state1 -> anim2Pattern
        u16 state1; // 0x36-0x37 | anim2Pattern
    } charFlags;

    s32 qUnk38;
    s32 qUnk3C;
    s16 timeSinceTagActionDelay;
    s16 timeSinceTagActionCharge;
    s16 unk44;
    s16 Spindash_Velocity; // 0x46
    s16 unk48;
    s16 framesInvulnerable; // 0x4A
    s16 framesInvincible; // 0x4C

    /* Not sure whether this is of type charFlags or not, but between @ _80006AE and
       _8000718 sub_8000538() takes the lower nybble of the v4E, containing the partner's
       charId
        --- UPDATE: This seems to be a frame counter of some sort?
                    If it's > 0 input is ignored if the character is on the ground and
                    tries to move left or right.
    */
    s16 unk4E;

    s16 boostEffectCounter; // 0x50

    s16 idleAndCamCounter; // 0x52 | counter until idle-animation
                           // or camera-movement when looking up/down (starts at 0x28)

    /* 0x54 */ s16 unk54;

    s8 unk56;
    s8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A; // TODO: unk5A might be an s8 ?
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    s16 timerSpeedup; // Timer countdown, while player has the Speed Shoes.
    s16 timerSlowItem; // The "Slow" item is used in Multiplayer. Music will slow down in SP if this timer is set, but its effects can only
                       // be felt in MP.
    s16 unk62;
    u16 unk64;
    s16 unk66;
    u8 unk68;
    u8 unk69;
    u8 filler6A[0x2];

    /* 0x6C */ Sprite *sprColliding; // set when interacting with some interactables

    s32 qUnk70;
    s32 qUnk74;
    s8 unk78[0x10];
    s32 unk88;

    // x8C and v90 are speed-related
    s32 unk8C; // max speed?
    s32 unk90; // acceleration?

    s32 unk94;

    u8 unk98; // is this a union?
    u8 unk99; // is this a union?
    u8 unk9A; // is this a union?
    u8 unk9B; // is this a union?

    /* 0x9C */ s16 qCamOffsetX;
    /* 0x9E */ s16 qCamOffsetY;

    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ s16 unkA2;

    u8 unkA4;
    u8 PaddingA5[0x3];

    // Maybe vA8 -> vC2 are signed?
    u32 unkA8;
    u32 unkAC;
    u32 unkB0;
    u32 unkB4;
    u32 unkB8;
    u32 unkBC;
    u16 unkC0;
    u16 unkC2;

    struct Task *unkC4[0x03]; // -> (PlayerUnkC4 *)
    struct Task *taskTagAction;
    struct Task *unkD4;
    struct Task *unkD8; // taskEffect?
    struct Task *unkDC;

    PlayerSpriteInfo *spriteInfoBody;
    PlayerSpriteInfo *spriteInfoLimbs;

    Vec2_16 unkE8;
    u8 unkEC;
    s32 qUnkF0;
    u16 palette[16];
    Sprite sprShield;

    u8 unk13C;
    u8 unk13D;

    u16 *demoplayInput_Start;
    u16 *demoplayInput_Current;

    union {
        PlayerUnk148 *ptr;
        u8 arr_u8[4];
        s16 arr_s16[2];
    } unk148;
    union {
        u8 arr_u8[4];
        s16 arr_s16[2];
    } unk14C;
};

extern Player gPlayers[NUM_MULTI_PLAYER_CHARS];

struct Struc_3001150_1C;
typedef u16 (*Struc_3001150_InputRes)(struct Struc_3001150_1C *strc, Player *partner, Player *p);
typedef bool32 (*Struc_3001150_BoolRes)(struct Struc_3001150_1C *strc, Player *partner, Player *p);
typedef struct Struc_3001150_1C {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ s16 unk2;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ u8 padd38[0x6];
    /* 0x03E */ s16 unk3E;
    /* 0x040 */ u16 unk40;
    /* 0x042 */ u16 inputBuffer[128];
    /* 0x142 */ u8 inputBufferIndex; // index of .inputBuffer[128]
    /* 0x143 */ u8 filler143[0x1];
    /* 0x144 */ Struc_3001150_InputRes func;
} Struc_3001150_1C; /* 0x148 */

typedef struct Struc_3001150_164_0 {
    s32 qWorldX;
    s32 qWorldY;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14; // TODO: Not sure if s8 or u8 type!
} Struc_3001150_164_0; /* 0x18 */

typedef struct Struc_3001150_164 {
    /* 0x000 */ Struc_3001150_164_0 unk0[32];
    /* 0x300 */ s16 unk0Index;
} Struc_3001150_164;

typedef struct Struc_3001150 {
    /* 0x008 */ s32 unk0;
    /* 0x004 */ u8 filler4[0x4];
    /* 0x008 */ s16 unk8;
    /* 0x00A */ s16 unkA;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s16 unk14;
    /* 0x016 */ s16 unk16;
    /* 0x018 */ s16 unk18;
    /* 0x01C */ Struc_3001150_1C unk1C;
    /* 0x164 */ Struc_3001150_164 unk164;
} Struc_3001150; /* 0x468 */
extern Struc_3001150 gUnknown_03001150;

typedef struct Strc_80E3254 {
    Struc_3001150_InputRes funcA;
    Struc_3001150_BoolRes funcB;
    u8 someCount;
} Strc_80E3254;

void InitializePlayer(s16 playerId);
#ifndef NON_MATCHING
bool16 IsInWater(s16 worldX, s16 worldY, s16 *outYPos);
#else
bool16 IsInWater(CamCoord worldX, CamCoord worldY, s16 *outYPos);
#endif
extern s16 sub_801480C(Player *p);
void Call__Player_8014550(Player *p);
void DemoPlayAlloc(Player *p, s16 zoneIndex);
bool32 sub_802C080(Player *p); // Player_Hurt ?
bool32 sub_802C0D4(Player *p);
void sub_8004CC8(s16 playerId);
void sub_8004D30(void);
void sub_80044CC(Player *p);
void sub_8004D68(s32 qWorldX, s32 qWorldY);
void sub_8004DD8(s32 qWorldX, s32 qWorldY);

bool32 sub_8010288(Sprite *s, s32 offsetX, s32 offsetY, s16 hbIndex, Player *p);
void sub_801038C(Player *p, u8 arg1);
s32 sub_8011BFC(u8, Player *p);

extern bool32 sub_8020700(Sprite *s, s32 worldX, s32 worldY, s16 p3, Player *p, s16 p5);
// Collision - 'p5' might be hitbox ID?
extern u32 sub_8020874(Sprite *s, s32 worldX, s32 worldY, s16 p3, Player *p, s16 p5, u8 p6);
u32 sub_8020950(Sprite *s, s32 worldX, s32 worldY, Player *p, u8 param4); // collision
bool32 sub_8020A58(Sprite *s, s16 hbIndex, s32 worldX, s32 worldY, Rect8 *param4, Player *p, u8 param6);
bool32 sub_8020CE0(Sprite *s, s32 worldX, s32 worldY, s16 hbIndex, Player *p);
bool32 sub_8020E3C(Sprite *s, s32 param1, s32 param2, s16 param3, Player *p);

void ResolvePlayerSpriteCollision(Sprite *s, Player *p);

#endif // GUARD_SA3_PLAYER_H
