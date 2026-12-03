#ifndef GUARD_ANIMATIONS_SA3_H
#define GUARD_ANIMATIONS_SA3_H

/* Collection of animation indices for Sonic Advance 3.
 * - By JaceCear
 */
#include "constants/anim_sizes.h"

// "x_PROJ" means "projectile belonging to x"

#define ANIM_SONIC_IDLE    0
#define ANIM_CREAM_IDLE    163
#define ANIM_TAILS_IDLE    326
#define ANIM_KNUCKLES_IDLE 489
#define ANIM_AMY_IDLE      652
#define ANIM_CHEESE_IDLE   815

#define CHAR_ANIM_SPIN_NEUTRAL 11 // Contains ears of Tails|Cream in variant 1
#define CHAR_ANIM_SPIN_ATTACK  43

#define CHAR_ANIM_ATK_DOWN_B 107

#define CHAR_ANIM_POLE_DANCE      133
#define CHAR_ANIM_PERSPECTIVE_RUN 161 // Char running front-facing, sidewards-facing AND back-facing

#define ANIM_CHEESE_BOSS_DEFEAT 825

// Rescued animals
#define ANIM_ANIMAL 840

// UI elements etc.
#define ANIM_CHAOS_EMERALD_BIG 854
#define ANIM_ARROWUP           855

#define ANIM_856             856
#define ANIM_857             857
#define ANIM_CHAOMAP_EMERALD 858

#define ANIM_ACT_EMBLEM 860
/*ANIM_ACT_EMBLEM:
    0="ACT 01"
    1="ACT 02"
    2="ACT 03"
    3="ACT 04"
    4="VS BOSS"
*/

#define ANIM_CHARACTER_NAMES 861
/*ANIM_CHARACTER_NAMES:
    0="SONIC"
*/

#define ANIM_ACT_MEDALS 862
/*ANIM_ACT_MEDALS:
    0=Gold
    1=Silver
    2=Bronze
*/

#define ANIM_ACT_NAMES_JP 863
// 864: White ???
#define ANIM_ACT_NAMES_ENG 865

// Interactables
#define ANIM_SPRING                    866
#define ANIM_DASH_RING                 867
#define ANIM_BOOSTER                   868
#define ANIM_SPIKES                    869
#define ANIM_RAMP                      870
#define ANIM_PLATFORM_1_1              871
#define ANIM_ZONE_WARP                 872
#define ANIM_BOUNCY_BAR                873
#define ANIM_ROTATING_HANDLE           874
#define ANIM_CHECKPOINT                875
#define ANIM_LIFT                      876
#define ANIM_PLATFORM_CRUMBLING_1      877
#define ANIM_TRAMPOLINE                878
#define ANIM_BUTTON_BLUE               879
#define ANIM_BUTTON_SPRING_1           880 // Has both the spring and the Red Button GFX
#define ANIM_BREAKABLE_WALL_1          881
#define ANIM_DECO_ROCK                 882
#define ANIM_FLAT_SPRING               883
#define ANIM_PLATFORM_RAISING_WHEEL    884 // 0: Still, 1: Rotating, 2: Platform
#define ANIM_SEESAW_1                  885
#define ANIM_ACCORDION_SPRING_2        886
#define ANIM_PLATFORM_WIDE_2_1         887
#define ANIM_PLATFORM_TALL_2_1         888
#define ANIM_PLATFORM_2                889
#define ANIM_PLATFORM_TALL_2_2         890
#define ANIM_BUNGEE_CORD               891
#define ANIM_SUNSET_BRIDGE             892
#define ANIM_PLATFORM_2_2              893
#define ANIM_WAGGLE_COIL               894
#define ANIM_BREAKABLE_WALL_2          895
#define ANIM_PLATFORM_CRUMBLING_2      896
#define ANIM_PLATFORM_SH               897
#define ANIM_PLATFORM_ON_A_PATH_3      898
#define ANIM_BREAKABLE_WALL_3          899
#define ANIM_PLATFORM_3_0              900
#define ANIM_SUCTION_3_VERTICAL        901
#define ANIM_SUCTION_3_HORIZONTAL      902
#define ANIM_DEATH_CRUSHER_SPIKED      903
#define ANIM_DEATH_CRUSHER_NO_LED      904
#define ANIM_DEATH_CRUSHER             905
#define ANIM_PLATFORM_CRUMBLING_3_IDLE 906 // Might instead be ANIM_PLATFORM_FALLING_3 ?
#define ANIM_PLATFORM_CRUMBLING_3      907
#define ANIM_PROPELLER_BUTTON_PLATFORM 908
#define ANIM_PLATFORM_SQUARE_3         909
#define ANIM_WATER_CANNON              910
#define ANIM_FACTORY_RING              911
#define ANIM_SPECIAL_SPRING            912
#define ANIM_BONUS_UFO                 913
#define ANIM_BONUS_UFO_RAY             914
#define ANIM_ROCKET                    915
#define ANIM_FERRIS_WHEEL              916
#define ANIM_TOY_BALLOON               917
#define ANIM_SPRING_IN_A_BOX           918
#define ANIM_PANDA_CART                919
#define ANIM_PENDULUM                  920
#define ANIM_PLATFORM_SPIKED           921
#define ANIM_ICE_SPIKE                 922
#define ANIM_ICE_LAUNCHER              923
#define ANIM_WINDUP_BLOCK              924
#define ANIM_MINECART                  925
#define ANIM_AIR_BUBBLES               926
#define ANIM_ATTACHED_PLATFORM         927
#define ANIM_GONDOLA                   928
#define ANIM_BOULDER                   929
#define ANIM_CLOSING_WALL              930
#define ANIM_UFO_PLATFORM              931
#define ANIM_PLATFORM_CA               932
#define ANIM_FALL_PLATFORM_CA          933
#define ANIM_WATER_CANNON_SPLASH       934
#define ANIM_PLATFORM_CRUMBLING_7      935
#define ANIM_SPRING_6                  936
#define ANIM_PLATFORM_BOSS_6           937 // TODO: Is it used elsewhere?
#define ANIM_PLATFORM_CRUMBLING_6      938
#define ANIM_SPRING_PLATFORM_6         939

