// CTCAnimationComplex::CTCAnimationComplex(CThing& owner) -- CTCBase(owner), this class's vtable, then PAnimation = new CAnimateThing(owner) (null when the allocation fails)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B3F0, length 67 bytes.
// Leaf: ??0CTCAnimationComplex@@QAE@AAVCThing@@@Z
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, operator new @ 0x00BFEA1A (0xbc bytes = sizeof(CAnimateThing) in retail),
// CAnimateThing::CAnimateThing(CThing&) @ 0x0070E710 (the manifest's "CAnimSet::Ctor" is propagated). Vtable 0x012650A4 =
// CTCAnimationComplex (rtti-vtables.tsv). Ego_r.pdb CTCAnimationComplex (0x10 bytes): CAnimateThing* PAnimation +0x0c (the
// landed `??_G` @ 0x0070BB80 deletes it).
// Shape: a member initialised by a call lands after the vtable store; the `new` null test splits the store into two
// tails (the constructor result, or a zero register), each with its own epilogue. No EH frame (the module is not /EHsc).
// TU: the destructor 0x0070B5B0 is in the same file. Only then the deleting destructor 0x0070BB80 beside the class table 0x012650A4 takes it in line (63 bytes), as Fable.exe has it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCANIMATIONBASE_CONSTRUCT
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_ONCREATE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS3
#define FABLE_RETAIL_CANIMATETHING_CTOR_PASS26
#define FABLE_RETAIL_CANIMATETHING_DTOR_DECL
#include "engine/CTCAnimationComplex.h"

CTCAnimationComplex::CTCAnimationComplex(CThing& parent_thing)
    : CTCAnimationBase(parent_thing), PAnimation(new CAnimateThing(parent_thing))
{
}

CTCAnimationComplex::~CTCAnimationComplex()
{
    if (PAnimation)
        delete PAnimation;
}
