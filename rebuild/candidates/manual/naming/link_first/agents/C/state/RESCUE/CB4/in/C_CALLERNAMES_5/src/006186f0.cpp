// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& things) [TThing = CThingAICreature, TContainer = vector<CThingAICreature*>, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>] -- append every scan-visible AI creature of its type list that passes both filters
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Naming (naming wave 23): the search templates call the filter on a reference (`filter(*p)`); CFilter_Bind2/3 hold their filters by pointer (Ego_r.pdb F1/F2/F3) and forward the reference; each CThingFilter_X::operator() takes its PDB `const T&` (DECISIONS_W22_RESOLVED item 2).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006186F0, length 155 bytes (`ret 8`).
// Callees: PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator() 0x006A80A0 (the component bitset test), CThingFilter_InMap::operator() 0x006A7930, vector::_M_insert_overflow 0x00515CC0.
// Model: CThingSearchTools from engine/CThingSearchTools.h (only passed through to the list getter); CThing, the thing list and
//   the result container are local retail-layout models (retail CThing sits 0x10 below Ego_r.pdb from ThingTypeFlags on; the
//   state byte +0x91 = Dead 0x01, IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20).
// Shape: the IsIncludedInThingScans test is inlined (`not cl ; test cl,1`); a vector push_back of an rvalue `(T*)thing` lands the value in the dead container argument slot,
//   and the same-TU noinline _M_insert_overflow stand-in lets VC7.1 home the __true_type tag in the filter argument slot.
// Identity: the catalog names the first filter CThingFilter_EnemyCreature; its callee 0x006A80A0 is the HasTC bitset test (UsingComponents +0x20).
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
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> CCreatureFilter;
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::vector<CThingAICreature*>, CCreatureFilter>(
    const CCreatureFilter& filter, std::vector<CThingAICreature*>& result) const;
