#ifndef GUARD_SA3_PLAYER_CALLBACKS_H
#define GUARD_SA3_PLAYER_CALLBACKS_H

#include "game/shared/stage/player.h"

bool32 Player_PlaySong(Player *p, u16 song);
void Player_StopSong(Player *, u16 song);

// Some collision function
s32 sub_80110E8(u16, Player *, u8 *, u32 *);
s32 sub_801226C(Player *);
s32 sub_8012368(Player *);
s32 sub_801246C(Player *);
s32 sub_8012550(Player *);
void Player_8012FE0(Player *);

void Player_80149E4(Player *p);
void Player_DoBreathe(Player *p);
void sub_8016F28(Player *p);
void Player_BoostModeEngage(Player *p);
void Player_BoostModeDisengage(Player *p);

extern void Player_8004FC4(Player *p); // unused
extern void Player_Flyer_SoundStop(Player *p);
extern void Player_800522C(Player *p);
extern void Player_80052C8(Player *p);
extern void Player_8005380(Player *p);
extern void Player_8005434(Player *p);
extern void Player_8005528(Player *p);
extern void Player_80055B8(Player *p);
extern void sub_8005800(Player *p);
extern void Player_8005BD4(Player *p); // Goal Ring related
extern void Player_8005CB8(Player *p);
extern void Player_8005DAC(Player *p);
extern void Player_8005E80(Player *p); // Goal Ring related
extern void Player_800613C(Player *p); // Goal Ring touch
extern void Player_80061D8(Player *p);
extern void Player_Shared_SpinJumpInit(Player *p); // Rocket
extern void Player_Shared_JumpInit(Player *p); // Rocket
extern void Player_8007930(Player *p);
extern void Player_8006424(Player *p);
extern void Player_Shared_JumpUpdate(Player *p);
extern void Player_800657C(Player *p);
extern void Player_8006654(Player *p);
extern void Player_800673C(Player *p);
extern void Player_80068EC(Player *p);
extern void Player_8006824(Player *p);
extern void Player_HitWithoutRingsUpdate(Player *p);
extern void Player_80069E4(Player *p);
extern void Player_8006AE4(Player *p);
extern void Player_8006C70(Player *p);
extern void Player_8006CF0(Player *p);
extern void Player_8006DB8(Player *p);
extern void Player_8006E70(Player *p);
extern void Player_8006F08(Player *p);
extern void Player_8006F98(Player *p); // ButtonSpring ver. of Player_800EA74
extern void Player_8007044(Player *p); // ButtonSpring ver. of Player_8009C94
extern void Player_8007110(Player *p); // DashRing 3, 4, 7, 8
extern void Player_80071A8(Player *p); // DashRing 0
extern void Player_8007240(Player *p); // DashRing 1, 9
extern void Player_80072D8(Player *p);
extern void Player_Speed_UpTrickInit(Player *p);
extern void Player_8007430(Player *p);
extern void Player_Flyer_SideTrickInit(Player *p);
extern void Player_Flyer_SideTrickUpdate(Player *p);
extern void Player_8007620(Player *p);
extern void Player_8007714(Player *p);
extern void Player_80077CC(Player *p); // Ramp, Seesaw, IA081 / IA082
extern void Player_8007898(Player *p); // Booster
extern void Player_8007B00(Player *p);
extern void Player_8007C28(Player *p);
extern void Player_8007DF4(Player *p);
extern void Player_8007EAC(Player *p);
extern void Player_8007F4C(Player *p);
extern void Player_8007FE8(Player *p);
extern void Player_8008080(Player *p);
extern void Player_80082BC(Player *p);
extern void Player_8008354(Player *p);
extern void Player_800856C(Player *p);
extern void Player_StandOnEdgeBackwardUpdate(Player *p);
extern void Player_800872C(Player *p);
extern void Player_80087CC(Player *p);
extern void Player_800891C(Player *p);
extern void Player_80089CC(Player *p);
extern void Player_8008A8C(Player *p);
extern void Player_8008C1C(Player *p);
extern void Player_8008CD0(Player *p);
extern void Player_800913C(Player *p);
extern void Player_8009518(Player *p);
extern void Player_80095E8(Player *p);
void Player_8009780(Player *p);
extern void sub_80099FC(Player *p);
extern void Player_80098D8(Player *p); // Grinding-related
extern void Player_8009B4C(Player *p);
extern void Player_8009850(Player *p);
extern void Player_8009BF0(Player *p); // ButtonSpring ver. of Player_8009D04
extern void Player_8009C94(Player *p);
extern void Player_8009D04(Player *p);
extern void sub_8009D74(Player *p);
extern void Player_8009E8C(Player *p);
extern void Player_8009F7C(Player *p, s16 someX, s16 someY);
extern void Player_800A094(Player *p);
extern void Player_800A168(Player *p);
extern void Player_800A218(Player *p);
extern void sub_800A2B8(Player *p);
extern void Player_800A3C0(Player *p);
extern void Player_800A438(Player *p);
extern void Player_800A4C8(Player *p);
extern void sub_800A540(Player *p);
extern void Player_800A5B0(Player *p);
extern void sub_800A62C(Player *p);
extern void Player_800A690(Player *p);
extern void Player_800A724(Player *p);
extern void Player_800A7CC(Player *p);
extern void Player_800A860(Player *p);
extern void Player_800A90C(Player *p);
extern void Player_800A98C(Player *p);
extern void Player_800AAC0(Player *p);
extern void Player_800AB48(Player *p);
extern void sub_800ACAC(Player *p);
extern void Player_UseSpecialSpringWithKey(Player *p);
extern void Player_800AD24(Player *p);
extern void Player_800AE14(Player *p);
extern void Player_800AEF4(Player *p);
extern void Player_800B004(Player *p);
extern void sub_800B0B0(Player *);
extern void Player_800B128(Player *p);
extern void Player_800B1B8(Player *p);
extern void Player_800B240(Player *p);
extern void Player_800B374(Player *p);
extern void Player_800B3FC(Player *p);
extern void Player_800B5A4(Player *p);
extern void Player_IceLauncherLaunch(Player *p);
extern void Player_800B628(Player *p);
extern void Player_800B6C4(Player *p);
extern void Player_800B748(Player *p);
extern void Player_800B920(Player *p);
extern void Player_800BA78(Player *p);
extern void Player_AtopUfoPlatformUpdate(Player *p);
extern void Player_800BB34(Player *);
extern void Player_CollideGroundAfterIceLauncher(Player *p);
extern void Player_800BC38(Player *p);
extern void Player_800BCE0(Player *p);
extern void Player_800BD88(Player *p);
extern void Player_800BE60(Player *p);
extern void Player_800BEE8(Player *p);
extern void sub_800BF78(Player *p);
extern void sub_800C064(Player *);
extern void sub_800C104(Player *);
extern void sub_800C1FC(Player *);
extern void sub_800C338(Player *);
extern void sub_800C7B8(Player *);
extern void sub_800C87C(Player *p);
extern void sub_800C910(Player *p);
extern void sub_800CBE8(Player *);
extern void sub_800CE30(Player *);
extern void sub_800CF08(Player *);
extern void sub_800D32C(Player *);
void sub_800C5D0(Player *);
void sub_800C684(Player *);
void sub_800C714(Player *);
void sub_800CF60(Player *);
void sub_800E218(Player *);
extern void sub_800EF50(Player *);
extern void sub_800EFB0(Player *);
extern void sub_800D500(Player *);
extern void sub_800D7C8(Player *p);
extern void Player_800D8DC(Player *p);
extern void Player_800D880(Player *p);
extern void Player_800D944(Player *p);
extern void Player_800D978(Player *p); // GrindRail-related
extern void Player_800D9B4(Player *p); // GrindRail-related
extern void Player_800D9F4(Player *p);
extern void SetPlayerCallback(Player *p, PlayerCallback callback);
extern void sub_800DA60(Player *p);
extern void Player_800DAF4(Player *p);
extern void sub_800EBD8(Player *p);
extern void Player_800DB30(Player *p);
extern void Player_800DB7C(Player *p);
extern void Player_800DBE8(Player *p);
extern void Player_800DCB4(Player *p);
extern void Player_800DD0C(Player *p);
extern void Player_800DD28(Player *p);
void sub_800DF10(Player *p);
extern void sub_800DF5C(Player *p);
extern void sub_800DFA0(Player *p);
void Player_StandOnEdgeForwardInit(Player *p);
extern void Player_800E084(Player *p);
extern void sub_800E150(Player *p);
extern void sub_800E198(Player *p);
extern void sub_800E508(Player *p);
extern void sub_800E968(Player *p);
extern void sub_800ECE0(Player *p);
extern void Player_800ED14(Player *p);
extern void Player_800ED4C(Player *p);
extern void sub_800ED80(Player *p);
extern void sub_800F228(Player *p);
extern void sub_800D5F4(Player *p);
extern void sub_800D81C(Player *p);
extern void Player_800DC50(Player *p);
extern void Player_800DD44(Player *p);
extern void Player_800DDB4(Player *p); // Player_InMazeAccelerated(?)
extern void Player_800DDD0(Player *p);
extern void Player_800DE48(Player *p);
extern void Player_AtopUfoPlatformInit(Player *p);
extern void Player_800DEC4(Player *p);
extern void Player_800DF9C(Player *p);
extern void Player_StandOnEdgeBackwardInit(Player *p);
extern void sub_800E0CC(Player *p);
extern void Player_800E1E4(Player *p);
extern void sub_800E27C(Player *p);
extern void Player_Shared_PikoPikoAttack(Player *p);
extern void Player_800E348(Player *p);
extern void Player_800E370(Player *p);
extern void Player_800E398(Player *p);
extern void Player_800E3C4(Player *p);
extern void Player_800E3EC(Player *p);
extern void Player_800E468(Player *p);
extern void Player_800E490(Player *p);
extern void Player_800E4B8(Player *p);
extern void Player_800E4E0(Player *p);
extern void Player_800E564(Player *p);
extern void Player_800E5CC(Player *p);
extern void Player_800E5D0(Player *p);
extern void Player_800E5EC(Player *p);
extern void Player_800E604(Player *p);
extern void Player_800E6CC(Player *p);
extern void Player_800E67C(Player *p);
extern void sub_800E724(Player *p);
extern void sub_800E764(Player *p);
void Player_800E7BC(Player *);
extern void Player_800E808(Player *p);
extern void sub_800E880(Player *p);
extern void sub_800E924(Player *p);
extern void Player_800E9A4(Player *p);
extern void Player_800EA0C(Player *p);
extern void Player_nullsub_800EAA8(Player *p);
extern void Player_800EAAC(Player *p);
extern void sub_800EAEC(Player *p);
extern void Player_800EA74(Player *p);
extern void sub_800EB14(Player *p);
extern void Player_800EB4C(Player *p);
extern void Player_800EB58(Player *p); // nullsub
extern void Player_800EB5C(Player *p);
extern void sub_800EC20(Player *p);
extern void sub_800EC68(Player *p);
extern void Player_800ED14(Player *p);
extern void Player_800ED34(Player *p);
extern void Player_800ED80(Player *p);
extern void sub_800EDC8(Player *p);
extern void sub_800EE38(Player *p);
extern void sub_800EE64(Player *p);
extern void sub_800EEC4(Player *p);
extern void sub_800EF18(Player *p);
extern void sub_800F004(Player *);
extern void Player_Speed_InitTrick_Up(Player *);
extern void Player_Flyer_InitTrick_Up(Player *);
extern void Player_Sonic_InitTrick_Down(Player *);
extern void Player_Flyer_InitTrick_Down(Player *);
extern void Player_Amy_InitTrick_Down(Player *);
extern void Player_Speed_InitTrick_Side(Player *);
extern void Player_Flyer_InitTrick_Side(Player *);
extern void sub_800F0BC(Player *);
extern void sub_800F0E8(Player *);
extern void sub_800F12C(Player *p);
extern void sub_800F170(Player *p);
extern void sub_800F734(Player *p);
extern void sub_800F1C4(Player *p);
extern void sub_800F3E8(Player *p);
extern void sub_800F634(Player *p);
extern void sub_800F9C0(Player *p);
extern void Player_800FA1C(Player *p);
extern void sub_800FABC(Player *p);
extern void sub_800FD60(Player *p);
extern void sub_8010430(Player *p);
extern void sub_80105F0(Player *p);
extern void sub_80106E0(Player *p);
extern void sub_80107B4(Player *p);
extern void Player_801080C(Player *p);
extern void Player_801086C(Player *p);
extern void Player_80108B8(Player *p);
extern void Player_80108FC(Player *p);
extern void sub_8010960(Player *p);
extern void sub_801098C(Player *p);
extern void Player_80109C0(Player *p);
extern void sub_80109FC(Player *p);
extern void sub_8010A3C(Player *p);
extern void Player_8010AA0(Player *p);
extern void sub_8010AE4(Player *p);
extern void sub_8010B7C(Player *p);
extern void sub_8010BBC(Player *p);
extern void sub_8010C04(Player *p);
extern void sub_8010C98(Player *p);
extern void sub_8010CD0(Player *p);
extern void sub_8010D28(Player *p);
extern void sub_8010D70(Player *p);
extern void sub_8010DC4(Player *p);
extern void sub_8010E04(Player *p);
extern void sub_8010E4C(Player *p);
extern void sub_8010E94(Player *p);
extern void sub_8010ED0(Player *p);
extern void sub_8010F38(Player *p);
extern void Player_8010F88(Player *p);
extern void sub_8010FE0(Player *p);
extern s16 sub_801139C(Player *p);
extern s16 sub_8011434(Player *p);
extern s32 sub_8011024(s16 arg0, Player *arg1, u8 *arg2, u32 *arg3);
extern bool16 sub_80114CC(Player *p);
extern s16 sub_80116A4(s16 arg0, Player *p);
extern s16 sub_8011978(s16 arg0, Player *p);
extern void sub_8011D08(Player *p);
extern void sub_8011E70(Player *p);
extern void sub_8011FB8(Player *p);
extern void sub_8012118(Player *p);
extern void sub_8012634(Player *p);
extern void sub_80126B8(Player *);
extern void sub_8012804(Player *);
extern void sub_8012930(Player *);
extern void sub_8012A6C(Player *);
extern s32 sub_8012E18(s32, Player *, u8 *, u32 *);
extern s32 sub_8012E54(u8, Player *);
extern s16 sub_8012EA8(Player *);
extern void sub_8012EB8(Player *p);
extern void sub_8012F10(Player *p);
extern void sub_8012FA0(Player *p);
extern void sub_8012FC0(Player *p);
extern void Player_8012FE0(Player *p);
extern void Player_8012FF0(Player *p);
extern void sub_801350C(Player *p);
extern void Player_Shared_StopStateSpecificSfx(Player *p);
extern void sub_8014710(Player *p);
extern void sub_8014230(Player *p, Sprite2 *s);
extern void Player_SetRingSpeedFactor(Player *);
extern void sub_80142CC(Player *);
extern void sub_80143E0(Player *);
extern void sub_80144B4(Player *);
extern void Player_8014550(Player *p);
extern void sub_8014670(Player *p);
extern void Player_801479C(Player *p);
extern void sub_8014940(Player *p);
extern void Player_80149E4(Player *p);
extern bool32 sub_8014AF8(Player *p);
extern s16 sub_8014BC4(Player *p);
extern void sub_8014E70(Player *p);
extern void sub_8014FA4(Player *p);
extern s16 sub_8015064(Player *p);
extern void sub_8015144(Player *p);
extern void sub_80151C4(Player *p);
extern void sub_8015228(Player *p);
extern void sub_80153BC(Player *);
extern void sub_8015A44(Player *);
extern void sub_8016D30(Player *p);
extern void sub_8016E00(Player *p);
extern void sub_8016E50(Player *p);
extern void sub_8016E70(Player *);
extern void sub_8016EB0(Player *p);
extern bool16 sub_8016FA8(Player *p);
extern void sub_8017004(Player *p);
void sub_80170A0(Player *p);
extern void sub_80173F0(Player *p);
extern void Player_InitializeShieldSprite(Player *p);
extern void sub_8017618(Player *p);
void sub_8017DB4(Player *);
extern void sub_8017134(Player *p);
extern void sub_80171C0(Player *p);
extern void sub_8017258(Player *p);
extern void sub_80172F0(Player *, s16 newY);
extern void Player_8017364(Player *p);
extern void sub_801782C(Player *, s16);
extern void sub_8017914(Player *p);
extern void Player_8017D18(Player *p);
extern void Player_InitializeTagAction(Player *);
extern void sub_801816C(Player *);
extern void sub_80193A4(Player *);
extern void sub_80193CC(Player *);
extern void sub_8019718(Player *p);
extern void Player_8019858(Player *);
extern void Player_Speed_SideTrickInit(Player *);
extern void sub_8019FF8(Player *p);
extern void sub_801A05C(Player *p);
extern void Player_Sonic_InstaShieldInit(Player *p);
extern void Player_Sonic_TrickUp(Player *p);
extern void Player_Sonic_BoundAttackInit(Player *);
extern void Player_Flyer_UpTrickInit(Player *);
extern void Player_Flyer_DownTrickInit(Player *);
extern void sub_801A504(Player *p);
extern void sub_801A9EC(Player *p);
extern void sub_801AA54(Player *p);
extern void sub_801AA78(Player *);
extern void sub_801AAEC(Player *p);
extern void sub_801AB10(Player *p);
extern void sub_801AB34(Player *p);
extern void sub_801AB58(Player *p);
extern void sub_801AB7C(Player *p);
extern void sub_801ABA0(Player *p);
extern void sub_801ADF4(Player *p);
extern void sub_801AE70(Player *p);
extern void sub_801BCCC(Player *p);
extern void sub_801BD1C(Player *p);
extern void sub_801BD84(Player *p);
extern void sub_801BDD8(Player *p);
extern void sub_801BE40(Player *);
extern void sub_801BEA0(Player *p);
extern void sub_801BF08(Player *p);
extern void sub_801BF6C(Player *p);
extern void sub_801C234(Player *p);
extern void sub_801C2D8(Player *p);
extern void sub_801C348(Player *p);
extern void Player_801D73C(Player *p);
extern void sub_801D7B0(Player *p);
extern void sub_801D804(Player *p);
extern void sub_801D84C(Player *p);
extern void sub_801D8A8(Player *p);
extern void sub_801D950(Player *p);
extern void sub_801D978(Player *p);
extern void Player_801DF18(Player *p);
extern void Player_Amy_LeapInit(Player *p);
extern void Player_Amy_801E038(Player *p);
extern void Player_Amy_SpinDashInit(Player *p);
extern void sub_801E69C(Player *p);
extern void Player_Amy_MidAirHammerAttackInit(Player *p);
extern void Player_Amy_MidAirHammerJumpInit(Player *p);
extern void Player_Amy_HammerSwirlInit(Player *);
extern void Player_Amy_MidAirHammerAttackUpdate(Player *p);
extern void Player_Amy_UnusedDoubleJump(Player *p);
extern void Player_Amy_MidAirHammerJumpUpdate(Player *p);
extern void Player_Amy_HammerJumpInit(Player *p);
extern void Player_Amy_InitFloatingFall(Player *p);
extern void sub_801E980(Player *p);
extern void Player_Amy_HammerSwirlUpdate(Player *p);
extern void sub_801EB44(Player *p);
extern void sub_801EBC0(s16, Player *);
extern void sub_801ECAC(Player *p);
extern void Task_801EE74(void);
extern void sub_801EEE8(void);
extern void sub_801EFE8(void);
extern void Task_801F064(void);
extern void Task_801F184(void);
extern void Task_801F2FC(void);
extern void Task_801F418(void);
extern void Task_801F534(void);
extern void Task_801F630(void);
extern void Task_801F6D8(void);
extern void Task_801F740(void);
extern void Task_801F848(void);
extern void Task_801F8D8(void);
extern void Task_801F970(void);
extern void Task_801F9D4(void);
extern void Task_801FA64(void);
extern void Task_801FAFC(void);
extern void Task_801FBA8(void);
extern void Task_801FC2C(void);
extern void Task_801FCD8(void);
extern void Task_801FDAC(void);
extern void Task_801FED0(void);
extern void Task_8020038(void);
extern void sub_8020130(s16);
extern void sub_8020284(void);
extern void TaskDestructor_Cheese(struct Task *t);
extern void Task_802056C(void);
extern void Task_80205F4(void);
extern void Task_8020660(void);
extern void Task_80206B0(void);
extern void CreateCheeseIfPlayerIsCream(Player *p);
extern void sub_8020444(Player *p);
extern void sub_8020488(Player *p);
extern void sub_802051C(Player *p);
extern void sub_8020530(Player *p);
extern void sub_8020544(Player *p);
extern void sub_8020558(Player *p);
extern void sub_80274AC(u16, u16);
extern void sub_802AE64(Player *, s16);