#define ANIM_MAZE 940
/* ANIM_MAZE:
    0=Std
    1=Blink Left
    2=Blink Right
    3=Downward std
    6=Corner
    7=Un-Launcher
*/

#define ANIM_ACCORDION_SPRING_6   941
#define ANIM_PLATFORM_ON_A_PATH_6 942
#define ANIM_PENDULUM_CYBER       943
#define ANIM_MUD_FX               945

#define ANIM_GOAL_RING                 948
#define ANIM_SUCTION_VERTICAL          949
#define ANIM_SUCTION_HORIZONTAL        950
#define ANIM_PLATFORM_CRUMBLING_4      951
#define ANIM_PLATFORM_CRUMBLING_5      952
#define ANIM_BREAKABLE_WALL_4          953
#define ANIM_BREAKABLE_WALL_5          954
#define ANIM_SUCTION_STREAM_HORIZONTAL 955
#define ANIM_SUCTION_STREAM_VERTICAL   956
#define ANIM_PLATFORM_5_1              957
#define ANIM_PLATFORM_5_2              958
#define ANIM_BOSS_7_WIDE_PLATFORM      959
#define ANIM_BOSS_7_NARROW_PLATFORM    961
#define ANIM_BOSS_7_TUNNEL             962
#define ANIM_PLATFORM_4_1              963
#define ANIM_PLATFORM_SQUARE_4         964
#define ANIM_965                       965
#define ANIM_BREAKABLE_WALL_6          966
#define ANIM_PLATFORM_CRUMBLE_6        967
#define ANIM_SEESAW_3                  968
#define ANIM_WINDUP_BLOCK_7            969
#define ANIM_WATER_RUNNING_PARTICLES   972
#define ANIM_WATER_SURFACE             973
#define ANIM_PLATFORM_TS               974
#define ANIM_TOY_BALLOON_POPPED        976
#define ANIM_OMOCHAO0                  977
#define ANIM_OMOCHAO1                  978
#define ANIM_OMOCHAO2                  979
#define ANIM_OMOCHAO3                  980
#define ANIM_OMOCHAO4                  981
#define ANIM_OMOCHAO5                  982
#define ANIM_ACT_RING                  983
/* ANIM_ACT_RINGS:
    0=Act 1
    1=Act 2
    2=Act 3
    3=Crown (completed stage)
*/

