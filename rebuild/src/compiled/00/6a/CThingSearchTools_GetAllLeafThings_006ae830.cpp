// CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None>(filter, things) const -- every AI creature that thing scans see goes to the end of the list
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AE830, length 115 bytes (`ret 8`).
// Identity: type list 1 = CThingAICreature, a list (nodes from malloc(0x0C)), a filter that leaves no call and no test; FableWin.pdb has this
//   spelling in the object of CThingPlayerCreature, whose ResetThingReactions 0x006AC140 is the only caller; the pointer goes into the list as it is.
// Callees: CThingSearchTools::PeekTypeList 0x0049C780, malloc 0x00BFEA0E (the list node).
// Shape: CThing::IsIncludedInThingScans is expanded (`not cl ; test cl,1`); the filter accepts every thing and leaves no code.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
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
