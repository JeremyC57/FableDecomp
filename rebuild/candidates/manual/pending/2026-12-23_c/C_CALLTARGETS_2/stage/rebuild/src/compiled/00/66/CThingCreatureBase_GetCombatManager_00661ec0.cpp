// CThingCreatureBase::GetCombatManager() const -- the world's combat manager, read only.
// Leaf: ?GetCombatManager@CThingCreatureBase@@QBEABVCCombatManager@@XZ
// TU: Option S owner of 0x00662410 IsInMeleeAsAttacker and 0x00662430 IsInMeleeAsAttacked (thin rows), which have it expanded; thing_creature_base.obj.
#define FABLE_RETAIL_GROUP_ACTION_FACING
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_ISATTACKER
#define FABLE_RETAIL_CCOMBATMANAGER_ISATTACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00661EC0, 9 bytes: `call 0x004C7AB0 ; mov eax,[eax+4Ch] ; ret`.
// Name: Ego_r.pdb 0x0053CD10 and FableWin.pdb 0x01D8B230, the const overload; the other one is 0x00661ED0, next to it in both images.
// Callee: CThing::PeekWorld 0x004C7AB0 (protected). FableWin.pdb reads the member through the inline CWorld::PeekCombatManager.
const CCombatManager& CThingCreatureBase::GetCombatManager() const                  // 0x00661EC0
{
    return *PeekWorld().PThingCombatManager_ptr;
}

bool CThingCreatureBase::IsInMeleeAsAttacker() const                                 // 0x00662410
{
    return GetCombatManager().IsAttacker(*this);
}

bool CThingCreatureBase::IsInMeleeAsAttacked() const                                 // 0x00662430
{
    return GetCombatManager().IsAttacked(*this);
}
