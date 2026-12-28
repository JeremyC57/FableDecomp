// CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(unsigned __int64, unsigned long, const C3DAnimationBlendState&, const C2DBoxF&, const C3DBoundingSphere&, const C3DOrientationInterpolator&, EEngineInterpolationSet, unsigned char, CRGBColour) -- construct a 2D animating-mesh descriptor: primitive type 0x25, mesh index, clip box, alpha, orientation, an animation interpolator holding the given blend state at both ends, bounding sphere and tint
// Leaf: ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@
//   ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z (the interpolation set is the EEngineInterpolationSet enum, from
//   engine/EEngineInterpolationSet.h), the spelling the landed 0x005BC1B0 binds here; engine/CEnginePrimitive2DAnimatingMesh.h declares
//   the constructor with EEngineInterpolationSet (mangles to the new self; NF533-1). Was ...ABVC3DOrientationInterpolator@@JEVCRGBColour@@@Z.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550A70, length 272 bytes (`ret 28h`: the unused 64-bit id + 8 arguments).
// Label correction: the manifest calls this "CEnginePrimitiveAnimation::CEnginePrimitiveAnimation" (4 parameters); the stores
// match the PDB CEnginePrimitive2DAnimatingMesh (0x80 bytes) exactly: ClipBox +0x0c, MeshIndex +0x1c, Alpha +0x20,
// Orientation +0x24, Anim +0x58, BoundingSphere +0x6c, TintColour +0x7c; type 0x25 (the 2D static mesh is 0x24).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (the animation interpolator's base). Vtables: 0x01239824 C3DOrientationInterpolator,
// 0x01239840 C3DAnimationInterpolator, 0x01239838 C3DAnimationBlendState.
// Model: the landed sibling CEnginePrimitive2DStaticMesh::CEnginePrimitive2DStaticMesh 0x00550940 (CEnginePrimitive base with the
// zeroing theme-channel ctor, member-wise copy ctors, CMeshTint::Set(r, g, b, a)). The animation interpolator is built from
// one blend state (`StartState(s), EndState(s)`, each an add-ref'ing copy of the counted animation pointer) after its
// out-of-line CBaseClass constructor; the orientation copy needs no base call (the base copy is implicit).
// Shared headers (2026-12-28): the local class models are replaced by engine/CEnginePrimitive2DAnimatingMesh.h and the headers it includes.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER       // 0x004C2DF0, 0x004C3CD0
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR     // 0x004C2130
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23   // 0x004C3CD0
#define FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33
#define FABLE_RETAIL_DRAW_TYPED_ANIMATION
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitive2DAnimatingMesh.h"
#include <new>                                         // placement new (the scaffolding use below)
inline CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(unsigned __int64 unused,unsigned long mesh,const C3DAnimationBlendState& anim,
    const C2DBoxF& box,const C3DBoundingSphere& sphere,const C3DOrientationInterpolator& orientation,EEngineInterpolationSet interpolation,
    unsigned char alpha,CRGBColour tint)
 : CEnginePrimitive(ENGINE_PRIMITIVE_2D_ANIMATING_MESH,interpolation),ClipBox(box),MeshIndex(mesh),Alpha(alpha),Orientation(orientation),Anim(anim,anim),
   BoundingSphere(sphere),TintColour(tint)
{ (void)unused; }

namespace {
// Fidelity: scaffolding, not retail (NF540; the NF535-1 / NF537-3 form): 0x005502E0 and 0x0064E978 emit pick-any copies of this
//   constructor (EQ at 0x00550A70), so the row defines it `inline` too and this internal, never-called use makes VC7.1 emit the leaf
//   as a pick-any COMDAT: the copies are one symbol at link. That retail compiled it as an inline member is not proven (DEBT).
#pragma inline_depth(0)
void EmitAnimatingMeshConstructor(void* where, const C3DAnimationBlendState& anim, const C2DBoxF& box, const C3DBoundingSphere& sphere,
                                  const C3DOrientationInterpolator& orientation, CRGBColour tint)
{
    new (where) CEnginePrimitive2DAnimatingMesh(0, 0, anim, box, sphere, orientation, (EEngineInterpolationSet)0, 0, tint);
}
#pragma inline_depth()
}
