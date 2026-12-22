// NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWife::Init() -- reset the affair wife's flags and make her an untouchable, unpushable NPC without deed reactions
// Leaf: ?Init@CNOVI_AffairWife@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members Count->RefCount are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DB2A70, 160 bytes. __fastcall, `ret`.
// Class: catalog "CTalkingTrader1::Init" is wrong. 0x00DB2A70 is slot 2 of the vtable 0x012D8C98 (no RTTI) that the ctor
//        0x00DB29A0 stores; that ctor is registered under the entity-script name "NOVI_AffairWife" (0x012D82E8, factory
//        record at 0x00DABE9D), and the byte stores match CNOVI_AffairWife (PDB, 0x20): GoingForHusband +0x1C,
//        ForceFirstTimeSpeak +0x1D, SaidRunningLine +0x1E.
// Callees (CGameScriptInterface virtuals, retail slot / address): EntitySetAsDamageable 516 0x0088EAD0, EntitySetAsKillable 517
//        0x0088EB30, EntitySetAsToAddToComboMultiplierWhenHit 526 0x0088EBC0, SetThingHasInformation 360 0x0088E440,
//        EntitySetAsUseMovementInActions 529 0x0088EC20, SetIsPushableByHero 844 0x008A6DD0 (CScriptThing BY VALUE: inline
//        CBase vtable 0x01231710 then CScriptThing vtable 0x01238C8C), EntitySetDeedReactionsEnabled 595 0x0088F850.
// Layout: entity-script base: vptr +0x00, CGameScriptInterface* +0x04, CScriptThing Me +0x08 (12 bytes); ParentClass +0x14,
//         PMasterData +0x18.
// Naming wave 35: identity reg 00dabe9d "NOVI_AffairWife" in 00dabac0; Alloc 00db29a0; vtable 012d8c98 slot 2; PDB ?Init@CNOVI_AffairWife@CQ_NewOakValeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CNOVI_AffairWife::Init (wave3/labels_alloc.tsv); PDB ?Init@CNOVI_AffairWife@CQ_NewOakValeIntroScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CNOVI_AffairWife@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Model (2026-12-22, kit B_DELDTOR_2): CScriptThing is the shared engine/CScriptThing.h with all 79 slots of the table 0x01238C8C (was a local model with a short table). Its empty destructor is inline, so the copies of 0x004AA840 and 0x004AB170 here equal those rows.
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                          // vtable 0x01231710; ~CBaseClass 0x0099A2E0 (was a row-local struct CBase)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "engine/CScriptThing.h"                        // vtable 0x01238C8C (was a row-local model with a short table); the implicit copy expands here
inline CScriptThing::~CScriptThing() { }               // 0x004AA840, inline in retail (the deleting destructor 0x004AB170 expands it)
#include "engine/CGameScriptInterface.h"
namespace NScript { class CQ_NewOakValeIntroScript; } using NScript::CQ_NewOakValeIntroScript;
struct CQ_SunnyvaleMasterData;
namespace NScript {
class CQ_NewOakValeIntroScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CNOVI_AffairWife;
};
}
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_AffairWife {
public:
    virtual void v00();
    CGameScriptInterface* GSI;                   // +0x04
    CScriptThing Me;                             // +0x08
    CQ_NewOakValeIntroScript* ParentClass;       // +0x14
    CQ_SunnyvaleMasterData* PMasterData;         // +0x18
    bool GoingForHusband;                        // +0x1c
    bool ForceFirstTimeSpeak;                    // +0x1d
    bool SaidRunningLine;                        // +0x1e
private:
    virtual void Init();                          // PDB ?Init@CNOVI_AffairWife@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
};
}
void NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWife::Init()
{
    GoingForHusband = false;
    ForceFirstTimeSpeak = true;
    GSI->EntitySetAsDamageable(Me, false);
    GSI->EntitySetAsKillable(Me, false, false);
    GSI->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    GSI->SetThingHasInformation(Me, false, true, false);
    GSI->EntitySetAsUseMovementInActions(Me, false);
    GSI->SetIsPushableByHero(Me, false);
    SaidRunningLine = false;
    GSI->EntitySetDeedReactionsEnabled(Me, false);
}