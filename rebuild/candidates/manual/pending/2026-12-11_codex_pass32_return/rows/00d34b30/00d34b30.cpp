// Flags: /d2inlT1 /d2inlS21
// Inline-budget: inline the local element copy and the STLport algorithms; keep both placement-loop element constructors out of line.
// Leaf: ?_M_fill_insert@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXPAVCScriptThing@@IABV3@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"


namespace std {
template<> FABLE_FORCEINLINE CScriptThing* __copy_backward(
    CScriptThing* first, CScriptThing* last, CScriptThing* result,
    const random_access_iterator_tag&, int*)
{
    for (int remaining = last - first; remaining > 0; --remaining)
        *--result = *--last;
    return result;
}
template<> FABLE_FORCEINLINE CScriptThing* __copy_backward_ptrs(
    CScriptThing* first, CScriptThing* last, CScriptThing* result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template<> FABLE_FORCEINLINE void fill(CScriptThing* first, CScriptThing* last, const CScriptThing& value)
{
    for (; first != last; ++first)
        *first = value;
}
}

template void std::vector<CScriptThing>::_M_fill_insert(CScriptThing*, unsigned int, const CScriptThing&);
