// CTCFollowed::QuitAIFollower(CThingAICreature* creature) -- release an AI follower: drop it from both follower lists, tell the follow-action component, post a "stopped following" opinion deed at the hero, clear its emote icon, and if it has neither a live home nor a live work building stop persisting it
// Leaf: QuitAIFollower
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
//
// Retail 0x006D56E0, 358 bytes (`ret 4`).
// Callees: CTCFollowed::IsAIFollower @ 0x006D4DB0, list<CIntelligentPointer<CThingAICreature>>::remove @ 0x0065DE48 and
// list<CIntelligentPointer<CThing>>::remove @ 0x0065DE8A (catalog "SetScriptBrushThingsToMove", propagated), CBaseIntelligentPointer
// ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10, the component-map LowerBound @ 0x0040F020
// (kinds 0x7a and 0x51), the 0x7a component's follower handler @ 0x006AEBA0, CThing::GetPos @ 0x004C73D0,
// CTCHeroOpinionDeedLog::PostDeed @ 0x006C6990 (deed 0x31), CTCFollowed::RemoveEmoteIcon @ 0x006D5050, CThing::SetAsGameStatePersisted
// @ 0x004C7880.
// Layout: Ego_r.pdb CTCFollowed Followers +0x0c, AIFollowers +0x10 (retail one-pointer lists); CThingAICreature HomeBuilding +0x168,
// WorkBuilding +0x170 (PDB +0x190/+0x198); CThing bitset +0x20, map +0x44, Dead bit 0 of +0x91, LevelPersistent bit 4 of +0x92.
// Shape: each remove gets an intelligent-pointer temporary (base ctor, vtable store, SetPItem, direct dtor); the two lookups are the
// out-parameter GetInterface with the result unchecked; the deed lookup's thing is a named local reused for the position.
// Naming (NF491 sr491): self ?QuitAIFollower@CTCFollowed@@QAEXPAVCThingAICreature@@@Z -> ?QuitAIFollower@CTCFollowed@@QAEXAAVCThingAICreature@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_REGIONLOAD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCFollowed.h"
#include "engine/EOpinionDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CTCRegionFollower.h"

void CTCFollowed::QuitAIFollower(CThingAICreature& creature)
{
    if (IsAIFollower(&creature)) {
        AIFollowers.remove(CIntelligentPointer<CThingAICreature>(&creature));
        Followers.remove(CIntelligentPointer<CThing>(&creature));
        CTCRegionFollower* ptc_region_follower;
        ParentThing->GetTC(&ptc_region_follower);
        ptc_region_follower->RemoveFollower(creature);
        CThing* thing = ParentThing;
        CTCHeroOpinionDeedLog* ptc_deedlog;
        thing->GetTC(&ptc_deedlog);
        ptc_deedlog->PostDeed(OPINION_DEED_TYPE_FOLLOWER_QUIT, thing->GetPos(), &creature, &creature, (EOpinionPostDeedType)1, false, false, 0, false, 0);
        RemoveEmoteIcon(creature);
        if (!IS_THING_ALIVE(creature.GetHomeBuilding()) && !IS_THING_ALIVE(creature.GetWorkBuilding())) {
            creature.SetAsGameStatePersisted(false);
            creature.SetAsLevelPersistent(false);
        }
    }
}
