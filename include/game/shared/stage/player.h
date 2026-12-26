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
    /*  -1 */ PAS__NONE = -1,
    /* 000 */ PAS__IDLE = 0,
    /* 001 */ PAS__LOOK_UP,
    /* 002 */ PAS__LOOK_DOWN,
    /* 003 */ PAS__TAG_ACTION_HOLD,
    /* 004 */ PAS__TAG_ACTION_HOLD_LOOK_UP,
    /* 005 */ PAS__TAG_ACTION_HOLD_LOOK_DOWN,
    /* 006 */ PAS__AWAIT_INPUT_A,
    /* 007 */ PAS__AWAIT_INPUT_B,
    /* 008 */ PAS__RUN,
    /* 009 */ PAS__TAG_ACTION_RUN,
    /* 010 */ PAS__SPIN_DASH,
    /* 011 */ PAS__SPIN_NEUTRAL,
    /* 012 */ PAS__TURN,
    /* 013 */ PAS__PLY_013,
    /* 014 */ PAS__PLY_014,
    /* 015 */ PAS__PLY_015,
    /* 016 */ PAS__BRAKE,
    /* 017 */ PAS__BRAKE_SLIDING,
    /* 018 */ PAS__BRAKE_TAG_ACTION,
    /* 019 */ PAS__SPIN_JUMP_A,
    /* 020 */ PAS__SPIN_JUMP_B,
    /* 021 */ PAS__JUMP_TAG_ACTION,
    /* 022 */ PAS__LANDING,
    /* 023 */ PAS__LANDING_TAG_ACTION,
    /* 024 */ PAS__FALL,
    /* 025 */ PAS__JUMP_DASH,
    /* 026 */ PAS__UNUSED__FLY_EXHAUSTED,
    /* 027 */ PAS__UNUSED__FLY_CANCEL,
    /* 028 */ PAS__NULL_28,
    /* 029 */ PAS__UNNAMED_29,
    /* 000 */ PAS__NULL_30,
    /* 031 */ PAS__NULL_31,
    /* 032 */ PAS__NULL_32,
    /* 033 */ PAS__PUSH,
    /* 034 */ PAS__EDGE_FORWARD,
    /* 035 */ PAS__EDGE_BACKWARD,
    /* 036 */ PAS__BREATHE,
    /* 037 */ PAS__ATK_NEUTRAL_A,
    /* 038 */ PAS__ATK_NEUTRAL_B,
    /* 039 */ PAS__NULL_39,
    /* 040 */ PAS__NULL_40,
    /* 041 */ PAS__NULL_41,
    /* 042 */ PAS__ATK_PIKO_PIKO,
    /* 043 */ PAS__ATK_AIR,
    /* 044 */ PAS__ATK_PIKO_PIKO_AIR,
    /* 045 */ PAS__NULL_45,
    /* 046 */ PAS__NULL_46,
    /* 047 */ PAS__ATK_AIR_2,
    /* 048 */ PAS__AWAIT_INPUT_AMY_HEARTS,
    /* 049 */ PAS__RUN_2,
    /* 050 */ PAS__IDLE_2,
    /* 051 */ PAS__NULL_51,
    /* 052 */ PAS__UNUSED__LEAP,
    /* 053 */ PAS__CURL,
    /* 054 */ PAS__WALL_SPIN_DASH,
    /* 055 */ PAS__EDGE_HOLD,
    /* 056 */ PAS__SPIN_ATTACK_2,
    /* 057 */ PAS__SPIN_ATTACK_2_2,
    /* 058 */ PAS__NULL_58,
    /* 059 */ PAS__NULL_59,
    /* 060 */ PAS__NULL_60,
    /* 061 */ PAS__NULL_61,
    /* 062 */ PAS__NULL_62,
    /* 063 */ PAS__NULL_63,
    /* 064 */ PAS__NULL_64,
    /* 065 */ PAS__NULL_65,
    /* 066 */ PAS__NULL_66,
    /* 067 */ PAS__SWIM,
    /* 068 */ PAS__FLY_CHANGE_DIR,
    /* 069 */ PAS__FLY_EXHAUSTED_2,
    /* 070 */ PAS__SWIM_DASH,
    /* 071 */ PAS__SWIM_TURN,
    /* 072 */ PAS__NULL_72,
    /* 073 */ PAS__HEAD_SLIDE,
    /* 074 */ PAS__NULL_74,
    /* 075 */ PAS__SWIM_FLOAT,
    /* 076 */ PAS__SWIM_FLOAT_TURN,
    /* 077 */ PAS__SWIM_FLOAT_LOOK_UP,
    /* 078 */ PAS__SWIM_FLOAT_MOVE,
    /* 079 */ PAS__NULL_79,
    /* 080 */ PAS__UPPER_DASH,
    /* 081 */ PAS__BOUNCE_ATTACK,
    /* 082 */ PAS__NULL_82,
    /* 083 */ PAS__NULL_83,
    /* 084 */ PAS__NULL_84,
    /* 085 */ PAS__NULL_85,
    /* 086 */ PAS__NULL_86,
    /* 087 */ PAS__NULL_87,
    /* 088 */ PAS__NULL_88,
    /* 089 */ PAS__AIR_DASH,
    /* 090 */ PAS__NULL_90,
    /* 091 */ PAS__PIGGY_BACK,
    /* 092 */ PAS__HANGING,
    /* 093 */ PAS__HANGING_TURN,
    /* 094 */ PAS__GLIDE,
    /* 095 */ PAS__GLIDE_TURN,
    /* 096 */ PAS__THROW,
    /* 097 */ PAS__NULL_97,
    /* 098 */ PAS__COMMAND_CHEESE,
    /* 099 */ PAS__COMMAND_CHEESE_AIR,
    /* 100 */ PAS__COMMAND_CHEESE_AIR_2,
    /* 101 */ PAS__UPPER_SPIN,
    /* 102 */ PAS__HIT,
    /* 103 */ PAS__DIED,
    /* 104 */ PAS__TRICK_UP,
    /* 105 */ PAS__TRICK_SIDE,
    /* 106 */ PAS__TRICK_NEUTRAL,
    /* 107 */ PAS__TRICK_DOWN,
    /* 108 */ PAS__JUMP,
    /* 109 */ PAS__CORKSCREW_RUN,
    /* 110 */ PAS__AIR_DASH_2,
    /* 111 */ PAS__GRINDING_NEUTRAL,
    /* 112 */ PAS__CORKSCREW_RUN_2,
    /* 113 */ PAS__GRINDING_BAIL_JUMP,
    /* 114 */ PAS__NULL_114,
    /* 115 */ PAS__GRINDING_2,
    /* 116 */ PAS__GRINDING_2_DASH,
    /* 117 */ PAS__GRINDING_2_SPIN,
    /* 118 */ PAS__NULL_118,
    /* 119 */ PAS__AIR_STREAM,
    /* 120 */ PAS__ROTATING_HANDLE_A,
    /* 121 */ PAS__ROTATING_HANDLE_B,
    /* 122 */ PAS__HANDLE_HANGING,
    /* 123 */ PAS__UNUSED_123,
    /* 124 */ PAS__UNUSED_124,
    /* 125 */ PAS__HANDLE_GROUND,
    /* 126 */ PAS__UNUSED_126,
    /* 127 */ PAS__BOUNCE_CAPSULE_TOP,
    /* 128 */ PAS__UNUSED_128,
    /* 129 */ PAS__CORKSCREW_RUN_3,
    /* 130 */ PAS__CORKSCREW_RUN_Y_AXIS,
    /* 131 */ PAS__SPIN_ATTACK_3,
    /* 132 */ PAS__UNUSED_132,
    /* 133 */ PAS__POLE_DANCE,
    /* 134 */ PAS__UNUSED_134,
    /* 135 */ PAS__UNUSED_135,
    /* 136 */ PAS__ICE_SLIDE,
    /* 137 */ PAS__UNKNOWN_137,
    /* 138 */ PAS__FALL_GRIP,
    /* 139 */ PAS__HIT_2,
    /* 140 */ PAS__HANGING_2,
    /* 141 */ PAS__IDLE_3,
    /* 142 */ PAS__BARREL_HANG,
    /* 143 */ PAS__FROZEN,
    /* 144 */ PAS__SP_STAGE_PILOT,
    /* 145 */ PAS__UNKNOWN_145,
    /* 146 */ PAS__SP_STAGE_IDLE,
    /* 147 */ PAS__SP_STAGE_TRIPPING,
    /* 148 */ PAS__SP_STAGE_WALK,
    /* 149 */ PAS__SP_STAGE_JUMP,
    /* 150 */ PAS__SP_STAGE_TRIPPING_2,
    /* 151 */ PAS__SP_STAGE_LAP_1_SUCCESS,
    /* 152 */ PAS__UNKNOWN_152,
    /* 153 */ PAS__SP_STAGE_LAP_2_SUCCESS,
    /* 154 */ PAS__SP_STAGE_CHAOS_EMERALD,
    /* 155 */ PAS__UNKNOWN_155,
    /* 156 */ PAS__SP_STAGE_FAILURE,
    /* 157 */ PAS__STAGE_CLEAR_NEUTRAL,
    /* 158 */ PAS__STAGE_CLEAR_GOLD,
    /* 159 */ PAS__UNKNOWN_159,
    /* 160 */ PAS__UNKNOWN_160,
    /* 161 */ PAS__BOSS_CLEAR,
    /* 162 */ PAS__SNAP,
    /* 163 */ PAS__OMOCHAO_PICK_UP,
    /* 164 */ PAS__OMOCHAO_PICK_SIT_DOWN,
    /* 165 */ PAS_SHARED_COUNT,

    // Sonic
    /* 165 */ PAS__SONIC__SOMERSAULT = PAS_SHARED_COUNT,
    /* 166 */ PAS__SONIC__ATK_NEUTRAL_B,
    /* 167 */ PAS__SONIC__ATK_AIR,
    /* 168 */ PAS__SONIC__ATK_PIKO_PIKO,
    /* 169 */ PAS__SONIC__TRICK_SIDE,
    /* 170 */ PAS__SONIC__TRICK_DOWN,
    /* 171 */ PAS__SONIC__JUMP_DASH,
    /* 172 */ PAS__SONIC__UPPER_DASH,
    /* 173 */ PAS__SONIC__TRICK_UP,
    /* 174 */ PAS__SONIC__THROW,
    /* 175 */ PAS__SONIC__GLIDE,
    /* 176 */ PAS__SONIC__GLIDE_TURN,
    /* 177 */ PAS__SONIC__GRINDING_2,
    /* 178 */ PAS__SONIC__GRINDING_2_2,
    /* 179 */ PAS__SONIC__GRINDING_2_SPIN,

    // Cream
    /* 180 */ PAS__CREAM__ATK_NEUTRAL_A,
    /* 181 */ PAS__CREAM__ATK_NEUTRAL_B,
    /* 182 */ PAS__CREAM__NULL_40,
    /* 183 */ PAS__CREAM__NULL_41,
    /* 184 */ PAS__CREAM__ATK_PIKO_PIKO,
    /* 185 */ PAS__CREAM__ATK_AIR,
    /* 186 */ PAS__CREAM__ATK_AIR_2,
    /* 187 */ PAS__CREAM__GROUND_POUND,
    /* 188 */ PAS__CREAM__FLY,
    /* 189 */ PAS__CREAM__FLY_2,
    /* 190 */ PAS__CREAM__FLY_EXHAUSTED,
    /* 191 */ PAS__CREAM__FLY_CANCEL,
    /* 192 */ PAS__CREAM__UMBRELLA_GLIDE,
    /* 193 */ PAS__CREAM__SWIM_FLOAT,
    /* 194 */ PAS__CREAM__SWIM_FLOAT_TURN,
    /* 195 */ PAS__CREAM__SWIM_FLOAT_LOOK_UP,
    /* 196 */ PAS__CREAM__SWIM_FLOAT_MOVE,
    /* 197 */ PAS__CREAM__TRICK_UP,
    /* 198 */ PAS__CREAM__TRICK_SIDE,
    /* 199 */ PAS__CREAM__THROW,
    /* 200 */ PAS__CREAM__GLIDE,
    /* 201 */ PAS__CREAM__GLIDE_TURN,

    // Tails
    /* 202 */ PAS__TAILS__ATK_NEUTRAL_A,
    /* 203 */ PAS__TAILS__ATK_NEUTRAL_B,
    /* 204 */ PAS__TAILS__ATK_PIKO_PIKO,
    /* 205 */ PAS__TAILS__ATK_AIR,
    /* 206 */ PAS__TAILS__FLY,
    /* 207 */ PAS__TAILS__FLY_TURN,
    /* 208 */ PAS__TAILS__FLY_EXHAUSTED,
    /* 209 */ PAS__TAILS__UNNAMED_29,
    /* 210 */ PAS__TAILS__UNNAMED_29_2,
    /* 211 */ PAS__TAILS__NULL_30,
    /* 212 */ PAS__TAILS__BOXING_GLOVES_AIR,
    /* 213 */ PAS__TAILS__ATK_PIKO_PIKO_AIR,
    /* 214 */ PAS__TAILS__SWIM,
    /* 215 */ PAS__TAILS__FLY_CHANGE_DIR,
    /* 216 */ PAS__TAILS__FLY_EXHAUSTED_2,
    /* 217 */ PAS__TAILS__SWIM_DASH,
    /* 218 */ PAS__TAILS__SWIM_TURN,
    /* 219 */ PAS__TAILS__TRICK_UP,
    /* 220 */ PAS__TAILS__TRICK_SIDE,
    /* 221 */ PAS__TAILS__TRICK_DOWN,
    /* 222 */ PAS__TAILS__NULL_85,
    /* 223 */ PAS__TAILS__THROW,
    /* 224 */ PAS__TAILS__GLIDE,
    /* 225 */ PAS__TAILS__GLIDE_TURN,

    // Knuckles
    /* 226 */ PAS__KNUCKLES__ATK_NEUTRAL_A,
    /* 227 */ PAS__KNUCKLES__ATK_NEUTRAL_B,
    /* 228 */ PAS__KNUCKLES__SPIRAL_UPPER,
    /* 229 */ PAS__KNUCKLES__DRILL_CLAW,
    /* 230 */ PAS__KNUCKLES__ATK_PIKO_PIKO,
    /* 231 */ PAS__KNUCKLES__GLIDE,
    /* 232 */ PAS__KNUCKLES__GLIDE_TURN,
    /* 233 */ PAS__KNUCKLES__GLIDE_LAND,
    /* 234 */ PAS__KNUCKLES__GLIDE_GROUND_SLIDE,
    /* 235 */ PAS__KNUCKLES__ATK_AIR_PUNCH,
    /* 236 */ PAS__KNUCKLES__ATK_AIR_PUNCH_2,
    /* 237 */ PAS__KNUCKLES__KNUCKLEHEAD,
    /* 238 */ PAS__KNUCKLES__WALL_ATTACH,
    /* 239 */ PAS__KNUCKLES__WALL_CLIMB,
    /* 240 */ PAS__KNUCKLES__SWIM_FLOAT,
    /* 241 */ PAS__KNUCKLES__SWIM_FLOAT_TURN,
    /* 242 */ PAS__KNUCKLES__SWIM_FLOAT_LOOK_UP,
    /* 243 */ PAS__KNUCKLES__SWIM_MOVE,
    /* 244 */ PAS__KNUCKLES__WALL_SPIN_DASH,
    /* 245 */ PAS__KNUCKLES__WALL_CLIMB_2,
    /* 246 */ PAS__KNUCKLES__OUTLIER_SPIN,

    // Amy
    /* 247 */ PAS__AMY__SPIN_DASH_CHARGE,
    /* 248 */ PAS__AMY__LEAP,
    /* 249 */ PAS__AMY__AWAIT_INPUT_AMY_HEARTS,
    /* 250 */ PAS__AMY__RUN_2,
    /* 251 */ PAS__AMY__IDLE_2,
    /* 252 */ PAS__AMY__JUMP,
    /* 253 */ PAS__AMY__AIR_DASH,
    /* 254 */ PAS__AMY__ATK_PIKO_PIKO,
    /* 255 */ PAS__AMY__BIG_HAMMER_ATTACK,
    /* 256 */ PAS__AMY__TRICK_DOWN,
    /* 257 */ PAS__AMY__HEAD_SLIDE,
    /* 258 */ PAS__AMY__FRONT_FLIP,
    /* 259 */ PAS__AMY__MIDAIR_HAMMER_JUMP,
    /* 260 */ PAS__AMY__HAMMER_JUMP,
    /* 261 */ PAS__AMY__UNUSED_JUMP,
    /* 262 */ PAS__AMY__FLOATING_FALL,
    /* 263 */ PAS__AMY__TRICK_UP,
    /* 264 */ PAS__AMY__TRICK_SIDE,
    /* 265 */ PAS__AMY__THROW,
    /* 266 */ PAS__AMY__GLIDE,
    /* 267 */ PAS__AMY__GLIDE_TURN,
    /* 268 */ PAS__AMY__ATK_PIKO_PIKO_2,
    /* 269 */ PAS__AMY__HAMMER_SPRING,

    // Super Sonic
    /* 270 */ PAS__SUPER_SONIC__MOVE_0,
    /* 271 */ PAS__SUPER_SONIC__MOVE_1,
    /* 272 */ PAS__SUPER_SONIC__MOVE_2,
    /* 273 */ PAS__SUPER_SONIC__MOVE_3,
    /* 274 */ PAS__SUPER_SONIC__MOVE_4,
    /* 275 */ PAS__SUPER_SONIC__MOVE_5,
    /* 276 */ PAS__SUPER_SONIC__MOVE_6,
    /* 277 */ PAS__SUPER_SONIC__MOVE_7,
    /* 278 */ PAS__SUPER_SONIC__MOVE_8,
    /* 279 */ PAS__SUPER_SONIC__MOVE_9,
    /* 280 */ PAS__SUPER_SONIC__MOVE_10,
    /* 281 */ PAS__SUPER_SONIC__MOVE_11,
    /* 282 */ PAS__SUPER_SONIC__MOVE_12,
    /* 283 */ PAS__SUPER_SONIC__MOVE_13,
    /* 284 */ PAS__SUPER_SONIC__MOVE_14,
    /* 285 */ PAS__SUPER_SONIC__MOVE_15,
    /* 286 */ PAS__SUPER_SONIC__MOVE_16,
    /* 287 */ PAS__SUPER_SONIC__MOVE_17,
    /* 288 */ PAS__SUPER_SONIC__MOVE_18,
    /* 289 */ PAS__SUPER_SONIC__MOVE_19,
    /* 290 */ PAS__SUPER_SONIC__TAG_ACTION_0,
    /* 291 */ PAS__SUPER_SONIC__TAG_ACTION_1,
    /* 292 */ PAS__SUPER_SONIC__PARALYSED,

    // Super Sonic Transform
    /* 293 */ PAS__SUPER_SONIC__TRANSFORMATION_0,
    /* 294 */ PAS__SUPER_SONIC__TRANSFORMATION_1,
    /* 295 */ PAS__SUPER_SONIC__TRANSFORMATION_2,
    /* 296 */ PAS__SUPER_SONIC__TRANSFORMATION_3,
    /* 297 */ PAS__SUPER_SONIC__TRANSFORMATION_4,
    /* 298 */ PAS__SUPER_SONIC__TRANSFORMATION_5,
    /* 299 */ PAS__SUPER_SONIC__TRANSFORMATION_6,

    // Neo Eggmobile
    /* 300 */ PAS__NEO_EGGMOBILE__A,
    /* 301 */ PAS__NEO_EGGMOBILE__B,
    /* 302 */ PAS__NEO_EGGMOBILE__C,
    /* 303 */ PAS__NEO_EGGMOBILE__D,
    /* 304 */ PAS__NEO_EGGMOBILE__E,
    /* 305 */ PAS__NEO_EGGMOBILE__F,
    /* 306 */ PAS__NEO_EGGMOBILE__G,
    /* 307 */ PAS__NEO_EGGMOBILE__H,

    /* 308 */ PAS_COUNT
} EPlayerAnimStatesSA3;

