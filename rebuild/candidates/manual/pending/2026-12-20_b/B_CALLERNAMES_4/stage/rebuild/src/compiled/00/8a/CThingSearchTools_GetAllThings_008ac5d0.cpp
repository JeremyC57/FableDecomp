// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThingDeadCreature, TContainer = std::list<CThing*>, TFilter = CThingFilter_None] -- append every scan-visible dead creature to the result list
// Leaf: ??$GetAllThings@VCThingDeadCreature@@V?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008AC5D0, 129 bytes (+ int3 padding to 144) (`ret 8`).
// Callees: PeekClassList() 0x0049C770, malloc 0x00BFEA0E (list node); CThingFilter_None inlines to true.
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGDEADCREATURE
#define FABLE_RETAIL_CTHINGDEADCREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetAllThings<CThingDeadCreature, std::list<CThing*>, CThingFilter_None> so
// this object emits it out of line as a pick-any COMDAT (retail 0x008AC5D0 is that out-of-line copy). Internal to this TU; never called.
void (CThingSearchTools::* ReferenceGetAllThingsCThingDeadCreatureNone())(const CThingFilter_None&, std::list<CThing*>&) const
{
    return &CThingSearchTools::GetAllThings<CThingDeadCreature, std::list<CThing*>, CThingFilter_None>;
}
}
