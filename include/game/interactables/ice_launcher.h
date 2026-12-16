#ifndef GUARD_SA3_ICE_LAUNCHER_H
#define GUARD_SA3_ICE_LAUNCHER_H

#ifndef NON_MATCHING
void CreateIceShiver(s16 worldX, s16 worldY, s16 speed, u16 angle, u8 timeVisible);
#else
#include "game/shared/stage/camera.h" // CamCoord
void CreateIceShiver(CamCoord worldX, CamCoord worldY, s16 speed, u16 angle, u8 timeVisible);
#endif

#endif // GUARD_SA3_ICE_LAUNCHER_H