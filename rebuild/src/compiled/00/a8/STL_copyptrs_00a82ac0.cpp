// std::__copy_ptrs(first, last, result, __false_type) for list<C2DLineF> -- STLport 4.6: assign the lists from the first to the last
// Leaf: ??$__copy_ptrs@PBV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@PAV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PBV10@0PAV10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A82AC0, 68 bytes.
// Caller: vector::operator= 0x00A83D70. Callee: list::operator= 0x00517720.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_COPY_FORCEINLINE
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> TLines;
extern template TLines& TLines::operator=(const TLines&);   // 0x00517720, called
template TLines* __fastcall std::__copy_ptrs<const TLines*, TLines*>(const TLines*, const TLines*, TLines*, const std::__false_type&);
