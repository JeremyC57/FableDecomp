// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCNavigationLayerUpdate@CNavigationAreaUpdate@@V?$allocator@VCNavigationLayerUpdate@CNavigationAreaUpdate@@@std@@@std@@IAEXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@ABV34@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {template void vector<Layer>::_M_insert_overflow(Layer*,const Layer&,const __false_type&,unsigned int,bool);}
