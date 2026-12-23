// CTCFishingRod::CTCFishingRod(CThing* parent) -- CTCBase(parent), this vtable, the def pointer cleared, then filled from the parent's def class (GetSubDef<CFishingRodDef>)
// Leaf: ??0CTCFishingRod@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCFishingRod@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2450, length 46 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CDefClassBase::GetSubDef<CFishingRodDef>(CDefPointer<..>*) @ 0x007E2390
// (on the def class at +0x70 of the parent thing; the bool result is dropped). Vtable 0x01270104 = CTCFishingRod
// (rtti-vtables.tsv); the landed factory 0x004D5F65 allocates 0x10 bytes for it.
// Layout: PDB CTCFishingRod (16 bytes): PDef +0xc (CDefPointer<CFishingRodDef const>).
// Shape: the def pointer's address is formed once (`lea eax,[esi+0Ch]`, before the vtable store) and serves both the
// inline constructor's zero store (`mov dword ptr [eax],0`) and the GetSubDef argument; ParentThing is re-read for the
// def class chain. No EH frame: the module is built without /EHsc.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
// Naming (wfr3 C06): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCFishingRodDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCFishingRodDef@@@@@Z, the target's own self (was the stand-in ?GetSubDef_007e2390@CDefClassBase@@QAE_NPAUCDefPointer@@@Z
//   over row-local CDefClassBase / CDefPointer models). CFishingRodDef is only named here (forward declaration).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CCharString; enum ETCInterfaceType;
class CFishingRodDef;

class CThing { public:
    unsigned char  _pad[0x70];
    CDefClassBase* m_pDefClass;                  // +0x70
};

class CTCFishingRod : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
 public:
    CDefPointer<const CFishingRodDef> PDef;      // +0x0c
    CTCFishingRod(CThing& parent);
};

CTCFishingRod::CTCFishingRod(CThing& parent)
    : CTCBase(parent), PDef()
{
    ParentThing->m_pDefClass->GetSubDef(&PDef);
}