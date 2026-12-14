//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00454961 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$_M_allocate_and_copy@PBJ@?$vector@JV?$allocator@J@std@@@std@@IAEPAJIPBJ0@Z
// Flags: /O2 /Oy /Os /Gr /W3
#pragma optimize("y",off)
// The vector<long> assignment at 00454886 passes const long pointers.
// STLport calls the separate true-tag range transfer at 0045493E.
#include "rebuild_abi.h"
#include "fable_compiler.h"
// Inline-budget: 00454961 expands the shared malloc allocator in the size build.
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#include "stlport/fable_containers.h"

namespace std {
template<> long* FABLE_FASTCALL __uninitialized_copy<const long*,long*>(
    const long*,const long*,long*,const __true_type&);
template long* vector<long>::_M_allocate_and_copy<const long*>(unsigned int,const long*,const long*);
}
