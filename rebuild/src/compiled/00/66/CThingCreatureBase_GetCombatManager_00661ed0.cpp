// CThingCreatureBase::GetCombatManager() -- the world's combat manager.
// Leaf: ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661ED0, 9 bytes, __thiscall: `call 0x004C7AA0 ; mov eax,[eax+4Ch] ; ret`.
// Port (agent BEH30, 2026-12-06): HEAD's row was the free stand-in ?CThingCreatureBase_GetCombatManager@@YIPAVCCombatManager@@PAVCThingCreatureBase@@@Z
//   calling the made-up ?CThingCreatureBase_GetCombatBase@@YIPAXPAVCThingCreatureBase@@@Z.
//   - Self: Ego_r.pdb 0x0053CD20 + FableWin.pdb 0x01D8B270 ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ (the non-const
//     overload; the const QBE twin is 0x00661EC0, Ego_r 0x0053CD10, which calls PeekWorld 0x004C7AB0), already declared in
//     engine/CThingCreatureBase.h (`CCombatManager& GetCombatManager(); // 0x00661ED0`) and bound by landed callers (0x006AA230).
//   - 0x004C7AA0 is Ego_r + FableWin ?GetWorld@CThing@@IAEAAVCWorld@@XZ (protected; landed self since BEH29 uSB); the +0x4C read is FableWin's
//     inline ?GetCombatManager@CWorld@@QAEAAVCCombatManager@@XZ (FABLE_RETAIL_CWORLD_COMBATMANAGER: *PThingCombatManager_ptr).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"

CCombatManager& CThingCreatureBase::GetCombatManager()
{
    return GetWorld().GetCombatManager();
}
