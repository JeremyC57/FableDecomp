// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& things) [TThing = CThingAICreature, TContainer = vector<CThingAICreature*>, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>] -- append every scan-visible AI creature of its type list that passes both filters
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Naming (naming wave 23): the search templates call the filter on a reference (`filter(*p)`); CFilter_Bind2 holds its filters by reference (Ego_r.pdb F1/F2); each CThingFilter_X::operator() takes its PDB `const T&` (DECISIONS_W22_RESOLVED item 2).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006186F0, length 155 bytes (`ret 8`).
// Callees: PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator() 0x006A80A0 (the component bitset test), CThingFilter_InMap::operator() 0x006A7930, vector::_M_insert_overflow 0x00515CC0.
// Model: engine/CThingSearchTools.h (GetAllLeafThings), engine/CThingAICreature.h, the shared filters and STLport's vector.
// Shape: the IsIncludedInThingScans test is inlined (`not cl ; test cl,1`); the push_back argument `static_cast<T*>(thing)` lands in the dead container argument slot,
//   and the empty __true_type tag in the filter argument slot. _M_insert_overflow is STLport's own text, visible and called.
// Identity: the catalog names the first filter CThingFilter_EnemyCreature; its callee 0x006A80A0 is the HasTC bitset test (UsingComponents +0x20).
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
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"
typedef std::vector<CThingAICreature*> CreatureVector;
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, CreatureVector, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>&, CreatureVector&) const;
