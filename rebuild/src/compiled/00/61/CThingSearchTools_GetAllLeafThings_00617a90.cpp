// CThingSearchTools::GetAllLeafThings(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>& filter, std::list<const CThingBuilding*>& things) const -- (<CThingBuilding>) every scan-visible CThingBuilding passing both filters, appended to the list
// Leaf: ??$GetAllLeafThings@VCThingBuilding@@V?$list@PBVCThingBuilding@@V?$allocator@PBVCThingBuilding@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$list@PBVCThingBuilding@@V?$allocator@PBVCThingBuilding@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617A90, 144 bytes, thiscall, `ret 8`.
// Identity (proven): PeekTypeList(3) is CThingBuilding's type list (ThingListType 3, as the landed CThingSearchTools rows) and
//   the first filter called is CThingFilter_HasTC::operator() 0x006A80A0; Ego_r.pdb/FableWin.pdb ??$GetAllLeafThings@VCThingBuilding@@V?$list@...
//   V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEX...@Z is the only list + Bind2<CThingFilter_HasTC, InMap>
//   instantiation for CThingBuilding; its callers are CTCInventoryMap's region-description builders 0x006001E0 / 0x00600B60 and CreateMiniMapMarkers 0x00603000. The manifest's "GetAllLeafThings<CThingAICreature, vector<...>>" is propagated.
// Callees: CThingSearchTools::PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator()(const CThing&) const 0x006A80A0,
//   CThingFilter_InMap::operator()(const CThing&) const 0x006A7930, malloc 0x00BFEA0E (the list node).
// Shape (family M167, representative 0x00617780): the M111 loop (end() re-read every pass, the inline IsIncludedInThingScans
//   test, push_back as insert(end(), x) with placement new's null test on the node's value) with both filters out of line.
// Model: the shared headers; an explicit instance of the body in engine/CThingSearchTools.h.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> TFilter;
template void CThingSearchTools::GetAllLeafThings<CThingBuilding, std::list<const CThingBuilding*>, TFilter>(const TFilter&, std::list<const CThingBuilding*>&) const;
