// CTCCupboard::CTCCupboard(CThing& thing) -- CTCBase(thing), then this class's vtable and Animating = false
// Leaf: ??0CTCCupboard@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D369B, 28 bytes (size-optimised TU, odd entry), thiscall, `ret 4`. Vtable 0x0123AB9C.
// Identity: CTCCupboard::CTCCupboard(CThing&) -- proven; evidence: it stores vtable 0x0123AB9C whose RTTI is .?AVCTCCupboard@@ : CTCBase : CBaseClassNonCopyable : CBaseClass;
//   FableWin.pdb name set holds ??0CTCCupboard@@QAE@AAVCThing@@@Z; its only caller is the landed type factory 0x004D7F42 (CTCCupboard_Alloc: news 0x10 bytes). Family G056 (seven such constructors; the propagated label
//   "CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun" is right only for 0x004DCA62).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800 (the TC base constructor, bound under this name).
// Layout: Ego_r.pdb CTCCupboard::Animating (bool) at retail +0x0c.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
class CTCCupboard : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;

public:
    CTCCupboard(CThing& thing);
    bool Animating;                    // +0x0c
};
CTCCupboard::CTCCupboard(CThing& thing)
    : CTCBase(thing), Animating(false)
{
}