void sub_8019E94(Player *p);
void sub_801A05C(Player *p);
void Player_Sonic_InstaShieldInit(Player *p);
void sub_801A1D4(Player *p);
void Player_Sonic_InstaShieldUpdate(Player *p);
void Player_Sonic_BoundAttackUpdate(Player *p);
void sub_801A330(Player *p);
void sub_801A38C(Player *p);
void sub_801A5A0(Player *p);
void Player_Flyer_UpTrickUpdate(Player *p);
void sub_801A7FC(Player *p);
void sub_801ADC0(Player *p);
void sub_801A87C(Player *p);
void sub_801AC04(Player *p);
void sub_801AC58(Player *p, u16);
void sub_801ACBC(Player *p, u16);
void Player_Flyer_DownTrickUpdate(Player *p);
void sub_801AD64(Player *p);
void sub_801B11C(Player *p);
void sub_801B1B0(Player *p);
void sub_801B458(Player *p);
void sub_801B58C(Player *p);
void sub_801B608(Player *p);
void sub_801B6A8(Player *p);
void sub_801B9A8(Player *p);
void sub_801BA2C(Player *p);
void sub_801B824(Player *p);
void Player_Tails_UpdateSwimming(Player *p);
void sub_801BC48(Player *p);
void sub_801BFD4(Player *p);
void sub_801C00C(Player *p);
void sub_801C068(Player *p);
void sub_801C098(Player *p);
void sub_801C14C(Player *p);
void sub_801C1D4(Player *p);
void sub_801CB68(Player *p);
s32 sub_801C884(Player *);
void sub_801CE94(Player *p);
void sub_801CFFC(Player *p);
void sub_801CF4C(Player *p);
void sub_801D16C(Player *p);
void Player_801D1D0(Player *p);
bool16 sub_801D2FC(Player *p);
void sub_801D3F0(Player *p);
void sub_801D8E8(Player *p);
void sub_801D9D0(Player *p);
void sub_801DCDC(Player *p);
void sub_801DD2C(Player *p);
void sub_801DE1C(Player *);
void sub_801DE94(Player *p);
void sub_801DEE4(Player *p);
void sub_801DF80(Player *p);

