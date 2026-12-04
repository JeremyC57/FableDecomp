// Leaf: ??$__uninitialized_copy@PAVCFlash@NCreatureHitNotification@@PAV12@@std@@YIPAVCFlash@NCreatureHitNotification@@PAV12@00ABU__false_type@0@@Z
// The original flash range copy constructs each destination flash and its geometry.
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCCreatureHitNotification.h"
typedef NCreatureHitNotification::CFlash Flash;
template Flash* FABLE_FASTCALL std::__uninitialized_copy<Flash*,Flash*>(Flash*,Flash*,Flash*,const std::__false_type&);