#define ANIM_SPRING_PLATFORM_4        984
#define ANIM_SLOW_LIFT_7              986
#define ANIM_SPRING_4                 987
#define ANIM_SPIKES_4                 988
#define ANIM_PLATFORM_WITH_SWITCH_W02 989
#define ANIM_PLATFORM_WITH_SWITCH_W03 990
#define ANIM_PLATFORM_WITH_SWITCH_W04 991
#define ANIM_PLATFORM_WITH_SWITCH_W05 992
#define ANIM_PLATFORM_WITH_SWITCH_W06 993
#define ANIM_PLATFORM_WITH_SWITCH_W07 994
#define ANIM_BUTTON_SPRING_6          995

#define ANIM_FINALZONE_RING 996
#define ANIM_PLATFORM_BONUS 997

// ANIM_MUD_FX with lighter colors, only used in Chaos Angel
#define ANIM_MUD_FX_CHAOS_ANGEL 999

#define ANIM_CHAO_NEUTRAL  1001
#define ANIM_CHAO_UNSURE   1002
#define ANIM_CHAO_LOOK_OUT 1003
#define ANIM_CHAO_SITTING  1004
#define ANIM_CHAO_STANDING 1005
#define ANIM_CHAO_WALKING  1006
// Variant 0: PRESS START
// Variant 1: GBA COLOR SETTING
// Variant 2: GBA SP COLOR SETTING
#define ANIM_TITLE_PRESS_START_JP 1007
#define ANIM_TITLE_COPYRIGHT      1008
// Variant 0: PRESS START
// Variant 1: GBA COLOR SETTING
// Variant 2: GBA SP COLOR SETTING
#define ANIM_TITLE_PRESS_START_EN 1009
#define ANIM_TITLE_PRESS_START_DE 1010
#define ANIM_TITLE_PRESS_START_FR 1011
#define ANIM_TITLE_PRESS_START_ES 1012
#define ANIM_TITLE_PRESS_START_IT 1013

#define ANIM_STAGE_NOTIF_TEXT_A 1028
#define ANIM_STAGE_NOTIF_TEXT_B 1029

#define ANIM_STAGE_NOTIF_TEXT_C 1041
#define ANIM_UI_PROMPT_BUTTON   1042

#define ANIM_SOUNDTEST_DIGITS  1043
#define ANIM_SOUNDTEST_WHEEL   1044
#define ANIM_SOUNDTEST_PLAY    1045
#define ANIM_SOUNDTEST_STOP_EN 1046
#define ANIM_SOUNDTEST_BACK_EN 1047
#define ANIM_SOUNDTEST_STOP_FR 1046
#define ANIM_SOUNDTEST_BACK_FR 1047
#define ANIM_SOUNDTEST_STOP_DE 1046
#define ANIM_SOUNDTEST_BACK_DE 1047
#define ANIM_SOUNDTEST_STOP_ES 1046
#define ANIM_SOUNDTEST_BACK_ES 1047
#define ANIM_SOUNDTEST_STOP_IT 1046
#define ANIM_SOUNDTEST_BACK_IT 1047

#define ANIM_SP_STAGE_RING_COLLECT_EFFECT 1116
#define ANIM_SP_STAGE_RING                1117

#define ANIM_SP_STAGE_TXT_SPECIAL_STAGE 1120
#define ANIM_ASCII                      1122

#define ANIM_ASCII_FIRST_CHAR '!'

#define ANIM_ASCII_YEN       '\\'
#define ANIM_ASCII_CHAR(c)   ((c)-ANIM_ASCII_FIRST_CHAR + 1)
#define ANIM_NUM_ASCII_CHARS 94

