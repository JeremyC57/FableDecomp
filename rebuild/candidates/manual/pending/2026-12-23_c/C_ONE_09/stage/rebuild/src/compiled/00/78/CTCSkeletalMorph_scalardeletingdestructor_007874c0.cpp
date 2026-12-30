// CTCSkeletalMorph::`scalar deleting destructor'(unsigned int) -- stores the CTCSkeletalMorph vtable, destroys the counted skeletal-morph pointer (+0x1c) and the morph array (+0x10), runs CTCBase::~CTCBase and frees on bit 0
// Leaf: ??_GCTCSkeletalMorph@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007874C0, length 54 bytes (vtable 0x0126B6F4 slot 0).
// Callees: CCountedPointer<C3DSkeletalMorph>::~CCountedPointer @ 0x005BA4F1 (manifest "_Dest_val<...>",
// propagated), CArray<CTCSkeletalMorph::CSkeletalMorph>::~CArray @ 0x00787340 (manifest
// "CCombatWheel::ResetRings", propagated), CTCBase::~CTCBase @ 0x00686830 (manifest "~CChunkedFileChunk",
// propagated), operator delete @ 0x00BFE9BC.
// The catalog label "CThingTrackNode::vector_deleting_destructor" is propagated: the only reference is
// slot 0 of the CTCSkeletalMorph vtable 0x0126B6F4.
// Layout: PDB CTCSkeletalMorph (40 bytes) puts Morphs at +0x10 and PSkeletalMorph at +0x20; the retail
// CArray is 0x0c bytes (wave 23 rule), so the counted pointer sits at +0x1c (the `lea ecx,[esi+1Ch]`).
// Shape: own vtable store, member destructors in reverse declaration order, then the base destructor;
// an internal helper pulls the vtable (and so the `??_G`) into the TU, the virtual destructor is inline.
// Advisor kit r20 (2026-12-15): the counted pointer member is the shared engine/CCountedPointer.h class (Ego_r: PSkeletalMorph is a
// CCountedPointer<C3DSkeletalMorph>), which this destructor calls out of line (`call 0x005BA4F1` at 0x007874CC); it replaces the local
// `CCountedPointerSkeletalMorph` stand-in. The header's FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY declares the destructor only (the
// 2026-11-20 pick-any rule's declaration-only route): this TU is /O2, so with the body visible it emits speed-mode copies of ~CCountedPointer
// and ReleaseData (53 bytes each, measured) where retail kept the clothing TU's /Os bodies (0x005BA4F1: 5 bytes, 0x005BA0F8: 44 bytes).
// The leaf is the same either way (`call` the destructor).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_VT_CTCSKELETALMORPH
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // 0x00787340
#include "engine/CTCSkeletalMorph.h"

FABLE_FORCEINLINE CTCSkeletalMorph::~CTCSkeletalMorph()
{
}

// Fidelity: scaffolding, not retail: makes the compiler write the vtable and with it the deleting destructor; internal to this TU, never called.
namespace {
void EmitCTCSkeletalMorphDestructor(CTCSkeletalMorph* p)
{
    p->CTCSkeletalMorph::~CTCSkeletalMorph();
}
}
