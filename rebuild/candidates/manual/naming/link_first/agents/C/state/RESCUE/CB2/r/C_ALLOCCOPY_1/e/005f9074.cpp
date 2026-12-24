// std::vector::operator=(const vector<pair<long, EHeroAbility> >& x) -- assign the hero ability-button map's entry vector: reallocate and copy when x outgrows the capacity, else copy over the live elements and copy-construct the rest
// Leaf: ??4?$vector@
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9074, 169 bytes, thiscall `ret 4`, in a size-optimised TU (unaligned entry, ebp frame).
// Callers: 0x005F9BBB -- CVectorMap<long, EHeroAbility>::operator= 0x005F9BB2 (the map's vector, then Dirty), which the landed
//   CTCInventoryAbilities::Copy 0x005F3DC6 calls for AbilityButtons; and 0x005F942E.
// Callees: _M_allocate_and_copy(n, first, last) 0x005F8BD8, free 0x00BFEA14, __copy(first, last, result,
//   random_access_iterator_tag, ptrdiff_t*) 0x005F7C3A, __uninitialized_copy(first, last, result, __false_type) 0x005F8325 (landed).
// Element: STLport pair<long, EHeroAbility> (8 bytes); a struct, so the type traits give __false_type: element-wise __copy and
//   placement-copy __uninitialized_copy.
// Label: catalog "vector<unsigned int>::operator=" is propagated.
// Shape: STLport 4.6 `operator=` verbatim (`_M_allocate_and_copy` + `_M_clear` + `_M_start/_M_end_of_storage` when xlen >
//   capacity(); `__copy_ptrs` + _Destroy when size() >= xlen; else `__copy_ptrs` over size() then `__uninitialized_copy` of
//   the rest; `_M_finish = _M_start + xlen`). The empty tag temporaries share the dead byte at [ebp+0Bh]; the common
//   `(ptrdiff_t*)0` push is hoisted above the size test. `#pragma optimize("s", on)` stands for the TU's size optimisation.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template std::vector<std::pair<long, EHeroAbility> >& std::vector<std::pair<long, EHeroAbility> >::operator=(const std::vector<std::pair<long, EHeroAbility> >&);
