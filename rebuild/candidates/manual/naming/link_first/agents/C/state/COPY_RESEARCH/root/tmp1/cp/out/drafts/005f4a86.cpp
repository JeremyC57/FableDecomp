// CTCInventoryAbilities::OnCreate() -- registers the abilities screen, points the inventory at its def, runs the base OnCreate and initialises abilities and expressions once (not while a hero state is about to load)
// Leaf: OnCreate
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F4A86, 170 bytes; frame-pointer size TU
// (`#pragma optimize("s", on)`). The twin of the landed CTCInventoryWeapons::OnCreate
// (0x005C3057) with the abilities def and the one-time initialisation.
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const @ 0x00437CD0 (through (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) @ 0x013B8790),
//          NHeroInformationScreens::CManager::RegisterScreen(const CBase*) @ 0x0066EB11, CDefClassBase::GetSubDef<T>
//          (CDefPointer<const T>*) @ 0x00485815, CTCInventoryBase::SetPDef(long) @ 0x005BDB4D, CTCInventoryBase::
//          OnCreate() @ 0x005C0121, CTCBase::PeekWorld() const @ 0x00686A80, InitialiseAbilities() @ 0x005EEDE2,
//          InitialiseExpressions() @ 0x005F3E3E; the defs' slot 1 on release.
// Shape: the screen argument is the null-safe conversion to the NHeroInformationScreens::CBase secondary base at
// +0x130 (`neg ; sbb ; and`); the owner's def is held by a CDefPointer temporary
// around GetSubDef and the abilities sub-def by a CDefPointer local, whose HeroAbilitiesScreenInventory (+0x84) goes to SetPDef.
// The one-time init tests Initialised and the
// world's SerialisingAboutToLoadHeroState (+0x101) as two nested ifs.
// Layout: retail CTCInventoryBase 0x130 bytes, ParentThing +0x04; CTCInventoryAbilities::Initialised +0x141 (PDB
// +0x159); CThing PDef +0x70; retail CWorld SerialisingAboutToLoadHeroState +0x101 (PDB +0x10D).
// Layout (supersedes any local-model note above): engine/CWorld.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#define CWorld CWorldDonor
#include "engine/CWorld.h"
#undef CWorld
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // GetSubDef<CCreatureDef> 0x00485815, frame-pointer size body
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureDef.h"
// The bodies above have the command-line mode: the size setting of this row starts here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

class CThing { public:
    unsigned char _pad00[0x70];
    CDefPointer<const CDefClassBase> PDef;                 // +0x70
};
namespace NHeroInformationScreens {
class CBase { public:                                       // vtable 0x0123A3E0
    virtual void v00();
    virtual void v01();
    virtual void v02();
};
class CManager { public:
    void RegisterScreen(const CBase& screen);        // 0x0066EB11
};
}
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0
};

class CWorld : public CWorldDonor {
 public:
};

class CTCBase
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void OnCreate();                         // slot 4
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};

// Naming (NF481 gen): 0x005C0121 ?OnCreate@CTCInventoryBase@NInventory@@UAEXXZ (was ?OnCreate@CTCInventoryBase_Abilities@@UAEXXZ, MEMBER)
namespace NInventory { class CTCInventoryBase { public: virtual void OnCreate(void); }; }  // NF481: PDB declaration (bodiless, r3)
struct CTCInventoryBase_Abilities : public CTCBase {
    virtual void OnCreate();
                  // retail 0x130 bytes
    CThing* ParentThing;                             // +0x04
    unsigned char _pad08[0x130 - 0x08];
    void SetPDef(long globalDefIndex);               // 0x005BDB4D
};

class CTCInventoryAbilities : public CTCInventoryBase_Abilities, public NHeroInformationScreens::CBase {
public:
    unsigned char _pad_0x134[0x0D];
    bool          Initialised;                       // +0x141
    void InitialiseAbilities();                      // 0x005EEDE2
    void InitialiseExpressions();                    // 0x005F3E3E
    virtual void OnCreate();
};

void CTCInventoryAbilities::OnCreate()
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> creatureDef;
    CDefPointer<const CDefClassBase>(ParentThing->PDef)->GetSubDef(&creatureDef);
    SetPDef(creatureDef->HeroAbilitiesScreenInventory);
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->NInventory::CTCInventoryBase::OnCreate();
    if (!Initialised) {
        if (!PeekWorld().SerialisingAboutToLoadHeroState) {
            InitialiseAbilities();
            InitialiseExpressions();
            Initialised = true;
        }
    }
}
