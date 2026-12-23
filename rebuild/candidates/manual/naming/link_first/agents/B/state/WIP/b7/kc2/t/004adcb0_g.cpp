// Flags: /Gr
// Leaf: ??$for_each@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@VCFillListIfPlayerStart@?A0xba32f203@@@std@@YI?AVCFillListIfPlayerStart@?A0xba32f203@@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@0@0V12@@Z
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
