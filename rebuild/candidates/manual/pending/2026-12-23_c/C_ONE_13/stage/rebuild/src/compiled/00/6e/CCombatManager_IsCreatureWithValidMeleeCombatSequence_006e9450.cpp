// Leaf: ?IsCreatureWithValidMeleeCombatSequence@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z
// CCombatManager::IsCreatureWithValidMeleeCombatSequence(const CThingCreatureBase&) -- whether any of the creature's combat sequences is a valid melee sequence in a valid zone
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E9450, 117 bytes of code (`ret 4`).
// Callees: the combatant map's find @ 0x006F0250 (STLport tree lookup on the 64-bit UniqueID; label "RedblackTree_FindLE"),
//          each sequence's virtual IsMeleeSequence (slot 7) and IsValid (slot 12), CCombatSequenceBase::IsZoneValid @ 0x008B0610.
// Shape: the inlined GetCombatantInfo(creature) -- the UniqueID copied into a frame local whose address goes to find, the
//          found node's value taken WITHOUT an end() test -- gives a reference local (edi, advanced to the value after
//          the vector words were read); the sequence end is re-read every pass; the three tests are one `&&` chain with
//          the shared `mov al,1` exit after the loop's false tail. Model of the landed IsCreatureFightingThing (0x006E9310).
// Name fix (NF185, 2026-11-20, q4389): the invented CRetailRbMap_UID_CombatantInfo stand-in is replaced in place by the STLport
//   map<unsigned __int64, CCombatantInfo> (stlport/fable_map.h); its _M_find<unsigned __int64> 0x006F0250 is declared only
//   (FABLE_RETAIL_STLP_TREE_MFIND_DECL), as the stand-in find was; FABLE_RETAIL_STLP_TREE_CONSTFIND gives the const find body.
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_ISCREATUREWITHVALIDMELEECOMBATSEQUENCE_ONE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CCombatManager.h"

bool CCombatManager::IsCreatureWithValidMeleeCombatSequence(const CThingCreatureBase& creature) const
{
    const CCombatantInfo& info = Combatants.find(creature.GetUniqueID())->second;
    for (std::vector<CCountedPointer<CCombatSequenceBase> >::const_iterator it = info.AttackerInfo.CombatSequences.begin(); it != info.AttackerInfo.CombatSequences.end(); ++it) {
        const CCombatSequenceBase* sequence = &**it;
        if (sequence->IsMeleeSequence() && sequence->IsValid() && sequence->IsZoneValid())
            return true;
    }
    return false;
}
