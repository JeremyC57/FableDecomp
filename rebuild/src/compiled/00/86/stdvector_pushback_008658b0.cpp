// Leaf: ?push_back@?$vector@VCFlash@NCreatureHitNotification@@V?$allocator@VCFlash@NCreatureHitNotification@@@std@@@std@@QAEXABVCFlash@NCreatureHitNotification@@@Z
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CREATURE_HIT_FLASH_COPY
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL

#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"
typedef NCreatureHitNotification::CFlash Flash;
namespace std { template<> void vector<Flash>::_M_insert_overflow(Flash*,const Flash&,const __false_type&,unsigned int,bool); }

template void std::vector<Flash>::push_back(const Flash&);
