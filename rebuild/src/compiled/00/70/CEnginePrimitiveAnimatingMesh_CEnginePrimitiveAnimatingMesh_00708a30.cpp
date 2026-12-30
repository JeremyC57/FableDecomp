// CEnginePrimitiveAnimatingMesh::~CEnginePrimitiveAnimatingMesh() -- members only, in reverse order: MeshEffect, Anim, Orientation, WorldPos
// Leaf: ??1CEnginePrimitiveAnimatingMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00708A30, length 58 bytes.
// Callees: the mesh effect's virtual slot 1 when the release at +0x80 drops the count to zero, C3DAnimationInterpolator::~C3DAnimationInterpolator @ 0x004C2E90
// (+0x6c), CBaseClass::~CBaseClass @ 0x0099A2E0 twice (the interpolators at +0x38 and +0x1c, the second as the tail jump).
// Name: the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00754B90.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEANIMATINGMESH_IMPLICIT_DTOR_ONE
#define FABLE_RETAIL_ANIMATED_PRIMITIVE_PASS33
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CIVCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/C3DAnimationInterpolator.h"
class CEngineMeshEffect;
#include "engine/CEnginePrimitiveAnimatingMesh.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CEnginePrimitiveAnimatingMesh TDestroyed;
void EmitDestructor(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
