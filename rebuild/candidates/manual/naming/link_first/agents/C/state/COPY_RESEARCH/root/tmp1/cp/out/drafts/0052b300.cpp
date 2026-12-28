// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThingAICreature, TContainer = std::vector<CThingAICreature*>, TFilter = CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC>] -- append every scan-visible AI creature that has the second filter's thing component to the result vector
// Leaf: ??$GetAllThings@VCThingAICreature@@V?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_None@@VCThingFilter_HasTC@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_None@@VCThingFilter_HasTC@@@@AAV?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B300, 150 bytes (`ret 8`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0 (through the bind's second reference; CThingFilter_None inlines to true),
// vector::_M_insert_overflow 0x00515CC0.
// Model: engine/CThingSearchTools.h (GetAllThings with Ego_d.pdb's locals), engine/CThingAICreature.h, the shared filters and STLport's vector.
// Shape: scan test, then the type-mask test (mask 0x1f), then the filter on the thing reference; the push goes through a local copy of the pointer.
//   The empty __true_type tag shares the dead argument slot; _M_insert_overflow is STLport's own text, visible and called.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind2.h"
typedef std::vector<CThingAICreature*> CreatureVector;
template void CThingSearchTools::GetAllThings<CThingAICreature, CreatureVector, CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC> >(const CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC>&, CreatureVector&) const;