#define ANIM_SP_STAGE_MULTIPLIER            1123
#define ANIM_SP_STAGE_RING_COUNTER_BACKDROP 1124
#define ANIM_SP_STAGE_UI_EMERALD_NONE       1125
#define ANIM_SP_STAGE_UI_EMERALD_RED        1126
#define ANIM_SP_STAGE_UI_EMERALD_BLUE       1127
#define ANIM_SP_STAGE_UI_EMERALD_YELLOW     1128
#define ANIM_SP_STAGE_UI_EMERALD_GREEN      1129
#define ANIM_SP_STAGE_UI_EMERALD_WHITE      1130
#define ANIM_SP_STAGE_UI_EMERALD_CYAN       1131
#define ANIM_SP_STAGE_UI_EMERALD_PURPLE     1132
#define ANIM_SP_STAGE_UI_RESULT_MESSAGES    1133
#define ANIM_SP_STAGE_UI_CHARACTER_NAMES    1134
#define ANIM_SP_STAGE_UI_CLOCK              1135
#define ANIM_PALETTE_SP_STAGE_1136          1136
#define ANIM_SP_STAGE_START                 1137
#define ANIM_SP_STAGE_BONUSES               1138
#define ANIM_SP_STAGE_IRON_BALL             1139
#define ANIM_SP_STAGE_MISSILE_BADNIK_PROJ   1140
#define ANIM_SP_STAGE_RING_BOOSTER          1141 // NOTE: Official(?) name, via Sonic Retro
#define ANIM_SP_STAGE_MISSILE_BADNIK        1142
#define ANIM_SP_STAGE_NOTIF_DIGITS          1143
#define ANIM_SP_STAGE_NOTIF                 1144
#define ANIM_SP_STAGE_EMERALD               1145
#define ANIM_SP_STAGE_EXPLOSION             1146

#define ANIM_SP_STAGE_DISCLAIMERS  1153
#define ANIM_BONUS_CAPSULE         1154
#define ANIM_BONUS_CAPSULE_POINTS  1155
#define ANIM_BONUS_CAPSULE_SWITCH  1156
#define ANIM_BONUS_UI_EXCLAMATION  1157
#define ANIM_BONUS_UI_COUNTDOWN    1158
#define ANIM_BONUS_UI_TIMER_DIGITS 1159
#define ANIM_BONUS_UI_SCORE        1160
#define ANIM_BONUS_UI_FLOWER       1163
#define ANIM_BONUS_UI_BAR          1164
#define ANIM_BONUS_UI_X            1165

// SA3 - Enemies
#define ANIM_SPINNER     1166
#define ANIM_CONDOR      1167
#define ANIM_AKATENTO    1168
#define ANIM_AOTENTO     1169
#define ANIM_CONDOR_PROJ 1170
#define ANIM_APE         1171

#define ANIM_FROG          1173
#define ANIM_MINIMOLE      1174
#define ANIM_BUZZER        1175
#define ANIM_BUZZER_PROJ   1176
#define ANIM_JOUSUN        1177 /* Green Plane */
#define ANIM_TAKKON        1178 /* Red Octopus */
#define ANIM_UUTSUBO       1179 /* Yellow Eel */
#define ANIM_TAKKON_PROJ   1180
#define ANIM_BUBU          1181
#define ANIM_GAOGAO        1182
#define ANIM_GUARD         1183
#define ANIM_GUARD_PROJ    1184
#define ANIM_JUGGLING      1185
#define ANIM_JUGGLING_PROJ 1186

#define ANIM_GINPE       1187 /* Penguin */
#define ANIM_GINPE_PROJ  1188
#define ANIM_PUFFER      1189
#define ANIM_PUFFER_PROJ 1190

// Crab with spin projectile (which isn't its own anim?)
#define ANIM_YADOKKA                    1191
#define ANIM_SNOWMAN                    1192
#define ANIM_SNOWMAN_PROJ               1193
#define ANIM_KYACCHAA                   1194 /* Spider */
#define ANIM_KYACCHAA_PROJ              1195
#define ANIM_GURUGURU                   1196
#define ANIM_KAMAKI                     1197 /* Mantis */
#define ANIM_KAMAKI_PROJ                1198
#define ANIM_CLAMP                      1199
#define ANIM_CLAMP_PROJ                 1200
#define ANIM_MARRUN                     1201
#define ANIM_MUUGADEN                   1202
#define ANIM_MUUGADEN_PART              1203
#define ANIM_MUUGADEN_PROJ              1204
#define ANIM_BOSS_1_GROUND_PLATE        1205
#define ANIM_BOSS_1_HAMMER_HEAD         1206
#define ANIM_BOSS_1_JOINT               1207
#define ANIM_BOSS_1_COCKPIT             1208
#define ANIM_PALETTE_BOSS_1_HAMMER_HIT  1209
#define ANIM_PALETTE_BOSS_1_COCKPIT_HIT 1210
#define ANIM_PALETTE_BOSS_1_MACHINE_HIT 1211

