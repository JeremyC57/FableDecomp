// Recovered original const CThing pointer specialization used by the Minion door sort.
// Retail: Fable.exe 0x009323D0, 80 bytes.
// Leaf: ??$__unguarded_insertion_sort_aux@PAPBVCThing@@PBV1@P6I_NPBV1@0@Z@std@@YIXPAPBVCThing@@00P6I_NPBV1@1@Z@Z
// Flags: none
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThing;
typedef bool (FABLE_FASTCALL *ThingCompare)(const CThing*,const CThing*);
namespace std {
template void FABLE_FASTCALL __unguarded_insertion_sort_aux(const CThing**,const CThing**,const CThing**,ThingCompare);
}
