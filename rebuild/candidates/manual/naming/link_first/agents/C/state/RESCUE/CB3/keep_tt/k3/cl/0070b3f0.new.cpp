// CTCAnimationComplex::CTCAnimationComplex(CThing& owner) -- CTCBase(owner), this class's vtable, then PAnimation = new CAnimateThing(owner) (null when the allocation fails)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B3F0, length 67 bytes.
// Leaf: ??0CTCAnimationComplex
// Callees: CTCBase::CTCAnimationBase(CThing&) @ 0x00686800, operator new @ 0x00BFEA1A (0xbc bytes = sizeof(CAnimateThing) in retail),
// CAnimateThing::CAnimateThing(CThing&) @ 0x0070E710 (the manifest's "CAnimSet::Ctor" is propagated). Vtable 0x012650A4 =
// CTCAnimationComplex (rtti-vtables.tsv). Ego_r.pdb CTCAnimationComplex (0x10 bytes): CAnimateThing* PAnimation +0x0c (the
// landed `??_G` @ 0x0070BB80 deletes it).
// Shape: a member initialised by a call lands after the vtable store; the `new` null test splits the store into two
// tails (the constructor result, or a zero register), each with its own epilogue. No EH frame (the module is not /EHsc).
#define FABLE_RETAIL_CTCANIMATIONBASE_CONSTRUCT
#define FABLE_RETAIL_VT_CTCANIMATIONBASE
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCAnimationBase.h"
class C3DAnimationBlendState; class CCharString;
class CThing;

class CAnimateThing { public:
    unsigned char _body[0xbc];                 // sizeof(CAnimateThing) = 0xbc in retail
    CAnimateThing(CThing& owner);              // 0x0070E710
};


class CTCAnimationComplex : public CTCAnimationBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCAnimationComplex();
    virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState &, float) const;
    virtual void GetMeshAnims(C3DAnimationBlendState &, C3DAnimationBlendState &) const;
    virtual void OnCreate();
    virtual void OnFrameUpdate();
    virtual bool HasFrameUpdate() const;
 public:         // vtable 0x012650A4
    CAnimateThing* PAnimation;                 // +0x0c
    CTCAnimationComplex(CThing& owner);
};

CTCAnimationComplex::CTCAnimationComplex(CThing& owner)
    : CTCAnimationBase(owner), PAnimation(new CAnimateThing(owner))
{
}