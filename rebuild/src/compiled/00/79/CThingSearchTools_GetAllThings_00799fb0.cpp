// CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThing*>, CThingFilter_HasTC>(filter, result) const -- append every scan-visible marker with the filter's thing component to the result vector
// Leaf: ??$GetAllThings@VCThingMarker@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasTC@@@CThingSearchTools@@QBEXABVCThingFilter_HasTC@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00799FB0, 153 bytes (+ int3 padding), `ret 8`. Caller: CTCShopKeeper::OnInitialActivate 0x00799790.
// Name: Ego_r.pdb 0x0079FF20 and FableWin.pdb 0x0269F8F0. The type mask 0x8007 is CThingMarker's; the container holds CThing*.
// Callees: PeekClassList() const 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0, vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Shape: push_back in place. The pushed value and the empty __true_type temporary share the dead argument slot, which needs the overflow body
//   visible and out of line.
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingMarker.h"

template void CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThing*>, CThingFilter_HasTC>(const CThingFilter_HasTC&, std::vector<CThing*>&) const;
