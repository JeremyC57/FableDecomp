// CTCInterestingToVillagers::CTCInterestingToVillagers(CThing& thing) -- CTCBase(thing), then this class's vtable and a null PDef
// Leaf: ??0CTCInterestingToVillagers@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB0CA, 28 bytes (size-optimised TU, odd entry), thiscall, `ret 4`. Vtable 0x012402F4.
// Identity (proven): CTCInterestingToVillagers::CTCInterestingToVillagers(CThing&); evidence: it stores vtable 0x012402F4 whose RTTI is .?AVCTCInterestingToVillagers@@ : CTCBase : CBaseClassNonCopyable : CBaseClass;
//   FableWin.pdb holds ??0CTCInterestingToVillagers@@QAE@AAVCThing@@@Z; its only caller is the TC type factory 0x004DC821 (`new CTCInterestingToVillagers(thing)`).
// Label: the manifest's "CTCCameraCollision" is propagated (family J079: five byte-identical TC constructors; retail has no
//   identical-code folding).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800 (agent951 G056's spelling).
// Layout: Ego_r.pdb CTCInterestingToVillagers::PDef (CDefPointer<const CInterestingToVillagersDef>) at +0x0C.
// Shape: agent951 G056 (0x004D369B) with a CDefPointer member: its inline default constructor nulls Object (`and dword ptr [esi+0Ch],0`
//   under /Os).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
class CDefPointeeBase;
template <class T> class CDefPointer {                     // Ego_r.pdb 4 bytes
public:
    CDefPointer() : Object(0) { }
    CDefPointeeBase* Object;                               // +0x00
};
class CInterestingToVillagersDef;
class CTCInterestingToVillagers : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
    virtual void OnInitialActivate();

public:
    CTCInterestingToVillagers(CThing& thing);
    CDefPointer<const CInterestingToVillagersDef> PDef;                    // +0x0c
    public: virtual ~CTCInterestingToVillagers();   // its own function in retail
};
CTCInterestingToVillagers::CTCInterestingToVillagers(CThing& thing)
    : CTCBase(thing)
{
}