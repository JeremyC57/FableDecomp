// CCombatSequenceBase::IsZoneValid() const -- does the defender's predicted combat zone intersect this sequence's zone mask
// Leaf: ?IsZoneValid@CCombatSequenceBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0610, length 47 bytes (+ int3 padding). Ego_r.pdb 0x008EBB00 / FableWin.pdb 0x02A38530
//   ?IsZoneValid@CCombatSequenceBase@@QBE_NXZ (const; the landed caller 0x006EB600 binds that spelling).
// Callees: GetFramesToPredictTargetPosition (slot 16, `call [eax+40h]`), CThingCreatureBase::GetCombatManager 0x00661ED0 on Creature
//   (`mov ecx,[esi+1Ch]` is both the second GetDefenderZone argument and `this`; Ego_r 0x0053CD20 / FableWin 0x01D8B270
//   ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ: a reference member is not const in a const method, so the non-const
//   overload), CCombatManager::GetDefenderZone 0x006E99B0 (defender Target, attacker Creature, frames ahead), GetZone (slot 15, `call [eax+3Ch]`).
// Port (agent BEH32, 2026-12-06, T3 nf305): the stand-in CCombatSequenceBase_Retail model and the free `GetCombatManager()` (HEAD's binder
//   spelling ?GetCombatManager@@YAPAVCCombatManager@@XZ, in no PDB set) replaced by engine/CCombatSequenceBase.h (Creature +0x1C, Target +0x20
//   as references), engine/CThingCreatureBase.h and engine/CCombatManager.h. The frame count goes through a local: written inline, VC7.1
//   loads the Creature reference before the slot-16 call and keeps it in edi (49 v 47 bytes); retail loads it after, into ecx. The bool is
//   `(zone & GetZone()) != 0` written with the ternary
//   so VC7.1 emits the bare `setne al` (HEAD's form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_COMBAT_DEFENDER_ZONE_PASS23
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ECombatZone.h"
#include "engine/CCombatManager.h"
#include "engine/CCombatSequenceBase.h"

bool CCombatSequenceBase::IsZoneValid() const
{
    long frames = GetFramesToPredictTargetPosition();
    return (GetZone() & Creature.GetCombatManager().GetDefenderZone(Target, Creature, frames)) != 0 ? true : false;
}
