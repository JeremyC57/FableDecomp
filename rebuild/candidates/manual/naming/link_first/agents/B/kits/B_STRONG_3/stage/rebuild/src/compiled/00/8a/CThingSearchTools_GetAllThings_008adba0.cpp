// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThing, TContainer = std::vector<CThing*>, TFilter = CThingFilter_HasDefGlobalIndex] -- append every scan-visible thing passing the filter to the result vector
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasDefGlobalIndex@@@CThingSearchTools@@QBEXABVCThingFilter_HasDefGlobalIndex@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ADBA0, 140 bytes (`ret 8`).
// Identity (proven): its one filter call is the bound ??RCThingFilter_HasDefGlobalIndex@@QBE_NABVCThing@@@Z 0x006A70B0; callers CGameScriptInterface::GetAllThingsWithDefName / ...ByDistanceFrom.
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasDefGlobalIndex::operator() 0x006A70B0, vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Body: the shared engine/CThingSearchTools.h template (scan test, type-mask test, filter, push_back); the row's own CThing, list, vector and filter models are gone.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasDefGlobalIndex> so this
// object emits it out of line as a pick-any COMDAT (retail 0x008ADBA0 is that out-of-line copy). Internal to this TU; never called.
void (CThingSearchTools::* ReferenceGetAllThingsCThingHasDefGlobalIndex())(const CThingFilter_HasDefGlobalIndex&, std::vector<CThing*>&) const
{
    return &CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasDefGlobalIndex>;
}
}
