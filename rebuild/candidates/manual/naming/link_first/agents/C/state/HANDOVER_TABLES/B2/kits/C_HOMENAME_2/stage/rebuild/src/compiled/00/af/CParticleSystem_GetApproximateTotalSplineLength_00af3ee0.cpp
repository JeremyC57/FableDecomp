// CParticleSystem::GetApproximateTotalSplineLength() -- the sum of the spline lengths of the enabled components
// Leaf: ?GetApproximateTotalSplineLength@CParticleSystem@NParticleEngine@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF3EE0, 76 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: CPSCBase::GetApproximateSplineLength (virtual slot 31).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CDECAL_CLEAR
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_SPLINELENGTH
#include "engine/CParticleSystem.h"
#include "engine/CComponentInstance.h"

namespace NParticleEngine {

float CParticleSystem::GetApproximateTotalSplineLength()
{
    float length = 0.0f;
    for (CVectorMap<EPSCType, CComponentInstance, CKeyPairCompareLess<EPSCType, CComponentInstance> >::iterator it = Components.begin();
         it != Components.end(); ++it) {
        CComponentInstance& instance = it->second;
        if (instance.Enabled)
            length += instance.Component->GetApproximateSplineLength();
    }
    return length;
}

}
