// NParticleEngine::CPSCAttractor::CPSCAttractor() -- CPSCBase base, enabled / not param-positioned, linear fall-off 0, unit radius and force, empty user-point array
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B18020, length 53 bytes.
// Leaf: ??0CPSCAttractor@NParticleEngine@@QAE@XZ
// Callees: NParticleEngine::CPSCBase::CPSCBase @ 0x00AF2620. Vtable 0x012A04AC = NParticleEngine::CPSCAttractor.
// Layout (Ego_r.pdb): AttractorEnabled / AttractorUseParamPosition bits at +0xc, AttractorInfluenceFallOff
// +0x10, AttractorPositionParam +0x14 and AttractorPositionParamName +0x18 (left unset),
// AttractorInfluenceRadius +0x1c, AttractorInfluenceForce +0x20, AttractorUserPointsArray +0x24
// (CArray<C3DVector>: three pointers in retail).
// Shape: the bit-fields are mem-initialisers (a body assignment sinks the read-modify-write to the
// end); with the fall-off zero they are scheduled before the vtable store, the two 1.0f floats
// (`mov ecx,3F800000h`) and the array's inline constructor follow it.
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#include "engine/CPSCAttractor.h"

namespace NParticleEngine {
CPSCAttractor::CPSCAttractor()
    : AttractorEnabled(true)
    , AttractorUseParamPosition(false)
    , AttractorInfluenceFallOff(0)
    , AttractorInfluenceRadius(1.0f)
    , AttractorInfluenceForce(1.0f)
{
}
}
