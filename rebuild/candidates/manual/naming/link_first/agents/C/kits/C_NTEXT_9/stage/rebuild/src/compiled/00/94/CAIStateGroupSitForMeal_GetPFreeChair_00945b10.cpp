// CAIStateGroup_SitForMeal::GetPFreeChair() -- find a free chair among the things of the creature's home
// Leaf: ?GetPFreeChair@CAIStateGroup_SitForMeal@@ABEPAVCThingObject@@XZ
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?GetPFreeChair@CAIStateGroup_SitForMeal@@ABEPAVCThingObject@@XZ (private, const, returns the chair as
//   a CThingObject*), the spelling the landed 0x00945BD0 binds here; declared in engine/CAIStateGroup_SitForMeal.h.
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00945B10, length 122 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the home at CThingAICreature+0x168, then the found
// element), CVectorMap::LowerBound @ 0x0040F020 (inlined GetTC, type 0x21 = bit 1 of the presence word
// at +0x24), std::find_if<list iterator, CIsSeatWithSpaceOwnedBy> @ 0x00946020 (/Gr algorithm TU: hidden result
// in ecx, both iterators and the 4-byte predicate on the stack, `ret 0Ch`).
//
// Shape: the home is kept in edi (named local): it is null-tested, searched for its CTCThingOwner component
// (GetTC), and pushed as the predicate's only member (a 4-byte predicate class constructed from it is
// pushed straight from the register). A found element is returned only when its thing flag word at +0x6c has
// bit 11 set (`test ch,8`), else null; the key and the returned iterator share the `push ecx` frame slot.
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
class CIsSeatWithSpaceOwnedBy {
public:
    CIsSeatWithSpaceOwnedBy(const CThing* owner) : POwner(owner) { }
    bool operator()(const CIntelligentPointer<CThing>& thing) const;   // 0x00945E70
private:
    const CThing* POwner;
};
}

CThingObject* CAIStateGroup_SitForMeal::GetPFreeChair() const
{
    CThingBuilding* home = GetCreature().GetHomeBuilding();
    CTCThingOwner* owner;
    if (home == 0 || !home->GetTC(TCI_THING_OWNER, &owner))
        return 0;
    {
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        std::list<CIntelligentPointer<CThing> >::const_iterator it = std::find_if(things.begin(), things.end(), CIsSeatWithSpaceOwnedBy(home));   // 0x00946020
        if (it != things.end()) {
            CThing* chair = (*it).Get();
            if (chair->GetTypeFlags() & 0x800)
                return (CThingObject*)chair;
        }
    }
    return 0;
}
