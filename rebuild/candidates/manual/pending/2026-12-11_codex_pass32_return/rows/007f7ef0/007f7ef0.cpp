// Leaf: ??$__find_if@PAPAVCThing@@V?$unary_negate@VCIsTriggerActivated@@@std@@@std@@YIPAPAVCThing@@PAPAV1@0V?$unary_negate@VCIsTriggerActivated@@@0@ABUrandom_access_iterator_tag@0@@Z
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "engine/CIsTriggerActivated.h"
#include "stlport/targeting_algorithms.h"

namespace std {
template CThing** FABLE_FASTCALL __find_if(CThing**, CThing**, unary_negate<CIsTriggerActivated>, const random_access_iterator_tag&);
template CThing** FABLE_FASTCALL find_if(CThing**, CThing**, unary_negate<CIsTriggerActivated>);
template class unary_negate<CIsTriggerActivated>;
}
