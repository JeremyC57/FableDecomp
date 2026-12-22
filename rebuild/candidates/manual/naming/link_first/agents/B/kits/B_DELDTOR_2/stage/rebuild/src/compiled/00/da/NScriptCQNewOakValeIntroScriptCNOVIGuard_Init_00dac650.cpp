// NScript::CQ_NewOakValeIntroScript::CNOVI_Guard::Init() -- make the Oakvale guard undamageable, unkillable and not counted for combos, centre his wander on his home position (0..6 m), put him in scripting state group 4 and keep his weapons out
// Leaf: ?Init@CNOVI_Guard@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members Count->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DAC650, 272 bytes, plain `ret` (virtual, slot 2).
// Callees (CGameScriptInterface virtuals, retail slot / address; ghidra_out/cgsi_vtable_slots.tsv is 4 rows high here):
//   EntitySetAsDamageable 516 0x0088EAD0, EntitySetAsKillable 517 0x0088EB30, EntitySetAsToAddToComboMultiplierWhenHit
//   526 0x0088EBC0, SetWanderCentrePoint 763 0x008A23B0, SetWanderMinDistance 766 0x008A2690, SetWanderMaxDistance 769
//   0x008A2950, SetScriptingStateGroup 784 0x008A36D0 (CScriptThing BY VALUE: inline CBaseClass vtable 0x01231710 then
//   CScriptThing vtable 0x01238C8C stored into the argument area, PImp copied with add-ref), EntitySheatheWeapons 506
//   0x00890BA0; CScriptThing slot 7 GetHomePos() (+0x1c, C3DVector built straight into the argument area).
// Layout: entity-script base as the landed CNOVI_Theresa::Init 0x00DAC4F0: vptr +0, CGameScriptInterface* +4, Me +8.
// Naming wave 35: identity reg 00dabbd3 "NOVI_Guard" in 00dabac0; Alloc 00dac580; vtable 012d83c0 slot 2; PDB ?Init@CNOVI_Guard@CQ_NewOakValeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CNOVI_Guard::Init (wave3/labels_alloc.tsv); PDB ?Init@CNOVI_Guard@CQ_NewOakValeIntroScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CNOVI_Guard@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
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
    class CNOVI_Guard;
};
}
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_Guard {
public:
    virtual void v00();
    CGameScriptInterface* GSI;                   // +0x04
    CScriptThing Me;                             // +0x08
    CQ_NewOakValeIntroScript* ParentClass;       // +0x14
    CQ_SunnyvaleMasterData* PMasterData;         // +0x18
private:
    virtual void Init();                          // PDB ?Init@CNOVI_Guard@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
};
}
void NScript::CQ_NewOakValeIntroScript::CNOVI_Guard::Init()
{
    GSI->EntitySetAsDamageable(Me, false);
    GSI->EntitySetAsKillable(Me, false, false);
    GSI->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    GSI->SetWanderCentrePoint(Me, Me.GetHomePos());
    GSI->SetWanderMinDistance(Me, 0.0f);
    GSI->SetWanderMaxDistance(Me, 6.0f);
    GSI->SetScriptingStateGroup(Me, (EScriptingStateGroups)4);
    GSI->EntitySheatheWeapons(Me, false);
}