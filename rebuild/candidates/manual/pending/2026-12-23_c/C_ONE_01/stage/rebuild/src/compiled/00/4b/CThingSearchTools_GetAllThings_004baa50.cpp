// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThing, TContainer = std::list<CThing*>, TFilter = CThingFilter_HasAnyScriptName] -- append every scan-visible thing passing the filter to the result list
// Leaf: ??$GetAllThings@VCThing@@V?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasAnyScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasAnyScriptName@@AAV?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BAA50, 133 bytes (`ret 8`).
// Callees: PeekClassList() 0x0049C770, malloc 0x00BFEA0E (list node), CThingFilter_HasAnyScriptName::operator() 0x006A74F0.
// Shape: the thing-list pointer is spilled to the `push ecx` slot (esi is reused for the list end node);
// the list insert reads end()->prev once into a local (`mov ecx,[esi+4]` before the node stores).
// Model: CThingSearchTools from engine/CThingSearchTools.h (`this` is only passed through to the list getter);
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ATTACHENTITIES
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasAnyScriptName.h"
#include "engine/CWorld.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"

template void CThingSearchTools::GetAllThings<CThing, std::list<CThing*>, CThingFilter_HasAnyScriptName>(const CThingFilter_HasAnyScriptName&, std::list<CThing*>&) const;
