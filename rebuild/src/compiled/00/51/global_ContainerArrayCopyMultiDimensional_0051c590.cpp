// 0051c590 std::__uninitialized_copy (catalog: ContainerArray_CopyMultiDimensional; element types unknown)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Layout: retail 0051c590 steps pairs by 24 and elements by 16; vectors are three pointers.
//   Layout: 0x0051ac00 copies two key dwords and deep-copies list at+0x8; B stride0x10.
//   0x005152c0 allocates0x18-byte nodes with four-dword payload at+0x8.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051c590 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__uninitialized_copy@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@00ABU__false_type@0@@Z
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
namespace std {template Layer* __fastcall __uninitialized_copy(Layer*,Layer*,Layer*,const __false_type&);}
