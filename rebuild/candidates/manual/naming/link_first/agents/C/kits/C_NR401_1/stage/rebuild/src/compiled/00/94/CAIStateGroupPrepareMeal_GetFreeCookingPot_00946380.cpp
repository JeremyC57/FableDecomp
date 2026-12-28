// CAIStateGroup_PrepareMeal::GetFreeCookingPot() -- find the cooking pot among the things of the creature's home
// Leaf: ?GetFreeCookingPot@CAIStateGroup_PrepareMeal@@ABEPAVCThing@@XZ
// NF127 (2026-11-20, q5032): Ego_r.pdb 0x0096A3A0 + FableWin.pdb 0x02BB3570 ?GetFreeCookingPot@CAIStateGroup_PrepareMeal@@ABEPAVCThing@@XZ
//   (private const); its only caller CAIStateGroup_PrepareMeal::IsRunnable 0x00946400 binds it. Moved off the local
//   CAIStateGroup_SitForMeal / CAIStateGroupBase / CAIBrain models onto engine/CAIStateGroup_PrepareMeal.h (retail branch, opt-in
//   FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_GETFREECOOKINGPOT), engine/CAIStateGroupBase.h and engine/CAIBrain.h (GetCreature).
//   Was CAIStateGroup_SitForMeal::GetPCookingPot.
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00946380, length 116 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the home at CThingAICreature+0x168, then the found
// element), CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x21 = bit 1 of the presence word
// at +0x24), std::find_if<list iterator, CIsCookingPotForMeal> @ 0x009465E0 (/Gr algorithm TU: hidden result in ecx,
// both iterators and the 1-byte predicate on the stack, `ret 0Ch`).
//
// Shape: `home != 0 && home->GetInterface(&contents, 0x21)` (the bool lookup is the second `je` to the null
// tail), then find_if over the contents list with a VALUE-INITIALISED empty predicate (`CIsCookingPot()` with
// no user constructor gives the `mov byte ptr [esp+4],0` before the dword push); the key, the predicate and
// the returned iterator all share the single `push ecx` frame slot. A hit returns the element's GetPItem, a
// miss (end() re-read from the list head) or no home returns null.
namespace std { template <class T0, class T1> struct _List_iterator; }
namespace std { template <class T0> struct _Const_traits; }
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
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL
#define FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_GETFREECOOKINGPOT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_PrepareMeal.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}


// The building's contents component (interface 0x21) keeps a VC6-era Dinkumware std::list of
// CIntelligentPointer<CThing> at +0x08 ({allocator byte, head, size}: head at +0x0c, node {next, prev, value}).
struct SThingListNode {
    SThingListNode* next;
    SThingListNode* prev;
    CIntelligentPointer<CThing> value;              // +0x08
};

// Scaffolding: the row's container model, spelled as the instance that Fable.exe calls.
namespace std {
template <> struct _List_iterator<CIntelligentPointer<CThing>, std::_Const_traits<CIntelligentPointer<CThing> > > {                     // 4-byte iterator class: returned through a hidden pointer
    SThingListNode* node;
    _List_iterator() {}
    _List_iterator(SThingListNode* n) : node(n) {}
};
}
typedef std::_List_iterator<CIntelligentPointer<CThing>, std::_Const_traits<CIntelligentPointer<CThing> > > SThingListIterator;

struct CThingList {
    unsigned char allocator;                    // +0x00 (empty allocator, padded)
    SThingListNode* head;                       // +0x04
    long size;                                  // +0x08
    SThingListIterator begin() const { return SThingListIterator(head->next); }
    SThingListIterator end() const { return SThingListIterator(head); }
};

struct CTCBuildingContents {                    // interface type 0x21 component
    unsigned char _pad[0x8];
    CThingList Things;                          // +0x08
};

class CIsFreeCookingPot { public:                   // empty predicate with a user constructor (no zero store)
    CIsFreeCookingPot() {}
};

namespace std { template <class T0, class T1> T0 __fastcall find_if(T0, T0, T1); }   // 0x009465E0

CThing* CAIStateGroup_PrepareMeal::GetFreeCookingPot() const
{
    CThing* home = GetCreature().GetHomeBuilding();
    CTCBuildingContents* contents;
    if (home != 0 && home->GetTC(TCI_THING_OWNER, &contents)) {
        SThingListIterator it = std::find_if<std::_List_iterator<CIntelligentPointer<CThing>, std::_Const_traits<CIntelligentPointer<CThing> > >, CIsFreeCookingPot >(contents->Things.begin(), contents->Things.end(),
                                                        CIsFreeCookingPot());
        if (it.node != contents->Things.end().node)
            return it.node->value.Get();
    }
    return 0;
}
