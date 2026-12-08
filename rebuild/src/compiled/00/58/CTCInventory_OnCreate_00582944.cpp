// CTCInventory::OnCreate() -- registers the inventory screen with the GUI manager, resolves its inventory def from the thing's CInventory sub-def, runs the base OnCreate and leaves quick-access assignment off
// Leaf: ?OnCreate@CTCInventory@@UAEXXZ
// Name (DEF60 2026-12-08, run inv; was ?OnCreate@CTCInventory@@QAEXXZ): Ego_r.pdb and FableWin.pdb ?OnCreate@CTCInventory@@UAEXXZ (public virtual, the
//   CTCBase slot-4 override; the landed constructor 0x00590D32 emits it in vftable slot 4). Name-only: the local model's OnCreate is declared
//   virtual; the bytes are unchanged. Not yet on engine/CTCInventory.h: retail's last sub-def release has no null test (`dec [edi+4] ; jne`
//   0x005829BD), which no engine/CDefPointer.h release form gave in a synthetic probe
//   (a local pointer class; the row itself was not compiled on the shared header, and 0x0066BC10's GETSUBDEF_NOINLINE device was not tried) (DEBT D60-6).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00582944, 137 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), no EH frame.
// Callees: CPlayerGui::GetPHeroInfoScreensManager @ 0x00437CD0 (+0x32C) on the singleton @ 0x013B8790, and
//          NHeroInformationScreens::CManager::RegisterScreen(const CBase*) @ 0x0066EB11 (argument = this as the
//          NHeroInformationScreens::CBase base at +0x130, null-safe `neg ; sbb ; and`),
//          CDefClassBase::GetSubDef<CInventorySubDef>(CDefPointer*) @ 0x00485815, NInventory::CTCInventoryBase::SetPDef
//          (long) @ 0x005BDB4D, NInventory::CTCInventoryBase::OnCreate() @ 0x005C0121 (qualified base call),
//          SetQuickAccessAssign(bool) @ 0x00581A14.
// Shape: the screen argument is evaluated before the manager getter (arguments first); the thing's def pointer is a
// by-value GetDef() temporary (a named copy in a block compiles the same);
// by-value CDefPointer copy (add-ref and release both null-tested) living in edi just for the GetSubDef call; the
// zeroed sub-def pointer local is released by hand at the end without a null test. In this size TU the CDefPointer
// copy ctor and dtor only inline as `__forceinline`.
// Layout: CTCInventory screen base subobject +0x130, quick-access-assign-pending flag +0x1CE; retail CThing def
// pointer object +0x70; sub-def +0x78 the inventory def's global index.
// NF79 (round 7, q10960): the screen manager is NHeroInformationScreens::CManager and the screen base NHeroInformationScreens::CBase
//   (engine/NHeroInformationScreens_CManager.h REGISTER opt-in, NHeroInformationScreens_CBase.h; Ego_r.pdb / FableWin.pdb
//   ?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ and ?RegisterScreen@CManager@NHeroInformationScreens@@QAEXPBVCBase@2@@Z);
//   were the stand-ins CScreenManager / CScreenBase / CPlayerGui::GetScreenManager. The other local models are pre-existing.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

struct CRefCounted {
    virtual void v00();
    virtual void Destroy();                          // slot 1 (+0x04)
    long RefCount;                                   // +0x04
};

class CCreatureDef : public CRefCounted { public:    // the owner's creature sub-def
    unsigned char _pad_0x08[0x70];
    long          InventoryDefIndex;                 // +0x78
};

template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
    FABLE_FORCEINLINE CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) ++Object->RefCount; }
    FABLE_FORCEINLINE ~CDefPointer() { if (Object && --Object->RefCount == 0) Object->Destroy(); }
    T* operator->() const { return Object; }
};

// agentNF15: the GetSubDef out slot is CDefPointer<const CCreatureDef>, released by hand below (no null test): a dtor-less
//   specialisation (the landed agentNF14 idiom for hand-released out slots).
template <> class CDefPointer<const CCreatureDef> { public:
    CCreatureDef* Object;
    CDefPointer() : Object(0) {}
};

class CDefClassBase : public CRefCounted { public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x00485815 GetSubDef<CCreatureDef> (Ego_r.pdb member template)
};
class CThingDef : public CDefClassBase { public:
};
void* FindDef_CThingDef_GetSubDef_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only inline, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* out) const
{
    void* def = FindDef_CThingDef_GetSubDef_0();
    if (!def)
        return false;
    *(void**)out = def;
    return true;
}
#pragma auto_inline(on)

class CThing { public:
    unsigned char           _pad_0x00[0x70];
    CDefPointer<CThingDef>  PDef;                    // +0x70
    FABLE_FORCEINLINE CDefPointer<CThingDef> GetDef() const { return PDef; }
};

#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER_REFERENCE   // NF300: the PDB reference form (0x0066EB11)
#include "engine/NHeroInformationScreens_CManager.h"

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0 (+0x32C)
};


struct CTCInventoryBase {
    virtual void v00();                              // +0x00 vtable
    CThing*       ParentThing;                       // +0x04 CTCBase
    unsigned char _pad_0x08[0x128];
    void SetPDef(long globalDefIndex);               // 0x005BDB4D
    void OnCreate();                                 // 0x005C0121
};

class CTCInventory : public CTCInventoryBase, public NHeroInformationScreens::CBase { public:    // CBase at +0x130
    unsigned char _pad_0x134[0x9A];
    bool          QuickAccessAssignPending;          // +0x1CE

    void SetQuickAccessAssign(bool assign);          // 0x00581A14
    virtual void OnCreate();                         // slot 4 (CTCBase::OnCreate override)
};

void CTCInventory::OnCreate()
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> pdef;
    ParentThing->GetDef()->GetSubDef(&pdef);
    CCreatureDef* def = pdef.Object;
    SetPDef(def->InventoryDefIndex);
    CTCInventoryBase::OnCreate();
    SetQuickAccessAssign(false);
    QuickAccessAssignPending = false;
    if (--def->RefCount == 0)
        def->Destroy();
}