// PDA_NONE:              No effects. Only set when Player and Partner are the same Character.
// PDA_RING_SPEED_FACTOR: Faster acceleration once more rings get collected. (Player_SetRingSpeedFactor() for details)
// PDA_2:                 ???
// PDA_4:                 ???
// PDA_8:                 ???
// PDA_10:                ???
// PDA_20:                ???
// PDA_SPIN_JUMP:         Curl into a ball when jumping
// PDA_80:                ???
// PDA_100:               ???
// PDA_200:               ???
// PDA_400:               ???
// PDA_800:               ???
// PDA_1000:              ???
// PDA_2000:              ???
// PDA_4000:              ???
// PDA_8000:              ???
// PDA_10000:             ???
// PDA_20000:             ???
// PDA_40000:             ???
// PDA_80000:             ???
// PDA_100000:            ???
// PDA_200000:            ???
// PDA_400000:            ???
// PDA_800000:            ???
// PDA_1000000:           ???
// PDA_2000000:           ???
// PDA_4000000:           ???
// PDA_8000000:           ???
// PDA_10000000:          ???
// PDA_20000000:          ???
// PDA_40000000:          ???
// PDA_80000000:          ???
typedef enum {
    PDA_NONE = 0,
    PDA_RING_SPEED_FACTOR = 0x1,
    PDA_2 = 0x2,
    PDA_4 = 0x4,
    PDA_8 = 0x8,
    PDA_10 = 0x10,
    PDA_20 = 0x20,
    PDA_SPIN_JUMP = 0x40,
    PDA_80 = 0x80,
    PDA_100 = 0x100,
    PDA_200 = 0x200,
    PDA_400 = 0x400,
    PDA_800 = 0x800,
    PDA_1000 = 0x1000,
    PDA_2000 = 0x2000,
    PDA_4000 = 0x4000, // Amy+Knuckles: Mid-Air Hammer Attack
    PDA_8000 = 0x8000, // Amy+Tails:    Mid-Air Hammer Jump
    PDA_10000 = 0x10000,
    PDA_20000 = 0x20000,
    PDA_40000 = 0x40000,
    PDA_80000 = 0x80000,
    PDA_100000 = 0x100000,
    PDA_200000 = 0x200000,
    PDA_400000 = 0x400000,
    PDA_800000 = 0x800000,
    PDA_1000000 = 0x1000000,
    PDA_2000000 = 0x2000000,
    PDA_4000000 = 0x4000000,
    PDA_8000000 = 0x8000000,
    PDA_10000000 = 0x10000000,
    PDA_20000000 = 0x20000000,
    PDA_40000000 = 0x40000000,
    PDA_80000000 = 0x80000000
} EPartnerDependendActions;

