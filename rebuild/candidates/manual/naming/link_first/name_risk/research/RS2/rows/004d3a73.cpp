// CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing& thing) -- CTCCameraPointShapeActivationBase(thing), then this class's vtable and TrackThing = true
// Leaf: ??0CTCCameraPointFixedPoint@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3A73, 28 bytes (size-optimised TU, odd entry), thiscall, `ret 4`. Vtable 0x0123AF8C.
// Identity: CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing&) -- proven; evidence: it stores vtable 0x0123AF8C whose RTTI is .?AVCTCCameraPointFixedPoint@@ : CTCCameraPointShapeActivationBase : CTCCameraPointDefinitionBase : CTCBase;
//   FableWin.pdb name set holds ??0CTCCameraPointFixedPoint@@QAE@AAVCThing@@@Z; its only caller is the landed type factory 0x004D81E6 (CTCCameraPointFixedPoint_Alloc); the base 0x004D3A03 stores vtable 0x0123AEDC (.?AVCTCCameraPointShapeActivationBase@@) after CTCCameraPointDefinitionBase 0x0075C180. Family G056 (seven such constructors; the propagated label
//   "CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun" is right only for 0x004DCA62).
// Callees: CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase(CThing&) 0x004D3A03 (landed callers bind it as ??0CTCCameraPointShapeActivationBase@@QAE@PAUCThing@@@Z; the PDB takes CThing&).
// Layout: Ego_r.pdb CTCCameraPointFixedPoint::TrackThing (bool) at retail +0x40; LookVector (C3DVector) after it has a trivial constructor.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCCameraPointGeneralCase.h"
class CCharString; class CPersistContext; enum ECameraPointType;
#pragma optimize("s", on)
class CThing;
class CTCCameraPointFixedPoint : public CTCCameraPointShapeActivationBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual void OnSerialseLeaf(CPersistContext &);

public:
    CTCCameraPointFixedPoint(CThing& thing);
    bool TrackThing;                    // +0x40
};
CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing& thing)
    : CTCCameraPointShapeActivationBase(thing), TrackThing(true)
{
}