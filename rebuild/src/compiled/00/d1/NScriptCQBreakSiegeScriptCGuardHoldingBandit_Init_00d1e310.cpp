// NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init() -- make guard unpushable and attach to Knothole Glade village.
// Leaf: ?Init@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Native00D1E310 length196. Game slot844 SetIsPushableByHero8A6DD0,slot72 GetThingWithScriptName8A7D60,slot492 EntityAttachToVillage89D3A0.
// Literal12CAECC=VILLAGE_KNOTHOLEGLADE. Actual headers, real ScriptThing/Game virtual ABI; freefastcall counted callback.
// Naming wave 35: identity reg 00d1d42a "GuardHoldingBandit" in 00d1d100; Alloc 00d1e230; vtable 012caf54 slot 2; PDB ?Init@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGuardHoldingBandit::Init (wave3/labels_alloc.tsv); PDB ?Init@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CGuardHoldingBandit@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own)); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
void __cdecl operator delete(void* p);             // 0x00BFE9BC
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
struct CScriptThingImp;
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR      // copy constructor, assignment and destructor expanded at this row's sites
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript { class CQ_BreakSiegeScript; } using NScript::CQ_BreakSiegeScript;
struct CQ_SunnyvaleMasterData;
namespace NScript {
class CQ_BreakSiegeScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CGuardHoldingBandit;
};
}
namespace NScript {
class CQ_BreakSiegeScript::CGuardHoldingBandit {
public:
    virtual void v00();
    CGameScriptInterface*   Interface;             // +0x04
    CScriptThing            Me;                    // +0x08
    CQ_BreakSiegeScript*    ParentClass;           // +0x14
    CQ_SunnyvaleMasterData* PMasterData;           // +0x18
private:
    virtual void Init();                          // PDB ?Init@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ
};
}

void NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init()
{
    Interface->SetIsPushableByHero(Me, false);
    CCharString village("VILLAGE_KNOTHOLEGLADE", -1);
    Interface->EntityAttachToVillage(Me, Interface->GetThingWithScriptName(village));
}