// Default bits for the following Player-Partner combinations:
// Player: Sonic
#define PDAS_SONIC_SONIC    (PDA_NONE)
#define PDAS_SONIC_CREAM    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_SPIN_JUMP | PDA_100 | PDA_200 | PDA_40000)
#define PDAS_SONIC_TAILS    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_SPIN_JUMP | PDA_800000)
#define PDAS_SONIC_KNUCKLES (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_8 | PDA_SPIN_JUMP | PDA_8000 | PDA_10000 | PDA_20000)
#define PDAS_SONIC_AMY      (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_8 | PDA_10 | PDA_2000 | PDA_4000)
// Player: Cream
#define PDAS_CREAM_SONIC    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_8 | PDA_SPIN_JUMP | PDA_100 | PDA_8000 | PDA_80000)
#define PDAS_CREAM_CREAM    (PDA_NONE)
#define PDAS_CREAM_TAILS    (PDA_2 | PDA_SPIN_JUMP | PDA_80 | PDA_4000)
#define PDAS_CREAM_KNUCKLES (PDA_2 | PDA_10 | PDA_SPIN_JUMP | PDA_80 | PDA_100 | PDA_4000 | PDA_8000)
#define PDAS_CREAM_AMY      (PDA_2 | PDA_8 | PDA_10 | PDA_100 | PDA_2000 | PDA_4000 | PDA_20000 | PDA_800000)
// Player: Tails
#define PDAS_TAILS_SONIC    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_SPIN_JUMP | PDA_200000 | PDA_800000)
#define PDAS_TAILS_CREAM    (PDA_2 | PDA_SPIN_JUMP | PDA_100 | PDA_200 | PDA_200000)
#define PDAS_TAILS_TAILS    (PDA_NONE)
#define PDAS_TAILS_KNUCKLES (PDA_2 | PDA_8 | PDA_SPIN_JUMP | PDA_80 | PDA_8000 | PDA_400000)
#define PDAS_TAILS_AMY      (PDA_2 | PDA_8 | PDA_10 | PDA_80 | PDA_100 | PDA_2000 | PDA_4000 | PDA_200000)
// Player: Knuckles
#define PDAS_KNUCKLES_SONIC    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_SPIN_JUMP | PDA_100 | PDA_800 | PDA_100000)
#define PDAS_KNUCKLES_CREAM    (PDA_2 | PDA_SPIN_JUMP | PDA_80 | PDA_400 | PDA_800 | PDA_100000)
#define PDAS_KNUCKLES_TAILS    (PDA_2 | PDA_8 | PDA_SPIN_JUMP | PDA_80 | PDA_100 | PDA_800 | PDA_100000)
#define PDAS_KNUCKLES_KNUCKLES (PDA_NONE)
#define PDAS_KNUCKLES_AMY      (PDA_2 | PDA_8 | PDA_10 | PDA_80 | PDA_1000 | PDA_2000 | PDA_4000 | PDA_20000 | PDA_100000)
// Player: Amy
#define PDAS_AMY_SONIC    (PDA_RING_SPEED_FACTOR | PDA_2 | PDA_8 | PDA_10 | PDA_100 | PDA_2000 | PDA_4000 | PDA_SPIN_JUMP | 0x20000)
#define PDAS_AMY_CREAM    (PDA_4 | PDA_8 | PDA_10 | PDA_80 | PDA_100 | PDA_2000 | PDA_4000 | PDA_800000)
#define PDAS_AMY_TAILS    (PDA_4 | PDA_8 | PDA_10 | PDA_80 | PDA_100 | PDA_2000 | PDA_8000)
#define PDAS_AMY_KNUCKLES (PDA_2 | PDA_4 | PDA_20 | PDA_2000 | PDA_4000 | PDA_20000)
#define PDAS_AMY_AMY      (PDA_NONE)
// Single Pak Multiplayer:
#define PDAS_MP_SINGLEPAK (PDA_2 | PDA_SPIN_JUMP)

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

