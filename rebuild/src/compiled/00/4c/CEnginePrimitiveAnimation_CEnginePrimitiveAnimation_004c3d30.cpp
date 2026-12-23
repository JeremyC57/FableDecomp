// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// CEnginePrimitiveAnimation::CEnginePrimitiveAnimation(const C3DAnimationInterpolator&, const C3DPositionInterpolator&,
//   const C3DOrientationInterpolator&) -- copy-construct the three interpolator members (the blend states' counted
//   shared data gains a reference each)
// Leaf: ??0CEnginePrimitiveAnimation@@QAE@ABVC3DAnimationInterpolator@@ABVC3DPositionInterpolator@@ABVC3DOrientationInterpolator@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3D30, 185 bytes; called from CTCGraphicAppearance::RefreshPrimitiveAnimationAndPos
//   (landed 0x004BCFE0). The four immediates are the implicit copy constructors' vtable stores:
//   0x01239840 C3DAnimationInterpolator, 0x01239838 C3DAnimationBlendState, 0x0123981C C3DPositionInterpolator,
//   0x01239824 C3DOrientationInterpolator (rtti-vtables.tsv; slot 0 of each is the deleting destructor).
// Layout: PDB (Ego_r) CEnginePrimitiveAnimation (0x64): Anim +0x00, WorldPos +0x14, Orientation +0x30; member types and
//   names from struct_layouts_egor.tsv.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_IMPLICIT
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#include "engine/C3DAnimationInterpolator.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
class CEnginePrimitiveAnimation {
public:
    CEnginePrimitiveAnimation(const C3DAnimationInterpolator& anim, const C3DPositionInterpolator& world_pos,
                              const C3DOrientationInterpolator& orientation);
    C3DAnimationInterpolator   Anim;                    // +0x00
    C3DPositionInterpolator    WorldPos;                // +0x14
    C3DOrientationInterpolator Orientation;             // +0x30
};
CEnginePrimitiveAnimation::CEnginePrimitiveAnimation(const C3DAnimationInterpolator& anim,
                                                     const C3DPositionInterpolator& world_pos,
                                                     const C3DOrientationInterpolator& orientation)
    : Anim(anim), WorldPos(world_pos), Orientation(orientation)
{
}