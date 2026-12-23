// CThingSearchTools::GetAllLeafThings(const CFilter_Bind2<CThingFilter_HasInformation, CThingFilter_InMap>& filter, std::list<CThingAICreature*>& things) const -- (<CThingAICreature>) every scan-visible CThingAICreature passing both filters, appended to the list
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasInformation@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasInformation@@VCThingFilter_InMap@@@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617A00, 144 bytes, thiscall, `ret 8`.
// Identity (proven): PeekTypeList(1) is CThingAICreature's type list (ThingListType 1, as the landed CThingSearchTools rows) and
//   the first filter called is CThingFilter_HasInformation::operator() 0x006A7140; Ego_r.pdb/FableWin.pdb ??$GetAllLeafThings@VCThingAICreature@@V?$list@...
//   V?$CFilter_Bind2@VCThingFilter_HasInformation@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEX...@Z is the only list + Bind2<CThingFilter_HasInformation, InMap>
//   instantiation for CThingAICreature; its caller is CTCInventoryMap::CreateMiniMapMarkers 0x00603000. The manifest's "GetAllLeafThings<CThingAICreature, vector<...>>" is propagated.
// Callees: CThingSearchTools::PeekTypeList(long) 0x0049C780, CThingFilter_HasInformation::operator()(const CThing&) const 0x006A7140,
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
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasInformation.h"
#include "engine/CThingFilter_InMap.h"
typedef CFilter_Bind2<CThingFilter_HasInformation, CThingFilter_InMap> TFilter;
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::list<CThingAICreature*>, TFilter>(const TFilter&, std::list<CThingAICreature*>&) const;
