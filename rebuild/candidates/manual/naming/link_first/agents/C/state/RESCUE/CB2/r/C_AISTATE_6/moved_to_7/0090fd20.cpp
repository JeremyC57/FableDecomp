// CAIStateGroup_MinionSitAtSchool::IsRunnable() -- runnable when the villager's village says it is time to go to
// Leaf: ?IsRunnable@CAIStateGroup_MinionSitAtSchool@@MAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// school and the seat base agrees.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090FD20, length 132 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x23 = CTCVillager, bit 3 of the bitset
// dword at +0x24), GFGetPVillageInterface @ 0x007EE540 (twice: null test, then the call object), the second world
// accessor @ 0x008FCFA0, CTCVillage::IsTimeToGoToSchool(CThingAICreature*, CWorld*, bool) @ 0x0065A8EE,
// CAIStateGroup_MinionSitOnSeatBase::IsRunnable @ 0x0090F9C0.
// Shape: one bool `&&` chain returned through the full register (`mov eax,1` / `xor eax,eax`): interface present,
// village exists, IsTimeToGoToSchool(creature, world, true), base IsRunnable. The villager pointer stays in edi
// across the chain, `this` in ebx; the creature is a named local loaded before the argument pushes (`push 1`
// first: right-to-left) so it rides in esi across the world call (three callee-saved registers).
// Layout local (the engine header flattens the base).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

class CTCVillage { public:
    bool IsTimeToGoToSchool(CThingAICreature*, const CWorld&, bool);   // 0x0065A8EE
};
class CTCVillageMember : public CTCBase { public:
    CTCVillage* GetPVillage() const;            // 0x007EE540
};

bool CAIStateGroup_MinionSitAtSchool::IsRunnable()
{
    CTCVillageMember* member;
    return GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member)
        && member->GetPVillage() != 0
        && member->GetPVillage()->IsTimeToGoToSchool(&GetCreature(), GetWorld(), true)
        && CAIStateGroup_MinionSitOnSeatBase::IsRunnable();
}
