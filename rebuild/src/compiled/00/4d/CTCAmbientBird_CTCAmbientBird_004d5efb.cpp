// CTCAmbientBird::CTCAmbientBird(CThing& owner) -- CTCBase(owner), zero initial height, this class's vtable, not flying
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5EFB, length 33 bytes.
// Leaf: ??0CTCAmbientBird@@QAE@AAVCThing@@@Z
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800. Vtable 0x0123DC0C = CTCAmbientBird (rtti-vtables.tsv). Ego_r.pdb
// CTCAmbientBird (0x14 bytes): bool Flying +0x0c, float InitialHeight +0x10.
// Shape: the size-optimised factory module: `#pragma optimize("s", on)` (pass-through `push dword ptr [esp+8]`); the float
// zero is `fldz ; fstp` ahead of the vtable store, the byte after it (the same shape as 0x0044C47B).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;


struct CTCAmbientBird : CTCBase {   // vtable 0x0123DC0C
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    bool  Flying;                              // +0x0c
    float InitialHeight;                       // +0x10
    CTCAmbientBird(CThing& owner);
};

CTCAmbientBird::CTCAmbientBird(CThing& owner)
    : CTCBase(owner), Flying(false), InitialHeight(0.0f)
{
}