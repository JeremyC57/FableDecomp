// 004eaad0 std::vector<CPrizeScoreDef>::operator=
// Leaf: ??4?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAAD0.
// Form: as row 0x004EBF32 (the same template function, other types), shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
#include "engine/CPrizeScoreDef.h"

template std::vector<CPrizeScoreDef>& std::vector<CPrizeScoreDef>::operator=(const std::vector<CPrizeScoreDef>&);
