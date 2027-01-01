// std::vector<EClothingSuitPart>::_M_insert_overflow(EClothingSuitPart* position, const EClothingSuitPart& x, const __false_type&, size_t fill_len, bool atend) -- STLport vector growth: allocate old + max(old, fill_len) slots, copy the head, construct fill_len copies of x, copy the tail unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z
// Retail: Fable.exe @ 0x005BB4E6, 180 bytes, `ret 14h` (thiscall; position, x, the __false_type reference, fill_len, atend).
// Element: the caller, push_back 0x005BBA94, is vector<EClothingSuitPart>'s; an enum goes down STLport's __false_type path.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, STLport __uninitialized_copy 0x005BA146 (fastcall, called twice).
// Shape: size code with a frame. __uninitialized_fill_n is expanded: its size form of stlport/fable_vector_counted_component_speed.h, as in 0x005B76D1 and 0x005B8743.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY
#include "stlport/fable_vector_counted_component_speed.h"
#include "engine/EClothingSuitPart.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template void std::vector<EClothingSuitPart, std::allocator<EClothingSuitPart> >::_M_insert_overflow(EClothingSuitPart*, const EClothingSuitPart&, const std::__false_type&, unsigned int, bool);
