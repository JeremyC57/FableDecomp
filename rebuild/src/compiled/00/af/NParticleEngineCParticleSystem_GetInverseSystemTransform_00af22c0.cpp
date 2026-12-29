// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF22C0.
// NParticleEngine::CParticleSystem::GetInverseSystemTransform(CMatrix3x4& out) const -- copy the emitter transform and scale its three basis rows.
// Leaf: ?GetInverseSystemTransform@CParticleSystem@NParticleEngine@@QBEXAAVCMatrix3x4@@@Z
// Identity: CParticleSystem::GetInverseSystemTransform(CMatrix3x4&) const (Ego_r.pdb, FableWin.pdb). The callee 0x00AF3DA0 PeekEmitterInverseTransform (private const,
//   both PDBs) returns the InverseTransform +0xE0 of PParentEmitter +4.
// Layout: engine/CParticleSystem.h (Scale +0x60). The translation row is copied and not scaled.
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
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM_SIBLINGS
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::GetInverseSystemTransform(CMatrix3x4& result) const
{
    result = PeekEmitterInverseTransform();
    result.E11 *= Scale.X;
    result.E12 *= Scale.Y;
    result.E13 *= Scale.Z;
    result.E21 *= Scale.X;
    result.E22 *= Scale.Y;
    result.E23 *= Scale.Z;
    result.E31 *= Scale.X;
    result.E32 *= Scale.Y;
    result.E33 *= Scale.Z;
}
}
