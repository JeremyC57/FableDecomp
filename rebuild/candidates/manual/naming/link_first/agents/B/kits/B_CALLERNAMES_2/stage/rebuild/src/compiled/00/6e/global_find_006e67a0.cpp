// Leaf: ??$__find@PAV?$CIntelligentPointer@VCThing@@@@PBVCThing@@@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@0ABQBVCThing@@ABUrandom_access_iterator_tag@0@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_algorithm.h"
typedef CIntelligentPointer<CThing> CThingPtr;
template CThingPtr* __fastcall std::__find<CThingPtr*, const CThing*>(CThingPtr*, CThingPtr*, const CThing* const&, const std::random_access_iterator_tag&);