#define ANIM_BOSS_2_EGGMAN                1213
#define ANIM_PALETTE_BOSS_2_A             1214
#define ANIM_PALETTE_BOSS_2_B             1215
#define ANIM_BOSS_3_COCKPIT               1216
#define ANIM_BOSS_3_DISC                  1217
#define ANIM_BOSS_3_SCREW                 1218
#define ANIM_BOSS_3_ANKLE                 1219
#define ANIM_BOSS_3_FOOT                  1220
#define ANIM_BOSS_3_PROJ                  1221
#define ANIM_BOSS_3_EGGMAN                1222
#define ANIM_PALETTE_BOSS_3_A             1223
#define ANIM_PALETTE_BOSS_3_B             1224
#define ANIM_BOSS_4_BOX                   1225
#define ANIM_BOSS_4_LID                   1226
#define ANIM_BOSS_4_COCKPIT               1227
#define ANIM_BOSS_4_GEMERL_MISSILE        1228
#define ANIM_BOSS_4_GEMERL_IMPACT         1229
#define ANIM_BOSS_4_ARROW                 1230
#define ANIM_BOSS_4_GEMERL_MACE           1231
#define ANIM_BOSS_4_GEMERL_MACE_NODE      1232
#define ANIM_BOSS_4_CLOWN_FACE            1233
#define ANIM_BOSS_4_CLOWN_COUPLING        1234
#define ANIM_BOSS_4_CLOWN_NECK            1235
#define ANIM_BOSS_4_CONFETTI              1236
#define ANIM_PALETTE_BOSS_4_A             1237
#define ANIM_PALETTE_BOSS_4_B             1238
#define ANIM_BOSS_5_COCKPIT               1239
#define ANIM_BOSS_5_MACE                  1240
#define ANIM_BOSS_5_MACE_NODE             1241
#define ANIM_BOSS_5_GEAR                  1242
#define ANIM_BOSS_5_RAIL                  1243
#define ANIM_BOSS_5_EGGMAN                1244
#define ANIM_PALETTE_BOSS_5_A             1245
#define ANIM_PALETTE_BOSS_5_B             1246
#define ANIM_BOSS_5_FALLING_PLATFORM      1247
#define ANIM_BOSS_6_COCKPIT               1248
#define ANIM_BOSS_6_GEMERL                1249
#define ANIM_BOSS_6_SHIELDING             1250
#define ANIM_BOSS_6_HOSE                  1251
#define ANIM_BOSS_6_BALL                  1252
#define ANIM_BOSS_6_EGGMAN                1253
#define ANIM_PALETTE_BOSS_6_A             1254
#define ANIM_PALETTE_BOSS_6_B             1255
#define ANIM_BOSS_7_COCKPIT               1256
#define ANIM_BOSS_7_GEMERL                1257
#define ANIM_BOSS_7_RAIL_CHAIN            1258
#define ANIM_BOSS_7_EGGMAN_ROTATED        1259
#define ANIM_BOSS_7_EGGMAN                1260
#define ANIM_BOSS_7_EGGMAN_Y_FLIPPED      1261
#define ANIM_PALETTE_BOSS_7_A             1262
#define ANIM_PALETTE_BOSS_7_B             1263
#define ANIM_BOSS_FINAL_PROJ              1264
#define ANIM_BOSS_FINAL_HAND              1265
#define ANIM_BOSS_FINAL_GLASS             1266
#define ANIM_BOSS_FINAL_EGGMAN            1267
#define ANIM_PALETTE_BOSS_FINAL_A         1268
#define ANIM_PALETTE_BOSS_FINAL_B         1269
#define ANIM_BOSS_FINAL_EXPLOSION         1270
#define ANIM_NEO_EGGMOBILE                1271
#define ANIM_EGGMAN_SIDE                  1272
#define ANIM_EXPLOSION_1273               1273
#define ANIM_BOSS_DEBRIS_A                1274
#define ANIM_BOSS_DEBRIS_B                1275
#define ANIM_BOSS_DEBRIS_C                1276
#define ANIM_BOSS_EXTRA_BODY              1277 // Ultimate Gemerl
#define ANIM_BOSS_EXTRA_CLAW              1278
#define ANIM_BOSS_EXTRA_ARM_NODE          1279
#define ANIM_BOSS_EXTRA_MISSILE           1280
#define ANIM_BOSS_EXTRA_MISSILE_EXPLOSION 1281
#define ANIM_PALETTE_BOSS_EXTRA_A         1282
#define ANIM_PALETTE_BOSS_EXTRA_B         1283
#define ANIM_BOSS_EXTRA_ELECTRIC_SPARK    1284
#define ANIM_PALETTE_BOSS_EXTRA_C         1285
#define ANIM_GEMERL_IDLE                  1286
#define ANIM_GEMERL_DEFEATED              1287
#define ANIM_GEMERL_GET_UP                1288
#define ANIM_GEMERL_SNIFF                 1289
#define ANIM_GEMERL_HOVER_AWAY            1290
#define ANIM_GEMERL_DASH                  1291
#define ANIM_GEMERL_DASH_DUST             1292
#define ANIM_GEMERL_DASH_CHARGE           1293
#define ANIM_GEMERL_SHIELD                1294
#define ANIM_GEMERL_LAND_1ST              1295
#define ANIM_GEMERL_LAND_2ND              1296
#define ANIM_GEMERL_LAND_3RD              1297
#define ANIM_GEMERL_TINY_MISSILE          1298
#define ANIM_GEMERL_INIT_LAUNCH_JUMP      1299 // TODO: Name not official!
#define ANIM_GEMERL_LAUNCH_JUMP_CLOUD     1300 // TODO: Name not official!
#define ANIM_GEMERL_ROTATE_JUMP           1301 // TODO: Name not official!
#define ANIM_GEMERL_BOOSTING              1302
#define ANIM_GEMERL_HANGING               1303
#define ANIM_PALETTE_GEMERL_HIT           1304
// Super Sonic : 1305 - 1306
// (1305 : a ton of variants/patterns)
#define ANIM_SUPER_SONIC_MOVES               1305
#define ANIM_SUPER_SONIC_TAG_ACTION_HOLD     1306
#define ANIM_SUPER_TAG_ACTION_CHARGED        1307
#define ANIM_SONIC_TO_SUPER_SONIC            1308
#define ANIM_CHAOS_EMERALDS                  1309
#define ANIM_SUPER_SONIC_SPARKLE             1310
#define ANIM_SUPER_SONIC_BLASTOFF_DUST       1311
#define ANIM_SUPER_SONIC_PARALYSED           1312
#define ANIM_PALETTE_SUPER_SONIC_AFTER_IMAGE 1313
#define ANIM_SUPER_TAG_ACTION_CHARGING       1314
#define ANIM_ITEM_BOX_TYPE                   1315
#define ANIM_ITEM_BOX                        1316
#define ANIM_HEART                           1317

