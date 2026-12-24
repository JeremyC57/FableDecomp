// CJoystick::CInitRumble::CInitRumble(float, float, float, float, bool) -- four float arguments and one byte copied into a 20-byte record
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A92B0, length 39 bytes.
// Leaf: ??0CInitRumble@CJoystick@@QAE@MMMM_N@Z
// Callees: none. `ret 14h` = five argument slots (the byte is passed in a full slot and read with `mov cl`);
// the loads alternate between ecx and edx (the scheduler pipelines the copy). Name: Ego_r.pdb
// and FableWin.pdb.
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                 // the header's nested CInitRumble
#include "engine/CJoystick.h"
CJoystick::CInitRumble::CInitRumble(float level, float smoothness, float attack, float decay, bool cumulative)
    : MaxLevel(level), Smoothness(smoothness), AttackTime(attack), DecayTime(decay), Cumulative(cumulative)
{
}
