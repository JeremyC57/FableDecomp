// CCombatActionBase::GetCombatManager() -- the acting creature's combat manager (PCreature +0x8, then the creature's out-of-line accessor)
// Leaf: ?GetCombatManager@CCombatActionBase@@IAEAAVCCombatManager@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00856B10, 15 bytes: `add ecx,8 ; call 0x00A01B50 ; mov ecx,eax ; jmp 0x00661ED0`.
// Identity (two sources): Ego_r.pdb 0x008369D0 / FableWin.pdb 0x02829500 ?GetCombatManager@CCombatActionBase@@IAEAAVCCombatManager@@XZ
//   (protected); Ego_r order const 0x008369C0 / this 0x008369D0 = retail 0x00856B00 / 0x00856B10 (the same 16-byte gap; the const twin
//   0x00856B00 has the same bytes: operator-> of the CIntelligentPointer member returns a non-const creature); the catalog already names it
//   CCombatActionBase::GetCombatManager, and the landed caller 0x008BF800 binds this spelling.
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50 (the CIntelligentPointer<CThingCreatureBase> operator->, engine
//   CIntelligentPointer.h), CThingCreatureBase::GetCombatManager 0x00661ED0 (Ego_r 0x0053CD20 / FableWin 0x01D8B270
//   ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ; tail jump).
// Port + respell (agent BEH32, 2026-12-06, T3 nf305): was the made-up free `Dest_val` (?Dest_val@@YIXPAX@Z) calling an address-named
//   stub ?dv_h2_00661ed0@@YIXPAX@Z; now the full CCombatActionBase branch (engine/CCombatActionBase.h, opened by FABLE_RETAIL_KRAKEN_ROAR as
//   the CCreatureAction_* headers document) and engine/CThingCreatureBase.h.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase.h"

CCombatManager& CCombatActionBase::GetCombatManager()
{
    return PCreature->GetCombatManager();
}