#define ANIM_GRINDING                 1329
#define ANIM_SPINDASH_DUST_EFFECT     1330
#define ANIM_SPINDASH_DUST_EFFECT_BIG 1331
#define ANIM_SMALL_DUST_PARTICLE      1332
#define ANIM_RING                     1333
#define ANIM_RING_COLLECT_EFFECT      1334
#define ANIM_ITEM_BOX_CLOUD_EFFECT    1338 // Also used for enemies
#define ANIM_CONDOR_PROJ_EXPLOSION    1339
#define ANIM_TAG_ACTION_CHARGE        1340

#define ANIM_1343            1343
#define ANIM_ICE_SHIVER      1344
#define ANIM_ICE_SHIVER_2    1345
#define ANIM_MINI_SPARKLE    1346
#define ANIM_1347            1347
#define ANIM_SPECIAL_KEY     1348
#define ANIM_DEBUG_CONV_TEXT 1349

#define ANIM_CHARSELECT_SINGLE_NAMETAG_BACKDROP   1392
#define ANIM_CHARSELECT_HEADER_BACKDROP           1393
#define ANIM_CHARSELECT_COMBINED_NAMETAG_BACKDROP 1394
#define ANIM_CHARSELECT_ARROW                     1395
#define ANIM_CHARSELECT_NAMETAG_NAMES_JP          1396
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_JP     1397
#define ANIM_CHARSELECT_TEAM_DESC_JP              1398
#define ANIM_CHARSELECT_CHARACTER_SONIC_N         1399
#define ANIM_CHARSELECT_CHARACTER_TAILS_N         1400
#define ANIM_CHARSELECT_CHARACTER_SONIC_A         1401
#define ANIM_CHARSELECT_CHARACTER_AMY_S           1402
#define ANIM_CHARSELECT_CHARACTER_SONIC_K         1403
#define ANIM_CHARSELECT_CHARACTER_KNUCKLES_S      1404
#define ANIM_CHARSELECT_CHARACTER_AMY_C           1405
#define ANIM_CHARSELECT_CHARACTER_CREAM_A         1406
#define ANIM_CHARSELECT_CHARACTER_CHEESE          1407
#define ANIM_CHARSELECT_CROSS                     1408
#define ANIM_CHARSELECT_NAMETAG_NAMES             1409
#define ANIM_CHARSELECT_TEAM_DESC_EN              1410
#define ANIM_CHARSELECT_TEAM_DESC_DE              1411
#define ANIM_CHARSELECT_TEAM_DESC_FR              1412
#define ANIM_CHARSELECT_TEAM_DESC_ES              1413
#define ANIM_CHARSELECT_TEAM_DESC_IT              1414
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_EN     1415
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_DE     1416
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_FR     1417
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_ES     1418
#define ANIM_CHARSELECT_SELECT_A_CHARACTER_IT     1419
#define ANIM_UI_CHARACTER_TYPE                    1420 // V0: Speed, V1: Flying, V2: Power
#define ANIM_UI_TIME                              1421
#define ANIM_UI_SPECIAL_KEY                       1422
#define ANIM_LIFE_ICONS                           1423
#define ANIM_ZONEX_NAME                           1424 /* Substate-Index == Zone number */
#define ANIM_PAUSE_MENU                           1425 // Patterns 0 and 1 are without Continue/Back buttons, but all ANIM_PAUSE_MENU_CONT frames are in here
#define ANIM_PAUSE_MENU_CONT                      1426 // Does not contain a button-less menu
#define ANIM_GAME_OVER                            1427
#define ANIM_DEMO_PLAY                            1428
#define ANIM_CHAO_NERVOUS                         1429 // NOTE: No bowtie, so it's not Cheese?
#define ANIM_MP_TXT_CHARS_AND_ACTS                1430
#define ANIM_TIME_RECORD_RANKS                    1431
#define ANIM_PALETTE_1432                         1432
#define ANIM_PRESS_START                          1433
#define ANIM_MP_PLAYER_AVATAR_AMY                 1434
#define ANIM_MP_PLAYER_AVATAR_KNUCKLES            1435
#define ANIM_MP_PLAYER_AVATAR_SONIC               1436
#define ANIM_MP_PLAYER_AVATAR_TAILS               1437
#define ANIM_MP_RESULT_EN                         1443
#define ANIM_MP_RESULT_FR                         1444
#define ANIM_MP_RESULT_DE                         1445
#define ANIM_MP_RESULT_IT                         1446
#define ANIM_MP_RESULT_JP                         1447
#define ANIM_MP_RESULT_ES                         1448
#define ANIM_MP_PLAYER_ID                         1449
#define ANIM_MP_SELECT_A_ZONE                     1450
#define ANIM_MP_WAIT                              1451
#define ANIM_MP_PLAYER_AVATAR_CREAM               1452
#define ANIM_MP_SINGLEPAK_TRANSFER_SCREEN_CHAO    1453

