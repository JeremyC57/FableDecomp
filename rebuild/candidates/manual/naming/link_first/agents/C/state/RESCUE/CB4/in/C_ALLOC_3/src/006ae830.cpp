// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& things) [TThing = CThingAICreature, TContainer = list<CThingAICreature*>, TFilter = CThingFilter_None] -- append every scan-visible AI creature of its type list to the result list
// Leaf: GetAllLeafThings
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AE830, length 115 bytes (`ret 8`).
// Callees: PeekTypeList(long) 0x0049C780, malloc 0x00BFEA0E (the list node).
// Identity: the catalog label <CThingBuilding, vector<CThingBuilding*>> is propagated; PeekTypeList(1) and the malloc(0x0c) node
//   make this the AI-creature LIST instance (caller CThingPlayerCreature::ResetThingReactions).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_None.h"
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::list<CThingAICreature*>, CThingFilter_None>(const CThingFilter_None&, std::list<CThingAICreature*>&) const;
