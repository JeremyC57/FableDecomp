// Leaf: ?_M_insert_overflow@?$vector@VCFlash@NCreatureHitNotification@@V?$allocator@VCFlash@NCreatureHitNotification@@@std@@@std@@IAEXPAVCFlash@NCreatureHitNotification@@ABV34@ABU__false_type@2@I_N@Z
// The retail object calls the 27-byte Flash range destructor at 004E366B.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL

#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"
typedef NCreatureHitNotification::CFlash Flash;
template void std::vector<Flash>::_M_insert_overflow(Flash*,const Flash&,const std::__false_type&,unsigned int,bool);