#define ANIM_GEMERL_TRANSFORM_INTO_ULTIMATE 1482

#define ANIM_INDICATOR_AMY                 1508
#define ANIM_INDICATOR_CREAM_TAILS         1509 // V0: Cream, V1: Tails
#define ANIM_INDICATOR_KNUCKLES            1510
#define ANIM_INDICATOR_SONIC               1511
#define ANIM_INDICATOR_TAILS               1512 // TODO: Kind of a duplicate for V1 of the shared Cream/Tails anim?
#define ANIM_VS_SQUARE_ICON                1513
#define ANIM_VS_CHECKERED_FLAG             1514
#define ANIM_VS_START_ICON                 1515
#define ANIM_VS_CHAO_ICON                  1516
#define ANIM_CREDITS_SEGA                  1517
#define ANIM_CREDITS_SONIC_TEAM            1518
#define ANIM_CREDITS_WAVE_MASTER           1519
#define ANIM_CREDITS_DIMPS                 1520
#define ANIM_CREDITS_CONGRATULATIONS       1521
#define ANIM_CREDITS_THANK_YOU_FOR_PLAYING 1522
#define ANIM_KNUCKLES_SPINNING_COPY        1523

#define ANIM_COUNT 1524
#endif // GUARD_ANIMATIONS_SA3_H
