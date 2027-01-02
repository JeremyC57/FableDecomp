// std::sort<CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare>(first, last, comp) -- STLport stl/_algo.c: sorts wide strings without regard to case
// Leaf: ??$sort@PAVCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@0VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004977D0, 110 bytes, fastcall, `ret 4`. Callers: CFrontendGameComponent::GetWorldNames 0x00495890 and GetProfileNames 0x004959E0.
// Name: descriptive (no PDB has STLport). FableWin.pdb has the same sort in frontend_game_component.obj, with another library's names (_Sort, _Push_heap ..) and with this comparator,
//   which stands in game_component_helpers.hpp, lines 20-22.
// Unit: the whole sort. VC7.1 writes it in the order in which it stands in Fable.exe, 0x00496EE0 to 0x004977D0. Thin rows of this file:
//   0x00496EE0 __median, 0x00496FD0 __unguarded_linear_insert, 0x00497060 __push_heap, 0x00497130 __unguarded_insertion_sort_aux, 0x00497160 __adjust_heap, 0x00497200 __unguarded_partition,
//   0x004972E0 __unguarded_insertion_sort, 0x00497310 __pop_heap, 0x00497350 __make_heap, 0x00497460 copy_backward, 0x00497500 __linear_insert, 0x00497570 sort_heap, 0x004975E0 __insertion_sort,
//   0x00497620 __partial_sort, 0x00497740 __introsort_loop.
// The object also holds eight functions of the sort that stand in Fable.exe without a caller and have no row: swap 0x00496F90, iter_swap 0x004970F0, __copy_backward_ptrs 0x004973A0,
//   __pop_heap_aux 0x004973E0, make_heap 0x00497440, pop_heap 0x004974A0, __final_insertion_sort 0x004976C0, partial_sort 0x00497700.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCASEINSENSITIVESTRINGCOMPARE_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_sort.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

typedef NGameComponentHelpers::CCaseInsensitiveStringCompare TCompare;
template void FABLE_FASTCALL std::sort(CWideString*, CWideString*, TCompare);
