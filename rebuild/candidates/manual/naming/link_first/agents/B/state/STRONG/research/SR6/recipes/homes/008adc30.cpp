// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_InMap@@@CThingSearchTools@@QBEXABVCThingFilter_InMap@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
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
#include "engine/CThingFilter_InMap.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetAllThings<CThing, std::vector<CThing*>, CThingFilter_InMap> so this
// object emits it out of line as a pick-any COMDAT (retail 0x008ADC30 is that out-of-line copy). Internal to this TU; never called.
void (CThingSearchTools::* ReferenceGetAllThingsCThingInMap())(const CThingFilter_InMap&, std::vector<CThing*>&) const
{
    return &CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_InMap>;
}
}
