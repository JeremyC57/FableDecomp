// C3DAnimationInterpolator::C3DAnimationInterpolator() -- CBaseClass base (@ 0x0099A2D0), own vtable (0x01239840), then the two C3DAnimationBlendState members (+4, +0xc) each built inline: CBaseClass, blend-state vtable (0x01239838), null data pointer
// Leaf: ??0C3DAnimationInterpolator@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2E20, length 66 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (stores vtable 0x01231710; rtti-vtables.tsv).
// PDB layout: C3DAnimationInterpolator = {vptr, StartState +4, EndState +0xc} (0x14 bytes);
// C3DAnimationBlendState = {vptr, CIVCountedPointer<CSharedData> Data +4} (8 bytes).
// Inline: the PDBs (Ego_r and FableWin) have it in tc_graphic_appearance.obj, and retail has it expanded in 0x00BD92E0, which belongs to other objects;
//   so it is an inline function of its class, from the shared header, and a pick-any COMDAT here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_CTOR_BODY
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_CTOR_BODY_PASS26
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#include "engine/C3DAnimationInterpolator.h"

// Emitter: VC7.1 puts the pick-any copy of an inline constructor into an object only where code uses it; this file-local helper is that use, nothing more (not retail's).
namespace {
void* MakeOne()
{
    return new C3DAnimationInterpolator;
}
}
