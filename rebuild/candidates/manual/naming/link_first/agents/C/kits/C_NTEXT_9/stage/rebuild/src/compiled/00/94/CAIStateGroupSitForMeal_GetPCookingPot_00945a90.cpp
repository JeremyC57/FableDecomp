// CAIStateGroup_SitForMeal::GetPCookingPot() -- find the cooking pot among the things of the creature's home
// Leaf: ?GetPCookingPot@CAIStateGroup_SitForMeal@@ABEPAVCThing@@XZ
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00945A90, length 121 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the home at CThingAICreature+0x168, then the found
// element), CVectorMap::LowerBound @ 0x0040F020 (inlined GetTC, type 0x21 = bit 1 of the presence word
// at +0x24), std::find_if<list iterator, CIsCookingPot> @ 0x00945FD0 (/Gr algorithm TU: hidden result in ecx,
// both iterators and the 1-byte predicate on the stack, `ret 0Ch`).
//
// Shape: `home != 0 && home->GetTC(TCI_THING_OWNER, &owner)` (the bool lookup is the second `je` to the null
// tail), then find_if over the list of the building's CTCThingOwner with a VALUE-INITIALISED one-byte predicate (`CIsCookingPot()` with
// no user constructor gives the `mov byte ptr [esp+4],0` before the dword push); the key, the predicate and
// the returned iterator all share the single `push ecx` frame slot. A hit returns the element's GetPItem, a
// miss (end() re-read from the list head) or no home returns null.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_GETPCOOKINGPOT_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCThingOwner.h"
#include "engine/CAIStateGroup_SitForMeal.h"

namespace {
class CIsCookingPot {                                    // Ego_r.pdb: one bool
public:
    bool operator()(const CIntelligentPointer<CThing>& thing) const;   // 0x00945DE0
    bool Free;
};
}

CThing* CAIStateGroup_SitForMeal::GetPCookingPot() const
{
    CThingBuilding* home = GetCreature().GetHomeBuilding();
    CTCThingOwner* owner;
    if (home != 0 && home->GetTC(TCI_THING_OWNER, &owner)) {
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        std::list<CIntelligentPointer<CThing> >::const_iterator first = things.begin();
        std::list<CIntelligentPointer<CThing> >::const_iterator it = std::find_if(first, things.end(), CIsCookingPot());   // 0x00945FD0
        if (it != things.end())
            return (*it).Get();
    }
    return 0;
}
