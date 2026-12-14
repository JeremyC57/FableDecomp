// CThingSearchTools::GetAllLeafThings(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>& filter, std::list<const CThingMarker*>& things) const -- (<CThingMarker>) every scan-visible CThingMarker passing both filters, appended to the list
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617780, 144 bytes, thiscall, `ret 8`.
// Identity (proven): PeekTypeList(11) is CThingMarker's type list (ThingListType 11, as the landed CThingSearchTools rows) and
//   the first filter called is CThingFilter_HasTC::operator() 0x006A80A0; Ego_r.pdb/FableWin.pdb ??$GetAllLeafThings@VCThingMarker@@V?$list@...
//   V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEX...@Z is the only list + Bind2<CThingFilter_HasTC, InMap>
//   instantiation for CThingMarker; its callers are CTCInventoryMap::FindTeleports 0x005FC620, FindTeleportsForActiveRegion 0x005FD1D0 and CreateMiniMapMarkers 0x00603000. The manifest's "GetAllLeafThings<CThingAICreature, vector<...>>" is propagated.
// Callees: CThingSearchTools::PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator()(const CThing&) const 0x006A80A0,
//   CThingFilter_InMap::operator()(const CThing&) const 0x006A7930, malloc 0x00BFEA0E (the list node).
// Shape (family M167, representative 0x00617780): the M111 loop (end() re-read every pass, the inline IsIncludedInThingScans
//   test, push_back as insert(end(), x) with placement new's null test on the node's value) with both filters out of line.
// Header debt: engine/CThingSearchTools.h declares no member functions, so the class is modelled locally with its Ego_r.pdb
//   members to carry the member template's real name.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   ---- CThing (retail layout): the state bit byte +0x91 = Dead 0x01, IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
//   The thing manager's per-type lists: STLport list<CThing*> (node = next, prev, value).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/00617780 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$GetAllLeafThings@VCThingMarker@@V?$list@PBVCThingMarker@@V?$allocator@PBVCThingMarker@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$list@PBVCThingMarker@@V?$allocator@PBVCThingMarker@@@std@@@std@@@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"


inline __declspec(noinline) bool CThingFilter_HasTC::operator()(const CThing& thing) const
{
    return thing.HasTC(Type);
}

template void CThingSearchTools::GetAllLeafThings<CThingMarker, std::list<const CThingMarker*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>& filter,std::list<const CThingMarker*>& result) const;

inline __declspec(noinline) const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    return ThingManager.GetTypeList(static_cast<unsigned char>(type));
}
