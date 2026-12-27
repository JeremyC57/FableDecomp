// CAIStateGroup_BoastingCrowdMember::OnReplace() -- when the boaster is alive and has a crowd component (interface 0x74), tells that component this creature has left the crowd
// Leaf: ?OnReplace@CAIStateGroup_BoastingCrowdMember@@MAEXXZ
// Name fix (PLAN3 S2_E2V, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_BoastingCrowdMember);
//   engine/CAIStateGroup_BoastingCrowdMember.h declares it protected virtual.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- HasTC + GetTC on a boaster local: the crowd loads straight into ecx before the creature argument
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095EBF0, length 107 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times on the boaster pointer at +0x14),
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetTC, interface 0x74 = bitset
// word 3 bit 20 -> `test dword ptr [eax+2Ch],100000h`), the component's virtual slot 29 (+0x74, RemoveMember) taking the creature.
// Shape: the same guard chain as IsStillValid (0x0095E870) as nested ifs falling to the shared epilogue; the
// component goes straight from the map entry into ecx and the creature argument is loaded after it.
// Classes: engine/CAIStateGroup_BoastingCrowdMember.h and engine/CTCCreatureGroupBoastingCrowd.h (account C, 2026-12-26); before, a local model.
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
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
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
#include "engine/CQuestManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CAIStateGroup_BoastingCrowdMember.h"

void CAIStateGroup_BoastingCrowdMember::OnReplace()
{
    if (PCrowdThing.Get() != 0 && !PCrowdThing.Get()->IsDead()) {
        CThing* boaster = PCrowdThing.Get();
        if (boaster->HasTC(TCI_CREATURE_GROUP_BOASTING_CROWD)) {
            CTCCreatureGroupBoastingCrowd& crowd = static_cast<CTCCreatureGroupBoastingCrowd&>(boaster->GetTC(TCI_CREATURE_GROUP_BOASTING_CROWD));
            crowd.RemoveMember(&GetCreature());
        }
    }
}
