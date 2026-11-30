// CAIStateGroup_MinionReactToCrime::IsGuardOnLevel() const -- true when a living guard (TCI_GUARD) lives in the creature's village
// Leaf: ?IsGuardOnLevel@CAIStateGroup_MinionReactToCrime@@ABE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00958C00, 163 bytes, `ret`.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (the inlined GetTC<CTCVillageMember>), CTCVillageMember::GetPVillage @ 0x007EE540 (twice),
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the inlined IS_THING_ALIVE and the HasTC read on each village person).
// NF559 (2026-11-30): onto engine/CAIStateGroup_MinionReactToCrime.h (FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME declares the private const
//   member, line 41) with the macro set of the landed sibling 0x00958840 (Update) and engine/CTCVillage.h's PeekVillagePeople; Ego_r.pdb /
//   FableWin.pdb ?IsGuardOnLevel@CAIStateGroup_MinionReactToCrime@@ABE_NXZ (also tabled here from 0x00958E20). Second check (NF542-2): the Ego_r
//   twin 0x0097D760 calls LowerBound, GetPVillage x2, GetPItem x3 (`ret`), FableWin's 0x02C08DD0 GetCreature, GetTC<CTCVillageMember>,
//   GetPVillage x2, PeekVillagePeople, the list walk, IS_THING_ALIVE, HasTC. Was the free __fastcall stand-in on row-local views.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_MinionReactToCrime.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_MinionReactToCrime::IsGuardOnLevel() const
{
    CTCVillageMember* village_member;
    if (GetCreature().GetTC(TCI_VILLAGE_MEMBER, &village_member)) {
        if (village_member->GetPVillage()) {
            const std::list<CIntelligentPointer<CThingAICreature> >& people = village_member->GetPVillage()->PeekVillagePeople();
            for (std::list<CIntelligentPointer<CThingAICreature> >::const_iterator it = people.begin(); it != people.end(); ++it) {
                if (IS_THING_ALIVE(*it) && (*it)->HasTC(TCI_GUARD))
                    return true;
            }
        }
    }
    return false;
}
