// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& things) [TThing = CThingAICreature, TContainer = vector<CThingAICreature*>, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>] -- append every scan-visible AI creature of its type list that passes both filters
// Leaf: GetAllLeafThings
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006186F0, length 155 bytes (`ret 8`).
// Callees: PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator() 0x006A80A0 (the component bitset test), CThingFilter_InMap::operator() 0x006A7930, vector::_M_insert_overflow 0x00515CC0.
// Identity: the catalog names the first filter CThingFilter_EnemyCreature; its callee 0x006A80A0 is the HasTC bitset test (UsingComponents +0x20).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> TFilter;
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::vector<CThingAICreature*>, TFilter>(const TFilter&, std::vector<CThingAICreature*>&) const;
