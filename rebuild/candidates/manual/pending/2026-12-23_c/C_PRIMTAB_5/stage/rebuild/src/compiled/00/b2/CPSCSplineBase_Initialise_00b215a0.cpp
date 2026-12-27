// Leaf: ?Initialise@CPSCSplineBase@NParticleEngine@@UAE_NPAVCIEngine@@AAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AAVCEnginePrimitiveHandle@@@Z
// CPSCSplineBase::Initialise(CIEngine*, CParticleSystem&, const CParticleUpdateParameters<unsigned long, unsigned long>&, CEnginePrimitiveHandle&): once, moves the random spline, hands the particle system to the position-parameter data and updates it from the spline; returns the Initialised bit.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B215A0, length 62 bytes.
// Callees: CPSCSplineBase::CSplineRandomOffsetData::OffsetSplinePositions @ 0x00B206B0, CPSCSplineBase::CSplinePosParamData::Update @ 0x00B20BA0.
// Identity: slot 28 of the tables of NParticleEngine::CPSCSpline (0x012A0934) and of CPSCSplineBase (0x012A0B14); FableWin.pdb 0x02F5F070, Ego_r.pdb psc_spline_base.obj.
// Only the third parameter is used here. The two Initialise functions of the nested classes and PeekParticleSystem are the calls of FableWin.pdb's build; Fable.exe expands them.
// Layout: engine/CPSCSplineBase.h (ParticleSystem +0x04, Initialised +0x08 bit 1, Spline +0x10, SplineRandomOffsetData +0x24, SplinePosParamData +0x2c).
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCBASE_PEEKPARTICLESYSTEM
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_UPDATE_PASS26
#define FABLE_RETAIL_CPSCSPLINEBASE_INITIALISE_PARTS
#include "engine/CPSCSplineBase.h"

namespace NParticleEngine {
bool CPSCSplineBase::Initialise(CIEngine*, CParticleSystem&, const CParticleUpdateParameters<unsigned long, unsigned long>& params, CEnginePrimitiveHandle&)
{
    if (!Initialised) {
        if (SplineRandomOffsetData.Data)
            SplineRandomOffsetData->Initialise();
        if (SplinePosParamData.Data)
            SplinePosParamData->Initialise(params, PeekParticleSystem(), Spline);
        Initialised = true;
    }
    return Initialised;
}
}
