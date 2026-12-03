#ifndef GUARD_TRIG_H
#define GUARD_TRIG_H

#include "global.h"

extern const s16 gSineTable[1280];

#define UNITVEC2_0_DEG_X   +1.0 // = cos(0°)
#define UNITVEC2_0_DEG_Y   +0.0 // = sin(0°)
#define UNITVEC2_45_DEG_X  +0.70710678118654752440084436210485 // = cos(45°)
#define UNITVEC2_45_DEG_Y  +0.70710678118654752440084436210485 // = sin(45°)
#define UNITVEC2_90_DEG_X  +0.0 // = cos(90°)
#define UNITVEC2_90_DEG_Y  +1.0 // = sin(90°)
#define UNITVEC2_135_DEG_X -0.70710678118654752440084436210485 // = cos(135°)
#define UNITVEC2_135_DEG_Y +0.70710678118654752440084436210485 // = sin(135°)
#define UNITVEC2_180_DEG_X -1.0 // = cos(180°)
#define UNITVEC2_180_DEG_Y -0.0 // = sin(180°)
#define UNITVEC2_225_DEG_X -0.70710678118654752440084436210485 // = cos(225°)
#define UNITVEC2_225_DEG_Y -0.70710678118654752440084436210485 // = sin(225°)
#define UNITVEC2_270_DEG_X +0.0 // = cos(270°)
#define UNITVEC2_270_DEG_Y -1.0 // = sin(270°)
#define UNITVEC2_315_DEG_X +0.70710678118654752440084436210485 // = cos(315°)
#define UNITVEC2_315_DEG_Y -0.70710678118654752440084436210485 // = sin(315°)

#define UNITVEC2_X(angle) UNITVEC2_##angle##_DEG_X // Counter-clockwise
#define UNITVEC2_Y(angle) UNITVEC2_##angle##_DEG_Y // Counter-clockwise

#define SIN_PERIOD 1024u

#define CLAMP_SIN_PERIOD(val)                                                                                                              \
    ({                                                                                                                                     \
        s16 clamped = (val) & (SIN_PERIOD - 1);                                                                                            \
        clamped;                                                                                                                           \
    })

#define ONE_CYCLE (SIN_PERIOD - 1)

#define SIN(radAngle) (gSineTable[(radAngle)])
#define COS(radAngle) (gSineTable[(radAngle) + 256])

#define SIN_INT(radAngle) (Q_2_14_TO_INT(SIN(radAngle)))
#define COS_INT(radAngle) (Q_2_14_TO_INT(COS(radAngle)))

#define SIN_24_8(radAngle) Q_2_14_TO_Q_24_8(SIN(radAngle))
#define COS_24_8(radAngle) Q_2_14_TO_Q_24_8(COS(radAngle))

#define DEG_TO_SIN(deg) ((int)((((double)(deg)) / 360.0) * SIN_PERIOD))

// NOTE: Returns a Q_24_8!
#define SIN_DEG(degrees) Q_2_14_TO_Q_24_8(gSineTable[DEG_TO_SIN(degrees)])
#define COS_DEG(degrees) Q_2_14_TO_Q_24_8(gSineTable[DEG_TO_SIN(degrees) + 256])

#define SQUARE(v) ((v) * (v))
#define CUBE(v)   ((v) * (v) * (v))

#endif // GUARD_TRIG_H
