// std::for_each(std::list<CClass*>::const_iterator first, std::list<CClass*>::const_iterator last, CFillListIfPlayerStart f) -- the CWorld file's own copy: append every holy site of the list that is a player start to f.Sites; returns f
// Leaf: ??$for_each@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@VCFillListIfPlayerStart@?A0xba32f203@@@std@@YI?AVCFillListIfPlayerStart@?A0xba32f203@@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@0@0V12@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ADCB0, 119 bytes (128 with padding), `ret 0Ch` (/Gr __fastcall: the hidden result in ecx;
//   the two list iterators and the functor by value on the stack, edx unused).
// Name: FableWin.pdb 0x01B5E8B0. There the functor of the CWorld file stands in an unnamed namespace (hash ?A0xba32f203; it follows the build path);
//   0x0048D5C0 is the player file's copy, with a global functor. Caller: CWorld::TeleportHeroToHSP 0x004A0940. Was CopyIfFlagSet.
// Callee: vector<CThingHolySite*>::_M_insert_overflow 0x0048D0D0. The +0xD4 bool is CThingHolySite::IsPlayerStart.
// Shape: as 0x0048D5C0; the loop keeps `site` in the dead functor argument slot, because push_back takes it by const reference.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART
#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CThingHolySite.h"
#include "stlport/fable_algorithm.h"
namespace {
class CFillListIfPlayerStart {
    std::vector<CThingHolySite*>& Sites;
public:
    CFillListIfPlayerStart(std::vector<CThingHolySite*>& sites) : Sites(sites) { }
    void operator()(CClass* thing) {
        CThingHolySite* site = static_cast<CThingHolySite*>(thing);
        if (site->IsPlayerStart())
            Sites.push_back(site);
    }
};
}
template CFillListIfPlayerStart __fastcall std::for_each<std::list<CClass*>::const_iterator, CFillListIfPlayerStart>(std::list<CClass*>::const_iterator, std::list<CClass*>::const_iterator, CFillListIfPlayerStart);
