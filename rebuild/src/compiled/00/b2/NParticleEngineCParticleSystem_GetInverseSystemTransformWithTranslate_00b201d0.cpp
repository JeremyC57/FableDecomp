// NParticleEngine::CParticleSystem::GetInverseSystemTransformWithTranslate(CMatrix3x4*) -- the inverse of the system transform including its translation (minus the inverse rotation applied to the forward translation), with every rotation row scaled by the system's Scale
// Leaf: ?GetInverseSystemTransformWithTranslate@CParticleSystem@NParticleEngine@@QBEXAAVCMatrix3x4@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH -- re-graded unchanged against the registered retry oracle (the earlier x87-order DIFFER no longer reproduces)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B201D0, length 225 bytes (`ret 4`; manifest label correct).
// Callees: CParticleSystem::PeekEmitterTransform @ 0x00AF3D80 (PParentEmitter->Transform) and PeekEmitterInverseTransform
//          @ 0x00AF3DA0 (&PParentEmitter->InverseTransform, emitter +0xe0); both labelled "CVertexBufferWin32::DoSizeof"
//          (propagated).
// Layout: engine/CParticleSystem.h (Scale +0x60) and engine/CMatrix3x4.h (E11 .. E33 the rows, E41 .. E43 the translation).
// Shape: the forward transform is copied to a local (rep movsd), the inverse straight into the result; each
// translation component is the negated dot product of the forward translation with a column of the inverse
// rotation; the scale multiplies in place, element by element.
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
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CPARTICLESYSTEM_INVERSE_TRANSLATE_PASS26
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM_SIBLINGS
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::GetInverseSystemTransformWithTranslate(CMatrix3x4& result) const
{
    CMatrix3x4 transform = PeekEmitterTransform();
    result = PeekEmitterInverseTransform();
    result.E41  = -(result.E11 * transform.E41 + result.E21 * transform.E42 + result.E31 * transform.E43);
    result.E42 = -(result.E12 * transform.E41 + result.E22 * transform.E42 + result.E32 * transform.E43);
    result.E43 = -(result.E13 * transform.E41 + result.E23 * transform.E42 + result.E33 * transform.E43);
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