void sub_801C4A0(Player *p);
void sub_801C934(Player *p);
void sub_801CA00(Player *p);
void sub_801CC14(Player *p);
void sub_801CFA4(Player *p);
void sub_801D0E8(Player *p);
void sub_801D550(Player *p);
void sub_801DD00(Player *p);
void sub_801E4C0(Player *p);
void sub_801E92C(Player *p);
void sub_801EAF4(Player *p);

void sub_801CD50(Player *p);
void Player_801D1D0(Player *p); /* extern */
void sub_8012BA4(Player *); /* extern */
void sub_8012F94(Player *p, s8 spriteOffsetX, s8 spriteOffsetY); /* extern */
void sub_801C414(Player *p); /* extern */
void sub_801CCB4(Player *); /* extern */
void sub_801CD50(Player *p); /* extern */
void sub_801DC60(Player *); /* extern */
void sub_801DD68(Player *); /* extern */
void sub_801DDF4(Player *p); /* extern */
void sub_801D684(Player *p); /* static */
void sub_801DA04(Player *p); /* static */
void sub_801DA74(Player *p); /* static */
void sub_801DB20(Player *p); /* static */
void sub_801DB70(Player *p); /* static */
void sub_801DBD0(Player *p); /* static */
void sub_801DC34(Player *p); /* static */
void sub_801EA44(Player *p); /* extern */
void sub_801EA9C(Player *p); /* extern */
void sub_801EB94(Player *p); /* extern */
void Player_Amy_SpinDashUpdate(Player *p); /* static */
void sub_801E4C0(Player *p); /* static */

void Player_Amy_MidAirHammerAttackUpdate(Player *p);

extern void sub_8019B4C(Player *p);

extern void sub_8015C90(Player *p, u32 param2);
s32 sub_80210BC(Player *playerA, s16 hbIndexA, Player *playerB, s16 hbIndexB);
extern void sub_80293E8(Player *p);

extern u16 gMedalTimes[][2];
extern u16 gCameraMaxCoords[][2];

#endif // GUARD_SA3_PLAYER_CALLBACKS_H