typedef enum {
    /* 0x00 */ SS_DIR_RIGHT,
    /* 0x01 */ SS_DIR_DOWN_RIGHT,
    /* 0x02 */ SS_DIR_DOWN,
    /* 0x03 */ SS_DIR_DOWN_LEFT,
    /* 0x04 */ SS_DIR_LEFT,
    /* 0x05 */ SS_DIR_UP_LEFT,
    /* 0x06 */ SS_DIR_UP,
    /* 0x07 */ SS_DIR_UP_RIGHT,
    /* 0x08 */ SS_DIR_COUNT,
} ESuperSonicDirections;

// TODO: Could these be the character flags in SA3?
typedef struct PlayerUnk148_A {
    s16 unk0;
    s16 unk2;
    ESuperSonicDirections dir;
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
    EPlayerAnimStatesSA3 stateId;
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
    /* 0x08 */ u32 prevMoveState;

    EPartnerDependendActions actions;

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
        /* 0x2D */ u8 ringSpeedFactor : 4; // The more rings you have, the faster you accelerate.

        // StateNum state0;    // 0x2E-0x2F
        u8 runPattern : 4;
        u8 state0_other : 3; // TODO: name
        u8 state0_subHighBit : 1;
        u8 SA2_LABEL(unk61) : 8;

        // NOTE: In rotating_handle.c:Task_80326D8 stateId is divided by 86
        // TODO: Find meaning of that value!
        /* 0x30 */ EPlayerAnimStatesSA3 stateId; // Index in gUnknown_080CE7E2[charFlags.stateId][]
        /* 0x32 */ EPlayerAnimStatesSA3 prevStateId; // Previous value of stateId.
        /* 0x34 */ AnimId anim; // Actually an animation index
        /* 0x36 */ u16 animPattern;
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
