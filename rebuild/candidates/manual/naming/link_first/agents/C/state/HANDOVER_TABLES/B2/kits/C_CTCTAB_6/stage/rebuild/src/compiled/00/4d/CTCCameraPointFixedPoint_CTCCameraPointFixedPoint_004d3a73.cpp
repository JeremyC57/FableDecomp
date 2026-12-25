// CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing& thing) -- CTCCameraPointShapeActivationBase(thing), then this class's vtable and TrackThing = true
// Leaf: ??0CTCCameraPointFixedPoint@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3A73, 28 bytes (size-optimised TU, odd entry), thiscall, `ret 4`. Vtable 0x0123AF8C.
// Identity: CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing&) -- proven; evidence: it stores vtable 0x0123AF8C whose RTTI is .?AVCTCCameraPointFixedPoint@@ : CTCCameraPointShapeActivationBase : CTCCameraPointDefinitionBase : CTCBase;
//   FableWin.pdb name set holds ??0CTCCameraPointFixedPoint@@QAE@AAVCThing@@@Z; its only caller is the landed type factory 0x004D81E6 (CTCCameraPointFixedPoint_Alloc); the base 0x004D3A03 stores vtable 0x0123AEDC (.?AVCTCCameraPointShapeActivationBase@@) after CTCCameraPointDefinitionBase 0x0075C180. Family G056 (seven such constructors; the propagated label
//   "CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun" is right only for 0x004DCA62).
// Callees: CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase(CThing&) 0x004D3A03 (landed callers bind it as ??0CTCCameraPointShapeActivationBase@@QAE@PAUCThing@@@Z; the PDB takes CThing&).
// Layout: Ego_r.pdb CTCCameraPointFixedPoint::TrackThing (bool) at retail +0x40; LookVector (C3DVector) after it has a trivial constructor.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#include "engine/CTCCameraPointGeneralCase.h"   // the base class with every virtual function
class CCharString;
class CTCCameraPointFixedPoint : public CTCCameraPointShapeActivationBase {   // virtual functions: FableWin.pdb class record; members: Ego_r.pdb
public:
    CTCCameraPointFixedPoint(CThing& thing);
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual void OnSerialseLeaf(CPersistContext &);
    bool TrackThing;                    // +0x40
    C3DVector LookVector;               // +0x44
};

CTCCameraPointFixedPoint::CTCCameraPointFixedPoint(CThing& thing)
    : CTCCameraPointShapeActivationBase(thing), TrackThing(true)
{
}