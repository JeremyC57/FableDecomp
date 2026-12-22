// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& result) [TThing = CThingMarker, TContainer = std::list<CThingMarker*>, TFilter = CThingFilter_HasTC] -- append every scan-visible thing of the marker type list (11) that has the filter's thing component to the result list
// Leaf: ??$GetAllLeafThings@VCThingMarker@@V?$list@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@VCThingFilter_HasTC@@@CThingSearchTools@@QBEXABVCThingFilter_HasTC@@AAV?$list@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617860, 129 bytes (+ int3 padding to 144) (`ret 8`).
// Callees: PeekTypeList(11) 0x0049C780, CThingFilter_HasTC::operator() 0x006A80A0, malloc 0x00BFEA0E (list node).
// Identity: type list 11 is the marker list (landed GetPFirstLeafThing siblings); the catalog label's
// vector<CThingBuilding const*> is propagated -- the body pushes into an STLport list.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORT
#define FABLE_RETAIL_CTCINVENTORYMAP_TELEPORTHEROTOGUILD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCTeleporter.h"
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ThingAlive.h"

template void CThingSearchTools::GetAllLeafThings<CThingMarker, std::list<CThingMarker*>, CThingFilter_HasTC>(const CThingFilter_HasTC&, std::list<CThingMarker*>&) const;
