// CCoda2DSource::GetEffectiveGain() const -- the gain of the parameter block
// Leaf: ?GetEffectiveGain@CCoda2DSource@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C445B0.
// Name: descriptive: slot 5 of the CCoda2DSource class table 0x012B7B88; engine/CCodaSource.h declares that slot as `virtual float GetEffectiveGain() const`, and the 3D override 0x00C412D0 multiplies
//   the same field by the distance and cone gains.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
#include "engine/CCoda2DSource.h"

float CCoda2DSource::GetEffectiveGain() const
{
    return m_Params.fGain;                                     // +0x18
}
