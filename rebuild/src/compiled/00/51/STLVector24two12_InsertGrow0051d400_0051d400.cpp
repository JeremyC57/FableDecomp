// 0051d400 STL::Vector24_two12::InsertGrow_0051d400
// Layout: element stride24 derived from retail pointer division and allocation; concrete identity uncertain except cited caller.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Layout: retail two 12-byte subobject ctors at00514eb0 and0051b4c0; stride24.
//   Layout: retail STL vector object uses three contiguous pointer words at+0,+4,+8.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051d400 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
