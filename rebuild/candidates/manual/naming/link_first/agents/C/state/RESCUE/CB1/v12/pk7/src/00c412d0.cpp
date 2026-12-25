// CCoda3DSource::GetEffectiveGain() const -- the gain of the parameter block times the distance and cone gains, and the direct level when one is set
// Leaf: ?GetEffectiveGain@CCoda3DSource@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C412D0, 49 bytes, thiscall, plain `ret`, float in st0.
// Name: descriptive, the same as CCoda2DSource::GetEffectiveGain 0x00C445B0: slot 5 of the CCoda3DSource class table 0x012B5AB0, which
//   engine/CCodaSource.h declares as `virtual float GetEffectiveGain() const`. The members are those of engine/CCodaSource.h and engine/CCoda3DSource.h
//   (+0x18 fGain, +0x130 fDistanceGain, +0x134 fConeGain, +0x13C iDirect).
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?GetEffectiveGain@CLibpkObject1D8@@UAEMXZ.
// Shape: the product is spilled to the `push ecx` slot; the attenuated arm multiplies the call result by it
//   (`fmul [esp+4]`), the other reloads it.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN
#include "engine/CCoda3DSource.h"

float __cdecl MillibelsToAmplitude_00c40ee0(long millibels);   // 0x00C40EE0

float CCoda3DSource::GetEffectiveGain() const
{
    float gain = m_3D.fConeGain * m_3D.fDistanceGain * m_Params.fGain;
    if (m_3D.iDirect)
        return MillibelsToAmplitude_00c40ee0(m_3D.iDirect) * gain;
    return gain;
}
