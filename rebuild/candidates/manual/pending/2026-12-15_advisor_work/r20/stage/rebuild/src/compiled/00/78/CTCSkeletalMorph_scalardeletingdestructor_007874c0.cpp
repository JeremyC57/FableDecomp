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
// a `new` factory pulls the vtable (and so the `??_G`) into the TU, the virtual destructor is inline.
// Advisor kit r20 (2026-12-15): the counted pointer member is the shared engine/CCountedPointer.h class (Ego_r: PSkeletalMorph is a
// CCountedPointer<C3DSkeletalMorph>), which this destructor calls out of line (`call 0x005BA4F1` at 0x007874CC); it replaces the local
// `CCountedPointerSkeletalMorph` stand-in. The header's FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY declares the destructor only (the
// 2026-11-20 pick-any rule's declaration-only route): this TU is /O2, so with the body visible it emits speed-mode copies of ~CCountedPointer
// and ReleaseData (53 bytes each, measured) where retail kept the clothing TU's /Os bodies (0x005BA4F1: 5 bytes, 0x005BA0F8: 44 bytes).
// The leaf is the same either way (`call` the destructor).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
class CThing;

class CTCBase { public:                                   // engine/CTCBase.h offsets, modelled polymorphic
    virtual void v00();
    CThing* ParentThing;                           // +0x04
    bool    ToBeRemoved;                           // +0x08
    bool    IsInGlobalUpdateTCs;                   // +0x09
    CTCBase(CThing& owner);                        // 0x00686800
    virtual ~CTCBase();                                    // 0x00686830
};

struct CSkeletalMorphArray {                       // CArray<CTCSkeletalMorph::CSkeletalMorph>, 0x0c bytes
    void* m_pData;
    long  m_size;
    long  m_capacity;
    CSkeletalMorphArray();
    ~CSkeletalMorphArray();                        // 0x00787340
};


class CTCSkeletalMorph : public CTCBase { public:                // vtable 0x0126B6F4
    bool                         Changed;          // +0x0c
    CSkeletalMorphArray          Morphs;           // +0x10
    CCountedPointer<C3DSkeletalMorph> PSkeletalMorph; // +0x1c
    CTCSkeletalMorph(CThing& owner) : CTCBase(owner) { }
    FABLE_FORCEINLINE virtual ~CTCSkeletalMorph() { }
};

CTCSkeletalMorph* Create_CTCSkeletalMorph(CThing& owner)
{
    return new CTCSkeletalMorph(owner);
}