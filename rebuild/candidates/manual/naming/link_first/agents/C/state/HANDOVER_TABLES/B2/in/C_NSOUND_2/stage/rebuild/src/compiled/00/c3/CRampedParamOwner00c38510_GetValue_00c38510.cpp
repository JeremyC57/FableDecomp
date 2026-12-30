// CSoundAtmosChannel::GetGain() -- read the owner's ramped audio parameter (member at +0x0c): its current value, wrapped once into [-pi, pi) when the parameter is an angle
// Leaf: ?GetGain@CSoundAtmosChannel@@QBEMXZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38510, 50 bytes (+ int3 padding), __fastcall, float result on the x87 stack.
// Library: libpk audio (no PDB/RTTI); descriptive names. The 0x34-byte ramped parameter is the landed CRampedParam
//   (0x00C0B510 SetImmediate / 0x00C0B570 SetTarget: +0x00 current value, +0x30 angle flag); here it is embedded at +0x0c,
//   so the flag reads at +0x3c. The manifest's "GetNormalizedAngleValue" is propagated.
// Constants: pi @ 0x0128F604, 2*pi @ 0x0128F608, -pi @ 0x012B1EB8.
// Shape: CRampedParam::GetValue inline, the value kept in a register (`fcom`, no reload).

#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN
#include "libpk/CSoundAtmos.h"

float CSoundAtmosChannel::GetGain() const
{
    return m_gain.GetValue();
}
